# chk.py FILE... : sandwich check stats. columns: d DS M est APsparse APdense pen k X
import sys
def rank(a):
    o=sorted(range(len(a)),key=lambda i:a[i]); r=[0]*len(a)
    i=0
    while i<len(o):
        j=i
        while j+1<len(o) and a[o[j+1]]==a[o[i]]: j+=1
        for q in range(i,j+1): r[o[q]]=(i+j)/2
        i=j+1
    return r
def pear(x,y):
    n=len(x); mx=sum(x)/n; my=sum(y)/n
    sxy=sum((a-mx)*(b-my) for a,b in zip(x,y)); sx=sum((a-mx)**2 for a in x)**.5; sy=sum((b-my)**2 for b in y)**.5
    return sxy/(sx*sy)
def spear(x,y): return pear(rank(x),rank(y))
for f in sys.argv[1:]:
    L=[list(map(float,l.split())) for l in open(f)]
    L=[l for l in L if l[4]<1e8]
    d=[l[0] for l in L]; ds=[l[1] for l in L]; M=[l[2] for l in L]; est=[l[3] for l in L]; ap=[l[4] for l in L]; apd=[l[5] for l in L]; pen=[l[6] for l in L]
    lo=sum(1 for a,b in zip(ds,ap) if a>b+1e-6); hi=sum(1 for l in L if l[6]==0 and l[4]>l[1]+l[2]+1e-6); hiall=sum(1 for l in L if l[4]>l[1]+l[2]+1e-6)
    gapL=sum(b-a for a,b in zip(ds,ap))/len(L); gapU=sum(a+m-b for a,m,b in zip(ds,M,ap))/len(L)
    print(f"{f}: N {len(L)} pen-frac {sum(pen)/len(L):.3f} | viol lower {lo} upper(non-pen) {hi} upper(all) {hiall} | mean AP*-DS {gapL:.2f} mean DS+M-AP* {gapU:.2f} mean M {sum(M)/len(M):.2f} mean k {sum(l[7] for l in L)/len(L):.2f} | sparse vs dense AP* mean diff {sum(a-b for a,b in zip(ap,apd))/len(L):.2f}")
    # within-depth correlations (states compared in the beam live in the same layer): demean by depth
    from collections import defaultdict
    g=defaultdict(list)
    for l in L: g[int(l[0])].append(l)
    def dm(col):
        out=[]
        for k in sorted(g):
            v=[l[col] for l in g[k]]; mu=sum(v)/len(v); out+= [x-mu for x in v]
        return out
    E=dm(3); A=dm(4); DSd=dm(1); AD=dm(5)
    # within-depth spearman: average over depths with >=5 samples
    def wsp(c1,c2):
        s=[];w=[]
        for k in g:
            if len(g[k])>=4:
                s.append(spear([l[c1] for l in g[k]],[l[c2] for l in g[k]])); w.append(len(g[k]))
        return sum(a*b for a,b in zip(s,w))/sum(w) if w else float('nan')
    print(f"   global  Pearson/Spearman: est~AP* {pear(est,ap):.4f}/{spear(est,ap):.4f}  DS~AP* {pear(ds,ap):.4f}/{spear(ds,ap):.4f}  est~APdense {pear(est,apd):.4f}  DS~APdense {pear(ds,apd):.4f}")
    print(f"   within-depth Pearson: est~AP* {pear(E,A):.4f} DS~AP* {pear(DSd,A):.4f} | within-depth Spearman (avg): est~AP* {wsp(3,4):.4f} DS~AP* {wsp(1,4):.4f} est~APdense {wsp(3,5):.4f} DS~APdense {wsp(1,5):.4f}")
