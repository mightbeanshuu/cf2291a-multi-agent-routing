import sys,collections
# summarize res file: per set sums of s375, s475, spol, and pol-vs-475 %
for fn in sys.argv[1:]:
    d=collections.defaultdict(lambda:[0,0,0,0]); 
    for line in open(fn):
        s,c,sd,a,b,x=line.split(); a,b,x=float(a),float(b),float(x)
        t=d[s]; t[0]+=a;t[1]+=b;t[2]+=x;t[3]+=1
    print(fn)
    for s,t in d.items(): print(f"  {s:8s} n={t[3]:2d} v14s4@3.75 {t[0]:9.3f}  v14s4@4.75 {t[1]:9.3f}  3.75+block1.0 {t[2]:9.3f}  pol-vs-4.75 {100*(t[2]/t[1]-1):+.3f}%  pol-vs-3.75 {100*(t[2]/t[0]-1):+.3f}%")
