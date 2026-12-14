#!/bin/bash
# jobs.sh JOBFILE : run lines (each a run.sh arg list) with 2 parallel
cat $1 | xargs -P 2 -L 1 /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/ls/run.sh
