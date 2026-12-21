# Estimate candidate regret by integrating over the current beam, then compute exact cost on commitment.
# Build each endpoint's connector list once per depth. Include the first unresolved deadlines.
before('bool sprint=false;',r'''
int mode=getenv("MODE")?atoi(getenv("MODE")):0;
bool fast=awake&&LAM<2&&(mode==0||(mode==1)==bool(gK0));
int breadth=getenv("BREADTH")?atoi(getenv("BREADTH")):12;
int tail=getenv("TAIL")?atoi(getenv("TAIL")):4;
vector<unsigned long long> op(n),total(n+1);
for(int t=0;t<n;t++){op[t]=(uint64_t(pR[t])<<32)+oR[t];total[t+1]=total[t]+op[t];}
vector<int> mark(n,-1);
vector<unsigned short> picks(n*(breadth+1));vector<float> ad(n),rough(n);
''')
before('const double pOff=Y4[0].val',r'''
int possible[512],countP=0;
bool ff=fast&&k&&n-k>20;
if(ff){
double opP=0,opO=0,rem=0;
for(int t=0;t<n&&rem<D2+10;t++){
int cnt=0,ready=0;double adj=0;
for(int j=0;j<8;j++){
const St &v=Y4[j*Y4.size()/8];
if(!placed(v,t)){
cnt++;
adj+=xF[v.hist*n+t];
int h=pS[t];while(h<pS[t+1]&&!(pM[h]&~v.pl[pW[h]]))h++;
ready+=h==pS[t+1];
}
}
ad[t]=fee[t]-invB*(oR[t]*opP-pR[t]*opO);
if(lR[t]<=k&&rR[t]>=k){
possible[countP++]=t;
rough[t]=ad[t]-Yx*X.q*(cnt?adj/cnt:xg[t])-(!ready?Y6*10:0);
}
opP+=pR[t]*(cnt*.125);opO+=oR[t]*(cnt*.125);rem+=cnt*.125;
}
}
''')
before('np=(hy?gTH[F]:gTab[F])',r'''
if(ff&&!restricted&&YO>=0){
unsigned short* pool=&picks[YO*(breadth+1)];
if(mark[YO]!=k){
mark[YO]=k;
int len=0;float best[513];float last=-1e10;
for(int z=0;z<countP;z++){
int t=possible[z];
float v=wrow[t]+rough[t]+(rR[t]<k+tail?Y6*45:0);
if(v<=last)continue;
int i=len<breadth?len++:breadth-1;
while(i&&best[i-1]<v){best[i]=best[i-1];pool[i]=pool[i-1];--i;}
best[i]=v;pool[i]=t;
if(len==breadth)last=best[len-1];
}
pool[len]=512;
}
size_t n0=np;float offset=Y8+Hb,fac=Yx*X.q;
for(int z=0;pool[z]<512;z++){
int t=pool[z];if(placed(s,t))continue;
int p=pS[t];while(p<pS[t+1]&&!(pM[p]&~s.pl[pW[p]]))p++;
if(p==pS[t+1]){pm[np]=offset+wrow[t]+ad[t]-fac*aLO[t];props[np++]=(pi<<9)|t;}
}
if(np>n0)continue;
}
''')
sub('c.YN+=pr[id];',r'''
if(ff){
int a=c.YK;
uint64_t rem=total[t]-total[a];
for(int w=a>>6;w<=t>>6;w++){
uint64_t mask=c.pl[w];
if(w==a>>6)mask&=~0ULL<<(a&63);
if(w==t>>6)mask&=(1ULL<<(t&63))-1;
while(mask){rem-=op[w*64+__builtin_ctzll(mask)];mask&=mask-1;}
}
c.YN+=oR[t]*(long long)(rem>>32)-pR[t]*(unsigned)rem;
if(c.YN>I.B){Y5.pop_back();if(own)fr.push_back(Y4[q.YP].hist);continue;}
}else c.YN+=pr[id];''')
