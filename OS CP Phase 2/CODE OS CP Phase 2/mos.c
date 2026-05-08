#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

char M[300][4], IR[4], R[4];
int IC, C;
int SI, PI, TI;
int PTR, RA;

int ended = 0;
char jobIdStr[5] = "0000"; /* 4 chars from $AMJ card (keeps leading zeros) */

FILE *fin, *fout;

int TTC, LLC, TTL, TLL;
int operandVA;
int faultPage;

int usedFrame[30];

void clearJobData()
{
    memset(M, ' ', sizeof(M));
    memset(IR, ' ', sizeof(IR));
    memset(R, ' ', sizeof(R));

    IC = C = 0;
    SI = PI = TI = 0;
    PTR = RA = 0;

    TTL = TLL = TTC = LLC = 0;
    operandVA = 0;
    faultPage = -1;

    for (int i = 0; i < 30; i++)
        usedFrame[i] = 0;

    strcpy(jobIdStr, "0000");

    ended = 0;
}

/* IR display: trim trailing spaces (matches mos_phase2 irText style) */
void print_ir_line(void)
{
    int last = 3;
    while (last >= 0 && IR[last] == ' ')
        last--;

    fputs("IR : ", fout);
    if (last < 0)
        fputc(' ', fout);
    else
    {
        for (int i = 0; i <= last; i++)
            fputc(IR[i], fout);
    }
    fputc('\n', fout);
}

void dumpMemory()
{
    fprintf(fout, "JOB ID : %s\n", jobIdStr);
    fprintf(fout, "Page Table location : %d\n", PTR);

    for (int i = 0; i < 300; i++)
    {
        fprintf(fout, "%03d : ", i);

        for (int j = 0; j < 4; j++)
            fprintf(fout, "%c", M[i][j]);

        fprintf(fout, "\n");
    }

    fprintf(fout, "=======================\n\n");
}

int allocateFrameRandom()
{
    while (1)
    {
        int x = rand() % 30;
        if (!usedFrame[x])
        {
            usedFrame[x] = 1;
            return x;
        }
    }
}

int mapAddress(int VA)
{
    if (VA < 0 || VA >= 100)
    {
        PI = 2;
        return -1;
    }

    int pte = PTR + VA / 10;

    if (M[pte][0] == '*')
    {
        PI = 3;
        return -1;
    }

    int frame = (M[pte][2] - '0') * 10 + (M[pte][3] - '0');
    return frame * 10 + (VA % 10);
}

void TERMINATE(int em1)
{
    char *msg[] = {
        "NO ERROR",
        "OUT OF DATA ERROR",
        "LINE LIMIT EXCEED ERROR",
        "TIME LIMIT EXCEED ERROR",
        "OPCODE ERROR",
        "OPERAND ERROR",
        "INVALID PAGE FAULT"};

    fprintf(fout, "JOB ID : %s\n", jobIdStr);
    fprintf(fout, "%s\n", msg[em1]);
    fprintf(fout, "IC : %d\n", IC);
    print_ir_line();
    fprintf(fout, "TTC : %d\n", TTC);
    fprintf(fout, "LLC : %d\n", LLC);

    dumpMemory();

    fprintf(fout, "\n");
    ended = 1;
}

void READ()
{
    char line[100];

    if (!fgets(line, sizeof(line), fin) || strncmp(line, "$END", 4) == 0)
    {
        TERMINATE(1);
        return;
    }

    int k = 0;
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (line[k] != '\0' && line[k] != '\n')
                M[RA + i][j] = line[k++];
            else
                M[RA + i][j] = ' ';
        }
    }
}

void WRITE()
{
    if (LLC + 1 > TLL)
    {
        TERMINATE(2);
        return;
    }

    LLC++;

    /* One block = 10 words x 4 bytes (same as Phase-II PD). */
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 4; j++)
            fprintf(fout, "%c", M[RA + i][j]);

    fprintf(fout, "\n");
}

void MOS()
{
    if (TI == 2)
    {
        fprintf(fout, "JOB ID : %s\n", jobIdStr);

        if (PI == 1)
            fprintf(fout, "TIME LIMIT EXCEED AND OPCODE ERROR\n");
        else if (PI == 2)
            fprintf(fout, "TIME LIMIT EXCEED AND OPERAND ERROR\n");
        else
            fprintf(fout, "TIME LIMIT EXCEED ERROR\n");

        fprintf(fout, "IC : %d\n", IC);
        print_ir_line();
        fprintf(fout, "TTC : %d\n", TTC);
        fprintf(fout, "LLC : %d\n\n", LLC);

        ended = 1;
        return;
    }

    if (SI == 1)
        READ();
    else if (SI == 2)
        WRITE();
    else if (SI == 3)
        TERMINATE(0);
    else if (PI == 1)
        TERMINATE(4);
    else if (PI == 2)
        TERMINATE(5);
    else if (PI == 3)
    {
        if ((IR[0] == 'G' && IR[1] == 'D') || (IR[0] == 'S' && IR[1] == 'R'))
        {
            faultPage = ((IR[2] - '0') * 10 + (IR[3] - '0')) / 10;
            int frame = allocateFrameRandom();
            int pte = PTR + faultPage;

            M[pte][0] = '0';
            M[pte][1] = '0';
            M[pte][2] = frame / 10 + '0';
            M[pte][3] = frame % 10 + '0';

            PI = 0;
            IC--;
        }
        else
            TERMINATE(6);
    }

    SI = PI = 0;
}

