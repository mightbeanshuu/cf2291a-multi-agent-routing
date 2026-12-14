#!/bin/zsh
# revrun.sh BIN : stdin = original instance; runs BIN on the mirrored instance and prints the reversed answer
T=$(mktemp /private/tmp/claude-501/s/186097679983/scratchpad/asa/rvXXXXXX)
cat > $T.in
python3 /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/asa/rev.py $T.in $T.r.in
${1:-/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/asa/champ} < $T.r.in 2>/dev/null | tr ' ' '\n' | grep -v '^$' | tail -r | tr '\n' ' '
echo
rm -f $T $T.in $T.r.in
