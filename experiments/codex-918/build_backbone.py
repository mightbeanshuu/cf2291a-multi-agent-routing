from pathlib import Path
r=Path(__file__).resolve().parent
s=(r.parent/'codex-915/beam.cpp').read_text().replace('beam-marginal.h','../codex-915/beam-marginal.h').replace('#include <iostream>','#include <iostream>\n#include <random>')
a=s.index('vector<int>deg(n),top;');s=s[:a]+r'''vector<int>p(n);FILE*f=fopen(getenv("DB_REF"),"r");if(!f)return 3;for(int&i:p){if(fscanf(f,"%d",&i)!=1)return 4;--i;}fclose(f);
auto eval=[&](const vector<int>&a,double*gp=nullptr){long long ctx=L,c=0;double g=0,e=0;for(int k=0;k<n;k++){int x=a[k];c+=pi[x]*ctx+po[x]*o[x];ctx+=o[x];if(k){g+=S[a[k-1]*n+x];e+=R[a[k-1]*n+x];}}if(gp)*gp=g;return c>B?-1e100:log(max(1e-100,Q+g))-double(c)/B-.002*e;};
double G,best=eval(p,&G),initial=best;int attempts=0,accepted=0,dead=0;mt19937 rng(setting("DB_SEED",2291));clock_t start=clock();double limit=setting("DB_SECONDS",2),fraction=setting("DB_FRACTION",.3);int width=setting("DB_WIDTH",500),group=setting("DB_GROUP",1);
auto elapsed=[&](){return double(clock()-start)/CLOCKS_PER_SEC;};
fbHT=.5;fbHB=96;fbHG=.6;fbHM=4;fbAuction=1;
while(elapsed()<limit){auto preds=in,succ=out;auto lo=l,hi=r;vector<char>free(n,0);int need=max(1,int(n*fraction)),ct=0;while(ct<need){int first=rng()%n;for(int j=first;j<min(n,first+group)&&ct<need;j++)if(!free[j]){free[j]=1;ct++;}}
int prev=-1;for(int k=0;k<n;k++)if(!free[k]){int u=p[k];if(prev>=0){preds[u].push_back(prev);succ[prev].push_back(u);}prev=u;}
vector<int>deg(n),top;for(int i=0;i<n;i++){deg[i]=preds[i].size();if(!deg[i])top.push_back(i);}for(size_t t=0;t<top.size();t++)for(int v:succ[top[t]])if(!--deg[v])top.push_back(v);if((int)top.size()!=n)return 6;
for(int u:top)for(int v:succ[u])lo[v]=max(lo[v],lo[u]+1);for(int t=n-1;t>=0;t--)for(int v:succ[top[t]])hi[top[t]]=min(hi[top[t]],hi[v]-1);
FBIn I{n,L,B,Q,o.data(),pi.data(),po.data(),S.data(),R.data(),&preds,lo.data(),hi.data()};fbKill=limit;fbClock=elapsed;auto a=fastBeam(I,width,128,128,0,1,G,[&](){return elapsed()>=limit;});attempts++;
if(a.empty()){dead++;continue;}double score=eval(a);if(score>best+1e-12){p.swap(a);best=score;eval(p,&G);accepted++;}
}
for(int i=0;i<n;i++)cout<<p[i]+1<<(i+1==n?'\n':' ');fprintf(stderr,"{\"seconds\":%.6f,\"attempts\":%d,\"accepted\":%d,\"dead\":%d,\"gain_log\":%.9f}\n",elapsed(),attempts,accepted,dead,best-initial);
}
'''
(r/'backbone.cpp').write_text(s)
d=(r/'pilot_window.py').read_text().replace('c918-window','c918-backbone').replace('codex-918/window','codex-918/backbone')
d=d.replace('for size,width in [(32,512),(64,256),(64,1000),(96,512),(128,256)]:','for size,width in [(.15,300),(.3,300),(.3,1000),(.5,300),(.7,300)]:').replace('DB_SIZE=str(size)','DB_FRACTION=str(size)')
(r/'pilot_backbone.py').write_text(d)
