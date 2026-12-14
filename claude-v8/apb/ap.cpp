// ap.cpp IN STATEFILE KR KC D : per state line "idx ... | prefix (0-based)", print idx and the max assignment value of the remaining
// successor problem: rows = last + unplaced, cols = unplaced + END; W = S - KR*R, minus KC*pair regret for links that go backwards
// in Smith rank; links farther than D ranks forbidden.
#include <bits/stdc++.h>
using namespace std;
int n; vector<double> S,R; vector<long long> O,P;
double hung(const vector<vector<double>>&a){
    int m=a.size(); const double INF=1e18; vector<double> u(m+1),v(m+1); vector<int> p(m+1),way(m+1);
    for(int i=1;i<=m;i++){p[0]=i;int j0=0;vector<double> mn(m+1,INF);vector<char> used(m+1,0);
        do{used[j0]=1;int i0=p[j0],j1=0;double d=INF;for(int j=1;j<=m;j++)if(!used[j]){double c=-a[i0-1][j-1]-u[i0]-v[j];if(c<mn[j]){mn[j]=c;way[j]=j0;}if(mn[j]<d){d=mn[j];j1=j;}}
            for(int j=0;j<=m;j++)if(used[j]){u[p[j]]+=d;v[j]-=d;}else mn[j]-=d;j0=j1;}while(p[j0]!=0);
        do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);}
    double s=0;for(int j=1;j<=m;j++)s+=a[p[j]-1][j-1];return s;}
int main(int argc,char**argv){
    ifstream in(argv[1]); long long L,B; in>>n>>L>>B; vector<double>q(n);O.resize(n);P.resize(n);vector<long long>po(n);
    for(int i=0;i<n;i++)in>>q[i]>>O[i]>>P[i]>>po[i]; S.resize(n*n);R.resize(n*n);for(auto&x:S)in>>x;for(auto&x:R)in>>x;
    double KR=atof(argv[3]),KC=atof(argv[4]);int D=atoi(argv[5]);
    vector<int> sm(n);iota(sm.begin(),sm.end(),0);sort(sm.begin(),sm.end(),[&](int a,int b){return (__int128)O[a]*P[b]<(__int128)O[b]*P[a];});
    vector<int> rk(n);for(int i=0;i<n;i++)rk[sm[i]]=i;
    ifstream st(argv[2]);string line;
    while(getline(st,line)){auto bar=line.find('|');if(bar==string::npos)continue;int idx=atoi(line.c_str());
        istringstream ss(line.substr(bar+1));vector<int>pre;int x;while(ss>>x)pre.push_back(x);
        vector<char> pl(n,0);for(int a:pre)pl[a]=1;vector<int> rem;for(int i=0;i<n;i++)if(!pl[i])rem.push_back(i);
        vector<int> rows={pre.back()};for(int a:rem)rows.push_back(a);int m=rows.size();
        vector<vector<double>> A(m,vector<double>(m,-1e7));
        for(int i=0;i<m;i++){int a=rows[i];for(int j=0;j<(int)rem.size();j++){int b=rem[j];if(a==b)continue;if(abs(rk[a]-rk[b])>D)continue;
                double w=S[(size_t)a*n+b]-KR*R[(size_t)a*n+b];if(rk[b]<rk[a]&&i>0)w-=KC*(double)(O[a]*P[b]-O[b]*P[a]);A[i][j]=w;}
            A[i][m-1]=0;}
        printf("%d %.4f\n",idx,hung(A));fflush(stdout);}
}
