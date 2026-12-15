import sys
for fn in sys.argv[1:]:
    t=open(fn).read().split()
    n=int(t[0]); p=3+4*n+2*n*n
    m=int(t[p]); p+=1+2*m
    w=[int(t[p+2*i+1])-int(t[p+2*i])+1 for i in range(n)]
    full=sum(1 for x in w if x>=n)
    print(fn,n,"m",m,"win avg %.1f min %d full %d"%(sum(w)/n,min(w),full))
