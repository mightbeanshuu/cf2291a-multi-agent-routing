# sub.py make INSTANCE ORDER FRAC OUTINST OUTMAP : sub-instance = last agent of the prefix + the remaining suffix set,
#   with exact constants so the solver's objective equals the full objective up to constants:
#   L0' = L0 + O-mass of the prefix before x; Q' spread so that sum Q' = Qtot + G_prefix (synergy weight 1/(Q+G) preserved);
#   B' = B (cost weight preserved); x forced to position 1; windows shifted; precedence restricted.
# sub.py splice INSTANCE ORDER FRAC MAP SUBOUT OUT
import sys
def rd(f):
    t = open(f).read().split(); return t
def main():
    mode = sys.argv[1]; inst = sys.argv[2]; order = [int(x)-1 for x in open(sys.argv[3]).read().split()]; frac = float(sys.argv[4])
    t = rd(inst); n = int(t[0]); L0 = int(t[1]); B = int(t[2])
    A = [t[3+4*i:7+4*i] for i in range(n)]; p = 3+4*n
    S = [t[p+i*n:p+(i+1)*n] for i in range(n)]; p += n*n
    R = [t[p+i*n:p+(i+1)*n] for i in range(n)]; p += n*n
    m = int(t[p]); p += 1; E = [(int(t[p+2*i])-1, int(t[p+2*i+1])-1) for i in range(m)]; p += 2*m
    W = [(int(t[p+2*i]), int(t[p+2*i+1])) for i in range(n)]
    k0 = int(n*(1-frac))            # prefix = order[:k0]; x = order[k0-1] kept as first agent of the sub-instance
    sub = order[k0-1:]; ns = len(sub); idx = {a: i for i, a in enumerate(sub)}
    if mode == 'make':
        L0s = L0 + sum(int(A[a][1]) for a in order[:k0-1])
        Qtot = sum(float(A[a][0]) for a in range(n)); Gp = sum(float(S[order[k]][order[k+1]]) for k in range(k0-2))
        qv = (Qtot + Gp)/ns
        out = [f"{ns} {L0s} {B}"]
        for a in sub: out.append(f"{qv:.6f} {A[a][1]} {A[a][2]} {A[a][3]}")
        for a in sub: out.append(' '.join(S[a][b] for b in sub))
        for a in sub: out.append(' '.join(R[a][b] for b in sub))
        es = [(idx[u], idx[v]) for u, v in E if u in idx and v in idx]
        out.append(str(len(es))); out += [f"{u+1} {v+1}" for u, v in es]
        sh = k0-1
        for i, a in enumerate(sub):
            if i == 0: out.append("1 1")
            else:
                l, r = W[a]; out.append(f"{max(2, l-sh)} {min(ns, r-sh)}")
        open(sys.argv[5], 'w').write('\n'.join(out)+'\n')
    else:
        so = [int(x)-1 for x in open(sys.argv[5]).read().split()]
        full = order[:k0-1] + [sub[i] for i in so]
        assert sorted(full) == list(range(n)) and full[k0-1] == order[k0-1]
        open(sys.argv[6], 'w').write(' '.join(str(a+1) for a in full)+'\n')
main()
