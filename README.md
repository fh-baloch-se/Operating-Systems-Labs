# Operating Systems Labs

My lab work for the Operating Systems course (Software Engineering, The Islamia University of Bahawalpur). All labs were done on Ubuntu Linux in a virtual machine. Each lab folder has its own README with the explanation, the code, and screenshots of the results.

**Developed by:** Fida Hussain (FH Baloch)

| Lab | Topic | What is inside |
|-----|-------|----------------|
| [Lab 01](Lab_01_Linux_Commands/) | Linux commands | 13 terminal commands (`mkdir`, `cd`, `pwd`, `touch`, `>`, `>>`, `cp`, `mv`, `rm`, `ls`, dry run) with screenshots |
| [Lab 02](Lab_02_System_Calls/) | System calls | 4 C programs using `open`, `read`, `write`, `lseek`, `close` |
| [Lab 03](Lab_03_Process_Creation_and_Management/) | Process creation and management | 6 C programs: `fork`, `exec`, `wait`, zombie and orphan processes |

## Structure
```
Operating-Systems-Labs/
├── Lab_01_Linux_Commands/
├── Lab_02_System_Calls/
│   └── src/            # C programs and their input files
└── Lab_03_Process_Creation_and_Management/
    └── src/            # C programs and lab3.txt
```
Each lab folder also has a `screenshots` folder and a `report` folder with the full PDF lab report.

## Run the C programs
```bash
gcc program.c -o program
./program
```
Run each program from inside its `src` folder, because some of them read text files by name.

More labs will be added here as the course continues.
