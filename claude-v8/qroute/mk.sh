#!/bin/bash
# mk.sh NAME : patch k1clk.cpp -> NAME.cpp, package with build_sc.py, compile bin/NAME (clang++ -O2, no -g)
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/qroute || exit 1
P=${PATCH:-patch.py}
python3 $P ../frag/k1clk.cpp $1.cpp && python3 ../speed/r4/build_sc.py $1.cpp $1.sub.cpp $1 && clang++ -std=c++17 -O2 -w -o bin/$1 $1.sub.cpp && echo built bin/$1
