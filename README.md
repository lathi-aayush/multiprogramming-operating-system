# Content Alert ! - You will Not need to read anything else if you just silently read this README.md file
- Diagrams are given below
- FlowChart is also given 

# OS Course Project (OS_CP)

This repository contains a **Memory Operating System (MOS)** simulation implemented in two phases as part of an Operating Systems course project.

## Index

- [Virtual Machine](#virtual-machine)
- [Flowchart](#flowchart)
- [Job Card Format](#job-card-format)
- [Virtual Machine Instruction Set](#virtual-machine-instruction-set)
- [Registers and Notation](#registers-and-notation)
- [Interrupt Table | Error Message Table | MOS Action Table](#interrupt-table--error-message-table--mos-action-table)
- [Memory Organization : Phase 2](#memory-organization--phase-2)
- [Memory Organization : Phase 1](#memory-organization--phase-1)
- [Address Translation](#address-translation)

---

## Virtual Machine

<p align="center">
  <img src="infographics/Virtual_Machine_OS_CP.jpg" width="800">
</p>

---

## Flowchart

<p align="center">
  <img src="infographics/flowchart%20OS%20CP.png" width="600">
</p>

---

## Job Card Format

<p align="center">
  <img src="infographics/jobcardformat.png" width="500">
</p>

---

## Virtual Machine Instruction Set

<p align="center">
  <img src="infographics/instruction_set.png" width="500">
</p>

---

## Registers and Notation

<p align="center">
  <img src="infographics/registers_and_notation.png" width="500">
</p>

---

## Interrupt Table | Error Message Table | MOS Action Table

<p align="center">
  <img src="infographics/interrupt_error_mos.png" width="500">
</p>

---

## Memory Organization : Phase 2

<p align="center">
  <img src="infographics/phase2_Memory_Management.png" width="500">
</p>

---

## Memory Organization : Phase 1

<p align="center">
  <img src="infographics/phase1_Memory_Management.png" width="500">
</p>

---

## Address Translation

<p align="center">
  <img src="infographics/address_translation.png" width="500">
</p>

## How to Run
Clone the repository onto your system 
or ZIP and download

### Run Phase 1 (C++)

```bash
cd "OS CP Phase 1/CODE OS CP Phase 1"
g++ mos_phase1.cpp -o mos_phase1
./mos_phase1
```

### Run Phase 2 (C)

```bash
cd "OS CP Phase 2/CODE OS CP Phase 2"
gcc mos.c -o mos
./mos
```

## Notes

- Keep input files in the same folder as their corresponding executable/source file.
- Outputs are generated in:
  - `OS CP Phase 1/CODE OS CP Phase 1/output1.txt`
  - `OS CP Phase 2/CODE OS CP Phase 2/output2.txt`
- If you want to change the name of the input and output files , change them in main() function.
