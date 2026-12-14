#!/usr/bin/env python3
# mku.py OUT.cpp : c5 + window-urgency term in the beam value.
# value -= UC * sum over unplaced x with 0 <= rt[x]-d < UK of 1/(rt[x]-d+1)   (d = #placed after the move)
# env LN_UC (coefficient, objective units; default UC0) and LN_UK (window, default UK0) for experiments.
import sys,os
D=os.path.dirname(os.path.abspath(__file__))
s=open(D+'/../compact/c5.cpp').read()
UC0=os.environ.get('UC0','0.003');UK0=os.environ.get('UK0','32')
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a[:80],s.count(a))
    s=s.replace(a,b)
rep('static std::vector<float> gARC;','static double fbLM=1;static double fbUC=%s;static int fbUK=%s;\nstatic std::vector<float> gARC;'%(UC0,UK0))
# kernel: extra per-candidate term uw[t]
rep('const double invB,const double ht,const long long room,const int D2,const int pi,float*__restrict PM,uint32_t*__restrict PP,size_t np,long long*cf){',
    'const double invB,const double ht,const long long room,const int D2,const int pi,float*__restrict PM,uint32_t*__restrict PP,size_t np,long long*cf,const float*__restrict uw){')
rep('PM[np]=base+(double)wrow[t]-invB*(double)reg+','PM[np]=base+(double)wrow[t]+(double)uw[t]-invB*(double)reg+')
rep('double,double,double,double,long long,int,int,float*,uint32_t*,size_t,long long*);','double,double,double,double,long long,int,int,float*,uint32_t*,size_t,long long*,const float*);')
rep('props.data(),np,cf);','props.data(),np,cf,uw.data());')
# per-layer weights and per-parent sum
rep('const double pOff=cur[0].val-invB*(double)cur[0].cost;size_t np=0;',
    '''uL.clear();{const int d=k+1;for(int t=0;t<n;t++){const int j=rR[t]-d;float v=0;if(fbUC>0&&j>=-1&&j<fbUK){v=(float)(fbUC/(double)(max(j,0)+1));uL.push_back(t);}uw[t]=v;}}
const double pOff=cur[0].val-invB*(double)cur[0].cost;size_t np=0;''')
rep('const double base=s.val-invB*(double)s.cost-pOff;','double uP=0;for(int t:uL)if(!((s.pl[t>>6]>>(t&63))&1))uP+=uw[t];const double base=s.val-invB*(double)s.cost-pOff-uP;')
rep('vector<St> cur,nxt;cur.reserve(W);nxt.reserve(W);','vector<St> cur,nxt;cur.reserve(W);nxt.reserve(W);vector<float> uw(n,0.f);vector<int> uL;')
rep('FastInput fi;int n=fi.number();','if(getenv("LN_LM"))fbLM=atof(getenv("LN_LM"));if(getenv("LN_UC"))fbUC=atof(getenv("LN_UC"));if(getenv("LN_UK"))fbUK=atoi(getenv("LN_UK"));\nFastInput fi;int n=fi.number();')
rep('const double invB=LAM/(double)I.B;','const double invB=LAM*fbLM/(double)I.B;')
rep('// v14a1:','// learn u1 (window urgency):  v14a1:')
open(sys.argv[1],'w').write(s)
print('ok')
