// All exchanges of two segments, any gap, length 1..LMAX.
// Order A L M R E -> A R M L E. Exact cost, gain, risk. Hits are
// rechecked by rebuilding the tour. Window and precedence are exact.
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cmath>
#include <iostream>
#include <vector>
using namespace std;
using ll = long long;

static int n, LMAX = 16;
static ll L0, B;
static double Q;
static vector<ll> o, pin, pout;
static vector<double> S, R;
static vector<int> succ_head, succ_to, pred_head, pred_to;
static vector<int> wl, wr, p, pos;
static vector<ll> PO, PP;

static int gc() {
    static char b[1 << 16];
    static int z = 0, i = 0;
    if (i >= z) {
        z = (int)fread(b, 1, sizeof b, stdin);
        i = 0;
        if (!z) return -1;
    }
    return b[i++];
}
static ll rd() {
    int c;
    do c = gc();
    while (c >= 0 && c <= 32);
    ll v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + c - '0';
        c = gc();
    }
    return v;
}
static double rf() {
    int c;
    do c = gc();
    while (c >= 0 && c <= 32);
    double x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    if (c == '.') {
        double d = 0.1;
        while ((c = gc()) >= '0' && c <= '9') {
            x += (c - '0') * d;
            d *= 0.1;
        }
    }
    return x;
}
static inline double gs(int u, int v) { return u < 0 || v < 0 ? 0 : S[(size_t)u * n + v]; }
static inline double gr(int u, int v) { return u < 0 || v < 0 ? 0 : R[(size_t)u * n + v]; }

