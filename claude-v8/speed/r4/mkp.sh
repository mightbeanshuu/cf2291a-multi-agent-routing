#!/bin/bash
# mkp.sh SRC.cpp W : fixed-width + section profile binary SRC_W.pf
cd "$(dirname "$0")"; S=$1; W=$2; N=$(basename $S .cpp)_$W
python3 ../harness.py $S $N.h.cpp && python3 prof.py $N.h.cpp $N.p.cpp && c++ -O2 -ffp-contract=off -std=c++17 -w -DFIXW=$W -o $N.pf $N.p.cpp && echo $N.pf
