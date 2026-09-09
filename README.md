# OOPD Assignment 1

**Name:** Mohd Alqama
**Roll No:** MT26063

## Assignment Description

My work for the OOPD Assignment 1 is stored in this repository. The assignment includes working with the C++ programming language, low-level input/output operations, Linux system calls, NASM assembly language, dynamic memory allocation, input validation, and working with Git/GitHub.

The assignment is implemented through multiple questions and Git branches as requested. 

## Questions

### Q1 - GitHub Repository

A private GitHub repository named `oopd-a1` is used for the assignment.

The files, build scripts, provided files, and this README are included in the repository. The project is being handled using Git commits and branches. 

### Q2 - Minimal C++ Program

Q2 includes a C++ program with a `main()` function only returns `0`. 

The program is compiled with no standard library via appropriate `g++` linker option. The build command is given in: 

`MT26063_Q2.sh`

### Q3 - Name and Age Confirmation

Q3 implements a program that performs the following steps: 

1. Takes the name of user in input.
2. Takes the age of the user in input.
3. Display the information entered as confirmation.
4. Accept `y/n` input from user.
5. Report if the information is confirmed or not. 


The given program utilizes low level I/O and system call interface instead of normal C/C++ I/O libraries. 


The NASM tool is used to assemble the provided `syscall.S` file. 


### Q4 - Dynamic Name Allocation


Q4 extends the Q3 program.


The program initially asks the user to enter the number of names needed and then allocates memory for that number of names. The program reads filenames from the user and checks the size of the input to prevent buffer overflow.


The program uses Linux system calls to allocate and release memory by using the supplied syscall interface.


Q4 has been implemented on the q4 Git branch.


### Q5 - Resizable Name Allocation

Q5 extends Q4 without changing the files of Q4.


The number of names can be adjusted while running the program. Increasing the number will keep the existing names and allocate memory for the new ones. Decreasing the number will only keep the first names needed and release the others.


Multiple adjustments are allowed, for example:


`2 → 5 → 3 → 7`


Q5 is added as a new commit on the existing `q4` branch.


## Building Technique


The programs are implemented in WSL Ubuntu using the g++ compiler and NASM.

The supplied syscall.S file is assembled using NASM.


The C++ source files are compiled with the g++ compiler using various flags to prevent the use of any disallowed runtime/library features.


The final programs are linked using:


```bash
g++ -nostdlib -no-pie ...
```
The supplied basicIO.cpp provides the needed low level input/output interface, and syscall.S provides the Linux system-call interface.


Build files for each question are provided as shell scripts:


- `MT26063_Q2.sh`
- `MT26063_Q3.sh`
- `MT26063_Q4.sh`
- `MT26063_Q5.sh`


Build outputs will be kept outside the Git repo for the reason that we do not want to commit binaries and object files to our repository.


## Input Validation


The validation includes:


- Positive integer validation for the number of names.
- Maximum name-count checking.
- Filename length checking.
- Empty filename rejection.
- Detection of oversized input.
- Validation of `y/n` responses.


## Memory Management


For Q4 and Q5, memory is allocated using Linux mmap via the provided system-call interface. 


Memory is freed using `munmap`. 


In Q5, resizing leaves allocations for existing filenames where possible, and frees memory belonging to names that are removed. 


## Git Branches


- `main` - Q1, Q2 and Q3
- `q4` - Q4 and Q5


Q5 is implemented as a new commit on the `q4` branch.


## Environment


The programs were developed and tested in WSL Ubuntu using:


- C++ compiler: `g++`
- Assembly assembler: `nasm`
- Version control: `git`
- Operating environment: WSL Ubuntu


Only source files, shell build scripts, the supplied files required by the assignment, and the README are maintained in the repository.


Generated binaries, object files, and library files are not committed to GitHub.


## Prompts I use to get step-by-step help and understand my Assignment:


“Guide me through the OOPD Assignment 1 from scratch on WSL Ubuntu, step by step.
I will give you the assignment document and the supplied source files; you should look through them before telling me what to implement.”


“Follow the instructions given in the assignment document strictly. Do not replace any of the requirements given in the assignment document with your own general programming practices.”


“The following restrictions apply to assignments: no prohibited C/C++ libraries, no templates, direct Linux syscalls where appropriate, and needed classes, objects, operators. You must validate all input and use the low-level I/O and syscall infrastructure provided.”


“Q3: build the name/age confirmation program using the provided low-level I/O and NASM syscall infrastructure.Q4: extend the result of Q3 to discover how many names are first, dynamically allocate exactly that many, safely accept the filenames to avoid overflow, and so on.”


“Q5 must extend Q4 in such a way that the files with Q4 data are not changed: rename several times, changing the number of stored names, but leave all the old data intact in the resulting files.Implement the support for such sequences of operations as 2→5→3→7 , correctly allocate and release memory using the provided syscall interface, instead of new/delete.”


“Use the private repository oopd-a1. Q1-Q3 are on the main branch; Q4 creates a branch Q4; Q5 is a new commit on the same Q4 branch.Never create a Q5 branch, and never edit any Q4 files while implementing Q5. The appropriate commits must be pushed to GitHub.”


“Place all build artifacts in /tmp and do not commit binaries, .o files, libraries, or generated artifacts.Before every commit, check relevant files and verify that the repo is clean; you are not to assume that a command passed, but ask me for its output.”


“Explain what you're about to do before asking me to execute a command, give only one step at a time then wait for "done" or for output. Before final submission, audit the repository, branch history, source structure, build scripts, validation, memory management, and absence of generated artifacts.”










