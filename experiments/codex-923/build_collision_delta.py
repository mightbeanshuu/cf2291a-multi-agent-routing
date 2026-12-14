from pathlib import Path
HERE=Path(__file__).resolve().parent
s=(HERE/'collision.h').read_text()
a=s.index('template<class TU> static std::vector<int> fastBeam')
s=s[:a]+(HERE/'collision_delta.h').read_text()+'\n'+s[a:]
a=s.index('if(fbCollision>0&&k>=fbCollisionStart*n&&k+1<n){')
b=s.index('uniq.clear();',a)
s=s[:a]+'''if(fbCollision>0&&k>=fbCollisionStart*n&&k+1<n){
CollisionSide ic(n,HK,H1,hIC.data(),hV.data(),hIF.data(),rIs.data(),rIx.data(),rIi.data());
CollisionSide oc(n,HK,HK,hOC.data(),hOV.data(),hOF.data(),rOs.data(),rOx.data(),rOi.data());
sort(sel.begin(),sel.end(),[&](int a,int b){int pa=props[a]>>9,pb=props[b]>>9;return pa!=pb?pa<pb:a<b;});
int lastParent=-1;
for(int id:sel){const FBQ q=fbQ(props[id]);if(q.parent!=lastParent){lastParent=q.parent;ic.prepare(cur[q.parent].pl);oc.prepare(cur[q.parent].pl);}
uint64_t pl[8];memcpy(pl,cur[q.parent].pl,sizeof pl);pl[q.t>>6]|=1ULL<<(q.t&63);
double cp=ic.remove(pl,q.t)+oc.remove(pl,q.t);pm[id]-=fbHT*fbCollision*cp;
}}
'''+s[b:]
(HERE/'collision-delta.h').write_text(s)
d=(HERE/'collision-periodic.cpp').read_text().replace('collision-periodic.h','collision-delta.h').replace('fbCollisionPeriod=max(1,(int)setting("DB_PERIOD",1));','')
(HERE/'collision-delta.cpp').write_text(d)
