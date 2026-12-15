#!/bin/bash
I="f02 f05 f12 f18 f25 mt03 mt15 af01 af04 af08 af11 af14 af16 af21 n_c06a n_c06b n_t06 n_t19 n_t13 n_a09_2 n_a22_2"
for s in 21 22 23 24; do for i in $I; do echo "v8 X=0 v8k $i $s"; echo "ag32 KAG=32 v8k $i $s"; echo "ag64 KAG=64 v8k $i $s"; echo "ag0 KAG=100000 v8k $i $s"; done; done
