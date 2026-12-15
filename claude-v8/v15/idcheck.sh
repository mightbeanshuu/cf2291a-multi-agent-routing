#!/bin/zsh
# idcheck.sh : pinned-mode identity v15d vs curd (debug builds honour HV_* env); prints SAME/DIFF per case
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/v15
O=/private/tmp/claude-501/s/849706899537/scratchpad/v15/id
I=../speed/b3/inst
run(){ # tag inst env...
  local tag=$1 inst=$2; shift 2
  env "$@" ./bin/curd < $inst > $O/$tag.c 2>/dev/null
  env "$@" ./bin/v15d < $inst > $O/$tag.v 2>/dev/null
  if cmp -s $O/$tag.c $O/$tag.v; then r=SAME; else r=DIFF; fi
  echo "$tag $r $(../../bin/local_scorer $inst $O/$tag.v | grep points)"
}
run f18_w6000 $I/f18.in HV_W=6000 &
run mt15_w4800 $I/mt15.in HV_W=4800 HV_L=100 HV_G=80 HV_B=88 HV_E=91 &
run af01_sw $I/af01.in HV_W=7675 HV_L=160 HV_A=-840,99999,5246 &
run f12_lam $I/f12.in HV_W=5424 HV_A=-343,100130,4854 &
wait
run s10a_w3502 $I/n_s10a.in HV_W=3502 HV_L=140 HV_E=98 HV_A=-385,99999,3328,-547,100130,2654,-773,99999,2106 &
run t13_w4000 $I/n_t13.in HV_W=4000 &
run a09_pg $I/n_a09_2.in HV_W=7566 HV_L=140 HV_B=88 HV_A=0,8,20,0,9,5 &
run c06a_ann $I/n_c06a.in HV_W=-9 HV_G=38 HV_A=0,4,832,0,5,75 &
wait
run f25_w6393 $I/f25.in HV_W=6393 &
run t23e1_sw $I/n_t23_e1.in HV_W=3537 HV_A=-714,99999,2833,-755,100145,2478 &
run af08_w11695 $I/af08.in HV_W=11695 HV_G=40 &
run t19_ann $I/n_t19.in HV_W=-12 HV_G=70 HV_A=0,4,419,0,5,91,0,6,479 &
wait
