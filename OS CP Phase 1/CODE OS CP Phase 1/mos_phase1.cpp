#include<iostream>
#include<fstream>
#include<iomanip>
#include<cstring>
using namespace std;

// MEMORY + REGISTERS
char M[100][4];
char IR[4];
char R[4];
int IC;
bool C;
int SI;

ifstream fin;
ofstream fout;

// -------- INITIALIZE --------
void INIT()
{
    for(int i=0;i<100;i++)
        for(int j=0;j<4;j++)
            M[i][j] = ' ';

    for(int i=0;i<4;i++)
    {
        IR[i] = ' ';
        R[i] = ' ';
    }

    IC = 0;
    C = false;
}

// -------- MEMORY DUMP --------
void PRINTMEMORY()
{
    fout << "\n========== MEMORY DUMP ==========\n";
    fout << "Index | Content\n";
    fout << "---------------------------------\n";

    for(int i=0;i<100;i++)
    {
        fout << setw(2) << setfill('0') << i << " | ";
        for(int j=0;j<4;j++)
            fout << (isprint(M[i][j]) ? M[i][j] : ' ');
        fout << "\n";
    }

    fout << "=================================\n";
}

// -------- TERMINATE --------
void TERMINATE()
{
    fout << "\nNORMAL TERMINATION\n";
    PRINTMEMORY();
    fout << "\n\n";
}

// -------- READ --------
void READ()
{
    char buffer[41];
    fin.getline(buffer,41);

    // Handle out of data
    if(buffer[0]=='$' && buffer[1]=='E')
    {
        fout << "\nOUT OF DATA\n";
        TERMINATE();
        return;
    }

    int loc = (IR[2]-'0')*10 + (IR[3]-'0');

    int k = 0;
    for(int i = loc; i < loc + 10; i++)
    {
        for(int j = 0; j < 4; j++)
        {
            if(buffer[k] != '\0')
                M[i][j] = buffer[k++];
            else
                M[i][j] = ' ';
        }
    }
}

// -------- WRITE --------
void WRITE()
{
    int loc = (IR[2]-'0')*10 + (IR[3]-'0');

    // PRINT FULL 40 CHARACTERS (10 WORDS)
    for(int i = 0; i < 40; i++)
    {
        fout << M[loc + i/4][i%4];
    }

    fout << endl;
}

// -------- MOS --------
void MOS()
{
    if(SI==1) READ();
    else if(SI==2) WRITE();
    else if(SI==3) TERMINATE();
}

// -------- EXECUTION --------
void EXECUTEUSERPROGRAM()
{
    while(true)
    {
        // FETCH
        for(int i=0;i<4;i++)
            IR[i] = M[IC][i];

        IC++;

        int addr = (IR[2]-'0')*10 + (IR[3]-'0');

        // EXECUTE
        if(IR[0]=='L' && IR[1]=='R')
        {
            for(int i=0;i<4;i++)
                R[i] = M[addr][i];
        }

        else if(IR[0]=='S' && IR[1]=='R')
        {
            for(int i=0;i<4;i++)
                M[addr][i] = R[i];
        }

        else if(IR[0]=='C' && IR[1]=='R')
        {
            C = (memcmp(R,M[addr],4)==0);
        }

        else if(IR[0]=='B' && IR[1]=='T')
        {
            if(C)
                IC = addr;
        }

        else if(IR[0]=='G' && IR[1]=='D')
        {
            SI = 1;
            MOS();
        }

        else if(IR[0]=='P' && IR[1]=='D')
        {
            SI = 2;
            MOS();
        }

        else if(IR[0]=='H')
        {
            SI = 3;
            MOS();
            break;
        }

        else
        {
            fout << "\nOPERATION CODE ERROR\n";
            break;
        }

        if(IC >= 100)
        {
            fout << "\nMEMORY ERROR\n";
            break;
        }
    }
}

// -------- LOAD --------
void LOAD()
{
    char buffer[41];
    int m = 0;
    int job = 0;

    while(fin.getline(buffer,41))
    {
        if(buffer[0]=='$' && buffer[1]=='A')   // $AMJ
        {
            INIT();
            m = 0;
            job++;
            fout << "========== JOB " << job << " ==========\n";
        }

        else if(buffer[0]=='$' && buffer[1]=='D')  // $DTA
        {
            IC = 0;
            EXECUTEUSERPROGRAM();
        }

        else if(buffer[0]=='$' && buffer[1]=='E')  // $END
        {
            continue;
        }

        else
        {
            int k = 0;
            while(buffer[k] != '\0')
            {
                for(int j = 0; j < 4; j++)
                {
                    if(buffer[k] != '\0')
                        M[m][j] = buffer[k++];
                    else
                        M[m][j] = ' ';
                }
                m++;
            }
        }
    }
}

// -------- MAIN --------
int main()
{
    fin.open("input1.txt");
    fout.open("output1.txt");

    if(!fin || !fout)
    {
        cout<<"File error\n";
        return 0;
    }

    LOAD();

    fin.close();
    fout.close();

    cout<<"Execution Completed. Check output1.txt\n";
    return 0;
}