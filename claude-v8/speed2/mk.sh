#!/bin/bash
# mk.sh NAME [W] : NAME_unshort.cpp -> NAME_h.cpp -> NAME_fx (FIXW=W) and NAME_st (STATS)
N=$1; W=${2:-3000}
python3 ../lean/harness.py ${N}_unshort.cpp ${N}_h.cpp && clang++ -O2 -std=c++17 -DFIXW=$W ${N}_h.cpp -o ${N}_fx 2>&1 | grep error
true
