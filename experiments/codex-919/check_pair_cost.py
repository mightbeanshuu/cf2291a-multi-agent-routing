from pathlib import Path
import functools,itertools,json,random,subprocess

HERE=Path(__file__).resolve().parent
s=(HERE/'reach.h').read_text()
a=s.index('auto pairRegret=[&]')
b=s.index('auto lv=[&]',a)
code='''#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
int main(){int n;cin>>n;vector<long long>oR(n),pR(n);vector<double>cO(n+1),cP(n+1);
for(int i=0;i<n;i++){cin>>oR[i]>>pR[i];cO[i+1]=cO[i]+oR[i];cP[i+1]=cP[i]+pR[i];}
'''+s[a:b]+'''
for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b)cout<<a<<" "<<b<<" "<<fixed<<pairRegret(a,b)<<"\\n";
}
'''
(HERE/'pair-cost-check.cpp').write_text(code)
subprocess.run(['clang++','-std=c++17','-O2',str(HERE/'pair-cost-check.cpp'),'-o',str(HERE/'pair-cost-check')],check=True)
rng=random.Random(91917)
checks=0
for case in range(14):
    n=2+case%6
    vals=[(rng.randrange(20),rng.randrange(1,20)) for _ in range(n)]
    if case==0:vals=[(0,1),(0,4)]
    if case==1:vals=[(4,2),(8,4),(12,6)]
    vals.sort(key=functools.cmp_to_key(lambda a,b:(a[0]*b[1]>b[0]*a[1])-(a[0]*b[1]<b[0]*a[1])))
    def cost(p):
        total=tokens=0
        for i in p:total+=tokens*vals[i][1];tokens+=vals[i][0]
        return total
    baseline=cost(range(n))
    best={(a,b):float('inf') for a in range(n) for b in range(n) if a!=b}
    for p in itertools.permutations(range(n)):
        c=cost(p)-baseline
        for a,b in zip(p,p[1:]):best[a,b]=min(best[a,b],c)
    data=str(n)+'\n'+'\n'.join(f'{o} {p}' for o,p in vals)+'\n'
    result=subprocess.run([str(HERE/'pair-cost-check')],input=data,text=True,capture_output=True,check=True)
    for line in result.stdout.splitlines():
        a,b,value=line.split();a=int(a);b=int(b)
        assert abs(float(value)-best[a,b])<1e-6,(case,a,b,value,best[a,b])
        checks+=1
report=dict(instances=14,pair_checks=checks,valid=True,method='Enumerate every permutation, compare minimum adjacency regret with extracted C++ helper.')
(HERE.parents[1]/'results/c919-pair-cost-check.json').write_text(json.dumps(report,indent=2))
print(report)
