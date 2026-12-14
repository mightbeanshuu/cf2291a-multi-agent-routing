#!/usr/bin/env python3
"""mirror2: one (or more) local instance per official preliminary test #1-#25.

Generator model (hypotheses and calibration in REPORT.md):
  * agents: Q ~ qmax*U[0,1], O ~ U{0..50000}, pin, pout ~ U{1..10000}, L0 ~ U{1..200000}
  * planted cost order c: Smith key log(O/pin) + sigma*N(0,1); sigma is bisected so that
    cost(c) = slack*C_smith/(1+eps); B = cost(c)*(1+eps)  (=> B/C_smith = decoded slack).
  * agents are LABELLED in c order (lab='c'): this is what makes the probe1 EDF order (index order with
    windowed agents pulled early) feasible on 17/25 official tests with C/B ~ 0.93-1.0.
  * eps is auto-calibrated per test so that the EDF-order score matches probe1 (EDF=0 -> EDF C/B ~ 1.01).
  * windows on a fraction wf of agents, centred on the c position, half-widths U{1..hw*n} on each side
    (never the full range).  precedence: m = mn*n random pairs oriented by c (local pairs if espan>0).
  * S/R families: U (bimodal "compatible pairs"), LR (low risk), RC (risk-conflict), N (narrow band with
    thin tail), P6 (low background + planted path), SP (sparse + planted path, q~0).
usage: gen_mirror2.py [OUTDIR] [--seeds 1,2] [--tests 1-25] [--set key=value ...]
"""
import argparse, math, sys
from pathlib import Path
import numpy as np
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]

# decoded per-test structure (results/official-probes/decoded.md): n, m/n, windowed fraction, slack, family
DEC = {1:(275,0,.18,1.65,'U'),2:(350,0,.18,1.45,'U'),3:(440,0,.71,1.15,'U'),4:(300,0,.46,1.02,'U'),
       5:(390,4,.71,1.02,'U'),6:(450,0,.18,1.40,'P6'),7:(70,0,.71,1.10,'U'),8:(270,2,.71,1.15,'LR'),
       9:(345,0,.71,1.05,'N'),10:(450,0,.18,1.60,'SP'),11:(200,0,.18,1.60,'U'),12:(390,10,.46,1.02,'U'),
       13:(450,0,.18,1.55,'RC'),14:(315,0,.18,1.60,'U'),15:(425,0,.18,1.45,'U'),16:(150,0,.71,1.15,'U'),
       17:(370,0,.46,1.02,'U'),18:(445,4,.71,1.02,'U'),19:(270,0,.18,1.50,'P6'),20:(25,0,.71,1.02,'U'),
       21:(290,2,.71,1.20,'LR'),22:(390,0,.71,1.05,'N'),23:(435,0,.18,1.55,'SP'),24:(70,0,.14,1.70,'U'),
       25:(420,10,.46,1.02,'U')}
# probe1 EDF-order points (0 = EDF order over budget)
EDF_OFF = {1:19.12,2:0,3:15.36,4:0,5:15.81,6:0,7:0,8:25.29,9:17.05,10:0,11:0,12:16.46,13:15.02,14:18.99,15:0,
           16:22.04,17:16.00,18:15.70,19:14.33,20:22.15,21:25.28,22:16.02,23:0,24:20.97,25:15.30}

DEFAULT = dict(lab='c', eps='auto', hw=0.2, qmax=100.0, sdist='bimodR', rcomp=0.6, rcorr=0.3,
               pathR='low', pathS=(80, 100), path_order='rand', prho=1.25, espan=0.0, ndist='exp', ntail=13.0, nhi=75,
               spfrac=0.09, sphi=30.0, epsmax=0.25)
GROUP_HW = {.18: 0.7, .14: 0.7, .46: 0.1, .71: 0.03}
CFG = {t: dict(hw='auto') for t in DEC}
for t in (10, 23): CFG[t].update(path_order='c', lab='rand', eps=0.08)   # SP: planted S-path = planted cost order
for t in (6, 19): CFG[t].update(path_order='rho', prho=1.25)             # P6: path = independent Smith+noise order
for t in (9, 22): CFG[t].update(ndist='band75')
CFG[6].update(prho=1.15)
for t in (5, 8, 12, 18, 21, 25): CFG[t].update(espan=0.2)                # precedence pairs within 20% of n in c order
CFG[3].update(hw=0.1); CFG[7].update(hw=0.12); CFG[8].update(hw=0.08); CFG[21].update(hw=0.08)    # level-calibrated window widths

