#!/bin/bash
# cmp.sh A.txt B.txt : per instance time A, time B, hash equality, speedup
paste -d' ' <(awk '{print $1,$2,$3}' $1) <(awk '{print $2,$3}' $2) | awk '{s=($3==$5?"SAME":"DIFF"); if(s=="DIFF")d++; ta+=$2; tb+=$4; printf "%-10s %7.3f %7.3f %s %.3f\n",$1,$2,$4,s,$2/$4} END{printf "TOTAL %7.3f %7.3f diffs=%d speedup %.3f\n",ta,tb,d,ta/tb}'
