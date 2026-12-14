#!/bin/bash
# mkr.sh SRC.cpp NAME : release build rel/NAME.cpp (v14SC packaging) + bin/NAME (-O2) + bin/NAME.d (diag: FBW lines on stderr)
cd "$(dirname "$0")"; mkdir -p rel bin; S=$1; N=$2
python3 build_sc.py $S rel/$N.cpp $N >/dev/null || exit 1
c++ -O2 -std=c++17 -w -o bin/$N rel/$N.cpp || exit 1
python3 harness.py rel/$N.cpp.pre.cpp rel/$N.d.cpp && c++ -O2 -std=c++17 -w -o bin/$N.d rel/$N.d.cpp || exit 1
echo "bin/$N $(wc -c < rel/$N.cpp)"
