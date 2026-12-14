from pathlib import Path
root=Path(__file__).resolve().parent
s=(root/'baseline.cpp').read_text()
s=s.replace('static double fbAuction=0;', 'static double fbDyn=0;static int fbDynPeriod=8;\nstatic double fbAuction=0;')
marker='const bool useAllow=fbAllow&&!fbAllow->empty();'
insert='''vector<short> dynMid((size_t)n*n);vector<double> dynO(n+1),dynP(n+1);
if(fbDyn>0){for(int a=0;a<n;a++)for(int b=a+1;b<n;b++){int lo=a,hi=b;while(lo+1<hi){int mid=(lo+hi)/2;if((__int128)oR[mid]*(pR[a]+pR[b])<=(__int128)pR[mid]*(oR[a]+oR[b]))lo=mid;else hi=mid;}dynMid[(size_t)a*n+b]=(short)lo;}}
'''
assert s.count(marker)==1;s=s.replace(marker,insert+marker)
marker='if(fbAuction>0&&useH&&hardH&&k%fbAG==0){'
insert='''bool dynRefresh=fbDyn>0&&useH&&hardH&&k%fbDynPeriod==0;
if(dynRefresh){
 fill(dynO.begin(),dynO.end(),0.);fill(dynP.begin(),dynP.end(),0.);int samples=min(4,(int)cur.size());
 for(int si=0;si<samples;si++){const St&st=cur[(size_t)si*cur.size()/samples];for(int x=0;x<n;x++)if(!placed(st,x)){dynO[x+1]+=(double)oR[x]/samples;dynP[x+1]+=(double)pR[x]/samples;}}
 for(int x=0;x<n;x++){dynO[x+1]+=dynO[x];dynP[x+1]+=dynP[x];}
 auto value=[&](int x,int y){int a=min(x,y),b=max(x,y),z=dynMid[(size_t)a*n+b];
 double j=(dynO[z+1]-dynO[a+1])*pR[a]-(dynP[z+1]-dynP[a+1])*oR[a]+(dynP[b]-dynP[z+1])*oR[b]-(dynO[b]-dynO[z+1])*pR[b];
 if(x>y)j+=(double)oR[x]*pR[y]-(double)pR[x]*oR[y];return float(Wt[(size_t)x*n+y]-fbDyn*max(0.,j)/(double)I.B);};
 vector<pair<float,short>> choices;choices.reserve(n);
 for(int x=0;x<n;x++){for(int side=0;side<2;side++){choices.clear();for(int y=0;y<n;y++){int a=side?x:y,b=side?y:x;if(a==b||!adjacency[(size_t)a*n+b]||abs(a-b)>fbHB||lR[a]+1>rR[b]||rR[a]+1<lR[b])continue;choices.emplace_back(value(a,b),(short)y);}
 int count=min(HK,(int)choices.size());partial_sort(choices.begin(),choices.begin()+count,choices.end(),[](auto a,auto b){return a.first>b.first;});
 auto&C=side?origOC:hIC;auto&V=side?origOV:hIV;auto&F=side?hOF:hIF;
 for(int i=0;i<HK;i++){C[(size_t)x*HK+i]=i<count?choices[i].second:-1;V[(size_t)x*HK+i]=i<count?choices[i].first:0;}
 F[x]=count?choices[count-1].first-(choices[0].first-choices[count-1].first)/count:0;
 }}hOC=origOC;hOV=origOV;
}
'''
assert s.count(marker)==1;s=s.replace(marker,insert+'if(fbAuction>0&&useH&&hardH&&(k%fbAG==0||dynRefresh)){')
s=s.replace('if(inc&&(k==0||(fbAuction>0&&k%fbAG==0)))', 'if(inc&&(k==0||dynRefresh||(fbAuction>0&&k%fbAG==0)))')
s=s.replace('if(k==0)buildRev(hIC', 'if(k==0||dynRefresh)buildRev(hIC')
s=s.replace('!(fbAuction>0&&(k+1)%fbAG==0)', '!((fbAuction>0&&(k+1)%fbAG==0)||(fbDyn>0&&(k+1)%fbDynPeriod==0))')
# Standalone header uses the exact modified beam, not the time-limited main.
a=s.index('struct FBIn{');b=s.index('typedef unsigned long long ull;',a)
header='#include <vector>\n#include <algorithm>\n#include <numeric>\n#include <cstdint>\n#include <cmath>\n#include <cstring>\n#include <functional>\n'+s[a:b]
(root/'beam-dynamic.h').write_text(header)
(root/'dynamic-full.cpp').write_text(s)
driver='''#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include "beam-dynamic.h"
using namespace std;
double setting(const char*k,double d){return getenv(k)?atof(getenv(k)):d;}
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);int n;long long L,B;cin>>n>>L>>B;vector<long long>o(n),pi(n),po(n);double Q=0;for(int x=0;x<n;x++){double q;cin>>q>>o[x]>>pi[x]>>po[x];Q+=q;}
vector<double>S(n*n),R(n*n);for(auto&v:S)cin>>v;for(auto&v:R)cin>>v;int m;cin>>m;vector<vector<int>>in(n),out(n);for(int i=0;i<m;i++){int u,v;cin>>u>>v;in[--v].push_back(--u);out[u].push_back(v);}
vector<int>l(n),r(n);for(int i=0;i<n;i++){cin>>l[i]>>r[i];--l[i];--r[i];}
vector<int>deg(n),top;for(int i=0;i<n;i++){deg[i]=in[i].size();if(!deg[i])top.push_back(i);}for(size_t t=0;t<top.size();t++)for(int v:out[top[t]])if(!--deg[v])top.push_back(v);
for(int u:top)for(int v:out[u])l[v]=max(l[v],l[u]+1);for(int t=n-1;t>=0;t--)for(int v:out[top[t]])r[top[t]]=min(r[top[t]],r[v]-1);
FBIn I{n,L,B,Q,o.data(),pi.data(),po.data(),S.data(),R.data(),&in,l.data(),r.data()};
fbHT=.5;fbHB=setting("DB_BAND",96);fbHG=.6;fbHM=4;fbAuction=1;fbDyn=setting("DB_WEIGHT",0);fbDynPeriod=setting("DB_PERIOD",8);fbHK=setting("DB_K",12);
clock_t start=clock();auto p=fastBeam(I,setting("DB_WIDTH",1000),128,128,0,1,.9*100*(n-1),[](){return false;});
fprintf(stderr,"{\\"seconds\\":%.6f}\\n",double(clock()-start)/CLOCKS_PER_SEC);if(p.empty())return 2;for(int i=0;i<n;i++)cout<<p[i]+1<<(i+1==n?'\\n':' ');}
'''
(root/'beam.cpp').write_text(driver)
