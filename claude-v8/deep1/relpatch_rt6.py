#!/usr/bin/env python3
# relpatch.py IN_unshort.cpp OUT_unshort.cpp : compact deep1 'dfin' change for release bases (m7_unshort / T17 family).
# hybrid word-wise generator (first 16 Smith candidates + top-16 link mask, continue past D2 to FBKMIN), gate n>=340 & non-sparse,
# fbAG 32, lookahead list 8, width-cap multiplier 2 on gated tests. Env DF_OFF=1 (dev only, define DFDEV) disables.
import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a[:60],s.count(a));s=s.replace(a,b)
i=s.find('template<int F> static size_t fbGen(');j=s.find('){',i)
sig=s[i+len('template<int F> static size_t fbGen('):j]
rep(s[i:j+2],'#define FBGP '+sig+'\ntemplate<int F> static size_t fbGen(FBGP){')
rep('static int fbInc=1,fbAG=8;','static int fbInc=1,fbAG=8,gK0=16,gF;static const uint64_t*gTM;')
GW=('template<int G> static size_t fbGW(FBGP){const int F=G|gF;long long dO=0,dP=0;int cnt=0,found=0;const uint32_t ph=(uint32_t)pi<<9;const long long cOm=cO2[minRank],cPm=cP2[minRank];uint64_t mlo=~0ULL<<(minRank&63);'
'for(int ww=minRank>>6;ww<WD;ww++){uint64_t un=~pl[ww]&mlo,plc=pl[ww]&mlo,el=un,bm=0;mlo=~0ULL;const int pc=__builtin_popcountll(un);if(F&8)el&=em[ww]&fm[ww];else if(F&2)el&=fm[ww];const uint64_t e0=el;'
'if(cnt>=gK0)el&=gTM[ww];else if(cnt+pc>gK0){uint64_t u=un;for(int i=gK0-cnt;i>0;i--)u&=u-1;const uint64_t l=(u&(0-u))-1;el=(el&l)|(el&~l&gTM[ww]);}'
'if(cnt>=D2)bm=~0ULL,el=e0;else if(cnt+pc>=D2){uint64_t u=un;for(int i=D2-cnt;i>0;i--)u&=u-1;if(u){const uint64_t l=(u&(0-u))-1;el=(el&l)|(e0&~l);bm=~l;}}'
'while(el){const int b=__builtin_ctzll(el);if((bm>>b&1)&&found>=FBKMIN)return np;el&=el-1;for(uint64_t x=plc&((1ULL<<b)-1);x;x&=x-1){const int y=(ww<<6)+__builtin_ctzll(x);dO+=oR[y];dP+=pR[y];}plc&=~0ULL<<b;'
'const int t=(ww<<6)+b;const long long reg=oR[t]*(cP2[t]-cPm-dP)-pR[t]*(cO2[t]-cOm-dO);bool ok=true;if(F&4)for(int j=pS[t];j<pS[t+1];j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}'
'if(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np++]=ph|(uint32_t)t;}}}'
'cnt+=pc;if(ww+1<WD)for(uint64_t x=plc;x;x&=x-1){const int y=(ww<<6)+__builtin_ctzll(x);dO+=oR[y];dP+=pR[y];}}return np;}\nstruct FBR{')
rep('struct FBR{',GW)
rep('if(D1<D2||K>0)return{};','if(D1<D2||K>0)return{};vector<uint64_t>TM;if(gK0){TM.assign((size_t)n*WD,0);for(int a=0;a<n;a++){const float*w=&Wt[(size_t)a*n];int id[16],m=0;for(int x=0;x<n;x++){int j=m<16?m++:16;if(j==16&&!(w[x]>w[id[15]]))continue;if(j==16)j=15;while(j>0&&w[x]>w[id[j-1]]){id[j]=id[j-1];j--;}id[j]=x;}for(int r=0;r<m;r++)TM[(size_t)a*WD+(id[r]>>6)]|=1ULL<<(id[r]&63);}}')
# F=(inc)|(R?8:(maxL>k?2:0))|(pred?4) never has 8 and 2 together: slots 10,11,14,15 are unreachable, reuse 8,9,12,13 (fewer instantiations -> faster compile)
u=lambda f,k:'%s<%d>'%(f,k&~2 if k&8 else k)
i=s.find('static decltype(&fbGen<0>) gTab[16]={');j=s.find('};',i)
rep(s[i:j+2],'static decltype(&fbGen<0>) gTH[16]={'+','.join('fbGW<%d>'%(k&(9 if k&8 else 3)) for k in range(16))+'},gTab[16]={'+','.join(u('fbGen',k) for k in range(16))+'};')
rep('np=gTab[F](s.pl,','const bool hy=gK0&&last>=0;if(hy)gTM=&TM[(size_t)last*WD],gF=F&4;np=(hy?gTH[F]:gTab[F])(s.pl,')
rep('const bool spIid=sparseGain&&!pathFam;','const bool spIid=sparseGain&&!pathFam,dOff=spIid||n<340'+('||getenv("DF_OFF")' if '-dev' in sys.argv else '')+';if(dOff)gK0=0;else fbAG=32;')
rep('fbHK=12;','fbHK=dOff?12:8;')
rep('Wm=(int)min<double>(FBWMAX,max(200.0,Wp*3));','Wm=(int)min<double>(FBWMAX,max(200.0,Wp*(dOff?3:2)));')
open(sys.argv[2],'w').write(s)
