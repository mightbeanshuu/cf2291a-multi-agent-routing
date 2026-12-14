import sys
src=open(sys.argv[1]).read()
def rep(a,b):
    global src
    assert src.count(a)==1,(src.count(a),a[:80]);src=src.replace(a,b)
rep('static double fbKill=1e9;','static double fbKill=1e9;static int gSPX=-1,gSPF=8,gSPK=16,gSPU=4;')
rep('const int FBDUAL=0;const int FBWMAX=FBWMAX0;','const int FBDUAL=0;const int FBWMAX=getenv("ROUTE_WMX")?atoi(getenv("ROUTE_WMX")):FBWMAX0;')
# succ lists after Wt final (after steer)
rep('const bool useGood=K>0&&D2>D1;',
r'''if(gSPX<0){gSPX=getenv("ROUTE_SPX")?atoi(getenv("ROUTE_SPX")):0;if(getenv("ROUTE_SPF"))gSPF=atoi(getenv("ROUTE_SPF"));if(getenv("ROUTE_SPK"))gSPK=atoi(getenv("ROUTE_SPK"));if(getenv("ROUTE_SPU"))gSPU=atoi(getenv("ROUTE_SPU"));}
const int KL=min(n-1,max(gSPK*3,48));vector<short> sL;vector<int> mk(n,-1),hR(n+1);vector<long long> hO(n+2),hP(n+2);int mkS=0;
const bool useGood=K>0&&D2>D1;''')
rep('bool anyPred=false;',r'''if(gSPX){sL.assign((size_t)n*KL,-1);vector<int> id(n);for(int a=0;a<n;a++){int c=0;for(int b=0;b<n;b++)if(b!=a&&adjacency[(size_t)a*n+b])id[c++]=b;int kk=min(KL,c);const float*w=Wt.data()+(size_t)a*n;
partial_sort(id.begin(),id.begin()+kk,id.begin()+c,[&](int x,int y){return w[x]>w[y];});for(int i=0;i<kk;i++)sL[(size_t)a*KL+i]=(short)id[i];}}
bool anyPred=false;''')
# sparse generation: insert before the generic while(true) loop of unrestricted states
rep('while(true){\nwhile(!bits){if(++w>=WD)break;bits=~s.pl[w];}',
r'''if(gSPX&&last>=0){const int mr=s.minRank;int hc=0;
for(int ww=mr>>6;ww<WD;ww++){uint64_t x=s.pl[ww];if(ww==(mr>>6))x&=~0ULL<<(mr&63);while(x){const int y=(ww<<6)+__builtin_ctzll(x);x&=x-1;if(y>=n)break;hR[hc]=y;hO[hc+1]=hO[hc]+oR[y];hP[hc+1]=hP[hc]+pR[y];hc++;}}
hR[hc]=1<<29;mkS++;
auto add=[&](int t,int hi){if(mk[t]==mkS)return;mk[t]=mkS;
if(lR[t]>k)return;if(anyPred&&hasPred[t]){const uint64_t*pb=predB.data()+(size_t)t*WD;for(int x=0;x<WD;x++)if(pb[x]&~s.pl[x])return;}
if(hi<0){hi=int(lower_bound(hR.begin(),hR.begin()+hc,t)-hR.begin());}
const long long ao=cO2[t]-cO2[mr]-hO[hi],ap=cP2[t]-cP2[mr]-hP[hi],reg=oR[t]*ap-pR[t]*ao;found++;
if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+(inc?Hb-fbHT*(double)(hV[(size_t)t*H1+aPI[t]]+(aLO[t]+auction[t])):0.0);PP[np++]=Pr{reg,pi,(short)t};}};
{int f=0,hi=0,c2=0;for(int t=mr;t<n&&f<gSPF&&c2<D2;t++){while(hR[hi]<t)hi++;if(hR[hi]==t)continue;c2++;const int fo=found;add(t,hi);f+=found>fo;}}
{const short*sl=sL.data()+(size_t)last*KL;int g=0;for(int i=0;i<KL&&g<gSPK;i++){const int t=sl[i];if(t<0)break;if((s.pl[t>>6]>>(t&63))&1)continue;const int fo=found;const bool was=mk[t]==mkS;add(t,-1);g+=(found>fo)||was;}}
{const int e=startJ[min(n,k+gSPU+1)];for(int j=startJ[k];j<e;j++){const int t=rord[j];if(!((s.pl[t>>6]>>(t&63))&1))add(t,-1);}}
fbSC+=1;fbSF+=1;continue;}
while(true){
while(!bits){if(++w>=WD)break;bits=~s.pl[w];}''')
open(sys.argv[2],'w').write(src)
