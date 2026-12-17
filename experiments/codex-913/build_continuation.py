from pathlib import Path

H = Path(__file__).resolve().parent
s = (H / 'temporal_beam.h').read_text()
old = 'const int n=I.n,WD=(n+63)>>6;if(n<2||n>512)return {};'
assert s.count(old) == 1
s = s.replace(old, old + '''
const int continuationMode=getenv("CONT_MODE")?atoi(getenv("CONT_MODE")):0;
const double continuationWeight=getenv("CONT_WEIGHT")?atof(getenv("CONT_WEIGHT")):1;
vector<double> continuationIncoming(n);
vector<float> sinkGroupBest(n+1),sinkGroupSecond(n+1),sinkGroupChanged(n+1);
vector<int> sinkGroupArg(n+1);
''')
s = s.replace('if((temporalMode&8)&&inc&&k+1<n){',
              'if(((temporalMode&8)||(continuationMode&4))&&inc&&k+1<n){')
start = s.index(' fill(sinkCorrection.begin(),sinkCorrection.end(),first);')
end = s.index('\n}\nconst size_t endpointNp=np;', start)
s = s[:start] + '''
 // Fallbacks can exceed a depleted auction-adjusted row's previous best.
 // Group rows by their best target, preserving both rises and falls.
 fill(sinkGroupBest.begin(),sinkGroupBest.end(),1e20f);
 fill(sinkGroupSecond.begin(),sinkGroupSecond.end(),1e20f);
 fill(sinkGroupChanged.begin(),sinkGroupChanged.end(),1e20f);
 fill(sinkGroupArg.begin(),sinkGroupArg.end(),-1);
 for(int x:sinkNodes)if(!placed(s,x)){
  int g=sinkTarget[x]<0?n:sinkTarget[x];float v=sinkBest[x];
  if(v<sinkGroupBest[g]){sinkGroupSecond[g]=sinkGroupBest[g];sinkGroupBest[g]=v;sinkGroupArg[g]=x;}
  else sinkGroupSecond[g]=min(sinkGroupSecond[g],v);
  sinkGroupChanged[g]=min(sinkGroupChanged[g],sinkSecond[x]);
 }
 int groups[3]={-1,-1,-1};
 for(int g=0;g<=n;g++)if(sinkGroupArg[g]>=0){
  for(int j=0;j<3;j++)if(groups[j]<0||sinkGroupBest[g]<sinkGroupBest[groups[j]]){
   for(int z=2;z>j;z--)groups[z]=groups[z-1];groups[j]=g;break;
  }
 }
 for(int t=0;t<n;t++){
  float best=sinkGroupChanged[t];
  for(int g:groups)if(g>=0&&g!=t)
   best=min(best,sinkGroupArg[g]==t?sinkGroupSecond[g]:sinkGroupBest[g]);
  sinkCorrection[t]=best;
 }
''' + s[end:]
old = 'if(fbDebt!=0&&np>np0)'
assert s.count(old) == 1
s = s.replace(old, '''
if(continuationMode&&inc&&k+1<n){
 // Experimental extra endpoint weights. The candidate ranking already
 // preserves t as a source; modes 1/3 double-count those contributions.
 // Mode 4 alone only subtracts the free-sink row.
 if(continuationMode&2){
  fill(continuationIncoming.begin(),continuationIncoming.end(),0.);
  for(int x=s.minRank;x<n;x++)if(!placed(s,x)){
   const short*ic=hIC.data()+(size_t)x*HK;
   const int j=fbNx(s.pl,ic,0,HK);
   if(j<HK){const int j2=fbNx(s.pl,ic,j+1,HK);
    continuationIncoming[ic[j]]+=hV[(size_t)x*H1+j]-hV[(size_t)x*H1+j2];
   }
  }
 }
 for(size_t ci=np0;ci<np;ci++){
  const int t=props[ci]&511;
  const short*oc=hOC.data()+(size_t)t*HK;
  const int j=fbNx(s.pl,oc,0,HK);
  double bonus=(continuationMode&1)?(j<HK?hOV[(size_t)t*HK+j]:hOF[t]):0;
  if(continuationMode&2)bonus+=continuationIncoming[t];
  if(continuationMode&4){
   const double sink=sinkCorrection[t];
   if(sink<1e19)bonus-=sink;
  }
#ifdef CONT_AUDIT
  double direct=0;
  auto incoming=[&](int x,bool excludeT){
   for(int z=0;z<HK;z++){int y=hIC[(size_t)x*HK+z];if(y<0)break;
    if(!placed(s,y)&&(!excludeT||y!=t))return (double)hV[(size_t)x*H1+z];
   }
   return (double)hV[(size_t)x*H1+HK];
  };
  auto outgoing=[&](int x){
   for(int z=0;z<HK;z++){int y=hOC[(size_t)x*HK+z];if(y<0)break;
    if(y!=t&&!placed(s,y))return (double)hOV[(size_t)x*HK+z];
   }
   return (double)hOF[x];
  };
  direct=(continuationMode&1)?outgoing(t):0;
  if(continuationMode&2)for(int x=0;x<n;x++)if(x!=t&&!placed(s,x))
   direct+=incoming(x,false)-incoming(x,true);
  if(continuationMode&4){double sink=1e20;
   for(int x:sinkNodes)if(x!=t&&!placed(s,x))sink=min(sink,outgoing(x));
   if(sink<1e19)direct-=sink;
  }
  if(fabs(bonus-direct)>1e-7){cerr<<"continuation mismatch "<<k<<" "<<t<<" "<<bonus<<" "<<direct<<endl;abort();}
  // Independently reconstruct the original ranker's endpoint-aware
  // future sum. Quantization may round each constituent by half a unit.
  double endpointH=outgoing(t);
  for(int x=0;x<n;x++)if(x!=t&&!placed(s,x))
   endpointH+=incoming(x,false)+outgoing(x)+auction[x];
  double incrementalH=xD[(size_t)s.hist*2]+xD[(size_t)s.hist*2+1]-X.q*aLO[t];
  if(fabs(endpointH-incrementalH)>X.q*(n+3)+1e-6){cerr<<"endpoint rank mismatch "<<k<<" "<<t<<" "<<endpointH<<" "<<incrementalH<<endl;abort();}
#endif
  pm[ci]+=(float)(continuationWeight*fbHT*bonus);
 }
}
if(fbDebt!=0&&np>np0)''')
(H / 'continuation_beam.h').write_text(s)
(H / 'continuation_probe.cpp').write_text((H / 'beam_probe.cpp').read_text().replace('"temporal_beam.h"', '"continuation_beam.h"'))
