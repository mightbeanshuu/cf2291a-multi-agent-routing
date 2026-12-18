#!/bin/bash
# mk.sh NAME : NAME.cpp -> bin/NAME_fx (FIXW=6000 + PROF), bin/NAME_f15 (FIXW=1500), bin/NAME_rel (plain)
set -e
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/bytetab
N=$1
python3 harness.py $N.cpp /private/tmp/claude-501/s/849706899537/scratchpad/bt_${N}_h.cpp
python3 prof.py /private/tmp/claude-501/s/849706899537/scratchpad/bt_${N}_h.cpp /private/tmp/claude-501/s/849706899537/scratchpad/bt_${N}_p.cpp
g++ -O2 -std=c++20 -w -DFIXW=6000 /private/tmp/claude-501/s/849706899537/scratchpad/bt_${N}_p.cpp -o bin/${N}_fx &
g++ -O2 -std=c++20 -w -DFIXW=1500 /private/tmp/claude-501/s/849706899537/scratchpad/bt_${N}_h.cpp -o bin/${N}_f15 &
g++ -O2 -std=c++20 -w $N.cpp -o bin/${N}_rel &
wait
echo built $N
