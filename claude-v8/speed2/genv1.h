typedef double FBv4d __attribute__((vector_size(32)));typedef float FBv4f __attribute__((vector_size(16)));
template<int F> static size_t fbGenV(const uint64_t*__restrict pl,int minRank,const int WD,const long long*__restrict oR,const long long*__restrict pR,const uint64_t*__restrict em,const uint64_t*__restrict fm,const long long*__restrict cO2,const long long*__restrict cP2,const long long*__restrict OP,const int*__restrict pS,const uint8_t*__restrict pW,const uint64_t*__restrict pM,const float*__restrict wrow,const short*__restrict aG,const double base,const double Hb,const double invB,const double ht,const long long room,const int D2,const int pi,float*__restrict PM,uint32_t*__restrict PP,long long*__restrict PR,size_t np,long long*cf){
long long aO=0,aP=0;int cnt=0,found=0,w=minRank>>6;

#define FBEMIT {bool ok=true;if((F&2)&&!(F&8))ok=(fm[t>>6]>>(t&63))&1;if((F&4)&&ok){for(int j=pS[t],e=pS[t+1];j<e;j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}}if(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np++]=(uint32_t)pi<<9|t;}}}

if(F&8){int p=minRank;for(int ww=w;ww<WD;ww++){uint64_t eb=~pl[ww]&em[ww]&fm[ww];if(ww==w)eb&=~0ULL<<(minRank&63);while(eb){const int t=(ww<<6)+__builtin_ctzll(eb);eb&=eb-1;aO+=cO2[t]-cO2[p];aP+=cP2[t]-cP2[p];cnt+=t-p;for(int v=p>>6;v<=(t-1)>>6&&p<t;v++){uint64_t x=pl[v];if(v==(p>>6))x&=~0ULL<<(p&63);if(v==((t-1)>>6)&&(t&63))x&=(1ULL<<(t&63))-1;while(x){const int y=(v<<6)+__builtin_ctzll(x);x&=x-1;aO-=oR[y];aP-=pR[y];cnt--;}}if(cnt>=D2&&found>=FBKMIN)goto done;{const long long reg=oR[t]*aP-pR[t]*aO;FBEMIT}aO+=oR[t];aP+=pR[t];cnt++;p=t+1;}}}else{uint64_t bits=~pl[w]&(~0ULL<<(minRank&63));
{int T[516];long long RG[516];uint8_t OK[516];const int M=D2<512?D2:512;int m=0;
while(m<M){if(!bits){do{if(++w>=WD)break;bits=~pl[w];}while(!bits);if(w>=WD)break;}const int t=(w<<6)+__builtin_ctzll(bits);bits&=bits-1;const long long o=OP[2*t],q=OP[2*t+1],reg=o*aP-q*aO;
bool ok=true;if(F&2)ok=(fm[t>>6]>>(t&63))&1;if((F&4)&&ok){for(int j=pS[t],e=pS[t+1];j<e;j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}}
T[m]=t;RG[m]=reg;OK[m]=ok&(reg<=room);found+=ok;aO+=o;aP+=q;m++;}
cnt=m;if(m){for(int j=m;j<m+3;j++){T[j]=T[0];RG[j]=0;OK[j]=0;}const uint32_t ph=(uint32_t)pi<<9;
for(int i=0;i<m;i+=4){const int*t=T+i;FBv4d wv={(double)wrow[t[0]],(double)wrow[t[1]],(double)wrow[t[2]],(double)wrow[t[3]]};FBv4d rv={(double)RG[i],(double)RG[i+1],(double)RG[i+2],(double)RG[i+3]};FBv4d sc;
if(F&1){FBv4d gv={(double)aG[t[0]],(double)aG[t[1]],(double)aG[t[2]],(double)aG[t[3]]};sc=base+wv-invB*rv+(Hb-ht*gv);}else sc=base+wv-invB*rv+0.0;
const FBv4f fv=__builtin_convertvector(sc,FBv4f);for(int j=0;j<4;j++){PM[np]=fv[j];PR[np]=RG[i+j];PP[np]=ph|t[j];np+=OK[i+j];}}}
if(m<M||(m>=D2&&found>=FBKMIN))goto done;}
while(true){while(!bits){if(++w>=WD)goto done;bits=~pl[w];}const int t=(w<<6)+__builtin_ctzll(bits);bits&=bits-1;const long long o=OP[2*t],q=OP[2*t+1],reg=o*aP-q*aO;FBEMIT aO+=o;aP+=q;cnt++;if(cnt>=D2&&found>=FBKMIN)break;}}
#undef FBEMIT
done:cf[0]+=cnt;cf[1]+=found;return np;}
