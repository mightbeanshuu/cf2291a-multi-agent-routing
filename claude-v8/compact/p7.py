# p7 (v2): in-layer threshold estimate from the first 1/16 parents (3x the keep fraction); first version (cross-layer) regenerated 10 % of layers
# p7: candidate stream filter: kernel stores every candidate branchlessly but advances only if value >= thF (conservative threshold carried
#     from the previous layer: last cut value - mg*(best-cut), values relative to the best parent's base); exact fallback = regenerate the layer
import sys
s=open(sys.argv[1]).read()
def rep(a,b,c=1):
    global s
    assert s.count(a)==c,(a,s.count(a));s=s.replace(a,b)
rep('long long aO=0,aP=0;int cnt=0,found=0,w=minRank>>6;','long long aO=0,aP=0;int cnt=0,found=0,na=0,w=minRank>>6;')
rep('const long long room,const int D2,const int pi,','const long long room,const int D2,const int pi,const float thF,')
rep('double,double,double,double,long long,int,int,','double,double,double,double,long long,int,int,float,')
rep('fbHT*X.q,room,D2,pi,','fbHT*X.q,room,D2,pi,thF,')
rep('PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PP[np++]=(uint32_t)pi<<9|t;',
    'const float v=(float)(base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0));PM[np]=v;PP[np]=(uint32_t)pi<<9|t;np+=v>=thF;na++;')
rep('done:cf[0]+=cnt;cf[1]+=found;return np;}','done:cf[0]+=cnt;cf[1]+=found;cf[2]+=na;return np;}')
rep('long long cf[2]={0,0};','long long cf[3]={0,0,0};')
rep('if(!restricted){fbSC+=cf[0];fbSF+=cf[1];}}','if(!restricted){fbSC+=cf[0];fbSF+=cf[1];}PA+=cf[2];}')
rep('const double pOff=cur[0].val-invB*(double)cur[0].cost;size_t np=0;const bool useF=fbSF<.45*fbSC;fbSC=fbSF=0;',
    'const double pOff=cur[0].val-invB*(double)cur[0].cost;const bool useF=fbSF<.45*fbSC;float thF=-INFINITY;bool est=cur.size()>=64;const int npre=(int)cur.size()/16;size_t np=0;long long PA=0;for(;;){np=0;PA=0;fbSC=fbSF=0;thF=-INFINITY;')
rep('const size_t P=np;totalProps+=P;','if((long long)np==PA||(long long)np>W2e||!est)break;est=false;fbTF++;}const size_t P=np;totalProps+=PA;\n#ifdef FBSTAT\nfbSW+=np;fbSA+=PA;\n#endif\n')
rep('if(!P)return {};','if(!PA)return {};')
rep('if((int)uniq.size()<We&&(int)P>W2e)','if((int)uniq.size()<We&&PA>W2e)')
i=s.index('template<class TU> static std::vector<int> fastBeam');j=s.index('for(int k=0;k<n;k++){',i)
s=s[:j]+'\n#ifdef FBSTAT\nlong long fbSW=0,fbSA=0;\n#endif\nint fbTF=0;'+s[j:]
rep('fbWavg=weSum/n;','fbWavg=weSum/n;\n#ifdef FBSTAT\nfprintf(stderr,"THR regen %d/%d layers written %.2f%%\\n",fbTF,n,100.*fbSW/max(1LL,fbSA));\n#endif\n')
rep('const St&s=cur[pi];const int last=s.last,dc=s.dcrit;','if(est&&pi==npre&&np>0){samp.assign(pm.begin(),pm.begin()+np);const double fq=3.0*W2e/((double)PA*cur.size()/npre);if(fq<.5){const size_t kq=min(np-1,(size_t)(fq*np)+8);nth_element(samp.begin(),samp.begin()+kq,samp.end(),[](double a,double b){return a>b;});thF=(float)samp[kq];}else est=false;}const St&s=cur[pi];const int last=s.last,dc=s.dcrit;')
open(sys.argv[2],'w').write(s)
