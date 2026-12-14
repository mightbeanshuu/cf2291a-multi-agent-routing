# restricted states (first tight deadline dc<n-1): only agents with rR<=dc and lR<=k can be proposed, so walk those (bitset masks)
# and get the unplaced prefix sums from rank prefix sums minus the placed agents in between; same proposals in the same order
import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('vector<int> rrv(n+1,-1)','vector<uint64_t> EM((size_t)n*WD,0),FM((size_t)n*WD,0);vector<long long> cO2(n+1,0),cP2(n+1,0);for(int t=0;t<n;t++){cO2[t+1]=cO2[t]+oR[t];cP2[t+1]=cP2[t]+pR[t];for(int d=max(0,rR[t]);d<n;d++)EM[(size_t)d*WD+(t>>6)]|=1ULL<<(t&63);for(int d=max(0,lR[t]);d<n;d++)FM[(size_t)d*WD+(t>>6)]|=1ULL<<(t&63);}\nvector<int> rrv(n+1,-1)')
rep('Pr*PP=props.data();double*PM=pm.data();\n','''Pr*PP=props.data();double*PM=pm.data();
if(restricted){const uint64_t*em=EM.data()+(size_t)dc*WD,*fm=FM.data()+(size_t)k*WD;int p=s.minRank;
for(int ww=w;ww<WD;ww++){uint64_t eb=~s.pl[ww]&em[ww]&fm[ww];if(ww==w)eb&=~0ULL<<(s.minRank&63);
while(eb){const int t=(ww<<6)+__builtin_ctzll(eb);eb&=eb-1;
aO+=cO2[t]-cO2[p];aP+=cP2[t]-cP2[p];cnt+=t-p;for(int v=p>>6;v<=(t-1)>>6&&p<t;v++){uint64_t x=s.pl[v];if(v==(p>>6))x&=~0ULL<<(p&63);if(v==((t-1)>>6)&&(t&63))x&=(1ULL<<(t&63))-1;
while(x){const int y=(v<<6)+__builtin_ctzll(x);x&=x-1;aO-=oR[y];aP-=pR[y];cnt--;}}
if(cnt>=D2&&found>=FBKMIN)goto rdone;
{const long long reg=oR[t]*aP-pR[t]*aO;bool ok=true;
if(anyPred&&hasPred[t]){const uint64_t*pb=predB.data()+(size_t)t*WD;for(int x=0;x<WD;x++)if(pb[x]&~s.pl[x]){ok=false;break;}}
if(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+(inc?Hb-fbHT*(double)(hV[(size_t)t*H1+aPI[t]]+(aLO[t]+auction[t])):0.0);PP[np++]=Pr{reg,pi,(short)t};}}}
aO+=oR[t];aP+=pR[t];cnt++;p=t+1;}}
rdone:continue;}
''')
open(sys.argv[2],'w').write(s)
