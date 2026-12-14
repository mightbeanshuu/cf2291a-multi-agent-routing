#!/bin/bash
# mk.sh SRC.cpp W : build fixed-width harness binary SRC_W.fx (judge-like: -O2 -ffp-contract=off)
cd "$(dirname "$0")"; S=$1; W=$2; N=$(basename $S .cpp)_$W
python3 ../harness.py $S $N.h.cpp && c++ -O2 -g -ffp-contract=off -std=c++17 -w -DFIXW=$W -o $N.fx $N.h.cpp && echo $N.fx
