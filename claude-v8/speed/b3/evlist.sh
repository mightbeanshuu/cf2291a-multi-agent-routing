#!/bin/bash
I="f02 f05 f12 f18 f25 mt03 mt15 af01 af04 af08 af11 af14 af16 af21 n_t10_e1 n_t23_e1 n_s10a n_s23a n_c06a n_c06b n_t06 n_t19 n_t13 n_a09_2 n_a22_2"
for s in 1 2 3; do for i in $I; do echo "base X=0 big $i $s"; echo "v8 X=0 v8k $i $s"; echo "d64 KD2=64 v8k $i $s"; echo "d96 KD2=96 v8k $i $s"; echo "ag16 KAG=16 v8k $i $s"; done; done
for s in 1 2 3 4 5 6; do echo "w1 KW1=1 v8k f25 $s"; echo "v8 X=0 v8k f25 $((s+3))"; done
