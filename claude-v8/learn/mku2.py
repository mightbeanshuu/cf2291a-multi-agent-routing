#!/usr/bin/env python3
# mku2.py OUT.cpp [clk] : c5 + gated window-urgency term (release candidate). clk -> + ROUTE_CLOCK (as frag/k1clk.cpp).
# beam value -= UC (0.0007) * sum over unplaced x with 0 <= rt[x]-d < 32 of 1/(rt[x]-d+1); on only if m==0 and >=30 % agents windowed; then also beam cost weight x LM (1.3).
# kernel bit 16 adds uw[t] per candidate (no cost when off). env LN_UC overrides UC (test builds only, clk).
import sys,os
D=os.path.dirname(os.path.abspath(__file__))
s=open(D+'/../compact/c5.cpp').read()
clk=len(sys.argv)>2 and sys.argv[2]=='clk'
UC0=os.environ.get('UC0','0.0007');LM0=os.environ.get('LM0','1.3')
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a[:80],s.count(a))
    s=s.replace(a,b)
rep('static std::vector<float> gARC;','static double fbUC=0,fbLM=1;\nstatic std::vector<float> gARC;')
rep('const double invB=LAM/(double)I.B;','const double invB=LAM*fbLM/(double)I.B;')
rep('const double invB,const double ht,const long long room,const int D2,const int pi,float*__restrict PM,uint32_t*__restrict PP,size_t np,long long*cf){',
    'const double invB,const double ht,const long long room,const int D2,const int pi,float*__restrict PM,uint32_t*__restrict PP,size_t np,long long*cf,const float*__restrict uw){')
rep('PM[np]=base+(double)wrow[t]-invB*(double)reg+','PM[np]=base+(double)wrow[t]+((F&16)?(double)uw[t]:0.0)-invB*(double)reg+')
rep('double,double,double,double,long long,int,int,float*,uint32_t*,size_t,long long*);','double,double,double,double,long long,int,int,float*,uint32_t*,size_t,long long*,const float*);')
rep('static const GF gTab[16]={fbGen<0>,fbGen<1>,fbGen<2>,fbGen<3>,fbGen<4>,fbGen<5>,fbGen<6>,fbGen<7>,fbGen<8>,fbGen<9>,fbGen<10>,fbGen<11>,fbGen<12>,fbGen<13>,fbGen<14>,fbGen<15>};',
    'static const GF gTab[32]={fbGen<0>,fbGen<1>,fbGen<2>,fbGen<3>,fbGen<4>,fbGen<5>,fbGen<6>,fbGen<7>,fbGen<8>,fbGen<9>,fbGen<10>,fbGen<11>,fbGen<12>,fbGen<13>,fbGen<14>,fbGen<15>,fbGen<16>,fbGen<17>,fbGen<18>,fbGen<19>,fbGen<20>,fbGen<21>,fbGen<22>,fbGen<23>,fbGen<24>,fbGen<25>,fbGen<26>,fbGen<27>,fbGen<28>,fbGen<29>,fbGen<30>,fbGen<31>};')
rep('const int F=(inc?1:0)|','const int F=(uOn?16:0)|(inc?1:0)|')
rep('props.data(),np,cf);','props.data(),np,cf,uw.data());')
rep('const double pOff=cur[0].val-invB*(double)cur[0].cost;size_t np=0;',
    '''if(uOn){uL.clear();const int d=k+1;for(int t=0;t<n;t++){const int j=rR[t]-d;float v=0;if(j>=-1&&j<32){v=(float)(fbUC/(max(j,0)+1));uL.push_back(t);}uw[t]=v;}}
const double pOff=cur[0].val-invB*(double)cur[0].cost;size_t np=0;''')
rep('const double base=s.val-invB*(double)s.cost-pOff;','double uP=0;if(uOn)for(int t:uL)if(!((s.pl[t>>6]>>(t&63))&1))uP+=uw[t];const double base=s.val-invB*(double)s.cost-pOff-uP;')
rep('vector<St> cur,nxt;cur.reserve(W);nxt.reserve(W);','vector<St> cur,nxt;cur.reserve(W);nxt.reserve(W);const bool uOn=fbUC>0;vector<float> uw(n,0.f);vector<int> uL;')
# gate: no precedence edges and >= 30 % of agents with a window
rep('fbHT=FBHT0;fbHB=(spIid?FBHBSP0:FBHB0);fbHK=12;','fbHT=FBHT0;fbHB=(spIid?FBHBSP0:FBHB0);fbHK=12;{int c=0;for(int i=0;i<n;i++)c+=l[i]>0||r[i]<n-1;fbUC=(m==0&&c*10>=3*n)?%s:0;fbLM=fbUC>0?%s:1;}'%(UC0,LM0))
rep('// v14a1:','// learn u2 (windowed family: window-urgency term + beam cost weight x1.3):  v14a1:')
if clk:
    rep('auto elapsed=[&](){double wall=chrono::duration<double>(Clock::now()-start).count();return max(processCpuSeconds()-cpu0,wall*limit/wallCap);};',
        'static const double CLK=getenv("ROUTE_CLOCK")?atof(getenv("ROUTE_CLOCK")):1.0;auto elapsed=[&](){double wall=chrono::duration<double>(Clock::now()-start).count();return CLK*max(processCpuSeconds()-cpu0,wall*limit/wallCap);};')
    rep('{int c=0;for(int i=0;i<n;i++)c+=l[i]>0||r[i]<n-1;fbUC=(m==0&&c*10>=3*n)?%s:0;fbLM=fbUC>0?%s:1;}'%(UC0,LM0),
        '{int c=0;for(int i=0;i<n;i++)c+=l[i]>0||r[i]<n-1;fbUC=((m==0||getenv("LN_UG"))&&c*10>=(getenv("LN_UW")?atoi(getenv("LN_UW")):3)*n)?(getenv("LN_UC")?atof(getenv("LN_UC")):%s):0;fbLM=fbUC>0?(getenv("LN_LM")?atof(getenv("LN_LM")):%s):1;}'%(UC0,LM0))
open(sys.argv[1],'w').write(s)
print('ok')
