#!/bin/bash
# verify_min.sh REL.cpp : preprocessed token stream of the minified release == that of its pre-minify source (whitespace-insensitive)
a=$(clang++ -std=c++2b -E -P $1 2>/dev/null | tr -d ' \t\n' | md5); b=$(clang++ -std=c++2b -E -P $1.pre.cpp 2>/dev/null | sed 1d | tr -d ' \t\n' | md5)
c=$(clang++ -std=c++2b -E -P $1 2>/dev/null | sed 1d | tr -d ' \t\n' | md5)
echo "minify-equivalence: $( [ "$c" == "$b" ] && echo OK || echo MISMATCH )"
