import collections,statistics as st,sys
fam={'gs10a':'sparse','gs23a':'sparse','e10':'sparse','e23':'sparse','s10a':'sparse','s23a':'sparse',
 'c6_1':'clust','c6_2':'clust','c19_1':'clust','c19_2':'clust','h13a':'corr13','h13b':'corr13',
 'a09_2':'plant','a09_3':'plant','a22_2':'plant','a22_3':'plant','f07':'small','f16':'small','f20':'small','f24':'small'}
D=collections.defaultdict(list); MB=collections.defaultdict(list)
for l in open('res.txt'):
    a=l.split()
    if len(a)<5: continue
    try: p=float(a[4])
    except: continue
    D[(a[0],a[1],int(a[2]))].append(p)
    if len(a)>6: MB[(a[0],a[1],int(a[2]))].append(int(a[6])/2**20)
extra=collections.defaultdict(list)  # best of other tags
for (t,i,k),v in D.items():
    extra[i]+=v
print('%-6s %-6s %8s %8s %8s %8s %8s | %7s %7s %7s %7s'%('fam','inst','1x','8x','30x','best','nols30','8x%','30x%','best%','maxMB'))
F=collections.defaultdict(list)
for i in fam:
    b1=D.get(('base',i,1));
    if not b1: continue
    m1=st.mean(b1)
    def mm(k,t='base'):
        v=D.get((t,i,k)); return st.mean(v) if v else None
    m8,m30,n30=mm(8),mm(30),mm(30,'nols')
    best=max(extra[i])
    g=lambda x: '%+.3f'%(100*(x/m1-1)) if x else '   -'
    mb=max([max(v) for k,v in MB.items() if k[1]==i] or [0])
    print('%-6s %-6s %8.4f %8s %8s %8.4f %8s | %7s %7s %7s %7.0f'%(fam[i],i,m1,'%.4f'%m8 if m8 else '-','%.4f'%m30 if m30 else '-',best,'%.4f'%n30 if n30 else '-',g(m8),g(m30),g(best),mb))
    F[fam[i]].append((100*(m8/m1-1) if m8 else None,100*(m30/m1-1) if m30 else None,100*(best/m1-1)))
print()
for f,v in F.items():
    def avg(j):
        x=[t[j] for t in v if t[j] is not None]; return '%+.3f'%st.mean(x) if x else '-'
    print('%-7s n=%d mean 8x %s  30x %s  best %s'%(f,len(v),avg(0),avg(1),avg(2)))
