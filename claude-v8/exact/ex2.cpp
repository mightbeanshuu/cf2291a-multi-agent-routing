// ex2.cpp: exact optimum SCORE (no order) for n<=60 with two rolling levels; Pareto (cost,value) lists capped at PC per (set,last).
// usage: ex2 G0LO G0HI STEPS < instance  (G0 per link range for the linearisation scan). Prints best true score per alpha and overall.
#include <bits/stdc++.h>
using namespace std;
const int PC=4;
struct En{long long c;float g,e;};
struct St{unsigned long long m;int l;int cnt;En e[PC];};
struct KH{size_t operator()(const pair<unsigned long long,int>&k)const{unsigned long long z=k.first*0x9E3779B97F4A7C15ULL^(unsigned long long)k.second*0xC2B2AE3D27D4EB4FULL;z^=z>>31;return z;}};
int main(int argc,char**argv){
  double g0lo=atof(argv[1]),g0hi=atof(argv[2]);int K=atoi(argv[3]);
  int n;long long L,B;scanf("%d %lld %lld",&n,&L,&B);vector<double>q(n);vector<long long>o(n),pin(n),pout(n);double Q=0;
  for(int i=0;i<n;i++){scanf("%lf %lld %lld %lld",&q[i],&o[i],&pin[i],&pout[i]);Q+=q[i];}
  vector<float>S(n*n),R(n*n);for(auto&x:S){double v;scanf("%lf",&v);x=v;}for(auto&x:R){double v;scanf("%lf",&v);x=v;}
  int m;scanf("%d",&m);vector<unsigned long long>pred(n,0);for(int k=0;k<m;k++){int u,v;scanf("%d %d",&u,&v);pred[v-1]|=1ull<<(u-1);}
  vector<int>lo(n),hi(n);for(int i=0;i<n;i++){scanf("%d %d",&lo[i],&hi[i]);lo[i]--;hi[i]--;}
  const double U=Q+100.0*(n-1);double best=-1;
  for(int ai=0;ai<K;ai++){
    const double G0=(K==1?g0lo:g0lo+(g0hi-g0lo)*ai/(K-1.0))*(n-1),al=1/(Q+G0);
    auto val=[&](const En&x){return al*x.g-.002*x.e-(double)x.c/B;};
    vector<St>cur,nxt;unordered_map<pair<unsigned long long,int>,int,KH>mp;
    for(int a=0;a<n;a++){if(lo[a]>0||pred[a])continue;long long c=pin[a]*L+pout[a]*o[a];if(c>B)continue;St s;s.m=1ull<<a;s.l=a;s.cnt=1;s.e[0]={c,0,0};cur.push_back(s);}
    size_t peak=0,tot=0;
    for(int k=1;k<n;k++){
      nxt.clear();mp.clear();mp.reserve(cur.size()*4);
      for(const St&s:cur){long long Os=0;for(int i=0;i<n;i++)if(s.m>>i&1)Os+=o[i];
        for(int a=0;a<n;a++){if(s.m>>a&1)continue;if(lo[a]>k||hi[a]<k)continue;if((pred[a]&s.m)!=pred[a])continue;
          unsigned long long nm=s.m|1ull<<a;bool ok=true;for(int b=0;b<n&&ok;b++)if(!(nm>>b&1)&&hi[b]<k+1)ok=false;if(!ok)continue;
          long long dc=pin[a]*(L+Os)+pout[a]*o[a];auto key=make_pair(nm,a);auto it=mp.find(key);int ti;
          if(it==mp.end()){ti=nxt.size();mp.emplace(key,ti);St t;t.m=nm;t.l=a;t.cnt=0;nxt.push_back(t);}else ti=it->second;
          St&t=nxt[ti];
          for(int e=0;e<s.cnt;e++){En x{s.e[e].c+dc,s.e[e].g+S[s.l*n+a],s.e[e].e+R[s.l*n+a]};if(x.c>B)continue;double v=val(x);
            bool dom=false;for(int j=0;j<t.cnt;j++)if(t.e[j].c<=x.c&&val(t.e[j])>=v){dom=true;break;}if(dom)continue;
            int w=0;for(int j=0;j<t.cnt;j++)if(!(x.c<=t.e[j].c&&v>=val(t.e[j])))t.e[w++]=t.e[j];t.cnt=w;
            if(t.cnt<PC)t.e[t.cnt++]=x;else{int wi=0;for(int j=1;j<PC;j++)if(val(t.e[j])<val(t.e[wi]))wi=j;if(val(t.e[wi])<v)t.e[wi]=x;}}
        }}
      swap(cur,nxt);peak=max(peak,cur.size());tot+=cur.size();
    }
    double bs=-1;for(const St&s:cur)for(int e=0;e<s.cnt;e++){const En&x=s.e[e];double sc=100*(Q+x.g)/U*exp(-(double)x.c/B)*exp(-.002*x.e);bs=max(bs,sc);}
    best=max(best,bs);fprintf(stderr,"G0/link %.1f states %zu peak %zu score %.6f best %.6f\n",G0/(n-1),tot,peak,bs,best);
  }
  printf("BEST %.6f\n",best);
}
