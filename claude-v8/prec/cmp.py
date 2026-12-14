#!/usr/bin/env python3
# cmp.py A B : paired % diff of res_B vs res_A
import sys, math
def rd(t): return {(l.split()[0],l.split()[1]):float(l.split()[2]) for l in open('res_%s.txt'%t)}
a,b=rd(sys.argv[1]),rd(sys.argv[2]); ks=sorted(set(a)&set(b))
d=[100*(b[k]-a[k])/a[k] for k in ks if a[k]>0]
for k in ks: print(k[0],k[1],'%.4f %.4f %+.3f%%'%(a[k],b[k],100*(b[k]-a[k])/a[k] if a[k]>0 else 0))
m=sum(d)/len(d); sd=math.sqrt(sum((x-m)**2 for x in d)/(len(d)-1)) if len(d)>1 else 0
print('n=%d mean %+.4f%% se %.4f wins %d/%d zero-scores %d'%(len(d),m,sd/math.sqrt(len(d)),sum(x>0 for x in d),len(d),sum(1 for k in ks if b[k]==0)))
