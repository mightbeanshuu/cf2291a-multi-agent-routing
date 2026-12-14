#!/usr/bin/env python3
# mksl.py SRC OUT : candidate-list proposal generation (SL) on top of a champion-format source
import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,('NF',a[:70],s.count(a))
    s=s.replace(a,b)
rep('static double fbSoft=0,fbWavg=0;','static double fbSoft=0,fbWavg=0;static int fbSL=0;static long long fbSLn=0,fbSLe=0;')
# build static lists after adjacency
rep('''  const bool useH=fbHT>0;
  const bool hardH=''','''  const int SLK=getenv("SLK")?atoi(getenv("SLK")):24,SLP=getenv("SLP")?atoi(getenv("SLP")):8;
  vector<uint64_t>LMk;
  if(fbSL){
    LMk.assign((size_t)n*WD,0);
    vector<int>id(n);
    for(int a=0;a<n;a++){
      int c=0;
      for(int b=0;b<n;b++)if(b!=a&&abs(b-a)<=D2&&adjacency[(size_t)a*n+b])id[c++]=b;
      const int kk=min(SLK,c);
      partial_sort(id.begin(),id.begin()+kk,id.begin()+c,[&](int x,int y){return Wt[(size_t)a*n+x]>Wt[(size_t)a*n+y];});
      for(int i=0;i<kk;i++)LMk[(size_t)a*WD+(id[i]>>6)]|=1ULL<<(id[i]&63);
    }
  }
  uint64_t slM[8];
  const bool useH=fbHT>0;
  const bool hardH=''')
rep('''        const bool R=restricted||useF;
        const int F=(inc?1:0)|(R?8:(maxL>k?2:0))|(anyPred?4:0);
        long long cf[2]={
          0,0}
        ;
        np=gTab[F](s.pl,s.minRank,WD,oR.data(),pR.data(),R?EM.data()+(size_t)(restricted?dc:n-1)*WD:nullptr,''','''        bool R=restricted||useF;
        int F=(inc?1:0)|(R?8:(maxL>k?2:0))|(anyPred?4:0);
        const uint64_t*emp=R?EM.data()+(size_t)(restricted?dc:n-1)*WD:nullptr;
        bool slU=false;
        if(fbSL&&!restricted&&last>=0){
          const uint64_t*lm=LMk.data()+(size_t)last*WD;
          for(int w=0;w<WD;w++)slM[w]=lm[w];
          int c=0;
          for(int ww=s.minRank>>6;ww<WD&&c<SLP;ww++){
            uint64_t b=~s.pl[ww];
            if(ww==(s.minRank>>6))b&=~0ULL<<(s.minRank&63);
            while(b&&c<SLP){
              const int t=__builtin_ctzll(b);
              b&=b-1;
              slM[ww]|=1ULL<<t;
              c++;
            }
          }
          F=(inc?1:0)|8|(anyPred?4:0);
          emp=slM;
          slU=true;
        }
        long long cf[2]={
          0,0}
        ;
        const size_t np0=np;
        np=gTab[F](s.pl,s.minRank,WD,oR.data(),pR.data(),emp,''')
rep('''        if(!restricted){
          fbSC+=cf[0];
          fbSF+=cf[1];
        }''','''        if(slU){fbSLn++;fbSLe+=np-np0;}
        else if(!restricted){
          fbSC+=cf[0];
          fbSF+=cf[1];
        }''')
# enable per family
rep('''        fbRd=rd;
        const double tr0=elapsed();''','''        fbSL=(getenv("SL")&&spIid)||(getenv("SLALL")!=nullptr)||(getenv("SLORD")&&ordFam);
        fbRd=rd;
        const double tr0=elapsed();''')
rep('''      fbRd=7;
      fbHG=0;''','''      fbSL=0;
      fbRd=7;
      fbHG=0;''')
open(sys.argv[2],'w').write(s)
