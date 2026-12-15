#!/bin/bash
# bn.sh GENV.h [W] [tests...] : bench variant generator against control on given mirror9 tests
G=$1; W=${2:-3000}; shift; shift; T=${@:-t15 t10 t13}
python3 bench.py base_h.cpp $G bn_v.cpp $INIT && clang++ -O2 -std=c++17 -DFIXW=$W bn_v.cpp -o bn_v 2>&1 | grep error
[ -f bn_c ] || { python3 bench.py base_h.cpp genv0.h bn_c.cpp && clang++ -O2 -std=c++17 -DFIXW=$W -DCTRL bn_c.cpp -o bn_c; }
for f in $T; do F=../../benchmarks/mirror9/$f.in; [ -f $F ] || F=$f; echo "$(basename $f) ctrl $(./bn_c < $F 2>&1 >/dev/null | grep GENV) | var $(./bn_v < $F 2>&1 >/dev/null | grep GENV)"; done
