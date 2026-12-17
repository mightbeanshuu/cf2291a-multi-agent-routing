#!/usr/bin/env python3
# prof2.py IN_p.cpp OUT.cpp : extra selection sub-phase timers on top of prof.py (stderr "SELP samp filter nthsel dedup uniqnth")
import sys
s=open(sys.argv[1]).read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a,s.count(a));s=s.replace(a,b)
rep('static double gPf[4];','static double gPf[4],gQ[6];')
rep('nth_element(samp.begin(),samp.begin()+want,samp.end(),[](double a,double b){return a>b;});const float thr=samp[want];',
    'nth_element(samp.begin(),samp.begin()+want,samp.end(),[](double a,double b){return a>b;});const float thr=samp[want];double qT1=pNow();gQ[0]+=qT1-pT2;')
rep('if((int)sel.size()<W2e){sel.resize(P);','double qT2=pNow();gQ[1]+=qT2-qT1;if((int)sel.size()<W2e){sel.resize(P);')
rep('sel.resize(W2e);}\n}','sel.resize(W2e);}gQ[2]+=pNow()-qT2;\n}double qT3=pNow();')
rep('}}nxt.clear();if(fbSelA)','}}gQ[3]+=pNow()-qT3;nxt.clear();if(fbSelA)')
rep('double pT3=pNow();gPf[2]+=pT3-pT2;','double pT3=pNow();gPf[2]+=pT3-pT2;gQ[4]+=pT3-qT3;')
rep('fprintf(stderr,"FBT %.4f\\n",fbSecUsed);','fprintf(stderr,"FBT %.4f\\n",fbSecUsed);fprintf(stderr,"SELP %.3f %.3f %.3f %.3f %.3f\\n",gQ[0],gQ[1],gQ[2],gQ[3],gQ[4]-gQ[3]);')
open(sys.argv[2],'w').write(s)
