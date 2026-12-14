#!/bin/bash
cat $1 | xargs -P ${PAR:-2} -L 1 /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/clu2/run.sh
