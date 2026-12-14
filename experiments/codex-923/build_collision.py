from pathlib import Path
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[1]
s=(ROOT/'claude-v8/compact/c5.cpp').read_text();s=s[:s.index('typedef unsigned long long ull;')]
a='static double fbAuction=0;';assert s.count(a)==1
s=s.replace(a,'static double fbCollision=0,fbCollisionStart=0;\n'+a)
a='uniq.clear();';assert s.count(a)==1
s=s.replace(a,'''if(fbCollision>0&&k>=fbCollisionStart*n&&k+1<n){
auto nxU=[&](const uint64_t*pl,const short*c,int i){while(i<HK&&c[i]>=0){int v=c[i];if(!((pl[v>>6]>>(v&63))&1))return i;i++;}return HK;};
for(int id:sel){const FBQ q=fbQ(props[id]);uint64_t pl[8];memcpy(pl,cur[q.parent].pl,sizeof pl);pl[q.t>>6]|=1ULL<<(q.t&63);
float sumsI[512]={},maxI[512]={},sumsO[512]={},maxO[512]={};double ci=0,co=0;
for(int w=0;w<WD;w++){uint64_t bits=~pl[w];while(bits){int x=64*w+__builtin_ctzll(bits);bits&=bits-1;
const short*ic=hIC.data()+(size_t)x*HK;const float*iv=hV.data()+(size_t)x*H1;
int i=nxU(pl,ic,0);if(i<HK){int j=nxU(pl,ic,i+1),v=ic[i];float gap=iv[i]-iv[j];sumsI[v]+=gap;maxI[v]=max(maxI[v],gap);}
const short*oc=hOC.data()+(size_t)x*HK;const float*ov=hOV.data()+(size_t)x*HK;
i=nxU(pl,oc,0);if(i<HK){int j=nxU(pl,oc,i+1),v=oc[i];float gap=ov[i]-(j<HK?ov[j]:hOF[x]);sumsO[v]+=gap;maxO[v]=max(maxO[v],gap);}
}}
for(int x=0;x<n;x++){ci+=sumsI[x]-maxI[x];co+=sumsO[x]-maxO[x];}
pm[id]-=fbHT*fbCollision*(ci+co);
}}
uniq.clear();''')
(HERE/'collision.h').write_text(s)
d=(HERE/'union.cpp').read_text().replace('union.h','collision.h')
a=d.index('if(const char*list=getenv("DB_PARENTS"))');b=d.index('clock_t start=clock();',a)
d=d[:a]+'fbCollision=setting("DB_WEIGHT",0);fbCollisionStart=setting("DB_START",0);\n'+d[b:]
(HERE/'collision.cpp').write_text(d)
