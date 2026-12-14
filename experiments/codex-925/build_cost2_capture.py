from pathlib import Path
H=Path(__file__).resolve().parent
s=(H/'capture.cpp').read_text()
a='int M=U.size(),N=M+1;double al=alpha;';assert s.count(a)==1
s=s.replace(a,a+'''
vector<double> cuO(n+1,0),cuP(n+1,0);for(int y=0;y<n;y++){cuO[y+1]=cuO[y];cuP[y+1]=cuP[y];if(!((pl[y>>6]>>(y&63))&1)){cuO[y+1]+=oR[y];cuP[y+1]+=pR[y];}}
auto surrogate=[&](int a,int b){int l=min(a,b),r=max(a,b),lo=l+1,hi=r;long long os=oR[l]+oR[r],ps=pR[l]+pR[r];while(lo<hi){int mid=(lo+hi)/2;if((__int128)oR[mid]*ps<(__int128)pR[mid]*os)lo=mid+1;else hi=mid;}
 double left=(cuO[lo]-cuO[l+1])*pR[l]-(cuP[lo]-cuP[l+1])*oR[l];
 double right=(cuP[r]-cuP[lo])*oR[r]-(cuO[r]-cuO[lo])*pR[r];
 return max(0.,left+right+(a>b?(double)oR[a]*pR[b]-(double)pR[a]*oR[b]:0));};
''')
a='C[i*N+j]=ok?-ww[(size_t)a*n+b]:100.;';assert s.count(a)==1
s=s.replace(a,'C[i*N+j]=ok?-ww[(size_t)a*n+b]+(i?.5*surrogate(a,b):max(0.,oR[b]*cuP[b]-pR[b]*cuO[b]))/(double)I.B:100.;')
(H/'capture-cost2.cpp').write_text(s)
s=(H/'collect_cheap.py').read_text().replace('c925-cheap','c925-cost2').replace('capture-cheap','capture-cost2');(H/'collect_cost2.py').write_text(s)
s=(H/'fit_cheap.py').read_text().replace('c925-cheap','c925-cost2');(H/'fit_cost2.py').write_text(s)
