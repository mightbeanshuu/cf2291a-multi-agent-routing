#!/bin/bash
# chk.sh FILE.cpp : size, fakewin syntax check, judge-like compile (-O2), forbidden pragmas
F=$1; T=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/tools/fakewin
echo "size $(wc -c < $F)"; grep -c "#pragma" $F | sed 's/^/pragmas /'
sed 's/^#ifdef _WIN32/#if 1/' $F > $T/t7.cpp && clang++ -std=c++2b -fsyntax-only -I $T $T/t7.cpp 2>&1 | grep -c "error" | sed 's/^/winerr /'; rm -f $T/t7.cpp
head -1 $F | cut -c1-100