void EXECUTE()
{
    while (!ended)
    {
        RA = mapAddress(IC);

        if (RA == -1)
        {
            MOS();
            continue;
        }

        memcpy(IR, M[RA], 4);
        IC++;

        if (IR[0] == 'H')
        {
            TTC++;
            SI = 3;
            MOS();
            continue;
        }

        if (!isdigit(IR[2]) || !isdigit(IR[3]))
        {
            PI = 2;
            MOS();
            continue;
        }

        /* First validate opcode */
        if (!(
                (IR[0] == 'G' && IR[1] == 'D') ||
                (IR[0] == 'P' && IR[1] == 'D') ||
                (IR[0] == 'L' && IR[1] == 'R') ||
                (IR[0] == 'S' && IR[1] == 'R') ||
                (IR[0] == 'C' && IR[1] == 'R') ||
                (IR[0] == 'B' && IR[1] == 'T')))
        {
            PI = 1;
            MOS();
            continue;
        }

        /* THEN do operand mapping */
        operandVA = (IR[2] - '0') * 10 + (IR[3] - '0');
        RA = mapAddress(operandVA);

        if (RA == -1)
        {
            MOS();
            continue;
        }

        if (IR[0] == 'G' && IR[1] == 'D')
        {
            TTC++;
            if (TTC > TTL)
                TI = 2;
            SI = 1;
            MOS();
            continue;
        }

        if (IR[0] == 'P' && IR[1] == 'D')
        {
            TTC++;
            if (TTC > TTL)
                TI = 2;
            SI = 2;
            MOS();
            continue;
        }

        if (IR[0] == 'L' && IR[1] == 'R')
            memcpy(R, M[RA], 4);
        else if (IR[0] == 'S' && IR[1] == 'R')
            memcpy(M[RA], R, 4);
        else if (IR[0] == 'C' && IR[1] == 'R')
            C = (memcmp(R, M[RA], 4) == 0);
        else if (IR[0] == 'B' && IR[1] == 'T')
        {
            if (C)
                IC = operandVA;
        }
        else
        {
            PI = 1;
            MOS();
            continue;
        }

        TTC++;

        if (TTC > TTL)
        {
            TI = 2;
            MOS();
        }
    }
}

void LOAD()
{
    char line[100];
    int page = 0;

    while (fgets(line, sizeof(line), fin))
    {
        if (strncmp(line, "$AMJ", 4) == 0)
        {
            clearJobData();

            char temp[5];

            strncpy(jobIdStr, line + 4, 4);
            jobIdStr[4] = '\0';

            strncpy(temp, line + 8, 4);
            temp[4] = '\0';
            TTL = atoi(temp);

            strncpy(temp, line + 12, 4);
            temp[4] = '\0';
            TLL = atoi(temp);

            int frame = allocateFrameRandom();
            PTR = frame * 10;

            for (int i = 0; i < 10; i++)
                for (int j = 0; j < 4; j++)
                    M[PTR + i][j] = '*';

            page = 0;
        }
        else if (strncmp(line, "$DTA", 4) == 0)
        {
            IC = 0;
            EXECUTE();
        }
        else if (strncmp(line, "$END", 4) == 0)
            continue;
        else
        {
            int frame = allocateFrameRandom();

            M[PTR + page][0] = '0';
            M[PTR + page][1] = '0';
            M[PTR + page][2] = frame / 10 + '0';
            M[PTR + page][3] = frame % 10 + '0';

            int k = 0;
            for (int i = frame * 10; i < frame * 10 + 10; i++)
            {
                for (int j = 0; j < 4; j++)
                {
                    if (k < strlen(line) && line[k] != '\n')
                        M[i][j] = line[k++];
                    else
                        M[i][j] = ' ';
                }
            }
            page++;
        }
    }
}

int main()
{
    srand(time(NULL));

    fin = fopen("input2.txt", "r");
    fout = fopen("output2.txt", "w");
    LOAD();

    fclose(fin);
    fclose(fout);

    printf("Execution Completed Successfully\n");
    return 0;
}