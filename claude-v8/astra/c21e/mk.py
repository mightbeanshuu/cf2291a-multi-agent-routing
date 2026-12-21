s=open('stack/stack.cpp').read()
a='const double tr0=elapsed();const double sr=take((tuEnd=fbHard,Yc(FI,Wm,'
assert s.count(a)==1
s=s.replace(a,'{static const double EL=getenv("ELITE")?atof(getenv("ELITE")):0;static vector<float> YA0;if(EL>0&&fbHave&&(int)fbBest.size()==n&&(int)YA.size()==n*n){if(YA0.empty())YA0=YA;YA=YA0;for(int q=0;q+1<n;q++)YA[(size_t)fbBest[q]*n+fbBest[q+1]]-=EL;}}'+a)
open('c21e/elite.cpp','w').write(s)
