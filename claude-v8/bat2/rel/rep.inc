auto rep=[&](const vector<int>&pr)->vector<int>{const double rE=elapsed()+.6;vector<int> np(n),res;vector<char> pl(n,0);for(int v=0;v<n;v++)np[v]=in[v].size();
auto edf=[&](int t)->bool{vector<int> q=np;vector<char> c=pl;for(int s=t;s<n;s++){int a=-1;for(int u=0;u<n;u++)if(!c[u]&&!q[u]&&l[u]<=s&&(a<0||r[u]<r[a]))a=u;if(a<0||r[a]<s)return 0;c[a]=1;for(int v:out[a])q[v]--;}return 1;};
for(int t=0;t<n;t++){if(elapsed()>rE)return {};int pk=-1,f=-1;for(int u:pr)if(!pl[u]&&!np[u]&&l[u]<=t){if(f<0)f=u;if(r[u]==t){pk=u;break;}}
if(pk<0)for(int u:pr)if(!pl[u]&&!np[u]&&l[u]<=t){pl[u]=1;for(int v:out[u])np[v]--;bool ok=edf(t+1);pl[u]=0;for(int v:out[u])np[v]++;if(ok){pk=u;break;}}
if(pk<0)pk=f;if(pk<0)return {};pl[pk]=1;for(int v:out[pk])np[v]--;res.push_back(pk);}return res;};
auto setStart=[&](const vector<int>&c)->bool{if((int)c.size()!=n)return 0;vector<int> ps(n,-1);for(int k=0;k<n;k++){if(ps[c[k]]>=0)return 0;ps[c[k]]=k;}for(int u=0;u<n;u++){if(ps[u]<l[u]||ps[u]>r[u])return 0;for(int v:out[u])if(ps[u]>=ps[v])return 0;}
Eval z=eval(c);if(z.c>B)return 0;best=c;bestE=z;found=true;return 1;};
