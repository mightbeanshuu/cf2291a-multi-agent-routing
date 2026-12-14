from pathlib import Path
HERE=Path(__file__).resolve().parent
s=(HERE/'collision.h').read_text()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
a=s.index('template<class TU> static std::vector<int> fastBeam')
s=s[:a]+(HERE/'collision_cache.h').read_text()+'\n'+s[a:]
rep('struct St{uint64_t pl[8],pq[8];','struct St{CPCache cp;uint64_t pl[8],pq[8];')
rep('fbFull(X,cur[i].pl,cur[i].minRank,xF.data()+z*n,xD.data()+z*2);','fbFull(X,cur[i].pl,cur[i].minRank,xF.data()+z*n,xD.data()+z*2);if(fbCollision>0)cpBuild(X,cur[i].pl,cur[i].cp);')
a=s.index('if(fbCollision>0&&k>=fbCollisionStart*n&&k+1<n){');b=s.index('uniq.clear();',a)
s=s[:a]+'''if(fbCollision>0&&k>=fbCollisionStart*n&&k+1<n){
for(int id:sel){const FBQ q=fbQ(props[id]);const St&p=cur[q.parent];uint64_t pl[8];memcpy(pl,p.pl,sizeof pl);pl[q.t>>6]|=1ULL<<(q.t&63);
int ci=cpRemove(X,pl,q.t,p.cp,0),co=cpRemove(X,pl,q.t,p.cp,1);pm[id]-=fbHT*fbCollision*X.q*(ci+co);
}}
'''+s[b:]
rep('c.pl[t>>6]|=1ULL<<(t&63);','''c.pl[t>>6]|=1ULL<<(t&63);
if(fbCollision>0){for(int side=0;side<2;side++)cpRemove(X,c.pl,t,cur[q.parent].cp,side,&c.cp);
#ifdef COLLISION_AUDIT
CPCache cc;cpBuild(X,c.pl,cc);
for(int side=0;side<2;side++){if(c.cp.penalty[side]!=cc.penalty[side]){fprintf(stderr,"collision total mismatch %d %d\\n",c.cp.penalty[side],cc.penalty[side]);abort();}
for(int x=0;x<n;x++){if(c.cp.maximum[side][x]!=cc.maximum[side][x])abort();if(!placed(c,x)&&(c.cp.first[side][x]!=cc.first[side][x]||c.cp.second[side][x]!=cc.second[side][x]))abort();}}
#endif
}
''')
(HERE/'collision-cache.h').write_text(s)
d=(HERE/'collision-delta.cpp').read_text().replace('collision-delta.h','collision-cache.h')
(HERE/'collision-cache.cpp').write_text(d)
