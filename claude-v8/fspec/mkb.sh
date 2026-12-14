#!/bin/bash
# mkb.sh NAME [KEY=VAL...] : src/NAME.cpp via mk.py; bin/NAME = harness build (normal solver + stderr "FBW rd Wm Wavg secs"), bin/NAME_fx (FIXW=${FW:-3000})
cd "$(dirname "$0")"; N=$1; shift
python3 mk.py src/$N.cpp "$@" >/dev/null && python3 ../compact/harness.py src/$N.cpp tmp/$N.h.cpp || exit 1
c++ -O2 -ffp-contract=off -std=c++17 -w -o bin/$N tmp/$N.h.cpp && c++ -O2 -ffp-contract=off -std=c++17 -w -DFIXW=${FW:-3000} -o bin/${N}_fx tmp/$N.h.cpp && rm tmp/$N.h.cpp && echo bin/$N
