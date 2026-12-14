#!/usr/bin/env python3
# feat.py DUMP.txt INSTANCE.in OUT.npz : per sampled state -> features (numpy) + labels
import sys, numpy as np
def load(path):
    a = np.array(open(path).read().split(), dtype=np.float64)
    n = int(a[0]); L = a[1]; B = a[2]; p = 3
    ag = a[p:p+4*n].reshape(n, 4); p += 4*n
    S = a[p:p+n*n].reshape(n, n); p += n*n
    R = a[p:p+n*n].reshape(n, n); p += n*n
    m = int(a[p]); p += 1
    E = a[p:p+2*m].reshape(m, 2).astype(int)-1; p += 2*m
    lr = a[p:p+2*n].reshape(n, 2).astype(int)-1
    return n, L, B, ag, S, R, E, lr

def main(dump, inst, out):
    n, L, B, ag, S, R, E, lr = load(inst)
    Q = ag[:, 0].sum(); O = ag[:, 1]; PI = ag[:, 2]
    lines = open(dump).read().split('\n')
    run = lines[0].split(); kv = dict(zip(run[1::2], run[2::2]))
    Gest = float(kv['Gest']); lam = float(kv['lam']); win = list(map(int, lines[1].split()[1:]))
    alpha = 1.0/max(1.0, Q+Gest)
    W = alpha*S - .002*R
    np.fill_diagonal(W, -1e9)
    # global ranks
    smr = np.argsort(O/PI, kind='stable'); srank = np.empty(n, int); srank[smr] = np.arange(n)
    preds = [[] for _ in range(n)]; succs = [[] for _ in range(n)]
    for u, v in E: preds[v].append(u); succs[u].append(v)
    npred = np.array([len(x) for x in preds])
    # tightened windows (as in the solver)
    indeg = np.array([len(x) for x in preds]); top = [i for i in range(n) if indeg[i] == 0]
    for t_ in top:
        for v in succs[t_]:
            indeg[v] -= 1
            if indeg[v] == 0: top.append(v)
    lt = lr[:, 0].copy(); rt = lr[:, 1].copy()
    if len(top) == n:
        for u in top:
            for v in succs[u]: lt[v] = max(lt[v], lt[u]+1)
        for u in reversed(top):
            for v in succs[u]: rt[u] = min(rt[u], rt[v]-1)
    # top-k global partners
    Wd = W.copy()
    topOut = np.argsort(-Wd, axis=1)[:, :5]   # x -> best successors
    topIn = np.argsort(-Wd, axis=0)[:5, :].T  # x -> best predecessors
    gBestIn = Wd.max(axis=0); gBestOut = Wd.max(axis=1)
    winpos = {}
    for k, x in enumerate(win): winpos[x] = k
    import subprocess
    apl = subprocess.run(['./bin/apfeat', inst, dump], capture_output=True, text=True).stdout.split('\n')
    rows = []; names = None; si = 0
    for ln in lines[2:]:
        if not ln.startswith('ST'): continue
        t = ln.split(); ip = t.index('P')
        d, rank, nu, we = map(int, t[1:5]); pm, pval = float(t[5]), float(t[6]); pcost = int(t[7]); wt, reg, hb, agv, A, HO = map(float, t[8:14])
        labs = {}
        for z in t[14:ip:2]: pass
        j = 14
        while j < ip: labs[t[j]] = float(t[j+1]); j += 2
        pre = list(map(int, t[ip+1:]))
        P = np.zeros(n, bool); P[pre] = True; U = ~P; last = pre[-1]
        Ui = np.nonzero(U)[0]; m = len(Ui)
        f = {}
        f['pm'] = pm
        f['cost'] = -(pcost+reg)/B*lam
        f['val_st'] = pval+wt
        f['hb'] = hb - agv
        f['A'] = A; f['HO'] = HO
        pa = np.array(pre)
        f['true_lin'] = W[pa[:-1], pa[1:]].sum() if len(pa) > 1 else 0.0
        # remaining best links (unbanded)
        if m > 0:
            sub = W[np.ix_(Ui, Ui)]
            inc = np.vstack([W[last, Ui][None, :], sub])          # preds: last + U
            srt_in = -np.sort(-inc, axis=0)
            f['bIn'] = srt_in[0].sum(); f['bIn2'] = srt_in[1].sum() if inc.shape[0] > 1 else 0
            f['bIn3m'] = srt_in[:3].mean(axis=0).sum()
            srt_out = -np.sort(-sub, axis=1) if m > 1 else np.zeros((m, 2))
            f['bOut'] = srt_out[:, 0].sum() if m > 1 else 0
            f['bOut2'] = srt_out[:, 1].sum() if m > 2 else 0
            f['bOut3m'] = srt_out[:, :3].mean(axis=1).sum() if m > 1 else 0
            f['lastBest'] = W[last, Ui].max(); f['lastBest2'] = np.sort(W[last, Ui])[-2] if m > 1 else 0
            # contention: how many x share the same best successor
            if m > 1:
                arg = np.argmax(sub, axis=1); cnt = np.bincount(arg, minlength=m)
                f['contOut'] = (cnt[cnt > 1]-1).sum()
                gap = srt_out[:, 0]-srt_out[:, 1]
                f['contGap'] = gap[cnt[arg] > 1].sum()
                argi = np.argmax(inc, axis=0); ci = np.bincount(argi, minlength=m+1)
                f['contIn'] = (ci[ci > 1]-1).sum()
            else:
                f['contOut'] = f['contGap'] = f['contIn'] = 0
            # orphans vs global top partners
            avail = U.copy(); availIn = U.copy(); availIn[last] = True
            for k in (1, 3, 5):
                f['orphIn%d' % k] = (~availIn[topIn[Ui, :k]]).all(axis=1).sum()
                f['orphOut%d' % k] = (~avail[topOut[Ui, :k]]).all(axis=1).sum()
            f['lostIn'] = (gBestIn[Ui] - srt_in[0]).sum()
            f['lostOut'] = (gBestOut[Ui] - srt_out[:, 0]).sum() if m > 1 else 0
        else:
            for k in ['bIn', 'bIn2', 'bIn3m', 'bOut', 'bOut2', 'bOut3m', 'lastBest', 'lastBest2', 'contOut', 'contGap', 'contIn', 'lostIn', 'lostOut'] + ['orph%s%d' % (a, k) for a in ('In', 'Out') for k in (1, 3, 5)]:
                f[k] = 0
        # Smith carry
        f['debtN'] = (U & (srank < d)).sum(); f['debtO'] = O[U & (srank < d)].sum()/O.mean(); f['debtP'] = PI[U & (srank < d)].sum()/PI.mean()
        f['advN'] = (P & (srank >= d)).sum(); f['advO'] = O[P & (srank >= d)].sum()/O.mean(); f['advP'] = PI[P & (srank >= d)].sum()/PI.mean()
        f['rkdev'] = np.abs(srank[pa]-np.arange(d)).mean()
        f['minRank'] = d - (np.argmax(U[smr]) if m > 0 else n)
        # windows / precedence
        f['urg'] = (U & (lr[:, 1] < d+10)).sum(); f['urg30'] = (U & (lr[:, 1] < d+30)).sum()
        ru = rt[U]-d
        for K in (3, 5, 10, 20, 30, 50, 80): f['u%d' % K] = (ru < K).sum()
        f['uinv'] = (1.0/(np.maximum(ru, 0)+1)).sum(); f['uexp10'] = np.exp(-np.maximum(ru, 0)/10).sum(); f['uexp30'] = np.exp(-np.maximum(ru, 0)/30).sum()
        cs = np.bincount(np.clip(ru, 0, n), minlength=n+1).cumsum()   # unplaced with deadline <= d+j
        rp = np.maximum(ru, 0)
        f['uinv16'] = (1.0/(rp[rp < 16]+1)).sum(); f['uinv32'] = (1.0/(rp[rp < 32]+1)).sum(); f['uinv64'] = (1.0/(rp[rp < 64]+1)).sum()
        f['ulin32'] = np.maximum(0, 1-rp/32).sum(); f['uinv2'] = (1.0/(rp+1)**2).sum(); f['usqrt'] = (1.0/np.sqrt(rp+1)).sum()
        f['minslack'] = (np.arange(1, n+2) - cs)[:max(1, n-d)].min()
        f['lfree'] = (lt[U] > d).sum()
        f['frontier'] = sum(1 for x in Ui if all(P[y] for y in preds[x]))
        # agreement with the round winner prefix
        f['winov'] = sum(1 for x in pre if winpos[x] < d)/d
        aw, ac = apl[si].split(); si += 1; f['ap'] = float(aw); f['apcyc'] = float(ac)
        f['rank'] = rank; f['rlog'] = np.log1p(rank); f['kept'] = float(rank < we)
        if names is None: names = list(f.keys()); lnames = sorted(labs.keys())
        rows.append(([f[k] for k in names], [labs[k] for k in lnames], d))
    X = np.array([r[0] for r in rows]); Y = np.array([r[1] for r in rows]); Dp = np.array([r[2] for r in rows])
    np.savez(out, X=X, Y=Y, D=Dp, names=np.array(names), lnames=np.array(lnames), n=n, winobj=float(kv['obj']))

if __name__ == '__main__':
    main(*sys.argv[1:4])
