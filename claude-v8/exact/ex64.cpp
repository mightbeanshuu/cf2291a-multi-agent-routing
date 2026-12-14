// ex.cpp: exact solver for n<=30 (level-wise DP over (mask,last) with Pareto (cost,value) lists; objective linearised at alpha, alpha scanned).
// usage: ex < instance  [env EX_K = alpha steps]. Prints best true score and order to stdout (order only), score to stderr.
#include <bits/stdc++.h>
using namespace std;
int n;long long L,B;vector<double>q;vector<long long>o,pin,pout;vector<vector<double>>S,R;vector<int>lo,hi;vector<unsigned long long>pred;
struct KEY{unsigned long long m;int l;bool operator==(const KEY&o)const{return m==o.m&&l==o.l;}};struct KH{size_t operator()(const KEY&k)const{unsigned long long z=k.m*0x9E3779B97F4A7C15ULL^(unsigned long long)k.l*0xC2B2AE3D27D4EB4FULL;z^=z>>31;return z;}};
struct E{long long c;double v,g,e;int pl,pk;};// pk: parent key index in previous level, pl: parent entry index
int main(){
  scanf("%d %lld %lld",&n,&L,&B);q.resize(n);o.resize(n);pin.resize(n);pout.resize(n);double Q=0;
  for(int i=0;i<n;i++){scanf("%lf %lld %lld %lld",&q[i],&o[i],&pin[i],&pout[i]);Q+=q[i];}
  S.assign(n,vector<double>(n));R=S;for(auto&r:S)for(auto&x:r)scanf("%lf",&x);for(auto&r:R)for(auto&x:r)scanf("%lf",&x);
  int m;scanf("%d",&m);pred.assign(n,0);for(int k=0;k<m;k++){int u,v;scanf("%d %d",&u,&v);pred[v-1]|=1ull<<(u-1);}
  lo.resize(n);hi.resize(n);for(int i=0;i<n;i++){scanf("%d %d",&lo[i],&hi[i]);lo[i]--;hi[i]--;}
  double U=Q+100.0*(n-1);int K=getenv("EX_K")?atoi(getenv("EX_K")):24;
  double bestSc=-1;vector<int>bestOrd;
  for(int ai=0;ai<K;ai++){
    double G0=(0.30+0.70*ai/(K-1.0))*100*(n-1);double al=1/(Q+G0);
    // level DP
    vector<unordered_map<KEY,int,KH>> idx(n+1);vector<vector<vector<E>>> lv(n+1);vector<vector<KEY>> keys(n+1);
    for(int a=0;a<n;a++){if(lo[a]>0||hi[a]<0||pred[a])continue;long long c=pin[a]*L+pout[a]*o[a];if(c>B)continue;KEY key{1ull<<a,a};idx[1][key]=keys[1].size();keys[1].push_back(key);lv[1].push_back({{c,-(double)c/B,0,0,-1,-1}});}
    for(int k=1;k<n;k++){
      for(size_t s=0;s<keys[k].size();s++){KEY key=keys[k][s];unsigned long long mask=key.m;int last=key.l;long long Osum=0;for(int i=0;i<n;i++)if(mask>>i&1)Osum+=o[i];
        for(int a=0;a<n;a++){if(mask>>a&1)continue;if(lo[a]>k||hi[a]<k)continue;if((pred[a]&mask)!=pred[a])continue;
          // feasibility: every unplaced agent b must still fit (hi[b]>=k)
          unsigned long long nm=mask|1ull<<a;bool ok=true;for(int b=0;b<n&&ok;b++)if(!(nm>>b&1)&&hi[b]<k+1)ok=false;if(!ok)continue;
          long long dc=pin[a]*(L+Osum)+pout[a]*o[a];KEY nk{nm,a};
          auto it=idx[k+1].find(nk);int ti;if(it==idx[k+1].end()){ti=keys[k+1].size();idx[k+1][nk]=ti;keys[k+1].push_back(nk);lv[k+1].push_back({});}else ti=it->second;
          auto&L2=lv[k+1][ti];
          for(size_t e=0;e<lv[k][s].size();e++){const E&p=lv[k][s][e];long long c=p.c+dc;if(c>B)continue;double g=p.g+S[last][a],ee=p.e+R[last][a];double v=al*g-.002*ee-(double)c/B;
            bool dom=false;for(auto&x:L2)if(x.c<=c&&x.v>=v){dom=true;break;}if(dom)continue;
            vector<E>nl;for(auto&x:L2)if(!(c<=x.c&&v>=x.v))nl.push_back(x);nl.push_back({c,v,g,ee,(int)e,(int)s});if(nl.size()>6){sort(nl.begin(),nl.end(),[](const E&x,const E&y){return x.v>y.v;});nl.resize(6);}L2.swap(nl);}
        }}
      // free memory of level k-1 maps
      idx[k].clear();
    }
    for(size_t s=0;s<keys[n].size();s++)for(size_t e=0;e<lv[n][s].size();e++){const E&x=lv[n][s][e];double sc=100*(Q+x.g)/U*exp(-(double)x.c/B)*exp(-.002*x.e);
      if(sc>bestSc){bestSc=sc;vector<int>ord(n);int ss=s,ee=e;for(int k=n;k>=1;k--){ord[k-1]=keys[k][ss].l;const E&y=lv[k][ss][ee];int ps=y.pk,pe=y.pl;ss=ps;ee=pe;}bestOrd=ord;}}
    size_t st=0;for(int k=1;k<=n;k++)st+=keys[k].size();fprintf(stderr,"alpha step %d G0/link %.1f states %zu best %.6f\n",ai,G0/(n-1),st,bestSc);
  }
  for(int k=0;k<n;k++)printf("%d%c",bestOrd[k]+1,k+1==n?'\n':' ');
  fprintf(stderr,"BEST %.6f\n",bestSc);
}