static bool edge_into_range(int u, int lo, int hi) {
    for (int e = succ_head[u]; e < succ_head[u + 1]; e++) {
        int q = pos[succ_to[e]];
        if (q >= lo && q < hi) return true;
    }
    return false;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: bridge ORDER [LMAX]\n");
        return 2;
    }
    if (argc > 2) LMAX = atoi(argv[2]);
    n = (int)rd();
    L0 = rd();
    B = rd();
    o.resize(n);
    pin.resize(n);
    pout.resize(n);
    Q = 0;
    for (int i = 0; i < n; i++) {
        Q += rf();
        o[i] = rd();
        pin[i] = rd();
        pout[i] = rd();
    }
    S.resize((size_t)n * n);
    R.resize((size_t)n * n);
    for (size_t i = 0; i < S.size(); i++) S[i] = rf();
    for (size_t i = 0; i < R.size(); i++) R[i] = rf();
    int m = (int)rd();
    vector<int> su(m), sv(m), indeg(n);
    for (int i = 0; i < m; i++) {
        su[i] = (int)rd() - 1;
        sv[i] = (int)rd() - 1;
        indeg[sv[i]]++;
    }
    wl.resize(n);
    wr.resize(n);
    for (int i = 0; i < n; i++) {
        wl[i] = (int)rd() - 1;
        wr[i] = (int)rd() - 1;
    }
    vector<int> deg = indeg, topo;
    for (int i = 0; i < n; i++)
        if (!deg[i]) topo.push_back(i);
    for (size_t t = 0; t < topo.size(); t++)
        for (int i = 0; i < m; i++)
            if (su[i] == topo[t] && --deg[sv[i]] == 0) topo.push_back(sv[i]);
    if ((int)topo.size() == n) {
        vector<vector<int>> out(n);
        for (int i = 0; i < m; i++) out[su[i]].push_back(sv[i]);
        for (int u : topo)
            for (int v : out[u]) wl[v] = max(wl[v], wl[u] + 1);
        for (int t = n - 1; t >= 0; t--)
            for (int v : out[topo[t]]) wr[topo[t]] = min(wr[topo[t]], wr[v] - 1);
    }
    vector<vector<int>> outs(n), ins(n);
    for (int i = 0; i < m; i++) {
        outs[su[i]].push_back(sv[i]);
        ins[sv[i]].push_back(su[i]);
    }
    succ_head.assign(n + 1, 0);
    pred_head.assign(n + 1, 0);
    for (int i = 0; i < n; i++) succ_head[i + 1] = succ_head[i] + (int)outs[i].size();
    for (int i = 0; i < n; i++) pred_head[i + 1] = pred_head[i] + (int)ins[i].size();
    succ_to.resize(succ_head[n]);
    pred_to.resize(pred_head[n]);
    for (int i = 0; i < n; i++) {
        copy(outs[i].begin(), outs[i].end(), succ_to.begin() + succ_head[i]);
        copy(ins[i].begin(), ins[i].end(), pred_to.begin() + pred_head[i]);
    }
    p.resize(n);
    pos.resize(n);
    FILE* fo = fopen(argv[1], "r");
    if (!fo) return 2;
    for (int i = 0; i < n; i++) {
        if (fscanf(fo, "%d", &p[i]) != 1) return 2;
        p[i]--;
        pos[p[i]] = i;
    }
    fclose(fo);
    PO.assign(n + 1, 0);
    PP.assign(n + 1, 0);
    double G = 0, E = 0;
    ll C = 0, tok = L0;
    for (int k = 0; k < n; k++) {
        C += pin[p[k]] * tok + pout[p[k]] * o[p[k]];
        tok += o[p[k]];
        PO[k + 1] = PO[k] + o[p[k]];
        PP[k + 1] = PP[k] + pin[p[k]];
        if (k) {
            G += S[(size_t)p[k - 1] * n + p[k]];
            E += R[(size_t)p[k - 1] * n + p[k]];
        }
    }
    auto f_of = [&](ll c, double g, double e) { return log(Q + g) - (double)c / (double)B - 0.002 * e; };
    double F0 = f_of(C, G, E);
    auto fullF = [&](const vector<int>& q) {
        ll c = 0, tk = L0;
        double g = 0, e = 0;
        for (int k = 0; k < n; k++) {
            c += pin[q[k]] * tk + pout[q[k]] * o[q[k]];
            tk += o[q[k]];
            if (k) {
                g += gs(q[k - 1], q[k]);
                e += gr(q[k - 1], q[k]);
            }
        }
        return f_of(c, g, e);
    };
    // Verify the delta on 40 random exchanges against a full rebuild.
    int checks = 0, bad = 0;
    for (int it = 0; it < 40; it++) {
        int la = 1 + (it * 3) % LMAX;
        int lb = 1 + (it * 5) % LMAX;
        int a = (it * 17) % max(1, n - la - lb - 1);
        int c = a + la + 1 + (it % max(1, n - a - la - lb - 1));
        if (c + lb > n) continue;
        int b = a + la, d = c + lb;
        ll OB = PO[b] - PO[a], PB = PP[b] - PP[a];
        ll OC = PO[c] - PO[b], PC = PP[c] - PP[b];
        ll OD = PO[d] - PO[c], PD = PP[d] - PP[c];
        ll dC = PB * (OC + OD) + PC * (OD - OB) - PD * (OB + OC);
        int A = a ? p[a - 1] : -1, L0a = p[a], L1 = p[b - 1];
        int M0 = p[b], M1 = p[c - 1], R0a = p[c], R1 = p[d - 1], Z = d < n ? p[d] : -1;
        double dG = gs(A, R0a) + gs(R1, M0) + gs(M1, L0a) + gs(L1, Z) - gs(A, L0a) - gs(L1, M0) - gs(M1, R0a) - gs(R1, Z);
        double dE = gr(A, R0a) + gr(R1, M0) + gr(M1, L0a) + gr(L1, Z) - gr(A, L0a) - gr(L1, M0) - gr(M1, R0a) - gr(R1, Z);
        vector<int> q;
        q.reserve(n);
        q.insert(q.end(), p.begin(), p.begin() + a);
        q.insert(q.end(), p.begin() + c, p.begin() + d);
        q.insert(q.end(), p.begin() + b, p.begin() + c);
        q.insert(q.end(), p.begin() + a, p.begin() + b);
        q.insert(q.end(), p.begin() + d, p.end());
        double got = f_of(C + dC, G + dG, E + dE);
        double tru = fullF(q);
        checks++;
        if (fabs(got - tru) > 1e-6) bad++;
    }
    if (bad) {
        fprintf(stderr, "delta mismatch %d/%d\n", bad, checks);
        return 3;
    }
    fprintf(stderr, "delta ok %d  n=%d F0=%.8f LMAX=%d\n", checks, n, F0, LMAX);
    long long seen = 0, feas = 0, improve = 0;
    double best = 0;
    int bi = -1, bj = -1, bk = -1, bl = -1;
    for (int la = 1; la <= LMAX; la++) {
        for (int a = 0; a + la < n; a++) {
            int b = a + la;
            bool badL = false;
            for (int t = a; t < b && !badL; t++)
                for (int e = succ_head[p[t]]; e < succ_head[p[t] + 1]; e++) {
                    int q = pos[succ_to[e]];
                    if (q >= b) {
                        badL = true;
                        break;
                    }
                }
            // badL means some successor lies at or after b. Those may sit in M or R.
            // We still have to look; the per-move test is the real filter. Skip this prune.
            (void)badL;
            for (int lb = 1; lb <= LMAX; lb++) {
                for (int c = b + 1; c + lb <= n; c++) {
                    int d = c + lb;
                    seen++;
                    ll OB = PO[b] - PO[a], PB = PP[b] - PP[a];
                    ll OC = PO[c] - PO[b], PC = PP[c] - PP[b];
                    ll OD = PO[d] - PO[c], PD = PP[d] - PP[c];
                    ll dC = PB * (OC + OD) + PC * (OD - OB) - PD * (OB + OC);
                    if (C + dC > B) continue;
                    int A = a ? p[a - 1] : -1, L0a = p[a], L1 = p[b - 1];
                    int M0 = p[b], M1 = p[c - 1], R0a = p[c], R1 = p[d - 1], Z = d < n ? p[d] : -1;
                    double dG = gs(A, R0a) + gs(R1, M0) + gs(M1, L0a) + gs(L1, Z) - gs(A, L0a) - gs(L1, M0) - gs(M1, R0a) -
                                gs(R1, Z);
                    double dE = gr(A, R0a) + gr(R1, M0) + gr(M1, L0a) + gr(L1, Z) - gr(A, L0a) - gr(L1, M0) - gr(M1, R0a) -
                                gr(R1, Z);
                    double dF = f_of(C + dC, G + dG, E + dE) - F0;
                    if (dF <= 1e-12) continue;
                    int shL = d - b, shR = a - c, shM = (d - c) - (b - a);
                    bool ok = true;
                    for (int t = a; ok && t < b; t++) {
                        int np = t + shL;
                        int u = p[t];
                        if (np < wl[u] || np > wr[u]) ok = false;
                    }
                    for (int t = b; ok && t < c; t++) {
                        int np = t + shM;
                        int u = p[t];
                        if (np < wl[u] || np > wr[u]) ok = false;
                    }
                    for (int t = c; ok && t < d; t++) {
                        int np = t + shR;
                        int u = p[t];
                        if (np < wl[u] || np > wr[u]) ok = false;
                    }
                    if (!ok) continue;
                    for (int t = a; ok && t < b; t++)
                        if (edge_into_range(p[t], b, d)) ok = false;
                    for (int t = b; ok && t < c; t++)
                        if (edge_into_range(p[t], c, d)) ok = false;
                    if (!ok) continue;
                    feas++;
                    vector<int> q;
                    q.reserve(n);
                    q.insert(q.end(), p.begin(), p.begin() + a);
                    q.insert(q.end(), p.begin() + c, p.begin() + d);
                    q.insert(q.end(), p.begin() + b, p.begin() + c);
                    q.insert(q.end(), p.begin() + a, p.begin() + b);
                    q.insert(q.end(), p.begin() + d, p.end());
                    double tru = fullF(q) - F0;
                    if (tru > best) {
                        best = tru;
                        bi = a;
                        bj = b;
                        bk = c;
                        bl = d;
                    }
                    if (tru > 1e-12) improve++;
                }
            }
        }
        fprintf(stderr, "len %d seen=%lld feas=%lld improve=%lld best=%+.8f\n", la, seen, feas, improve, best);
    }
    printf("seen=%lld feas=%lld improve=%lld best_dF=%+.10f at %d %d %d %d\n", seen, feas, improve, best, bi, bj, bk, bl);
    return 0;
}
