s=open('stack/stack.cpp').read()
def sub(a,b,n=1):
 global s
 assert s.count(a)==n,(a,s.count(a))
 s=s.replace(a,b)
sub('double ht=(gK0?8.5:6.);','''auto opt=[](const char *v,double d){return getenv(v)?atof(getenv(v)):d;};
double ht=(gK0?8.5:6.)*opt("TEMP",1);
double bal=opt("BAL",.72),expn=opt("POW",.5),drift=opt("DRIFT",0);
int rounds1=int(opt("NN",4));
vector<float> bo(n,1),bi(n,1),vo(n),vi(n),massk(n);
''')
sub('float wt=.72;\nfor(int it=0;it<3;it++){','''float wt=opt("MW",.78);
for(int it=0;it<rounds1;it++){''')
sub('ld[b][k+1]+=leftD[a][k]*z.w;','ld[b][k+1]+=leftD[a][k]*(z.w*bo[a]);')
sub('rd[a][k]+=rightD[b][k+1]*z.w;', 'rd[a][k]+=rightD[b][k+1]*(z.w*bi[b]);')
sub('auto norm=[&](auto &m,auto &buf){','''double av=0,bv=0;fill(massk.begin(),massk.end(),0.f);
for(int i=0;i<n;i++){
double x=0,y=0,d=0;
for(int k=0;k<n;k++){
x+=rd[i][k]*leftD[i][k]; y+=ld[i][k]*rightD[i][k];
d+=YF[i][k]*rd[i][k]*ld[i][k];
}
vo[i]=x;vi[i]=y;av+=log(x);bv+=log(y);
if(drift)for(int k=0;k<n;k++)massk[k]+=YF[i][k]*rd[i][k]*ld[i][k]/max(1e-30,d);
}
for(int i=0;i<n;i++){
bo[i]=exp(.5*(log(bo[i])+bal*(av/n-log(vo[i]))));
bi[i]=exp(.5*(log(bi[i])+bal*(bv/n-log(vi[i]))));
}
if(drift)for(int k=0;k<n;k++)massk[k]=pow(.1+.9*massk[k],-drift);
if(drift)for(int i=0;i<n;i++){
double z=0;
for(int k=0;k<n;k++)z+=(YF[i][k]*=massk[k]);
for(float &p:YF[i])p/=max(1e-30,z);
}
auto norm=[&](auto &m,auto &buf){''')
sub('for(auto& row:leftD)for(float &p:row)p=sqrt(p);\nfor(auto& row:rightD)for(float &p:row)p=sqrt(p);','''for(auto *m:{&leftD,&rightD})for(auto& row:*m){
double z=0;
for(float &p:row){p=pow(p,expn);z+=p*p;}
double sc=1/sqrt(max(z,1e-24));for(float &p:row)p*=sc;
}
temp*=opt("PREG",.5/expn);''')
open('c21f/sflow.cpp','w').write(s)
