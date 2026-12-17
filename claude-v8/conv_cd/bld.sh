#!/bin/bash
# bld.sh NAME [-DFLAGS...]
cd "$(dirname "$0")"; n=$1; shift
g++ -O2 -std=c++20 -w "$@" dev.cpp -o bin/$n && echo built $n
