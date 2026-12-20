#!/bin/zsh
set -e
cd "$(dirname "$0")"
echo 'Compiling NIGHTSHIFT ULTIMATE (pure C / macOS GLUT)...'
clang -std=c11 -Wall -Wextra -DGL_SILENCE_DEPRECATION nightshift_ultimate.c -o nightshift_ultimate -framework OpenGL -framework GLUT -lm
echo 'Launching NIGHTSHIFT ULTIMATE...'
./nightshift_ultimate
