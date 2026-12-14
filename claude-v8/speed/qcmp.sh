#!/bin/bash
# qcmp.sh A.cpp B.cpp : normal -O2 builds, claude-v8/cmpdir.sh sums on benchmarks/mirror7 and benchmarks/sparse5, seeds 1 and 2
cd "$(dirname "$0")"; c++ -std=c++17 -O2 -w -o qa.bin $1 && c++ -std=c++17 -O2 -w -o qb.bin $2 || exit 1
cd ../..; for d in mirror7 sparse5; do for sd in 1 2; do bash claude-v8/cmpdir.sh benchmarks/$d $sd claude-v8/speed/qa.bin claude-v8/speed/qb.bin > claude-v8/speed/q_${d}_$sd.txt 2>&1; echo "$d seed$sd $(tail -1 claude-v8/speed/q_${d}_$sd.txt)"; done; done
