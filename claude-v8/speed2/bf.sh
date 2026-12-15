#!/bin/bash
# bf.sh FULLV.h [W] [tests] : bench fbFull variant vs control
G=$1; W=${2:-3000}; shift; shift; T=${@:-t15 t10 t13}
python3 bench2.py base_h.cpp $G bf_v.cpp && clang++ -O2 -std=c++17 -DFIXW=$W bf_v.cpp -o bf_v 2>&1 | grep error
[ -f bf_c ] || { python3 bench2.py base_h.cpp fullv0.h bf_c.cpp && clang++ -O2 -std=c++17 -DFIXW=$W -DCTRL bf_c.cpp -o bf_c; }
for f in $T; do F=../../benchmarks/mirror9/$f.in; [ -f $F ] || F=$f; echo "$(basename $f) ctrl $(./bf_c < $F 2>&1 >/dev/null | grep FULLV) | var $(./bf_v < $F 2>&1 >/dev/null | grep -E 'FULLV|PATH' | tr '\n' ' ')"; done
