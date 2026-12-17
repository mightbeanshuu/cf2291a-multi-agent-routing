# uni.py INST OUT sol1 sol2 ... : instance with S zeroed outside the union of the solutions' links (S kept on union links)
import sys
t=open(sys.argv[1]).read().split(); n=int(t[0])
U=set()
for fn in sys.argv[3:]:
    o=[int(x)-1 for x in open(fn).read().split()]
    for i in range(n-1): U.add((o[i],o[i+1]))
off=3+4*n
for a in range(n):
    for b in range(n):
        if (a,b) not in U: t[off+a*n+b]='0'
# rebuild with line structure
out=[' '.join(t[0:3])]
for i in range(n): out.append(' '.join(t[3+4*i:7+4*i]))
for a in range(2*n): out.append(' '.join(t[off+a*n:off+(a+1)*n]))
rest=t[off+2*n*n:]; m=int(rest[0]); out.append(rest[0])
for j in range(m): out.append(rest[1+2*j]+' '+rest[2+2*j])
for j in range(n): out.append(rest[1+2*m+2*j]+' '+rest[2+2*m+2*j])
open(sys.argv[2],'w').write('\n'.join(out)+'\n')
print('union links',len(U))
