// prune: Gemini idea 3 diagnostic. Edge (i,j) impossible as consecutive pair if j ->* i, or exists c: i ->* c ->* j,
// or window-incompatible after transitive tightening. Prints % of edges removed and assignment-bound G before/after,
// plus whether our solution uses only feasible edges (sanity).
#include <bits/stdc++.h>
using namespace std;
int n; long long L0,B;
// Hungarian (max) on dense matrix with -inf for forbidden
double hung(const vector<vector<double>>&a){int N=a.size();const double INF=1e18;vector<double>u(N+1),v(N+1);vector<int>p(N+1),way(N+1);
 for(int i=1;i<=N;i++){p[0]=i;int j0=0;vector<double>minv(N+1,INF);vector<char>used(N+1,0);
  do{used[j0]=1;int i0=p[j0],j1=0;double d=INF;for(int j=1;j<=N;j++)if(!used[j]){double cur=-a[i0-1][j-1]-u[i0]-v[j];if(cur<minv[j]){minv[j]=cur;way[j]=j0;}if(minv[j]<d){d=minv[j];j1=j;}}
   for(int j=0;j<=N;j++)if(used[j]){u[p[j]]+=d;v[j]-=d;}else minv[j]-=d;j0=j1;}while(p[j0]!=0);
  do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);}
 double s=0;for(int j=1;j<=N;j++)s+=a[p[j]-1][j-1];return s;}
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"r");fscanf(f,"%d %lld %lld",&n,&L0,&B);vector<double>Q(n);vector<long long>O(n),pi(n),po(n);
 for(int i=0;i<n;i++)fscanf(f,"%lf %lld %lld %lld",&Q[i],&O[i],&pi[i],&po[i]);
 vector<vector<double>>S(n,vector<double>(n)),R(n,vector<double>(n));
 for(auto&r:S)for(auto&x:r)fscanf(f,"%lf",&x);for(auto&r:R)for(auto&x:r)fscanf(f,"%lf",&x);
 int m;fscanf(f,"%d",&m);vector<vector<int>>out(n);for(int e=0;e<m;e++){int u,v;fscanf(f,"%d %d",&u,&v);out[u-1].push_back(v-1);}
 vector<int>lo(n),hi(n);for(int i=0;i<n;i++){fscanf(f,"%d %d",&lo[i],&hi[i]);}fclose(f);
 // transitive closure
 vector<vector<char>>reach(n,vector<char>(n,0));vector<int>indeg(n,0),topo;for(int i=0;i<n;i++)for(int v:out[i])indeg[v]++;
 {queue<int>q;for(int i=0;i<n;i++)if(!indeg[i])q.push(i);while(!q.empty()){int x=q.front();q.pop();topo.push_back(x);for(int v:out[x])if(--indeg[v]==0)q.push(v);}}
 for(int t=n-1;t>=0;t--){int x=topo[t];for(int v:out[x]){reach[x][v]=1;for(int w=0;w<n;w++)if(reach[v][w])reach[x][w]=1;}}
 vector<int>anc(n,0),des(n,0);for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(reach[i][j]){des[i]++;anc[j]++;}
 vector<int>l2(n),h2(n);for(int i=0;i<n;i++){l2[i]=max(lo[i],anc[i]+1);h2[i]=min(hi[i],n-des[i]);}
 for(int it=0;it<n;it++){bool ch=false;for(int x:topo)for(int v:out[x]){if(l2[v]<l2[x]+1){l2[v]=l2[x]+1;ch=true;}}
   for(int t=n-1;t>=0;t--){int x=topo[t];for(int v:out[x])if(h2[x]>h2[v]-1){h2[x]=h2[v]-1;ch=true;}}if(!ch)break;}
 double Qs=0;for(double q:Q)Qs+=q;
 long long tot=0,rmPrec=0,rmWin=0,rmBetween=0,rmRaw=0;
 vector<vector<char>>ok(n,vector<char>(n,1));
 for(int i=0;i<n;i++)for(int j=0;j<n;j++){if(i==j){ok[i][j]=0;continue;}tot++;
  if(reach[j][i]){ok[i][j]=0;rmPrec++;continue;}
  if(reach[i][j]){bool btw=false;for(int c=0;c<n&&!btw;c++)if(reach[i][c]&&reach[c][j])btw=true;if(btw){ok[i][j]=0;rmBetween++;continue;}}
  if(hi[i]<lo[j]-1||lo[i]>hi[j]-1){ok[i][j]=0;rmRaw++;continue;}
  if(h2[i]<l2[j]-1||l2[i]>h2[j]-1){ok[i][j]=0;rmWin++;continue;}}
 // AP bound on G with dummy node (path): maximise sum S over n-1 edges
 auto apG=[&](bool useOk){vector<vector<double>>a(n+1,vector<double>(n+1,-1e9));
  for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i!=j&&(!useOk||ok[i][j]))a[i][j]=S[i][j]-0.002*R[i][j]*(Qs+0.95*100*(n-1));
  for(int i=0;i<n;i++){if(!useOk||l2[i]==1)a[n][i]=0; if(!useOk||h2[i]==n)a[i][n]=0;}
  return hung(a);};
 double g0=apG(false),g1=apG(true);
 // our solution
 double ours=-1;if(argc>2){FILE*g=fopen(argv[2],"r");vector<int>p(n);for(auto&x:p){fscanf(g,"%d",&x);x--;}fclose(g);ours=0;int bad=0;for(int k=0;k+1<n;k++){ours+=S[p[k]][p[k+1]]-0.002*R[p[k]][p[k+1]]*(Qs+0.95*100*(n-1));if(!ok[p[k]][p[k+1]])bad++;}fprintf(stderr,"bad edges used %d\n",bad);}
 printf("n %d m %d  removed: reverse-prec %.1f%%  has-between %.1f%%  rawwin %.1f%% EXTRA-tightened %.1f%%  | AP(S-risk) raw %.1f pruned %.1f ours %.1f | gap raw %.2f%% pruned %.2f%%\n",
  n,m,100.0*rmPrec/tot,100.0*rmBetween/tot,100.0*rmRaw/tot,100.0*rmWin/tot,g0,g1,ours,100*(g0-ours)/ours,100*(g1-ours)/ours);
}
