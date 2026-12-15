#!/bin/bash
# bu.sh UPDV.h [W] [tests] : bench fbUpd variant vs control
G=$1; W=${2:-3000}; shift; shift; T=${@:-t15 t10 t13}
python3 bench3.py base_h.cpp $G bu_v.cpp && clang++ -O2 -std=c++17 -DFIXW=$W bu_v.cpp -o bu_v 2>&1 | grep error
[ -f bu_c ] || { python3 bench3.py base_h.cpp updv0.h bu_c.cpp && clang++ -O2 -std=c++17 -DFIXW=$W -DCTRL bu_c.cpp -o bu_c; }
for f in $T; do F=../../benchmarks/mirror9/$f.in; [ -f $F ] || F=$f; echo "$(basename $f) ctrl $(./bu_c < $F 2>&1 >/dev/null | grep UPDV) | var $(./bu_v < $F 2>&1 >/dev/null | grep -E 'UPDV' | tr '\n' ' ')"; done
