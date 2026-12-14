from pathlib import Path
HERE=Path(__file__).resolve().parent
s=(HERE/'union.h').read_text()
def replace(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a))
    s=s.replace(a,b)
replace('const bool useH=fbHT>0;', '''vector<vector<int>> unOut(n),unIn(n);
if(!fbArcUnion.empty())for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(fbArcUnion[(size_t)sm[a]*n+sm[b]]){unOut[a].push_back(b);unIn[b].push_back(a);}
const bool useH=fbHT>0;''')
replace('struct St{uint64_t pl[8],pq[8];','struct St{unsigned short di[512],dout[512];int zi,zo,rootX,endX;uint64_t pl[8],pq[8];')
replace('s.cost=Csm;s.last=-1;', '''if(!fbArcUnion.empty())for(int t=0;t<n;t++){s.di[t]=unIn[t].size();s.dout[t]=unOut[t].size();if(!s.di[t]){s.zi++;s.rootX^=t;}if(!s.dout[t]){s.zo++;s.endX^=t;}}
s.cost=Csm;s.last=-1;''')
replace('const bool R=restricted||useF||(!fbArcUnion.empty()&&last>=0);','const bool R=restricted||useF||!fbArcUnion.empty();')
replace('if(!fbArcUnion.empty()&&last>=0){for(int w=0;w<WD;w++)filtered[w]=emitMask[w]&unionMask[(size_t)last*WD+w];emitMask=filtered;}', '''if(!fbArcUnion.empty()){
if(s.zi>1||s.zo>1)continue;
for(int w=0;w<WD;w++)filtered[w]=emitMask[w]&~s.pl[w]&(last>=0?unionMask[(size_t)last*WD+w]:~0ULL);
if(s.zi){for(int w=0;w<WD;w++)filtered[w]&=w==(s.rootX>>6)?1ULL<<(s.rootX&63):0;}
if(s.zo&&k+1<n)filtered[s.endX>>6]&=~(1ULL<<(s.endX&63));
for(int w=0;w<WD;w++){uint64_t bits=filtered[w];while(bits){int t=64*w+__builtin_ctzll(bits);bits&=bits-1;int zi=s.zi-(s.di[t]==0),zo=s.zo-(s.dout[t]==0);
for(int v:unOut[t])if(!placed(s,v)&&s.di[v]==1)zi++;
for(int v:unIn[t])if(!placed(s,v)&&s.dout[v]==1)zo++;
if(zi>1||zo>1)filtered[w]&=~(1ULL<<(t&63));}}
emitMask=filtered;}''')
replace('c.pl[t>>6]|=1ULL<<(t&63);c.pq', '''c.pl[t>>6]|=1ULL<<(t&63);
if(!fbArcUnion.empty()){
if(!c.di[t]){c.zi--;c.rootX^=t;}if(!c.dout[t]){c.zo--;c.endX^=t;}
for(int v:unOut[t])if(!placed(c,v)&&!--c.di[v]){c.zi++;c.rootX^=v;}
for(int v:unIn[t])if(!placed(c,v)&&!--c.dout[v]){c.zo++;c.endX^=v;}
#ifdef DEGREE_AUDIT
int zi=0,zo=0,rx=0,ex=0;for(int v=0;v<n;v++)if(!placed(c,v)){int di=0,dout=0;for(int u:unIn[v])di+=!placed(c,u);for(int u:unOut[v])dout+=!placed(c,u);if(di!=c.di[v]||dout!=c.dout[v])abort();if(!di){zi++;rx^=v;}if(!dout){zo++;ex^=v;}}
if(zi!=c.zi||zo!=c.zo||rx!=c.rootX||ex!=c.endX)abort();
#endif
}
c.pq''')
(HERE/'degree.h').write_text(s)
(HERE/'degree.cpp').write_text((HERE/'union.cpp').read_text().replace('union.h','degree.h'))
p=(HERE/'union_pilot.py').read_text().replace("results/c923-union","results/c923-degree").replace("codex-923/union'","codex-923/degree'")
(HERE/'degree_pilot.py').write_text(p)
