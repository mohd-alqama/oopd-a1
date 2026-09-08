#!/bin/bash

# Roll No: MT26063
# Name: Mohd Alqama

set -e

BUILD_DIR=/tmp/MT26063_Q4_build

mkdir -p "$BUILD_DIR"

nasm -f elf64 MT26063/supplied/syscall.S \
    -o "$BUILD_DIR/syscall.o"

g++ -c MT26063/supplied/basicIO.cpp \
    -o "$BUILD_DIR/basicIO.o" \
    -fno-exceptions -fno-rtti -ffreestanding -fno-stack-protector

g++ -c MT26063/MT26063_Q4.cpp \
    -o "$BUILD_DIR/MT26063_Q4.o" \
    -fno-exceptions -fno-rtti -ffreestanding -fno-stack-protector

g++ -nostdlib -no-pie \
    "$BUILD_DIR/syscall.o" \
    "$BUILD_DIR/basicIO.o" \
    "$BUILD_DIR/MT26063_Q4.o" \
    -o "$BUILD_DIR/Q4"

echo "Q4 build successful."
echo "Executable: $BUILD_DIR/Q4"
