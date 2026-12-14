#!/bin/bash
# mkp.sh NAME : bin/NAME_pf = src/NAME.cpp + harness + prof timers (FIXW=${FW:-3000})
cd "$(dirname "$0")"; N=$1
python3 ../compact/harness.py src/$N.cpp tmp/$N.h.cpp && python3 ../treediff/prof.py tmp/$N.h.cpp tmp/$N.p.cpp && c++ -O2 -ffp-contract=off -std=c++17 -w -DFIXW=${FW:-3000} -o bin/${N}_pf tmp/$N.p.cpp && rm tmp/$N.h.cpp tmp/$N.p.cpp && echo bin/${N}_pf
