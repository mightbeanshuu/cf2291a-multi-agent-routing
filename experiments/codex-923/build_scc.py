from pathlib import Path
HERE=Path(__file__).resolve().parent
s=(HERE/'degree.h').read_text()
a='if(s.zi>1||s.zo>1)continue;'
b='''if(s.zi>1||s.zo>1)continue;
int index[512]={},low[512],comp[512],stack[512],sp=0,tick=0,nc=0;bool on[512]={};
auto visit=[&](auto&&self,int u)->void{index[u]=low[u]=++tick;stack[sp++]=u;on[u]=true;
for(int v:unOut[u])if(!placed(s,v)){if(!index[v]){self(self,v);low[u]=min(low[u],low[v]);}else if(on[v])low[u]=min(low[u],index[v]);}
if(low[u]==index[u]){int v;do{v=stack[--sp];on[v]=false;comp[v]=nc;}while(v!=u);nc++;}};
for(int u=0;u<n;u++)if(!placed(s,u)&&!index[u])visit(visit,u);
bool bridge[512]={};for(int u=0;u<n;u++)if(!placed(s,u))for(int v:unOut[u])if(!placed(s,v)&&comp[u]==comp[v]+1)bridge[comp[v]]=true;
bool reachable=true;for(int c=0;c+1<nc;c++)if(!bridge[c])reachable=false;if(!reachable)continue;'''
assert s.count(a)==1;s=s.replace(a,b)
a='int t=64*w+__builtin_ctzll(bits);bits&=bits-1;int zi='
b='int t=64*w+__builtin_ctzll(bits);bits&=bits-1;if(comp[t]!=nc-1){filtered[w]&=~(1ULL<<(t&63));continue;}int zi='
assert s.count(a)==1;s=s.replace(a,b)
(HERE/'scc.h').write_text(s)
(HERE/'scc.cpp').write_text((HERE/'degree.cpp').read_text().replace('degree.h','scc.h'))
