#!/bin/bash
# chain.sh PID q2.txt q3.txt ... : wait for PID to exit, then run the queues in order
F=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/retune; cd $F
P=$1; shift; while kill -0 $P 2>/dev/null; do sleep 3; done
for q in "$@"; do ./q.sh $q > ${q%.txt}.log 2>&1; done
