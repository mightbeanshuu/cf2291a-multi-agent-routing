# Separate real score, reduced cost, and posterior timing overlap. Replace the proxy as an arc ages.
sub('double val;int hist;', 'double val,discount;int hist;')
before('bool sprint=false;',r'''
double rho=getenv("RHO")?atof(getenv("RHO")):.88;
double arcRefund=getenv("ARC")?atof(getenv("ARC")):.5;
double timeRefund=getenv("CREDIT")?atof(getenv("CREDIT")):.25;
double mature=getenv("MATURE")?atof(getenv("MATURE")):0;
double price=getenv("PRICE")?atof(getenv("PRICE")):0;
vector<float> repay(n*n),grad(n*n);
if(awake){
 for(int a=0;a<n;a++)for(int b=0;b<n;b++){
  int e=a*n+b,ab=sm[a]*n+sm[b];
  double rate=clamp(YA[ab]/(gK0?16.8f:8.f),0.f,3.f);
  double x=W0[e]-Wt[e];
  repay[e]=x*(arcRefund+price*(rate-.65))+timeRefund*min(35.f,YA[ab])*Y6;
 }
 for(int b=0;b<n;b++){
  double val=0;
  for(int k=0;k<n;k++)grad[k*n+b]=val+=DP[sm[b]][k];
 }
}
''')
sub('double Y8=s.val-invB*(double)s.YN-pOff;', 'double Y8=s.val-invB*(double)s.YN-pOff+s.discount*(1-rho);')
sub('if(c.YO>=0)c.val+=Wt[(size_t)c.YO*n+t];', r'''
if(c.YO>=0){
 int e=c.YO*n+t;
 c.val+=Wt[e]+c.discount*(1-rho);
 if(awake)c.discount=rho*c.discount+repay[e]*(1+mature*(grad[k*n+t]-.5));
}''')