def cost_of(L, o, pin, pout, order):
    oo = o[order]; T = L + np.concatenate(([0], np.cumsum(oo)[:-1]))
    return int((pin[order]*T).sum() + (pout[order]*oo).sum())

def s_background(rng, n, fam, cfg):
    if fam in ('U', 'LR', 'RC'):
        if cfg['sdist'] == 'unif': return rng.integers(0, 100001, (n, n))/1000
        if cfg['sdist'] == 'mix':  # .6*U[0,100] + .4*U[0,75]
            return np.where(rng.random((n, n)) < .6, rng.integers(0, 100001, (n, n)), rng.integers(0, 75001, (n, n)))/1000
        # bimod: 'compatible' pairs U[80,100] w.p. .15, else U[0,70]: f75=.15 f25=.70 mean 43
        return np.where(rng.random((n, n)) < .15, rng.integers(80000, 100001, (n, n)), rng.integers(0, 70001, (n, n)))/1000
    if fam == 'P6': return rng.integers(0, 46001, (n, n))/1000                    # f25=.46, mean 23
    if fam == 'N':
        if cfg['ndist'] == 'band': return rng.integers(23500, 60001, (n, n))/1000  # f25=.96, f75=0, mean 42
        if cfg['ndist'] == 'band75':  # .96*U[25,75) + .04*U[0,25): f25=.96 f75=0 mean 48.5
            return np.where(rng.random((n, n)) < .04, rng.integers(0, 25000, (n, n)), rng.integers(25000, cfg['nhi']*1000, (n, n)))/1000
        S = np.where(rng.random((n, n)) < .04, rng.uniform(0, 25, (n, n)), np.minimum(100, 25 + rng.exponential(cfg['ntail'], (n, n))))
        return np.round(S, 3)                                                      # 25+Exp(13): f25=.96 f75=.02 mean 39
    if fam == 'SP':  # sparse: ~91% in [0,1], ~9% in [25, sphi]
        return np.where(rng.random((n, n)) < cfg['spfrac'], rng.integers(25000, int(cfg['sphi']*1000)+1, (n, n)),
                        rng.integers(0, 1001, (n, n)))/1000
    raise ValueError(fam)

def r_background(rng, n, fam, S, cfg):
    u = rng.integers(0, 1001, (n, n))/1000
    if fam == 'LR': return np.round(u*.14, 3)
    if fam == 'RC':  # risk-conflict: R increases with S (Rhi .65 / Rlo .22)
        return np.round(np.clip(.92*S/100 + rng.uniform(-.15, .15, (n, n)), 0, 1), 3)
    if fam == 'U' and cfg['sdist'] == 'bimodR':  # compatible pairs get lower risk
        return np.round(np.where(S >= 80, u*cfg['rcomp'], u*.95), 3)
    return np.round(u*(1 - cfg['rcorr']*S/100), 3)

class Inst:
    pass

