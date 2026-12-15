#!/bin/bash
I="f02 f05 f12 f18 f25 mt03 mt15 af01 af04 af14 n_c06a n_t06 n_t19 n_t13 n_a09_2 n_a22_2"
for s in 4 5 6 7; do for i in $I; do echo "v8 X=0 v8k $i $s"; echo "nola KHT=0 v8k $i $s"; echo "c1 KD2=64,KAG=32 v8k $i $s"; echo "ag32 KAG=32 v8k $i $s"; done; done
for s in 10 11 12 13 14 15 16 17; do echo "w1 KW1=1 v8k f25 $s"; echo "v8 X=0 v8k f25 $s"; done
