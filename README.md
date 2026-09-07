# OOPD Assignment 1 — Basic Programming Practices

**Roll Number:** MT26063
**Name:** Mohd Alqama

## Assignment Overview

This repository contains the work for Assignment 1 of Object-Oriented Programming and Design.

The assignment consists of the following tasks:

1. Create and maintain a private GitHub repository for the assignment.
2. Write a C++ program that does nothing except return 0 and build it using g++ options that exclude the library files.
3. Use the supplied assembly file and direct system calls to create a program that asks for the user's name and age, accepts the input, asks the user to confirm the information using either `y` or `n`, and finally reports whether the information was confirmed.
4. Extend the program to first determine the number of names required and then allocate storage for that number of names. The program must ensure that there is no possibility of filename overflow.
5. Extend the previous program to allow the number of names required to be changed through an additional user input.

## Assignment Requirements

The assignment requires the utilization of classes, objects and C++ operators.

Direct system calls must be used. Standard C/C++ libraries, templates and template libraries are not allowed.

Input validity checks are also compulsory, including validation such as checking whether an entered age is a number.

## Development Environment

The assignment is being developed and tested using Ubuntu running under WSL.

The development tools include:

* Git
* g++
* NASM
* Linux system calls

## File Naming Convention

Newly created source files follow the required naming convention:

`MT26063_NameOfTheFile.extension`

The supplied files retain their supplied names.

The README and Makefile use their standard names.

Each newly created code file contains the roll number and student's name in a comment at the beginning of the file.

## Repository Structure

The source files for submission are organized inside the roll-number directory:

`MT26063/`

The repository will contain the source code, shell scripts, README and Makefile required for the assignment.

Binary files and library files will not be committed to the repository.

## Git Branches

The later C++ versions of the assignment will be maintained using Git branches as required by the assignment.

The repository history will contain the required commits before submission.
