#!/usr/bin/env python3
# mkaco.py OUT.cpp : frag/k1clk.cpp (c5 + ROUTE_CLOCK) -> Beam-ACO test build with env knobs
#  ACO_K   rounds (iterations) of the main beam (0 = champion behaviour)
#  ACO_P   pheromone bonus weight, in S-points per link: Wt[u][v] += ACO_P*alpha*tau(u,v)   (variant a)
#  ACO_T   Gumbel noise scale in S-points on candidate values -> sampling ~ exp(value/T) w/o replacement (variant b)
#  ACO_RHO evaporation; ACO_WI weight of iteration-best vs global-best deposit
#  ACO_FIN fraction of the beam budget for a final noise-free beam (variant c); ACO_PF pheromone weight in that final beam
#  ACO_V   1 -> per-round diagnostics on stderr
import sys
R = '/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/'
s = open(R + 'frag/k1clk.cpp').read()
def rep(a, b, cnt=1):
    global s
    assert s.count(a) == cnt, (a[:80], s.count(a))
    s = s.replace(a, b)
L = s.split('\n'); s = s.replace(L[0], '// aco a1: k1clk + Beam-ACO knobs (pheromone link bonus, Gumbel top-W, final beam)', 1)
rep('static std::vector<float> gARC;',
    'static std::vector<float> gTau;static double gPW=0,gPT=0;static uint64_t gPR=0x9E3779B97F4A7C15ULL;static float gGum[4096];static std::vector<float> gARC;')
# pheromone bonus on link values (after steering), W0 keeps true values for the final pick
rep('if(D1<D2||K>0)return {};',
    'const bool pher=gPW>0&&!gTau.empty();if(pher){if(!steer)W0=Wt;const float pw=(float)(gPW*alpha);for(int a=0;a<n;a++){float*w=Wt.data()+(size_t)a*n;const float*tr=gTau.data()+(size_t)sm[a]*n;for(int b=0;b<n;b++)w[b]+=pw*tr[sm[b]];}}\nif(D1<D2||K>0)return {};')
rep('if(steer){for(int i=0;i<(int)cur.size();i++)', 'if(steer||pher){for(int i=0;i<(int)cur.size();i++)')
# Gumbel noise on proposals (selection only; child values stay exact)
rep('const size_t P=np;totalProps+=P;',
    'const size_t P=np;totalProps+=P;if(gPT>0){const float tz=(float)(gPT*alpha);uint64_t x=gPR;for(size_t i=0;i<P;i++){x^=x<<13;x^=x>>7;x^=x<<17;pm[i]+=tz*gGum[x>>52];}gPR=x;}')
# rounds loop
rep('const double R0F=R0F0;\nfor(int rd=0;rd<rounds;rd++){double remain=fbEnd-elapsed();if(remain<.05)break;',
    r'''const double R0F=R0F0;
auto ge=[](const char*k,double d){const char*v=getenv(k);return v?atof(v):d;};const int AK=(int)ge("ACO_K",0);const double AP=ge("ACO_P",0),AT=ge("ACO_T",0),ARHO=ge("ACO_RHO",.3),AWI=ge("ACO_WI",.5),AFIN=ge("ACO_FIN",0),APF=ge("ACO_PF",AP);const int AV=(int)ge("ACO_V",0);
if(AK>0){rounds=AK;gPR^=getenv("ROUTE_SEED")?strtoull(getenv("ROUTE_SEED"),nullptr,10)*0xD1B54A32D192ED03ULL:0;for(int i=0;i<4096;i++){double u=(i+.5)/4096;gGum[i]=(float)(-log(-log(u)));}}
const double aT0=fbEnd-elapsed(),aS0=elapsed();
auto dep=[&](const vector<int>&ob,bool ok){if((int)gTau.size()!=n*n)gTau.assign((size_t)n*n,0.f);for(auto&x:gTau)x*=(float)(1-ARHO);
if(ok)for(int k=0;k+1<n;k++)gTau[(size_t)ob[k]*n+ob[k+1]]+=(float)(ARHO*AWI);if(fbHave)for(int k=0;k+1<n;k++)gTau[(size_t)fbBest[k]*n+fbBest[k+1]]+=(float)(ARHO*(ok?1-AWI:1));};
for(int rd=0;rd<rounds;rd++){double remain=fbEnd-elapsed();if(remain<.05)break;
const bool aFin=AK>0&&AFIN>0&&rd==rounds-1;const double sh=AK>0&&AFIN>0?(aFin?remain:max(.01,((1-AFIN)*aT0-(elapsed()-aS0))/(rounds-1-rd))):remain/(rounds-rd);
if(AK>0){gPW=aFin?APF:AP;gPT=aFin?0:AT;}''')
rep('remain/(rounds-rd)', 'sh', 3)  # first occurrence is inside our sh definition
# undo the replacement inside the sh definition
rep('(rounds-1-rd))):sh;', '(rounds-1-rd))):remain/(rounds-rd);')
rep('fbRd=rd;const double tr0=elapsed();const double sr=take(fastBeam(FI,Wm,FBD1,FBD2,FBK,fbLam,Gest,[&](){return elapsed()>fbHard;}));',
    'fbRd=AK>0?min(rd,1):rd;const double tr0=elapsed();vector<int> ob=fastBeam(FI,Wm,FBD1,FBD2,FBK,fbLam,Gest,[&](){return elapsed()>fbHard;});const double sr=take(ob);'
    'if(AK>0){if(AV)fprintf(stderr,"ACO rd %d W %d wavg %.0f t %.3f sc %.5f best %.5f\\n",rd,Wm,fbWavg,elapsed(),sr,fbHave?score(fbE):-1.);dep(ob,sr>=0);}')
rep('fbRd=7;fbHG=0;fbHM=0;', 'fbRd=7;fbHG=0;fbHM=0;gPW=gPT=0;')
open(sys.argv[1], 'w').write(s)
print('ok', len(s))
