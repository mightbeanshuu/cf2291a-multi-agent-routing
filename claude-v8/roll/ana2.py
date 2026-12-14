# component analysis: which partial-state feature predicts the completed value (W8000)?
import sys,math
sys.path.insert(0,'.')
from ana import sp,qsum,D
def load(outdir,t):
    inst=D+'benchmarks/mirror7/%s.in'%t
    B=float(open(inst).readline().split()[2]);Q=qsum(inst)
    rounds={}
    for l in open(outdir+'/%s.err'%t):
        w=l.split()
        if l.startswith('RLROUND'):rounds[int(w[1])]={'lam':float(w[3]),'Gest':float(w[5]),'beam':float(w[9]),'rows':[]}
        elif l.startswith('RL '):
            row=dict(rd=int(w[1]),d=int(w[2]),rank=int(w[3]),We=int(w[4]),pm=float(w[5]),val=float(w[6]),cost=float(w[7]),sg=float(w[8]),se=float(w[9]))
            for x in w[10:]:a,b=x.split(':');row[int(a)]=float(b)
            rounds[row['rd']]['rows'].append(row)
    return B,Q,rounds
if __name__=='__main__':
    outdir=sys.argv[1]
    print('Spearman with W8000 completion: pm | steered committed (val-lam*c/B) | H=pm-committed | true committed a*S-.002R-c/B | cost only | true logobj (log(Q+Gpre)...) ')
    for t in sys.argv[2:]:
        try:B,Q,rounds=load(outdir,t)
        except FileNotFoundError:continue
        for rd,R in sorted(rounds.items()):
            a=1/max(1,Q+R['Gest'])
            for d in sorted(set(r['d'] for r in R['rows'])):
                rows=[r for r in R['rows'] if r['d']==d and 8000 in r]
                if len(rows)<10:continue
                c8=[r[8000] for r in rows]
                com=[r['val']-R['lam']*r['cost']/B for r in rows]
                H=[r['pm']-c for r,c in zip(rows,com)]
                tc=[a*r['sg']-.002*r['se']-r['cost']/B for r in rows]
                co=[-r['cost'] for r in rows]
                sd=lambda x:(sum((v-sum(x)/len(x))**2 for v in x)/len(x))**.5
                print('%s rd%d d%3d  pm %+.2f  com %+.2f  H %+.2f  true %+.2f  cost %+.2f   sd: c8 %.4f pm %.4f com %.4f H %.4f true %.4f'%(t,rd,d,sp(R and [r['pm'] for r in rows],c8),sp(com,c8),sp(H,c8),sp(tc,c8),sp(co,c8),sd(c8),sd([r['pm'] for r in rows]),sd(com),sd(H),sd(tc)))
