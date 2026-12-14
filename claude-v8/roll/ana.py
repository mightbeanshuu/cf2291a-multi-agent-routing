import sys,re,math,glob,os
D='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/'
def rankdata(x):
    o=sorted(range(len(x)),key=lambda i:x[i]);r=[0]*len(x);i=0
    while i<len(o):
        j=i
        while j+1<len(o) and x[o[j+1]]==x[o[i]]:j+=1
        for k in range(i,j+1):r[o[k]]=(i+j)/2
        i=j+1
    return r
def pear(a,b):
    n=len(a);ma=sum(a)/n;mb=sum(b)/n
    va=sum((x-ma)**2 for x in a);vb=sum((y-mb)**2 for y in b)
    if va<=0 or vb<=0:return float('nan')
    return sum((x-ma)*(y-mb) for x,y in zip(a,b))/math.sqrt(va*vb)
def sp(a,b):return pear(rankdata(a),rankdata(b))
def qsum(inst):
    with open(inst) as f:
        n=int(f.readline().split()[0]);return sum(float(f.readline().split()[0]) for _ in range(n))
def final_obj(t,outdir):
    inst=D+'benchmarks/mirror7/%s.in'%t
    import subprocess
    s=subprocess.run([D+'bin/local_scorer',inst,outdir+'/%s.out'%t],capture_output=True,text=True).stdout
    c,B=map(float,re.search(r'cost: (\S+) / (\S+)',s).groups());g=float(re.search(r'gain: (\S+)',s).group(1));e=float(re.search(r'risk: (\S+)',s).group(1))
    return math.log(qsum(inst)+g)-c/B-.002*e
def main(outdir,tests):
    print('obj units: 0.001 = 0.1 % score. rho = Spearman(beam score pm, completion value); rel = Spearman(comp W400 or W2000, comp W8000)')
    print('%-4s rd depth  We   win@d | rho400 rho2k rho8k | rel400 rel2k | best8k@rank  gap8k(best-r0)  r0-8k  beam  final | top20best-r0  cmax-final | mean8k-beam pick400-beam pick2k-beam'%'inst')
    for t in tests:
        f=outdir+'/%s.err'%t
        if not os.path.exists(f):continue
        L=open(f).read().split('\n')
        try:fo=final_obj(t,outdir)
        except Exception as ex:fo=float('nan')
        rounds={}
        for l in L:
            if l.startswith('RLROUND'):
                w=l.split();rounds[int(w[1])]={'beam':float(w[9]),'win':list(map(int,w[11:14])),'n':int(w[15]),'rows':[]}
            elif l.startswith('RL '):
                w=l.split();rd=int(w[1]);row={'d':int(w[2]),'rank':int(w[3]),'We':int(w[4]),'pm':float(w[5]),'val':float(w[6]),'cost':float(w[7]),'sg':float(w[8]),'se':float(w[9])}
                for x in w[10:]:
                    a,b=x.split(':');row[int(a)]=float(b)
                rounds[rd]['rows'].append(row)
        for rd,R in sorted(rounds.items()):
            ds=sorted(set(r['d'] for r in R['rows']))
            for j,d in enumerate(ds):
                rows=[r for r in R['rows'] if r['d']==d]
                if not rows or 8000 not in rows[0]:continue
                pm=[r['pm'] for r in rows]
                c4=[r[400] for r in rows];c2=[r[2000] for r in rows];c8=[r[8000] for r in rows]
                ib=max(range(len(rows)),key=lambda i:c8[i])
                r0=[i for i in range(len(rows)) if rows[i]['rank']==0][0]
                top=[i for i in range(len(rows)) if rows[i]['rank']<20]
                tb=max(c8[i] for i in top)
                print('%-4s %d %4d %5d %5d | %5.2f %5.2f %5.2f | %5.2f %5.2f | %5d  %+.4f  %.4f %.4f %.4f | %+.4f %+.4f'%(t,rd,d,rows[0]['We'],R['win'][j],sp(pm,c4),sp(pm,c2),sp(pm,c8),sp(c4,c8),sp(c2,c8),rows[ib]['rank'],c8[ib]-c8[r0],c8[r0],R['beam'],fo,tb-c8[r0],max(c8)-fo),'| %+.4f %+.4f %+.4f'%(sum(c8)/len(c8)-R['beam'],c8[max(range(len(rows)),key=lambda i:c4[i])]-R['beam'],c8[max(range(len(rows)),key=lambda i:c2[i])]-R['beam']))
if __name__=='__main__':
    main(sys.argv[1],sys.argv[2:] or ['t01','t14','t03','t17','t18','t10','t23','t05','t12','t22'])
