#!/usr/bin/env python3
# ana.py GLOG...: ghost diagnosis. H = high-compute path (g0, forced alive), L = 1x path (g1).
import sys, statistics as st
def load(fn):
    G = {0: {}, 1: {}}; CUT = {}; forcel = 0; W = None
    for line in open(fn):
        a = line.split()
        if a[0] == 'BEGIN': W = int(a[2])
        elif a[0] == 'G':
            g, k = int(a[1]), int(a[2]); d = dict(zip(a[3::2], a[4::2]))
            G[g][k] = {x: float(d[x]) for x in d}
        elif a[0] == 'CUT':
            k = int(a[1]); d = a[2:]
            CUT[k] = dict(V=float(d[1]), C=float(d[3]), H=float(d[5]), K=float(d[7]), mr=int(d[9]),
                          BV=float(d[12]), BC=float(d[14]), BH=float(d[16]), BK=float(d[18]), We=int(d[22]))
        elif a[0] == 'FORCEL': forcel += 1
    return G, CUT, forcel, W
for fn in sys.argv[1:]:
    G, CUT, forcel, W = load(fn)
    H, L = G[0], G[1]
    ks = sorted(k for k in H if k in L)
    n = max(ks) + 1
    fin = ks[-1]
    dVf = H[fin]['V'] - L[fin]['V']; dCf = H[fin]['C'] - L[fin]['C']
    pr = [k for k in ks if k in CUT and H[k]['rk'] >= CUT[k]['We']]
    shared = [k for k in ks if H[k]['rk'] == L[k]['rk'] and H[k]['t'] == L[k]['t'] and abs(H[k]['V']-L[k]['V']) < 1e-9]
    # first divergence: first k where the H prefix state differs from L's
    div = next((k for k in ks if not (H[k]['t'] == L[k]['t'] and abs(H[k]['V']-L[k]['V']) < 1e-9 and abs(H[k]['C']-L[k]['C']) < 1e-12)), None)
    print('== %s n=%d W=%d forcedL=%d | final dV %+.5f dC %+.5f dObj %+.5f (H-L, beam units) | H pruned at %d levels, first %s, first divergence k=%s'
          % (fn.split('/')[-1], n, W, forcel, dVf, dCf, dVf - dCf, len(pr), pr[:1], div))
    # bursts
    bursts = [];
    for k in pr:
        if bursts and k == bursts[-1][1] + 1: bursts[-1][1] = k
        else: bursts.append([k, k])
    print('   bursts:', ' '.join('%d-%d' % (a, b) if a != b else '%d' % a for a, b in bursts[:30]))
    if pr:
        mg = [H[k]['K'] - CUT[k]['K'] for k in pr]
        rr = [H[k]['rk'] / CUT[k]['We'] for k in pr]
        print('   at pruned levels: margin to cut median %.2e min %.2e | rank/We median %.2f max %.1f' % (st.median(mg), min(mg), st.median(rr), max(rr)))
        # decomposition vs the cut state and vs L
        def agg(name, f):
            v = [f(k) for k in pr]; print('   %-28s mean %+.2e  median %+.2e  frac>0 %.2f' % (name, st.mean(v), st.median(v), sum(x > 0 for x in v) / len(v)))
        agg('dV  H-cut (links so far)', lambda k: H[k]['V'] - CUT[k]['V'])
        agg('-dC H-cut (cost so far)', lambda k: -(H[k]['C'] - CUT[k]['C']))
        agg('dH  H-cut (lookahead)', lambda k: H[k]['H'] - CUT[k]['H'])
        agg('dV  H-L', lambda k: H[k]['V'] - L[k]['V'])
        agg('-dC H-L', lambda k: -(H[k]['C'] - L[k]['C']))
        agg('dH  H-L', lambda k: H[k]['H'] - L[k]['H'])
        agg('dK  H-L', lambda k: H[k]['K'] - L[k]['K'])
        # prediction error of the key: final dObj - dK(k) split into future links vs lookahead and future cost
        agg('err links: dVfut - dH', lambda k: (dVf - (H[k]['V'] - L[k]['V'])) - (H[k]['H'] - L[k]['H']))
        agg('err cost: -dCfut', lambda k: -(dCf - (H[k]['C'] - L[k]['C'])))
        agg('minRank H - cut', lambda k: H[k]['mr'] - CUT[k]['mr'])
    # trajectory of H-L components over depth (every n/10 levels)
    print('   k:      ' + ' '.join('%8d' % k for k in ks[::max(1, n // 10)]))
    for nm, f in [('dV', lambda k: H[k]['V'] - L[k]['V']), ('-dC', lambda k: -(H[k]['C'] - L[k]['C'])), ('dH', lambda k: H[k]['H'] - L[k]['H']),
                  ('dK', lambda k: H[k]['K'] - L[k]['K']), ('rkH/W', lambda k: H[k]['rk'] / W)]:
        print('   %-7s ' % nm + ' '.join('%+8.4f' % f(k) for k in ks[::max(1, n // 10)]))
