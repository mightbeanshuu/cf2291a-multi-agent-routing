typedef double FBv4d __attribute__((vector_size(32)));typedef float FBv4f __attribute__((vector_size(16)));typedef long long FBv4l __attribute__((vector_size(32)));typedef int FBv4i __attribute__((vector_size(16)));typedef short FBv4s __attribute__((vector_size(8)));
static const double*gOD,*gPD;static bool gVX;static long long gRC[4];static struct GRC{~GRC(){fprintf(stderr,"RUNS runs %lld blk4 %lld full4 %lld tail %lld\n",gRC[0],gRC[1],gRC[2],gRC[3]);}}gRCp;
template<int F> static size_t fbGenV(const uint64_t*__restrict pl,int minRank,const int WD,const long long*__restrict oR,const long long*__restrict pR,const uint64_t*__restrict em,const uint64_t*__restrict fm,const long long*__restrict cO2,const long long*__restrict cP2,const long long*__restrict OP,const int*__restrict pS,const uint8_t*__restrict pW,const uint64_t*__restrict pM,const float*__restrict wrow,const short*__restrict aG,const double base,const double Hb,const double invB,const double ht,const long long room,const int D2,const int pi,float*__restrict PM,uint32_t*__restrict PP,long long*__restrict PR,size_t np,long long*cf){
long long aO=0,aP=0;int cnt=0,found=0,w=minRank>>6;

#define FBEMIT {bool ok=true;if((F&2)&&!(F&8))ok=(fm[t>>6]>>(t&63))&1;if((F&4)&&ok){for(int j=pS[t],e=pS[t+1];j<e;j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}}if(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np++]=(uint32_t)pi<<9|t;}}}

if(F&8){int p=minRank;for(int ww=w;ww<WD;ww++){uint64_t eb=~pl[ww]&em[ww]&fm[ww];if(ww==w)eb&=~0ULL<<(minRank&63);while(eb){const int t=(ww<<6)+__builtin_ctzll(eb);eb&=eb-1;aO+=cO2[t]-cO2[p];aP+=cP2[t]-cP2[p];cnt+=t-p;for(int v=p>>6;v<=(t-1)>>6&&p<t;v++){uint64_t x=pl[v];if(v==(p>>6))x&=~0ULL<<(p&63);if(v==((t-1)>>6)&&(t&63))x&=(1ULL<<(t&63))-1;while(x){const int y=(v<<6)+__builtin_ctzll(x);x&=x-1;aO-=oR[y];aP-=pR[y];cnt--;}}if(cnt>=D2&&found>=FBKMIN)goto done;{const long long reg=oR[t]*aP-pR[t]*aO;FBEMIT}aO+=oR[t];aP+=pR[t];cnt++;p=t+1;}}}else{uint64_t bits=~pl[w]&(~0ULL<<(minRank&63));
if(gVX){double aOd=0,aPd=0;const double rm=(double)room;const uint32_t ph=(uint32_t)pi<<9;
while(cnt<D2){while(!bits){if(++w>=WD){aO=(long long)aOd;aP=(long long)aPd;goto done;}bits=~pl[w];}
const int s=__builtin_ctzll(bits);const uint64_t iv=~(bits>>s);int L=iv?__builtin_ctzll(iv):64-s;if(L>D2-cnt)L=D2-cnt;
gRC[0]++;const uint64_t fw=(F&2)?fm[w]>>s:~0ULL;int t=(w<<6)+s;const int te=t+L;int bi=0;
for(;t+4<=te;t+=4,bi+=4){FBv4d o,q;memcpy(&o,gOD+t,32);memcpy(&q,gPD+t,32);
const double o1=o[0],o2=o1+o[1],o3=o2+o[2],q1=q[0],q2=q1+q[1],q3=q2+q[2];
const FBv4d ao={aOd,aOd+o1,aOd+o2,aOd+o3},ap={aPd,aPd+q1,aPd+q2,aPd+q3};aOd+=o3+o[3];aPd+=q3+q[3];
const FBv4d rg=o*ap-q*ao;FBv4f wf;memcpy(&wf,wrow+t,16);const FBv4d wv=__builtin_convertvector(wf,FBv4d);FBv4d sc;
if(F&1){FBv4s gs;memcpy(&gs,aG+t,8);const FBv4d gv=__builtin_convertvector(gs,FBv4d);sc=base+wv-invB*rg+(Hb-ht*gv);}else sc=base+wv-invB*rg+0.0;
unsigned okm=(F&2)?(unsigned)(fw>>bi)&15u:15u;
if(F&4){for(int j=0;j<4;j++)if((okm>>j)&1){const int tt=t+j;for(int a=pS[tt],e=pS[tt+1];a<e;a++)if(pM[a]&~pl[pW[a]]){okm&=~(1u<<j);break;}}}
found+=__builtin_popcount(okm);const FBv4f fv=__builtin_convertvector(sc,FBv4f);const FBv4l rl=__builtin_convertvector(rg,FBv4l);
const unsigned em2=okm&(unsigned)((rg[0]<=rm)|(rg[1]<=rm)<<1|(rg[2]<=rm)<<2|(rg[3]<=rm)<<3);
gRC[1]++;if(em2==15u){gRC[2]++;memcpy(PM+np,&fv,16);memcpy(PR+np,&rl,32);const FBv4i tv={(int)(ph|t),(int)(ph|(t+1)),(int)(ph|(t+2)),(int)(ph|(t+3))};memcpy(PP+np,&tv,16);np+=4;}
else for(int j=0;j<4;j++){PM[np]=fv[j];PR[np]=rl[j];PP[np]=ph|(t+j);np+=(em2>>j)&1;}}
for(;t<te;t++,bi++){gRC[3]++;const long long o=OP[2*t],q=OP[2*t+1],reg=o*(long long)aPd-q*(long long)aOd;bool ok=true;if(F&2)ok=(fw>>bi)&1;if((F&4)&&ok){for(int j=pS[t],e=pS[t+1];j<e;j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}}
if(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np++]=ph|t;}}aOd+=(double)o;aPd+=(double)q;}
bits&=~((L>=64?~0ULL:((1ULL<<L)-1))<<s);cnt+=L;}
aO=(long long)aOd;aP=(long long)aPd;if(found>=FBKMIN)goto done;}
while(true){while(!bits){if(++w>=WD)goto done;bits=~pl[w];}const int t=(w<<6)+__builtin_ctzll(bits);bits&=bits-1;const long long o=OP[2*t],q=OP[2*t+1],reg=o*aP-q*aO;FBEMIT aO+=o;aP+=q;cnt++;if(cnt>=D2&&found>=FBKMIN)break;}}
#undef FBEMIT
done:cf[0]+=cnt;cf[1]+=found;return np;}
