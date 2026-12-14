"""Compare the actual C++ precedence-link filter with exhaustive topological orders."""
import itertools,json,random,subprocess
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];D=Path(__file__).resolve().parent
s=(D/'fb-iterative.h').read_text();a=s.index(' vector<unsigned char> adjacency');b=s.index(' const bool useH=',a);body=s[a:b]
prefix='''#include <bits/stdc++.h>
using namespace std;
int main(){int n,m;while(cin>>n>>m){int WD=(n+63)/64;vector<vector<int>>preds(n);for(int e=0;e<m;e++){int u,v;cin>>u>>v;preds[v].push_back(u);}struct Input{vector<vector<int>>*preds;}I{&preds};vector<int>rk(n);iota(rk.begin(),rk.end(),0);vector<long long>oR(n,1),pR(n,1);vector<double>pRg(n);bool fbDag=true,fbMandatory=false;
'''.replace('#include <bits/stdc++.h>','#include <iostream>\n#include <vector>\n#include <cstdint>\n#include <numeric>')
cpp=D/'check-adjacency.cpp';cpp.write_text(prefix+body+'for(int x=0;x<n;x++)for(int y=0;y<n;y++)cout<<int(adjacency[x*n+y]);cout<<"\\n";}}')
exe=D/'check-adjacency';subprocess.run(['clang++','-std=c++17','-O2',str(cpp),'-o',str(exe)],check=True)
rng=random.Random(920);cases=[];expected=[]
for trial in range(36):
 n=7;order=list(range(n));rng.shuffle(order);edges=[(order[i],order[j]) for i in range(n) for j in range(i+1,n) if rng.random()<trial/60]
 possible=[[i==j for j in range(n)] for i in range(n)]
 for perm in itertools.permutations(range(n)):
  pos=[0]*n
  for k,u in enumerate(perm):pos[u]=k
  if any(pos[u]>=pos[v] for u,v in edges):continue
  for u,v in zip(perm,perm[1:]):possible[u][v]=True
 cases.append(f'{n} {len(edges)}\n'+''.join(f'{u} {v}\n' for u,v in edges));expected.append(''.join(str(int(x)) for row in possible for x in row))
run=subprocess.run([str(exe)],input=''.join(cases),text=True,capture_output=True,check=True)
assert run.stdout.splitlines()==expected
out=ROOT/'results/c920b-checks/adjacency-oracle.json';out.write_text(json.dumps(dict(passed=36,n=7,enumerated_orders_per_case=5040,implementation='extracted from fb-iterative.h'),indent=2))
print('36 exhaustive precedence-adjacency checks passed')
