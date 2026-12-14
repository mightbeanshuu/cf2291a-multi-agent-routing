import sys
L=open(sys.argv[1]).read().split('\n')
BR=int(sys.argv[3]) if len(sys.argv)>3 else 1
assert L[339].startswith('props.clear();pm.clear();') and L[377]=='}' and L[378].startswith('const size_t P=props.size()')
new=r'''size_t np=0;
for(int pi=0;pi<(int)cur.size();pi++){
const St&s=cur[pi];const int last=s.last,dc=s.dcrit;long long aO=0,aP=0;int cnt=0,found=0;
const float*wrow=last>=0?Wt.data()+(size_t)last*n:Z.data();const uint64_t*grow=(useGood&&last>=0)?good.data()+(size_t)last*WD:nullptr;
const bool restricted=dc<n-1;const double base=s.val-invB*(double)s.cost;const long long room=I.B-s.cost;
double Hb=0;const uint8_t*aPI=nullptr;const float*aLO=nullptr;
if(inc){aPI=xB.data()+(size_t)pi*AB;aLO=xF.data()+(size_t)pi*n;Hb=fbHT*(xD[(size_t)pi*2]+xD[(size_t)pi*2+1]);}
int w=s.minRank>>6;if(w>=WD)continue;uint64_t bits=~s.pl[w]&(~0ULL<<(s.minRank&63));
if(np+n>props.size()){props.resize(2*(np+n));pm.resize(2*(np+n));}Pr*PP=props.data();double*PM=pm.data();
while(true){
while(!bits){if(++w>=WD)break;bits=~s.pl[w];}
if(w>=WD)break;
const int t=(w<<6)+__builtin_ctzll(bits);bits&=bits-1;
const long long reg=oR[t]*aP-pR[t]*aO;
bool ok=(cnt<D1||found<FBKMIN||(grow&&((grow[t>>6]>>(t&63))&1))||restricted)&(lR[t]<=k)&(rR[t]<=dc);
if(ok&&anyPred&&hasPred[t]){const uint64_t*pb=predB.data()+(size_t)t*WD;for(int x=0;x<WD;x++)if(pb[x]&~s.pl[x]){ok=false;break;}}
'''
if BR:
  new+=r'''found+=ok;PM[np]=base+(double)wrow[t]-invB*(double)reg+(inc?Hb-fbHT*(double)(hV[(size_t)t*H1+aPI[t]]+(aLO[t]+auction[t])):0.0);PP[np]=Pr{reg,pi,(short)t};np+=ok&(reg<=room);
'''
else:
  new+=r'''if(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+(inc?Hb-fbHT*(double)(hV[(size_t)t*H1+aPI[t]]+(aLO[t]+auction[t])):0.0);PP[np++]=Pr{reg,pi,(short)t};}}
'''
new+=r'''aO+=oR[t];aP+=pR[t];cnt++;if(cnt>=D2&&found>=FBKMIN)break;}
}
const size_t P=np;totalProps+=P;'''
L=L[:339]+[new]+L[379:]
s='\n'.join(L)
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('props.reserve((size_t)W*min(n,D2+8));pm.reserve((size_t)W*min(n,D2+8));','props.resize((size_t)W*min(n,D2+8));pm.resize((size_t)W*min(n,D2+8));vector<float> Z(n,0.f);')
rep('for(size_t i=0;i<P;i++)if(pm[i]>=thr)sel.push_back((int)i);','{sel.resize(P);size_t m=0;for(size_t i=0;i<P;i++){sel[m]=(int)i;m+=pm[i]>=thr;}sel.resize(m);}')
# lookahead table with the floor value appended: hV[x*H1+i] = hIV[x*HK+i] (i<HK), hV[x*H1+HK] = hIF[x]
rep('const bool useAllow=fbAllow','const int H1=HK+1;vector<float> hV;if(useH){hV.resize((size_t)n*H1);for(int x=0;x<n;x++){for(int i=0;i<HK;i++)hV[(size_t)x*H1+i]=hIV[(size_t)x*HK+i];hV[(size_t)x*H1+HK]=hIF[x];}}\nconst bool useAllow=fbAllow')
open(sys.argv[2],'w').write(s)
