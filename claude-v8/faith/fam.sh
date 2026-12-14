#!/bin/zsh
# usage: fam.sh TAG SRC SLACK WF NOISE MN NCH EG ECL [SEEDS] [extra S/R params: ps0 ps1 rmaxp lb lt]
# generates copies, prints per seed: champion@1.85, DF, dfCB, rhoCen, and mean
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/faith
D=/private/tmp/claude-501/s/186097679983/scratchpad/faith; CH=/private/tmp/claude-501/s/186097679983/scratchpad/pf9/base
tag=$1 src=$2 sl=$3 wf=$4 nz=$5 mn=$6 nch=$7 eg=$8 ecl=$9; seeds=${10:-"1 2 3 4"}; PSV=${PS:-"80 100 .18 22 78"}; ps=(${=PSV}); 
tot=0; k=0; line="$tag"
for s in ${=seeds}; do f=$D/${tag}_$s.in; python3 gen_wt.py $src $f $s $sl $wf .1 $nz $mn rand $nch $ps $eg $ecl >/dev/null; done
set -- ${=seeds}
while (( $# > 0 )); do
  a=$1; b=${2:-}; shift; [[ -n $b ]] && shift
  ./run.sh $CH $D/${tag}_$a.in ROUTE_SECONDS=1.85 > $D/${tag}_$a.r & 
  [[ -n $b ]] && ./run.sh $CH $D/${tag}_$b.in ROUTE_SECONDS=1.85 > $D/${tag}_$b.r; wait
done
for s in ${=seeds}; do p=$(cut -d' ' -f1 $D/${tag}_$s.r); st=$(./stats $D/${tag}_$s.in); df=$(echo $st|grep -o 'DF=[0-9.-]*'|cut -d= -f2); cb=$(echo $st|grep -o 'dfCB=[0-9.]*'|cut -d= -f2); line="$line | s$s $p DF $df CB $cb"; tot=$(( tot + p )); k=$((k+1)); done
echo "$line | mean $(( tot / k ))"
