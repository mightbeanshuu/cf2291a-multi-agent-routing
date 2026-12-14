#!/bin/zsh
# hr2.sh FILE ARM : c185 | c47 | w30 | w90
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/allf
o=/private/tmp/claude-501/s/186097679983/scratchpad/hr2_${1:r}_$2.out
case $2 in c185) ROUTE_SECONDS=1.85 ../review/champ < $1 > $o 2>/dev/null;; c47) ROUTE_SECONDS=4.7 ../review/champ < $1 > $o 2>/dev/null;; w30) WMAX=100000 ROUTE_SECONDS=30 ../band/bd < $1 > $o 2>/dev/null;; w90) WMAX=300000 ROUTE_SECONDS=90 ../band/bd < $1 > $o 2>/dev/null;; esac
echo "$1 $2 $(/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/bin/local_scorer $1 $o | grep -oE 'points: [0-9.]+' | cut -d' ' -f2)"
