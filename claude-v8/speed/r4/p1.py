# p1.py IN OUT : candidate generation as standalone kernels (no globals/closures in the hot loop)
import sys
s=open(sys.argv[1]).read()
def rep(a,b,c=1):
    global s
    assert s.count(a)==c,(a[:60],s.count(a));s=s.replace(a,b)
KER=r'''struct FBPr{long long reg;int parent;short t;};
template<int F> static size_t fbGen(const uint64_t*__restrict pl,int minRank,const int WD,const long long*__restrict oR,const long long*__restrict pR,const uint64_t*__restrict em,const uint64_t*__restrict fm,const long long*__restrict cO2,const long long*__restrict cP2,const uint64_t*__restrict predB,const char*__restrict hasPred,const float*__restrict wrow,const float*__restrict hV,const int H1,const uint8_t*__restrict aPI,const float*__restrict aLO,const float*__restrict auc,const double base,const double Hb,const double invB,const double ht,const long long room,const int D2,const int pi,double*__restrict PM,FBPr*__restrict PP,size_t np,long long*cf){
long long aO=0,aP=0;int cnt=0,found=0,w=minRank>>6;
#define FBEMIT {bool ok=true;if((F&2)&&!(F&8))ok=(fm[t>>6]>>(t&63))&1;if((F&4)&&ok&&hasPred[t]){const uint64_t*pb=predB+(size_t)t*WD;for(int x=0;x<WD;x++)if(pb[x]&~pl[x]){ok=false;break;}}\
if(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)(hV[(size_t)t*H1+aPI[t]]+(aLO[t]+auc[t])):0.0);PP[np++]=FBPr{reg,pi,(short)t};}}}
if(F&8){int p=minRank;for(int ww=w;ww<WD;ww++){uint64_t eb=~pl[ww]&em[ww]&fm[ww];if(ww==w)eb&=~0ULL<<(minRank&63);
while(eb){const int t=(ww<<6)+__builtin_ctzll(eb);eb&=eb-1;
aO+=cO2[t]-cO2[p];aP+=cP2[t]-cP2[p];cnt+=t-p;for(int v=p>>6;v<=(t-1)>>6&&p<t;v++){uint64_t x=pl[v];if(v==(p>>6))x&=~0ULL<<(p&63);if(v==((t-1)>>6)&&(t&63))x&=(1ULL<<(t&63))-1;
while(x){const int y=(v<<6)+__builtin_ctzll(x);x&=x-1;aO-=oR[y];aP-=pR[y];cnt--;}}
if(cnt>=D2&&found>=FBKMIN)goto done;
{const long long reg=oR[t]*aP-pR[t]*aO;FBEMIT}
aO+=oR[t];aP+=pR[t];cnt++;p=t+1;}}}
else{uint64_t bits=~pl[w]&(~0ULL<<(minRank&63));
while(true){while(!bits){if(++w>=WD)goto done;bits=~pl[w];}
const int t=(w<<6)+__builtin_ctzll(bits);bits&=bits-1;const long long o=oR[t],q=pR[t],reg=o*aP-q*aO;
FBEMIT
aO+=o;aP+=q;cnt++;if(cnt>=D2&&found>=FBKMIN)break;}}
#undef FBEMIT
done:cf[0]+=cnt;cf[1]+=found;return np;}
'''
rep('template<class TU> static std::vector<int> fastBeam(',KER+'template<class TU> static std::vector<int> fastBeam(')
rep('struct Pr{long long reg;int parent;short t;};vector<Pr> props;','typedef FBPr Pr;vector<Pr> props;')
# new per-parent loop
a=s.index('if(np+n>props.size()){props.resize(2*(np+n));pm.resize(2*(np+n));}Pr*PP=props.data();double*PM=pm.data();')
b=s.index('fbSC+=cnt;fbSF+=found;\n}\nconst size_t P=np;')
new=r'''if(np+n>props.size()){props.resize(2*(np+n));pm.resize(2*(np+n));}
{const bool R=restricted||useF;const int F=(inc?1:0)|(R?8:(maxL>k?2:0))|(anyPred?4:0);long long cf[2]={0,0};
np=gTab[F](s.pl,s.minRank,WD,oR.data(),pR.data(),R?EM.data()+(size_t)(restricted?dc:n-1)*WD:nullptr,FM.data()+(size_t)k*WD,cO2.data(),cP2.data(),predB.data(),hasPred.data(),wrow,hV.data(),H1,aPI,aLO,auction.data(),base,Hb,invB,fbHT,room,D2,pi,pm.data(),props.data(),np,cf);
if(!restricted){fbSC+=cf[0];fbSF+=cf[1];}}
'''
s=s[:a]+new+s[b+len('fbSC+=cnt;fbSF+=found;\n'):]
# table + maxL; guard: kernel assumes D1>=D2 and !useGood (first factor of ok always true)
rep('size_t np=0;const bool useF=','typedef size_t(*GF)(const uint64_t*,int,int,const long long*,const long long*,const uint64_t*,const uint64_t*,const long long*,const long long*,const uint64_t*,const char*,const float*,const float*,int,const uint8_t*,const float*,const float*,double,double,double,double,long long,int,int,double*,FBPr*,size_t,long long*);\n'
 'static const GF gTab[16]={fbGen<0>,fbGen<1>,fbGen<2>,fbGen<3>,fbGen<4>,fbGen<5>,fbGen<6>,fbGen<7>,fbGen<8>,fbGen<9>,fbGen<10>,fbGen<11>,fbGen<12>,fbGen<13>,fbGen<14>,fbGen<15>};\n'
 'size_t np=0;const bool useF=')
rep('int maxW=0;for(int t=0;t<n;t++)','int maxL=0;for(int t=0;t<n;t++)maxL=max(maxL,lR[t]);int maxW=0;for(int t=0;t<n;t++)')
rep('const bool useGood=K>0&&D2>D1;','if(D1<D2||K>0)return {};const bool useGood=false;')
open(sys.argv[2],'w').write(s)
