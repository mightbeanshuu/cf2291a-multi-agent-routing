from pathlib import Path

H = Path(__file__).resolve().parent
s = (H / 'temporal_beam.h').read_text()

def replace(old, new):
    global s
    assert s.count(old) == 1, (old[:100], s.count(old))
    s = s.replace(old, new)

replace('const int n=I.n,WD=(n+63)>>6;if(n<2||n>512)return {};', '''
const int n=I.n,WD=(n+63)>>6;if(n<2||n>512)return {};
const bool fastCont=getenv("FAST_CONT")&&atoi(getenv("FAST_CONT"));
const int contPool=fastCont?(getenv("FAST_CONT_POOL")?atoi(getenv("FAST_CONT_POOL")):2):1;
''')
replace('short last,minRank,dcrit,U;};', 'short last,minRank,dcrit,U;float sinkValue;int sinkArg;};')
replace('while((1<<hb)<4*W2&&hb<22)', 'while((1<<hb)<4*W2*max(1,contPool)&&hb<22)')
replace('weSum+=We;const int W2e=(int)(selMul*We);',
        'weSum+=We;const int W2e=(int)(selMul*We*max(1,contPool));')

helpers = r'''
struct SinkResult {float value;int arg;};
vector<unsigned char> isSink(n,0);for(int x:sinkNodes)isSink[x]=1;
vector<SinkResult> contSinks;
long long sinkRescans=0,contEvaluations=0;
auto outAfter=[&](const St&s,int x,int t)->float{
 const short*oc=hOC.data()+(size_t)x*HK;
 int j=fbNx(s.pl,oc,0,HK);
 if(j<HK&&oc[j]==t)j=fbNx(s.pl,oc,j+1,HK);
 return j<HK?hOV[(size_t)x*HK+j]:hOF[x];
};
auto fullSink=[&](const St&s,int t)->SinkResult{
 sinkRescans++;
 SinkResult z{1e20f,-1};
 for(int x:sinkNodes)if(x!=t&&!placed(s,x)){
  float v=outAfter(s,x,t);
  if(v<z.value)z={v,x};
 }
 return z;
};
auto childSink=[&](const St&s,int t)->SinkResult{
 if(s.sinkArg<0||s.sinkArg==t)return fullSink(s,t);
 float v=outAfter(s,s.sinkArg,t);
 if(v>s.sinkValue)return fullSink(s,t);
 SinkResult z{v,s.sinkArg};
 for(int e=rOs[t];e<rOs[t+1];e++){
  const int x=rOx[e],idx=rOi[e];
  if(x==t||!isSink[x]||placed(s,x))continue;
  const short*oc=hOC.data()+(size_t)x*HK;
  const int j=fbNx(s.pl,oc,0,HK);
  if(j!=idx)continue;
  const int j2=fbNx(s.pl,oc,j+1,HK);
  float nv=j2<HK?hOV[(size_t)x*HK+j2]:hOF[x];
  if(nv<z.value)z={nv,x};
 }
 return z;
};
'''
replace('bool sprint=false;double selMul=2;', helpers + '\nbool sprint=false;double selMul=2;')
replace('typedef size_t(*GF)', '''
if(fastCont&&inc&&(k==0||temporalRefresh||(fbAuction>0&&k%fbAG==0)))
 for(St&s:cur){auto z=fullSink(s,-1);s.sinkValue=z.value;s.sinkArg=z.arg;}
typedef size_t(*GF)''')
correction = r'''
if(fastCont&&inc&&k+1<n)contSinks.resize(P);
auto correctCandidate=[&](int id){
 const FBQ cq=fbQ(props[id]);const St&s=cur[cq.parent];const int t=cq.t;
 const short*oc=hOC.data()+(size_t)t*HK;
 const int oj=fbNx(s.pl,oc,0,HK);
 double bonus=oj<HK?hOV[(size_t)t*HK+oj]:hOF[t];
 for(int e=rIs[t];e<rIs[t+1];e++){
  const int x=rIx[e],idx=rIi[e];if(placed(s,x))continue;
  const short*ic=hIC.data()+(size_t)x*HK;
  const int j=fbNx(s.pl,ic,0,HK);if(j!=idx)continue;
  const int j2=fbNx(s.pl,ic,j+1,HK);
  bonus+=hV[(size_t)x*H1+j]-hV[(size_t)x*H1+j2];
 }
 const auto z=childSink(s,t);contSinks[id]=z;
 if(z.value<1e19f)bonus-=z.value;
#ifdef FAST_CONT_AUDIT
 const auto exact=fullSink(s,t);
 if(exact.value!=z.value){cerr<<"cached sink mismatch "<<k<<" "<<t<<endl;abort();}
 double direct=outAfter(s,t,t);
 for(int x=0;x<n;x++)if(x!=t&&!placed(s,x)){
  const short*ic=hIC.data()+(size_t)x*HK;
  int j=fbNx(s.pl,ic,0,HK),j2=j;
  if(j<HK&&ic[j]==t)j2=fbNx(s.pl,ic,j+1,HK);
  direct+=hV[(size_t)x*H1+j]-hV[(size_t)x*H1+j2];
 }
 if(exact.value<1e19f)direct-=exact.value;
 if(fabs(direct-bonus)>1e-7){cerr<<"fast correction mismatch "<<k<<" "<<t<<endl;abort();}
#endif
 pm[id]+=(float)(fbHT*bonus);contEvaluations++;
};
if(fastCont&&inc&&k+1<n&&contPool==0)for(size_t id=0;id<P;id++)correctCandidate((int)id);
'''
replace('if(!P)return {};\nsel.clear();', 'if(!P)return {};\n'+correction+'\nsel.clear();')
replace('uniq.clear();', '''
if(fastCont&&inc&&k+1<n&&contPool>0)for(int id:sel)correctCandidate(id);
uniq.clear();''')
replace('St&c=nxt.back();const int t=q.t;', '''St&c=nxt.back();const int t=q.t;
if(fastCont&&inc&&k+1<n){c.sinkValue=contSinks[id].value;c.sinkArg=contSinks[id].arg;}
''')
(H / 'fast_cont_beam.h').write_text(s)
p = (H / 'beam_probe.cpp').read_text().replace('"temporal_beam.h"', '"fast_cont_beam.h"')
# Fixed-budget probes use the existing adaptive width controller, and retain
# a short completion reserve. This does not replace full-solver validation.
p = p.replace('FBStat stat;', '''
if(sec>0){fbSoft=sec*.94;fbCtl=1;fbW0=min(width,3000);fbKill=sec;}
FBStat stat;''').replace('sec>0&&fbClock()>sec;', 'sec>0&&fbClock()>sec*.97;')
(H / 'fast_cont_probe.cpp').write_text(p)
