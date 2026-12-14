#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
int main(){int n;cin>>n;vector<long long>oR(n),pR(n);vector<double>cO(n+1),cP(n+1);
for(int i=0;i<n;i++){cin>>oR[i]>>pR[i];cO[i+1]=cO[i]+oR[i];cP[i+1]=cP[i]+pR[i];}
auto pairRegret=[&](int y,int x)->double{
    const int a=min(x,y),b=max(x,y);int lo=a,hi=b;
    while(lo+1<hi){int mid=(lo+hi)/2;
        if((__int128)oR[mid]*(pR[a]+pR[b])<=(__int128)pR[mid]*(oR[a]+oR[b]))lo=mid;else hi=mid;}
    double z=(cO[lo+1]-cO[a+1])*pR[a]-(cP[lo+1]-cP[a+1])*oR[a]
        +(cP[b]-cP[lo+1])*oR[b]-(cO[b]-cO[lo+1])*pR[b];
    if(y>x)z+=(double)oR[y]*pR[x]-(double)pR[y]*oR[x];return max(0.0,z);
};

for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b)cout<<a<<" "<<b<<" "<<fixed<<pairRegret(a,b)<<"\n";
}
