#!/bin/zsh
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/review
until [ $(grep -c "vs B0" r2.log 2>/dev/null) -ge 5 ]; do sleep 5; done
python3 ab.py r3sp 1.83,1.85,1.87 ms7e/t10_e1,ms7e/t23_e1,lp16/s10a,lp16/s23a ./cx3 ./cx3,RV_SP=0 ./cx3,RV_PATH=1 ./cx3,RV_LAM1=1
python3 ab.py r3ord 1.85,1.87 lpd10/t01a,lpd10/t15a,lpd10/t03a,nowin/a01,faith/a09_2,faith/a22_1 ./cx3 ./cx3,RV_SP=1 ./cx3,RV_PATH=1 ./cx3,RV_HB=1
python3 ab.py r3corr 1.83,1.85,1.87 mirror9/t13,m13e/t13s1a,m13e/t13s2a ./cx3 ./cx3,RV_CORR=0 ./cx3,RV_HB=1
python3 ab.py r3clu 1.85,1.87 lpc8/c06a,lpc8/c19a,lpc8/c36a,lpc8/c39a ./cx3 ./cx3,ROUTE_NOLS=1
echo R3DONE
