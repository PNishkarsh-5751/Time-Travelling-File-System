#!/bin/bash
set -e  # stop if any error happens

echo "Compiling..."
g++ -std=c++17 -Wall -Wextra main.cpp tree.cpp -o program

echo "Running program..."
./program
