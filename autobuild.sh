#!/bin/bash

find build/ -mindepth 1 -not -path 'build/assets*' -delete
cmake -B build -S .
cd build
echo "using $1 cores"
if [ -n "$1" ]; then
    make -j$1
else
    make
fi