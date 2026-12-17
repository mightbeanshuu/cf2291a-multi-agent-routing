#!/bin/bash
# jl.sh "SEEDS" "VARIANT-LINES(TAG ENV BIN;...)" [INSTS] : print an interleaved job list
I=${3:-"f02 f05 f12 f18 f25 mt03 mt15 af01 af04 af08 af11 af14 af16 af21 n_t10_e1 n_t23_e1 n_s10a n_s23a n_c06a n_t06 n_t19 n_t13 n_a09_2 n_a22_2"}
IFS=';' read -ra V <<< "$2"
for s in $1; do for i in $I; do for v in "${V[@]}"; do set -- $v; echo "$1 $2 $3 $i $s"; done; done; done
