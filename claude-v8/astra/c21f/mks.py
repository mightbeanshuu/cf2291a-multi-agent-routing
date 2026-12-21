s=open('stack/stack.cpp').read()
a='if(inc&&(k==0||(YU>0&&k%fbAG==0))){buildRev'
assert s.count(a)==1
s=s.replace(a,'''if(inc&&(k==0||(YU>0&&k%fbAG==0))){
if(steer&&n>=180&&gStar<0){
auto opt=[](const char*x,double y){return getenv(x)?atof(getenv(x)):y;};
float tau=Y6*(gK0?11.:6.)*opt("TAU",1),power=opt("SW",1);
int samples=min(16,(int)Y4.size());
vector<float> avail(n);
for(int y=0;y<n;y++){int m=0;for(int j=0;j<samples;j++)m+=!placed(Y4[j*Y4.size()/samples],y);avail[y]=(float)m/samples;}
auto soften=[&](float*vals,short*ids){
double rest=0;
for(int j=HK-1;j>=0;j--){
int t=ids[j];if(t<0)continue;
double w=exp((vals[j]-100*Y6)/tau);
vals[j]+=power*tau*log1p(rest/w);
rest+=w*avail[t];
}
};
for(int i=0;i<n;i++){
copy_n(&hIV[i*HK],HK,&hV[i*H1]);
soften(&hV[i*H1],&hIC[i*HK]);soften(&hOV[i*HK],&hOC[i*HK]);
}
}
buildRev''')
open('c21f/ssoft.cpp','w').write(s)
