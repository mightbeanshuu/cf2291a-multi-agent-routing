#!/bin/bash
# bld.sh NAME PATCH... : src/NAME.cpp (dfin + patches) -> src/NAME_h.cpp (harness) -> bin/NAME and bin/NAME_fx (FIXW=${FIXW:-6000})
cd "$(dirname "$0")"; n=$1; shift
python3 mk.py src/$n.cpp "$@" || exit 1
python3 ../lean/harness.py src/$n.cpp src/${n}_h.cpp || exit 1
clang++ -O2 -std=c++17 -w src/${n}_h.cpp -o bin/$n &
clang++ -O2 -std=c++17 -w -DFIXW=${FIXW:-6000} src/${n}_h.cpp -o bin/${n}_fx; wait; echo built $n
