#!/bin/bash
# mkpc.sh SRC.cpp W : fixed-width binary with PC sampler -> SRC_W.pc ; run with PCPROF=file
cd "$(dirname "$0")"; S=$1; W=$2; N=$(basename $S .cpp)_$W
python3 ../harness.py $S $N.h.cpp && python3 split.py $N.h.cpp $N.s.cpp && { echo '#include "pcprof.h"'; cat $N.s.cpp; } > $N.c.cpp && c++ -O2 -g -ffp-contract=off -std=c++17 -w -DFIXW=$W -o $N.pc $N.c.cpp && echo $N.pc
