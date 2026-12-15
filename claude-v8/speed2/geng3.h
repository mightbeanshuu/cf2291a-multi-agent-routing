template<int F> static size_t fbGenV(const uint64_t*__restrict pl,int minRank,const int WD,const long long*__restrict oR,const long long*__restrict pR,const uint64_t*__restrict em,const uint64_t*__restrict fm,const long long*__restrict cO2,const long long*__restrict cP2,const long long*__restrict OP,const int*__restrict pS,const uint8_t*__restrict pW,const uint64_t*__restrict pM,const float*__restrict wrow,const short*__restrict aG,const double base,const double Hb,const double invB,const double ht,const long long room,const int D2,const int pi,float*__restrict PM,uint32_t*__restrict PP,long long*__restrict PR,size_t np,long long*cf){
long long aO=0,aP=0;int cnt=0,found=0,w=minRank>>6;

#define FBEMIT {bool ok=true;if((F&2)&&!(F&8))ok=(fm[t>>6]>>(t&63))&1;if((F&4)&&ok){for(int j=pS[t],e=pS[t+1];j<e;j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}}if(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np++]=(uint32_t)pi<<9|t;}}}

if(F&8){int p=minRank;for(int ww=w;ww<WD;ww++){uint64_t eb=~pl[ww]&em[ww]&fm[ww];if(ww==w)eb&=~0ULL<<(minRank&63);while(eb){const int t=(ww<<6)+__builtin_ctzll(eb);eb&=eb-1;aO+=cO2[t]-cO2[p];aP+=cP2[t]-cP2[p];cnt+=t-p;for(int v=p>>6;v<=(t-1)>>6&&p<t;v++){uint64_t x=pl[v];if(v==(p>>6))x&=~0ULL<<(p&63);if(v==((t-1)>>6)&&(t&63))x&=(1ULL<<(t&63))-1;while(x){const int y=(v<<6)+__builtin_ctzll(x);x&=x-1;aO-=oR[y];aP-=pR[y];cnt--;}}if(cnt>=D2&&found>=FBKMIN)goto done;{const long long reg=oR[t]*aP-pR[t]*aO;FBEMIT}aO+=oR[t];aP+=pR[t];cnt++;p=t+1;}}}else{uint64_t bits=~pl[w]&(~0ULL<<(minRank&63));size_t wb=(size_t)w<<6;uint64_t fw=(F&2)?fm[w]:0;const uint32_t ph=(uint32_t)pi<<9;
for(;cnt<D2;){while(!bits){if(++w>=WD)goto done;bits=~pl[w];wb=(size_t)w<<6;if(F&2)fw=fm[w];}const unsigned b=(unsigned)__builtin_ctzll(bits);bits&=bits-1;const size_t t=wb+b;const long long*op=OP+2*t;const long long o=op[0],q=op[1],reg=o*aP-q*aO;
bool ok=true;if(F&2)ok=(fw>>b)&1;if((F&4)&&ok){for(int j=pS[t],e=pS[t+1];j<e;j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}}
if(__builtin_expect(ok,1)){found++;if(__builtin_expect(reg<=room,1)){const int gq=(F&1)?(int)aG[t]:0;PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)gq:0.0);PR[np]=reg;PP[np++]=ph|(uint32_t)t;}}
aO+=o;aP+=q;cnt++;}if(found<FBKMIN)while(true){while(!bits){if(++w>=WD)goto done;bits=~pl[w];wb=(size_t)w<<6;if(F&2)fw=fm[w];}const unsigned b=(unsigned)__builtin_ctzll(bits);bits&=bits-1;const size_t t=wb+b;const long long*op=OP+2*t;const long long o=op[0],q=op[1],reg=o*aP-q*aO;
bool ok=true;if(F&2)ok=(fw>>b)&1;if((F&4)&&ok){for(int j=pS[t],e=pS[t+1];j<e;j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}}
if(__builtin_expect(ok,1)){found++;if(__builtin_expect(reg<=room,1)){const int gq=(F&1)?(int)aG[t]:0;PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)gq:0.0);PR[np]=reg;PP[np++]=ph|(uint32_t)t;}}
aO+=o;aP+=q;cnt++;if(found>=FBKMIN)break;}}
#undef FBEMIT
done:cf[0]+=cnt;cf[1]+=found;return np;}
