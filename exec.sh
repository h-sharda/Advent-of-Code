#!/bin/zsh

cppFile="$1"
cppDir="${cppFile:A:h}"
inputFile="${2:-$cppDir/input.txt}"

# Compile
g++ "$cppFile" -o test || exit 1

# Clean up on exit
trap 'rm -f ./test' EXIT

# Run
./test < "$inputFile"