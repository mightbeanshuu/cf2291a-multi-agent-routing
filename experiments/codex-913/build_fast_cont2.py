from pathlib import Path
H=Path(__file__).resolve().parent
s=(H/'fast_cont_beam.h').read_text()
def replace(old,new):
 global s
 assert s.count(old)==1,(old[:80],s.count(old))
 s=s.replace(old,new)
replace('vector<SinkResult> contSinks;', '''vector<SinkResult> contSinks;
vector<float> inLoss(fastCont?(size_t)2*W*n:0,0.f),sinkLower(n,1e20f);
auto rebuildInLoss=[&](const St&s){
 float*loss=inLoss.data()+(size_t)s.hist*n;fill(loss,loss+n,0.f);
 for(int x=s.minRank;x<n;x++)if(!placed(s,x)){
  const short*ic=hIC.data()+(size_t)x*HK;int j=fbNx(s.pl,ic,0,HK);
  if(j<HK){int j2=fbNx(s.pl,ic,j+1,HK);loss[ic[j]]+=hV[(size_t)x*H1+j]-hV[(size_t)x*H1+j2];}
 }
};
auto updateInLoss=[&](const St&c,int t,float*loss){
 const short*ic=hIC.data()+(size_t)t*HK;int j=fbNx(c.pl,ic,0,HK);
 if(j<HK){int j2=fbNx(c.pl,ic,j+1,HK);loss[ic[j]]-=hV[(size_t)t*H1+j]-hV[(size_t)t*H1+j2];}
 for(int e=rIs[t];e<rIs[t+1];e++){
  int x=rIx[e],idx=rIi[e];if(placed(c,x))continue;
  const short*row=hIC.data()+(size_t)x*HK;int jn=fbNx(c.pl,row,0,HK);
  if(jn>idx){if(jn<HK){int j3=fbNx(c.pl,row,jn+1,HK);loss[row[jn]]+=hV[(size_t)x*H1+jn]-hV[(size_t)x*H1+j3];}}
  else{int j2=fbNx(c.pl,row,jn+1,HK);if(j2>idx)loss[row[jn]]+=hV[(size_t)x*H1+idx]-hV[(size_t)x*H1+j2];}
 }
};''')
replace('SinkResult z{v,s.sinkArg};', 'SinkResult z{v,s.sinkArg};\n if(sinkLower[t]>=z.value)return z;')
old='for(St&s:cur){auto z=fullSink(s,-1);s.sinkValue=z.value;s.sinkArg=z.arg;}'
replace(old,'''{
 fill(sinkLower.begin(),sinkLower.end(),1e20f);
 for(int x:sinkNodes){float low=hOF[x];for(int j=HK-1;j>=0;j--){
  int t=hOC[(size_t)x*HK+j];if(t<0)continue;
  sinkLower[t]=min(sinkLower[t],low);low=min(low,hOV[(size_t)x*HK+j]);
 }}
 for(St&s:cur){auto z=fullSink(s,-1);s.sinkValue=z.value;s.sinkArg=z.arg;}
}
if(fastCont&&inc&&(k==0||temporalRefresh))for(const St&s:cur)rebuildInLoss(s);''')
start=s.index(' for(int e=rIs[t];e<rIs[t+1];e++){',s.index('auto correctCandidate='))
end=s.index('\n const auto z=childSink',start)
s=s[:start]+' bonus+=inLoss[(size_t)s.hist*n+t];'+s[end:]
old='fbUpd(X,c.pl,t,lo,d,o);'
replace(old,'''if(fastCont){float*loss=inLoss.data()+z*n;
 if(!own)memcpy(loss,inLoss.data()+z0*n,n*sizeof(float));
 updateInLoss(c,t,loss);
}
fbUpd(X,c.pl,t,lo,d,o);''')
(H/'fast_cont2_beam.h').write_text(s)
(H/'fast_cont2_probe.cpp').write_text((H/'fast_cont_probe.cpp').read_text().replace('"fast_cont_beam.h"','"fast_cont2_beam.h"'))
