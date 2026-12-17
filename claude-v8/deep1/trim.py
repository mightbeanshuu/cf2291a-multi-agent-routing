#!/usr/bin/env python3
# trim.py IN OUT : remove dead diagnostics/constants from an m7-family unshort source (no behaviour change)
import sys,re
s=open(sys.argv[1]).read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a[:60],s.count(a));s=s.replace(a,b)
for a,b in [('fbWon=1;',''),('fbWallDiag=fbLam>1?2:1;',''),('if(FBMODE==0&&(!found||score(z)>score(bestE))){best=cp;bestE=z;found=true;fbUsed=1;}',''),
 ('fbScore=max(fbScore,score(z));',''),('fbSecUsed=elapsed()-fb0;',''),('fbWUsed=Wm;',''),('orTrials++;',''),('orAcc++;',''),('rvTrials++;',''),('rvAcc++;',''),('chTrials++;',''),('nnwBuilt++;',''),
 ('gSaScore=score(bestE);',''),('exactCost=complete;',''),('double constructionScore=score(bestE);',''),('const int FBDUAL=0;',''),
 ('double fl=FLATLAM0;if(fl>0&&gSpread<FLATSPREAD&&!pathFam&&!sparseGain){LAMC=fl;gFlat=1;}',''),
 ('const ll Bsoft=B+ll(double(B)*BOVER);',''),
 ('static long long orTrials=0,orAcc=0;static double gSaScore=0,gSpread=0;static int gFlat=0;static long long rvTrials=0,rvAcc=0,chTrials=0;','static double gSpread=0;'),
 ('static long long nnwBuilt=0;',''),('int fbUsed=0;double fbScore=0,fbSecUsed=0;int fbWUsed=0;',''),('int fbWon=0,fbWallDiag=0;const int FBMODE=FBMODE0;',''),
 ('fbDag&&',''),('if(fbSelA){if((int)uniq.size()<We&&(int)P>W2e)selMul=min(4.0,selMul*1.25);else selMul=max(2.0,selMul*.97);}','if((int)uniq.size()<We&&(int)P>W2e)selMul=min(4.0,selMul*1.25);else selMul=max(2.0,selMul*.97);'),
 ('&&fbInc',''),('bool exactCost=false;','')]:
    rep(a,b)

for a,b in [('if(stat){stat->bestObj=bo;stat->steps=n;stat->props=totalProps;stat->dead=deadCount;}',''),(',FBStat*stat=nullptr){','){'),
 ('struct FBStat{double bestObj=-1e300;int steps=0;long long props=0;int dead=0;};',''),
 ('long long totalProps=0;int deadCount=0;',''),('totalProps+=P;',''),('deadCount++;',''),
 ('double initial=score(cur);uint64_t trials=0,legal=0,accepted=0,updates=0,beamPasses=0,beamTrials=0,beamGains=0;','uint64_t trials=0;'),
 ('beamPasses++;',''),('beamGains++;',''),('updates++;','')]:
    rep(a,b)
s=s.replace('legal++;','').replace('accepted++;','').replace('beamTrials++;','')
s=s.replace('Bsoft','B')
rep('{vector<int>so(n);iota(so. begin(),so.end(),0);sort(so. begin(),so.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];return x!=y?x<y:a<b;});long double cs=0,cr=0,t=0;for(int k=0;k<n;k++){cs+=t*pin[so[k]];t+=o[so[k]];}t=0;for(int k=n-1;k>=0;k--){cr+=t*pin[so[k]];t+=o[so[k]];}gSpread=double((cr-cs)/(long double)B);}','')
rep('static double gSpread=0;','')
rep('const int SPR=SPR0;if(spIid&&SPR>1)rounds=SPR;','')
rep('static double fbHR=0,fbHG=0;','static double fbHG=0;')
rep('const bool hardH=fbHR==0&&(fbHM==0||fbHM>=4);','const bool hardH=fbHM==0||fbHM>=4;')
rep('static long long fbCostOff=0;','')
rep('long long Csm=fbCostOff;','long long Csm=0;')
for d in ['CB_ON','CBW','CBD','CBLAM','CB_SEC','FBSEC0','FBSECORD0','FLATLAM0','FLATSPREAD','BOVER','FBMODE0','SPR0']:
    m=re.findall(r'^#define '+d+r' .*\n',s,re.M);assert len(m)==1,d;s=s.replace(m[0],'\n')
for v in ['static bool fbDag=true;','static int fbSelA=1;']:
    rep(v,'')
s=s.replace('static int fbInc=1,fbAG=8','static int fbAG=8')
open(sys.argv[2],'w').write(s)