def build(test, seed, cfg, eps):
    """Build instance with a given eps. Independent RNG streams so eps only moves c (and what hangs on it)."""
    n, mn, wf, slack, fam = DEC[test]
    # decoded slack is round(20*(B/Cs-1))/20: true value within +-0.025. If eps exceeds slack-1 the planted order is
    # Smith itself and B = Cs*(1+eps) (slack drifts up, at most to slack+0.024 -- see eps cap in make()).
    if slack <= 1.02: slack = 1.0
    R_ag, R_c, R_sr, R_path, R_e, R_w = (np.random.default_rng([seed, k]) for k in range(6))
    qmax = 1.0 if fam == 'SP' else cfg['qmax']
    q = np.round(R_ag.random(n)*qmax, 3)
    o = R_ag.integers(0, 50001, n); pin = R_ag.integers(1, 10001, n); pout = R_ag.integers(1, 10001, n)
    L = int(R_ag.integers(1, 200001))
    key = np.log((o+1)/pin); smith = np.argsort(key, kind='stable'); cs = cost_of(L, o, pin, pout, smith)
    target = slack*cs/(1+eps); z = R_c.standard_normal(n)
    order_for = lambda sig: np.argsort(key + sig*z, kind='stable')
    lo, hi = 0.0, 60.0
    if cost_of(L, o, pin, pout, smith) < target:
        for _ in range(36):
            mid = (lo+hi)/2
            if cost_of(L, o, pin, pout, order_for(mid)) <= target: lo = mid
            else: hi = mid
    c = order_for(lo); cc = cost_of(L, o, pin, pout, c)
    B = int(max(cc*(1+eps), slack*cs) if eps <= slack-1 else cc*(1+eps))
    perm = c.copy() if cfg['lab'] == 'c' else R_c.permutation(n)   # new label k = old agent perm[k]
    inv = np.empty(n, int); inv[perm] = np.arange(n)
    cpos = inv[c]; pos = np.empty(n, int); pos[cpos] = np.arange(n)
    S = s_background(R_sr, n, fam, cfg); R = r_background(R_sr, n, fam, S, cfg)
    if fam in ('P6', 'SP'):
        po = cfg['path_order']
        if po == 'rand': a = R_path.permutation(n)
        elif po == 'c': a = cpos
        elif po == 'rho':  # Smith key + noise, sigma bisected so cost(path) = prho*C_smith
            z2 = R_path.standard_normal(n); lo2, hi2 = 0.0, 60.0
            for _ in range(36):
                mid = (lo2+hi2)/2
                if cost_of(L, o, pin, pout, np.argsort(key + mid*z2, kind='stable')) <= cfg['prho']*cs: lo2 = mid
                else: hi2 = mid
            a = inv[np.argsort(key + lo2*z2, kind='stable')]
        elif po == 'func':  # random successor function (not a permutation): every row gets one high entry
            a = None; succ = (np.arange(n) + R_path.integers(1, n, n)) % n
        else: raise ValueError(po)
        lo_s, hi_s = cfg['pathS']
        pairs = list(zip(a[:-1], a[1:])) if a is not None else list(enumerate(succ))
        for u, v in pairs:
            S[u, v] = R_path.integers(int(lo_s*1000), int(hi_s*1000)+1)/1000
            R[u, v] = {'zero': 0.0, 'low': R_path.integers(0, 101)/1000, 'unif': R_path.integers(0, 1001)/1000}[cfg['pathR']]
    np.fill_diagonal(S, 0); np.fill_diagonal(R, 0)
    m = int(mn*n); edges = set()
    span = max(int(cfg['espan']*n), int(3*mn)+2)
    while len(edges) < m:
        if cfg['espan'] > 0:
            i = int(R_e.integers(0, n-1)); j = min(n-1, i + int(R_e.integers(1, span+1)))
        else: i, j = sorted(R_e.choice(n, 2, replace=False))
        edges.add((int(cpos[i]), int(cpos[j])))
    W = np.tile([0, n-1], (n, 1)); hwn = max(2, int(cfg['hw']*n))
    for u in R_w.choice(n, int(round(wf*n)), replace=False):
        k = pos[u]
        for _ in range(50):
            l, r = max(0, k-int(R_w.integers(1, hwn))), min(n-1, k+int(R_w.integers(1, hwn)))
            if l > 0 or r < n-1: break
        W[u] = (l, r)
    I = Inst(); I.__dict__.update(n=n, L=L, B=B, q=q[perm], o=o[perm], pin=pin[perm], pout=pout[perm], S=S, R=R,
                                  edges=np.array(sorted(edges), int).reshape(-1, 2), W=W, cpos=cpos, eps=eps, cs=cs)
    return I

def edf_eval(I):
    """probe1 EDF order and (X, C/B) with EDF points = X*exp(-C/B) if C<=B."""
    import stats as ST
    d = dict(n=I.n, L=I.L, B=I.B, q=I.q, o=I.o, pin=I.pin, pout=I.pout, S=I.S, R=I.R, edges=I.edges, W=I.W)
    p = ST.edf(d); n = I.n; Q = I.q.sum(); U = Q+100*(n-1)
    G = I.S[p[:-1], p[1:]].sum(); E = I.R[p[:-1], p[1:]].sum()
    return 100*(Q+G)/U*math.exp(-.002*E), ST.cost(d, p)/I.B

