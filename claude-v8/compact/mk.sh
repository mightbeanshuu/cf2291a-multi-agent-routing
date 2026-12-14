#!/bin/bash
# mk.sh SRC.cpp W : fixed-width harness binary bin/SRC_W (-O2 -ffp-contract=off, no -g)
cd "$(dirname "$0")"; mkdir -p bin tmp; S=$1; W=$2; N=$(basename $S .cpp)_$W
python3 harness.py $S tmp/$N.h.cpp && c++ -O2 -ffp-contract=off -std=c++17 -w -DFIXW=$W -o bin/$N tmp/$N.h.cpp && rm tmp/$N.h.cpp && echo bin/$N
