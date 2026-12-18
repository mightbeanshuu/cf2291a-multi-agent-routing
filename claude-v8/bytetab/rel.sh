#!/bin/bash
# rel.sh GROUPS NAME : base.cpp -port GROUPS-> NAME_u.cpp -ren-> NAME_r.cpp (reference source) -short-> NAME_rel.cpp (release)
# checks: release size, preprocessed token stream of release == NAME_r.cpp, compiles.
set -e
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/speed3
S=/private/tmp/claude-501/s/849706899537/scratchpad
python3 port.py base.cpp ${2}_u.cpp $1
python3 ../lowmem/ren.py ${2}_u.cpp ${2}_r.cpp | tail -1
python3 ../m7/short.py ${2}_r.cpp ${2}_rel.cpp "m7g+cd+speed3 $1"
for f in ${2}_r ${2}_rel; do clang++ -std=c++20 -E -P -w $f.cpp 2>/dev/null | tr -d ' \n\t' > $S/$f.tok; done
cmp $S/${2}_r.tok $S/${2}_rel.tok && echo "PREPROCESSED IDENTICAL (whitespace-free, $(wc -c < $S/${2}_rel.tok) chars)"
wc -c ${2}_rel.cpp