HW_GRID = (0.7, 0.5, 0.35, 0.25, 0.18, 0.12, 0.08, 0.05, 0.03, 0.02)

def make(test, seed, over=None, verbose=False):
    cfg = dict(DEFAULT); cfg.update(CFG.get(test, {})); cfg.update(over or {})
    sl = 1.0 if DEC[test][3] <= 1.02 else DEC[test][3]
    epshi = min(cfg['epsmax'], sl + 0.024 - 1)            # keep B/Cs inside the decoded slack bucket
    def target_of(I):
        X, cb = edf_eval(I)
        return (min(0.995, max(0.85, math.log(X/EDF_OFF[test]))) if EDF_OFF[test] > 0 else 1.003), cb
    if cfg['hw'] == 'auto':   # widest windows for which the probe1 EDF outcome is still reproducible
        for hw in HW_GRID:
            cfg['hw'] = hw
            if EDF_OFF[test] == 0 or cfg['eps'] != 'auto': break
            tgt, cb = target_of(build(test, seed, cfg, epshi))
            if cb <= tgt: break
    if cfg['eps'] != 'auto':
        I = build(test, seed, cfg, float(cfg['eps']))
    else:
        I = build(test, seed, cfg, 0.0); tgt, cb = target_of(I)
        lo, hi = 0.0, epshi
        if cb > tgt:
            for _ in range(12):
                mid = (lo+hi)/2; J = build(test, seed, cfg, mid); _, cb = target_of(J)
                if cb > tgt: lo = mid
                else: hi = mid
            # probe1 EDF feasible: smallest eps that reaches the target; infeasible: largest eps still over budget
            I = build(test, seed, cfg, hi if EDF_OFF[test] > 0 else lo)
        X, cb = edf_eval(I)
        if verbose: print(f'#{test} seed {seed}: hw={cfg["hw"]} eps={I.eps:.4f} EDF C/B={cb:.3f} target={tgt:.3f} EDFpts={X*math.exp(-cb) if cb <= 1 else 0:.2f}/{EDF_OFF[test]}', file=sys.stderr)
    n = I.n
    lines = [f'{n} {I.L} {I.B}'] + [f'{I.q[i]:.3f} {I.o[i]} {I.pin[i]} {I.pout[i]}' for i in range(n)]
    for M in (I.S, I.R): lines += [' '.join(f'{x:.3f}' for x in row) for row in M]
    lines += [str(len(I.edges))] + [f'{u+1} {v+1}' for u, v in I.edges] + [f'{l+1} {r+1}' for l, r in I.W]
    return '\n'.join(lines)+'\n', ' '.join(str(int(x)+1) for x in I.cpos)+'\n'

def parse_tests(s):
    out = []
    for part in s.split(','):
        if '-' in part: a, b = map(int, part.split('-')); out += list(range(a, b+1))
        else: out.append(int(part))
    return out

def parse_val(v):
    try: return float(v)
    except ValueError:
        if ',' in v: return tuple(float(x) for x in v.split(','))
        return v

if __name__ == '__main__':
    ap = argparse.ArgumentParser(); ap.add_argument('outdir', nargs='?', default=str(ROOT/'benchmarks/mirror2'))
    ap.add_argument('--seeds', default='1'); ap.add_argument('--tests', default='1-25'); ap.add_argument('--set', nargs='*', default=[])
    ap.add_argument('--tset', nargs='*', default=[], help='per-test overrides T:key=value')
    a = ap.parse_args(); out = Path(a.outdir); out.mkdir(parents=True, exist_ok=True)
    over = {k: parse_val(v) for k, v in (x.split('=', 1) for x in a.set)}
    tover = {}
    for x in a.tset:
        t, kv = x.split(':', 1); k, v = kv.split('=', 1); tover.setdefault(int(t), {})[k] = parse_val(v)
    for t in parse_tests(a.tests):
        for si, s in enumerate(int(x) for x in a.seeds.split(',')):
            o2 = dict(over); o2.update(tover.get(t, {}))
            txt, wit = make(t, 2291_000 + 100*t + s, o2, verbose=True)
            name = f't{t:02d}' + ('' if si == 0 else chr(ord('a')+si))
            (out/f'{name}.in').write_text(txt); (out/f'{name}.witness').write_text(wit)
