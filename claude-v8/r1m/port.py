#!/usr/bin/env python3
# port.py IN OUT : port m7t's sparse-only candidate mask (fbGW + per-agent top-gHM link masks) into an hr1/r1-family source.
import sys
src=open(sys.argv[1]).read()
def rep(a,b,c=1):
    global src
    assert src.count(a)==c,(a[:80],src.count(a)); src=src.replace(a,b)
# 1 globals
rep('fbHK=12,fbHB=128,fbHM=0;','fbHK=12,fbHB=128,fbHM=0;static int gK0=0,gF,gHM=16;static const uint64_t*gTM;')
# 2 FBGP macro (r1 param names: Kq4 = minRank)
i=src.index('template<int F> static size_t fbGen(');j=src.index('){',i)
P=src[i+len('template<int F> static size_t fbGen('):j]
src=src[:i]+'#define FBGP '+P+'\ntemplate<int F> static size_t fbGen(FBGP'+src[j:]
# 3 fbGW generator (m7t verbatim, minRank -> Kq4, uint32_t -> U4)
GW=('template<int G> static size_t fbGW(FBGP){const int F=G|gF;long long dO=0,dP=0;int cnt=0,found=0;const U4 ph=(U4)pi<<9;const long long cOm=cO2[Kq4],cPm=cP2[Kq4];uint64_t mlo=~0ULL<<(Kq4&63);'
 'for(int ww=Kq4>>6;ww<WD;ww++){uint64_t un=~pl[ww]&mlo,plc=pl[ww]&mlo,el=un,bm=0;mlo=~0ULL;const int pc=__builtin_popcountll(un);if(F&8)el&=em[ww]&fm[ww];else if(F&2)el&=fm[ww];const uint64_t e0=el;'
 'if(cnt>=gK0)el&=gTM[ww];else if(cnt+pc>gK0){uint64_t u=un;for(int i=gK0-cnt;i>0;i--)u&=u-1;const uint64_t l=(u&(0-u))-1;el=(el&l)|(el&~l&gTM[ww]);}'
 'if(cnt>=D2)bm=~0ULL,el=e0;else if(cnt+pc>=D2){uint64_t u=un;for(int i=D2-cnt;i>0;i--)u&=u-1;if(u){const uint64_t l=(u&(0-u))-1;el=(el&l)|(e0&~l);bm=~l;}}'
 'while(el){const int b=__builtin_ctzll(el);if((bm>>b&1)&&found>=FBKMIN)return np;el&=el-1;for(uint64_t x=plc&((1ULL<<b)-1);x;x&=x-1){const int y=(ww<<6)+__builtin_ctzll(x);dO+=oR[y];dP+=pR[y];}plc&=~0ULL<<b;'
 'const int t=(ww<<6)+b;const long long reg=oR[t]*(cP2[t]-cPm-dP)-pR[t]*(cO2[t]-cOm-dO);bool ok=true;if(F&4)for(int j=pS[t];j<pS[t+1];j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}'
 'if(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np++]=ph|(U4)t;}}}'
 'cnt+=pc;if(ww+1<WD)for(uint64_t x=plc;x;x&=x-1){const int y=(ww<<6)+__builtin_ctzll(x);dO+=oR[y];dP+=pR[y];}}return np;}')
rep('done:cf[0]+=cnt;cf[1]+=Kq3;return np;}\n','done:cf[0]+=cnt;cf[1]+=Kq3;return np;}\n'+GW+'\n')
# 4 dispatch table
rep('static decltype(&fbGen<0>) gTab[16]={','static decltype(&fbGen<0>) gTH[16]={fbGW<0>,fbGW<0>,fbGW<2>,fbGW<2>,fbGW<0>,fbGW<0>,fbGW<2>,fbGW<2>,fbGW<8>,fbGW<8>,fbGW<8>,fbGW<8>,fbGW<8>,fbGW<8>,fbGW<8>,fbGW<8>},gTab[16]={')
# 5 per-agent top-gHM link masks
rep('if(D1<D2||K>0)return{};vector<unsigned char>adjacency',
    'if(D1<D2||K>0)return{};vector<uint64_t>TM;if(gK0){TM.assign((size_t)n*WD,0);for(int a=0;a<n;a++){const float*w=&Wt[(size_t)a*n];int id[32],m=0;for(int x=0;x<n;x++){int j=m<gHM?m++:gHM;if(j==gHM&&!(w[x]>w[id[gHM-1]]))continue;if(j==gHM)j=gHM-1;while(j>0&&w[x]>w[id[j-1]]){id[j]=id[j-1];j--;}id[j]=x;}for(int r=0;r<m;r++)TM[(size_t)a*WD+(id[r]>>6)]|=1ULL<<(id[r]&63);}}vector<unsigned char>adjacency')
# 6 dispatch
rep('np=gTab[F](s.pl,s.Kq4,','const bool hy=gK0&&last>=0;if(hy)gTM=&TM[(size_t)last*WD],gF=F&5;np=(hy?gTH[F]:gTab[F])(s.pl,s.Kq4,')
# 7 gating in main (r1 already: fbHK=12, Wp*3, spIid fbAG=32)
rep('const bool spIid=sparseGain&&!pathFam;','const bool spIid=sparseGain&&!pathFam;gK0=spIid?16:0;gHM=spIid?32:16;')
open(sys.argv[2],'w').write(src)
