#!/bin/bash
# vmfx.sh NAME PATCHES... : build NAME (dfin+patches) harness src, copy to VM, compile FIXW=6000 there with g++-14
cd "$(dirname "$0")"; n=$1; shift
python3 mk.py src/$n.cpp "$@" || exit 1
python3 ../lean/harness.py src/$n.cpp src/${n}_h.cpp || exit 1
scp -q src/${n}_h.cpp azureuser@20.196.221.17:deep4/src/ && ssh azureuser@20.196.221.17 "cd ~/deep4 && g++-14 -O2 -std=c++20 -w -DFIXW=\${FIXW:-6000} src/${n}_h.cpp -o bin/${n}_fx && g++-14 -O2 -std=c++20 -w src/${n}_h.cpp -o bin/${n}" && echo built $n
