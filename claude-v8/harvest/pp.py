# pp.py FILE : wrap the beam functions in a scoped AVX2/BMI target pragma (as in T6p)
import sys
f=sys.argv[1];s=open(f).read()
if 'push_options' in s: sys.exit(0)
a='struct FBR{';assert s.count(a)==1
s=s.replace(a,'\n#pragma GCC push_options\n#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")\n'+a)
i=s.index('hbLS(int n,');j=s.rfind('typedef ',0,i);assert j>0
s=s[:j]+'\n#pragma GCC pop_options\n'+s[j:]
assert len(s.encode())<65535
open(f,'w').write(s);print('pragma ok',len(s.encode()),'B')
