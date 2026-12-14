# final per-family table. values in % of score (obj*100)
import sys
from ana import sp,final_obj
from ana2 import load
FAM={'t01':'dense','t14':'dense','t02':'dense','t03':'windowed','t17':'windowed','t22':'windowed','t18':'preced','t05':'preced','t12':'preced','t10':'sparse','t23':'sparse'}
outdir=sys.argv[1]
print('inst fam      rd  d/n  We    win@d  rho8k  rel1  rel16 rel400 rel2k  best@rank  best-r0%  best-beam%  best-final%  pick16-beam% pick400-beam%')
for t in sys.argv[2:]:
    try:B,Q,R=load(outdir,t);fo=final_obj(t,outdir)
    except Exception as e:continue
    wins={}
    for l in open(outdir+'/%s.err'%t):
        if l.startswith('RLROUND'):w=l.split();wins[int(w[1])]=list(map(int,w[11:14]));N=int(w[15])
    for rd,r in sorted(R.items()):
        ds=sorted(set(x['d'] for x in r['rows']))
        for j,d in enumerate(ds):
            rows=[x for x in r['rows'] if x['d']==d and 8000 in x]
            if len(rows)<10:continue
            c8=[x[8000] for x in rows];pm=[x['pm'] for x in rows]
            g=lambda w:[x[w] for x in rows] if w in rows[0] else None
            rel=lambda w:'%5.2f'%sp(g(w),c8) if g(w) else '  -  '
            pick=lambda w:'%+6.2f'%(100*(c8[max(range(len(rows)),key=lambda i:g(w)[i])]-r['beam'])) if g(w) else '   -  '
            ib=max(range(len(rows)),key=lambda i:c8[i]);i0=[i for i in range(len(rows)) if rows[i]['rank']==0][0]
            print('%-4s %-8s %d %4.2f %5d %6d  %5.2f %s %s %s %s  %6d    %+6.2f     %+6.2f      %+6.2f       %s       %s'%(t,FAM.get(t,'?'),rd,d/N,rows[0]['We'],wins[rd][j],sp(pm,c8),rel(1),rel(16),rel(400),rel(2000),rows[ib]['rank'],100*(c8[ib]-c8[i0]),100*(c8[ib]-r['beam']),100*(c8[ib]-fo),pick(16),pick(400)))
