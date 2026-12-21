# Re-score a wider fringe. The correction is transient and never enters accumulated path value.
before('bool sprint=false;',r'''
float piFactor=getenv("PIW")?atof(getenv("PIW")):.42;
float piS=getenv("PIS")?atof(getenv("PIS")):1;
int piN=getenv("PINEXT")?atoi(getenv("PINEXT")):6;
bool policy=awake&&YU>0&&W>300;
''')
sub('samp.size()*(1.3*We/', 'samp.size()*((policy?1.9:1.3)*We/')
before('const int Wu=min(W,int(1.3*We));', r'''
if(policy&&k&&k+2<n){
for(int id:uniq){
 int t=props[id]&511;
 const auto &s=Y4[props[id]>>9];
 const auto* x=xF.data()+s.hist*n;
 int e=s.YO*n+t;
 float bonus=piS*((gK0?.62f:1.18f)*(Wt[e]-W0[e])-.4f*fee[t]-.08f*X.q*x[t]);
 if(piN){
 float best=hOF[t],next=best,can=-1,adj=-1,raw=-1;
 int seen=0;
 for(int j=0;j<min(piN,HK);j++){
  int a=hOC[t*HK+j];if(a<0)break;
  if(placed(s,a))continue;
  float v=hOV[t*HK+j];if(!seen)best=v;else if(seen==1)next=v;
  seen++;
  if(lR[a]>k+1)continue;
  int h=pS[a];
  for(;h<pS[a+1];h++){
   int w=pW[h];uint64_t bits=pM[h]&~s.pl[w];
   if(w==t>>6)bits&=~(1ULL<<(t&63));
   if(bits)break;
  }
  if(h<pS[a+1])continue;
  can=max(can,v);
  float u=Wt[t*n+a];adj=max(adj,float(u-.5*X.q*x[a]));raw=max(raw,u);
 }
 if(seen<2)next=best;
 float low=-25*Y6;
 bonus+=(gK0?-.11f:-.16f)*best+(gK0?.33f:.48f)*(best-next)+.68f*max(low,can-best)+(gK0?.61f:.80f)*max(low,adj-.5f*best)-.14f*max(low,raw-best);
 }
 pm[id]+=piFactor*bonus;
}
}
''')
