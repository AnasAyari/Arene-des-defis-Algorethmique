#!/bin/bash
# build script for linux/macos

# check if gcc is available
if ! command -v gcc &> /dev/null; then
    echo "error: gcc not found. please install gcc."
    exit 1
fi

echo "building arena de defis algorithmiques..."
echo ""

# create directories
mkdir -p build
data

# compile source files
echo "compiling main sources..."
gcc -Wall -Wextra -O2 -c src/main.c -o build/main.o -I./include || exit 1
gcc -Wall -Wextra -O2 -c src/common.c -o build/common.o -I./include || exit 1
gcc -Wall -Wextra -O2 -c src/ui.c -o build/ui.o -I./include || exit 1

echo "compiling challenge modules..."
gcc -Wall -Wextra -O2 -c challenges/compte_bon.c -o build/compte_bon.o -I./include || exit 1
gcc -Wall -Wextra -O2 -c challenges/mastermind.c -o build/mastermind.o -I./include || exit 1
gcc -Wall -Wextra -O2 -c challenges/robot.c -o build/robot.o -I./include || exit 1
gcc -Wall -Wextra -O2 -c challenges/sorting.c -o build/sorting.o -I./include || exit 1
gcc -Wall -Wextra -O2 -c challenges/maze.c -o build/maze.o -I./include || exit 1

echo "linking executable..."
gcc build/main.o build/common.o build/ui.o build/compte_bon.o build/mastermind.o build/robot.o build/sorting.o build/maze.o -o Arena.exe -lgdi32 -luser32 -lkernel32 -mwindows || exit 1

echo ""
echo "build successful! executable: Arena.exe"
echo ""
echo "to run: ./Arena.exe"
