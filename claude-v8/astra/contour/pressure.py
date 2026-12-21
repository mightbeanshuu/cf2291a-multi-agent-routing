# Price successors whose remaining posterior mass shrinks when a predecessor is delayed.
before('bool sprint=false;',r'''
float prScale=getenv("PR")?atof(getenv("PR")):.7;
float prEdge=getenv("EDGE")?atof(getenv("EDGE")):0;
vector<float> releaseP(n*n);
if(awake){
for(int b=0;b<n;b++){
float tail=0;int t=rk[b];
for(int j=n-1;j>=0;j--){
tail+=DP[b][j];
if(j<1)break;
float tax=-logf(min(1.f,.02f+.98f*tail));
if(tax>.035f)for(int a:(*I.preds)[b])releaseP[(j-1)*n+rk[a]]+=tax;
}
}
if(prEdge>0){
for(int i=0;i<n;i++)for(int d=0;d<2;d++){
double weights[512]={},tot=.04;
for(int h=0;h<HK;h++){
int t=d?hOC[i*HK+h]:hIC[i*HK+h];if(t<0)break;
float v=d?hOV[i*HK+h]:hIV[i*HK+h];
float v0=d?hOV[i*HK]:hIV[i*HK];
float w=expf((v-v0)/(Y6*(gK0?9:5)));
weights[clamp(rR[t]+(d?-1:1),0,n-1)]+=w;tot+=w;
}
double left=tot;
for(int j=0;j<n;j++){
releaseP[j*n+i]+=prEdge*log(tot/max(.04,left));
left-=weights[j];
}
}
}
}
''')
before('int keys[512],amt=0;', 'if(awake)fill(fee,fee+n,0.f);')
before('const double pOff=Y4[0].val',r'''
if(awake){
amt=0;
for(int i=0;i<n;i++)if(rR[i]>=k&&lR[i]<=k){
float v=releaseP[k*n+i];
if(v>.06f)fee[i]+=Y6*(gK0?12:7)*prScale*min(3.f,v);
if(fee[i]>0)keys[amt++]=i;
}
}
''')
