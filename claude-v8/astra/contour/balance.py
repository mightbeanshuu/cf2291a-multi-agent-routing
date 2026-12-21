# Use the posterior occupancy error at this depth to reward taking an underrepresented next agent.
# Keep recent, decaying increments separately from the true gain.
sub('double val;int hist;', 'double val,drift;int hist;')
before('bool sprint=false;',r'''
float lagWeight=getenv("LAGW")?atof(getenv("LAGW")):5;
float memory=getenv("MEM")?atof(getenv("MEM")):.84;
float ew=getenv("EW")?atof(getenv("EW")):.8;
vector<float> cdf(n),integral(n),incentive(n);
''')
before('int keys[512],amt=0;', 'if(awake)fill(fee,fee+n,0.f);')
before('const double pOff=Y4[0].val',r'''
float debt[512];
for(int j=0;j<amt;j++)debt[j]=fee[keys[j]];
if(awake){
for(int i=0;i<n;i++){
int a=sm[i];
cdf[i]+=DP[a][k];
if((k&3)==0&&lR[i]<=k+3&&rR[i]>=k){
int used=0;
for(int h=0;h<16;h++)used+=placed(Y4[h*Y4.size()/16],i);
float error=cdf[i]-used/16.f;
integral[i]=ew*integral[i]+(1-ew)*error;
incentive[i]=lagWeight*Y6*(gK0?1.8:1)*(.45f*error+.55f*integral[i]);
}
fee[i]+=incentive[i];
}
}
''')
sub('Y8-=fee[keys[j]];', 'Y8-=debt[j];Y8+=s.drift*memory;')
sub('c.YN+=pr[id];','c.YN+=pr[id];c.drift=c.drift*memory+incentive[t];')
