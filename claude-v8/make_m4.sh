#!/bin/bash
# usage: make_m4.sh OUTDIR NOISE [SEEDBASE]
O=$1; NZ=$2; SB=${3:-400}; M=benchmarks/mirror2; mkdir -p $O
g(){ src=$1; t=$2; mn=$3; sl=$4; wf=$5; hw=${6:-.1}; sp=${7:-0}; python3 claude-v8/gen_m4.py $src $O/t$t.in $((SB+10#$t)) $mn $sl $wf $hw $sp $NZ >/dev/null; }
g $M/t01.in 01 0 1.70 .18; g $M/t02.in 02 0 1.47 .18; g $M/t03.in 03 0 1.17 .71; g $M/t04.in 04 0 1.04 .46 .1 .31
g $M/t05.in 05 4 1.04 .71; g benchmarks/geo/g06.in 06 0 1.46 .18; g $M/t07.in 07 0 1.13 .71 .045; g $M/t08.in 08 2 1.23 .71
g $M/t09.in 09 0 1.095 .71; g benchmarks/sparse3/r1.in 10 0 1.60 .18; g $M/t11.in 11 0 1.65 .18; g $M/t12.in 12 10 1.015 .46 .1 .31
g $M/t13.in 13 0 1.60 .18; g $M/t14.in 14 0 1.59 .18; g $M/t15.in 15 0 1.47 .18; g $M/t16.in 16 0 1.18 .71
g $M/t17.in 17 0 1.055 .46 .1 .31; g $M/t18.in 18 4 1.055 .71; g benchmarks/geo/g19.in 19 0 1.49 .18; g $M/t20.in 20 0 1.075 .71 .045
g $M/t21.in 21 2 1.245 .71; g $M/t22.in 22 0 1.125 .71; g benchmarks/sparse3/r2.in 23 0 1.52 .18; g $M/t24.in 24 0 1.70 .14; g $M/t25.in 25 10 1.01 .46 .1 .31
