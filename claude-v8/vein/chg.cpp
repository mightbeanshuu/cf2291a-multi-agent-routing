// chg IN OUT KAPPA : S'_ij = max(0, S_ij - KAPPA*(Q+G0)*charge_ij/B), charge = Thm 10 arc charge (direct 1/2 + between 1/4). Rest of the file unchanged.
#include <bits/stdc++.h>
using namespace std;
int main(int argc,char**argv){ifstream in(argv[1]);vector<string>lines;string l;while(getline(in,l))lines.push_back(l);
 double kap=atof(argv[3]);istringstream h(lines[0]);int n;long long L0;double B;h>>n>>L0>>B;
 vector<double>o(n),pin(n);double Q=0;for(int i=0;i<n;i++){istringstream s(lines[1+i]);double q,po;s>>q>>o[i]>>pin[i]>>po;Q+=q;}
 vector<vector<double>>S(n,vector<double>(n));for(int i=0;i<n;i++){istringstream s(lines[1+n+i]);for(int j=0;j<n;j++)s>>S[i][j];}
 vector<int>sm(n);iota(sm.begin(),sm.end(),0);sort(sm.begin(),sm.end(),[&](int a,int b){return o[a]*pin[b]<o[b]*pin[a];});vector<int>rk(n);for(int k=0;k<n;k++)rk[sm[k]]=k;
 double G0=87.0*(n-1),scale=kap*(Q+G0)/B;auto cr=[&](int a,int b){return fabs(o[a]*pin[b]-o[b]*pin[a]);};
 for(int i=0;i<n;i++){string out;char buf[32];for(int j=0;j<n;j++){double v=S[i][j];if(i!=j){double c=0;if(rk[j]<rk[i])c+=.5*cr(i,j);int lo=min(rk[i],rk[j]),hi=max(rk[i],rk[j]);double bt=0;for(int r=lo+1;r<hi;r++){int k=sm[r];bt+=min(cr(k,i),cr(k,j));}c+=.25*bt;v=max(0.0,v-scale*c);}
   snprintf(buf,32,"%.3f",v);if(j)out+=' ';out+=buf;}lines[1+n+i]=out;}
 ofstream of(argv[2]);for(auto&x:lines)of<<x<<"\n";}
