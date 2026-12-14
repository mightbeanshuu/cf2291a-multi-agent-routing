#!/bin/bash
# sweep.sh BIN < lines of "VAR=VAL VAR=VAL ..." ; env TESTS passes through
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fbx
bin=$1
while read -r line; do [ -z "$line" ] && continue; ./run5.sh $bin $line; done
