from pathlib import Path
HERE=Path(__file__).resolve().parent
s=(HERE/'collision.h').read_text()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('static double fbCollision=0,fbCollisionStart=0;','static double fbCollision=0,fbCollisionStart=0;static int fbCollisionPeriod=1;')
rep('struct St{uint64_t pl[8],pq[8];','struct St{double collision;uint64_t pl[8],pq[8];')
rep('const size_t P=np;totalProps+=P;', '''const size_t P=np;totalProps+=P;
const bool collisionActive=fbCollision>0&&k>=fbCollisionStart*n&&k+1<n;
const bool collisionRefresh=collisionActive&&k%fbCollisionPeriod==0;
const double collisionDecay=(n-k-1.)/(n-k);vector<float> collisionValues;
if(collisionRefresh)collisionValues.resize(P);
else if(collisionActive)for(size_t id=0;id<P;id++)pm[id]-=fbHT*fbCollision*cur[props[id]>>9].collision*collisionDecay;''')
rep('if(fbCollision>0&&k>=fbCollisionStart*n&&k+1<n){','if(collisionRefresh){')
rep('pm[id]-=fbHT*fbCollision*(ci+co);','collisionValues[id]=ci+co;pm[id]-=fbHT*fbCollision*(ci+co);')
rep('c.pl[t>>6]|=1ULL<<(t&63);','c.collision=collisionRefresh?collisionValues[id]:c.collision*collisionDecay;\nc.pl[t>>6]|=1ULL<<(t&63);')
# A fallback is another available option; a nominal top edge below it has no positive exclusivity gap.
rep('float gap=ov[i]-(j<HK?ov[j]:hOF[x]);','float gap=max(0.f,ov[i]-(j<HK?ov[j]:hOF[x]));')
(HERE/'collision-periodic.h').write_text(s)
d=(HERE/'collision.cpp').read_text().replace('collision.h','collision-periodic.h').replace('clock_t start=clock();','fbCollisionPeriod=max(1,(int)setting("DB_PERIOD",1));\nclock_t start=clock();')
d=d.replace('fbHG=.6;','fbHG=setting("DB_HG",.6);').replace('setting("DB_WIDTH",1000),128,128,0,1,','setting("DB_WIDTH",1000),setting("DB_D",128),setting("DB_D",128),0,1,')
(HERE/'collision-periodic.cpp').write_text(d)
