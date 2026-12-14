#!/bin/bash
# mkt.sh SUFFIX SECONDS : time-limit copy of v14Lb
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
d=releases/v14Lb$1; mkdir -p $d
{ echo "// v14Lb$1: v14Lb with limit=$2 s (compute-sensitivity probe per official test)"; tail -n +2 releases/v14Lb/submission.cpp | sed "s/Xd limit=4.75;/Xd limit=$2;/"; } > $d/submission.cpp
W=/private/tmp/claude-501/s/186097679983/scratchpad/fakewin
sed 's/^#ifdef _WIN32/#if 1/' $d/submission.cpp > $W/t.cpp
echo "$d $(grep -o 'Xd limit=[0-9.]*;' $d/submission.cpp) winerr $(clang++ -std=c++2b -fsyntax-only -I$W $W/t.cpp 2>&1 | grep -c 'error:') bytes $(wc -c < $d/submission.cpp)"
