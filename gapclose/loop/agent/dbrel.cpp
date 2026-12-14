// Iterated double-bridge kicks + best-improvement relocation.
// Kick: non-reversing double-bridge that inserts a per-node top-8 synergy edge
// (S only), cuts anywhere in the tour. Not a prefix beam, not a cooling anneal.
// Then steepest relocation of one agent into the feasible slot that maximises
// F = log(Q+G) - Cost/B - 0.002*E. Windows, precedence and Cost<=B stay hard.
// Budget: DB_LIMIT seconds wall (default 20). Seed order: argv init file.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

static int gc() {
    static char b[1 << 16];
    static size_t p = 0, z = 0;
    if (p == z) {
        z = fread(b, 1, sizeof b, stdin);
        p = 0;
        if (!z) return -1;
    }
    return b[p++];
}
static double num() {
    int c;
    do c = gc();
    while (c >= 0 && c <= 32);
    int sig = 1;
    if (c == '-') {
        sig = -1;
        c = gc();
    }
    long long v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + c - '0';
        c = gc();
    }
    double x = (double)v;
    if (c == '.') {
        double d = .1;
        while ((c = gc()) >= '0' && c <= '9') {
            x += (c - '0') * d;
            d *= .1;
        }
    }
    return sig * x;
}
static long long numll() { return llround(num()); }

struct Rng {
    uint64_t s;
    explicit Rng(uint64_t seed) : s(seed ? seed : 0x9E3779B97F4A7C15ULL) {}
    uint32_t next() {
        s ^= s << 7;
        s ^= s >> 9;
        return (uint32_t)(s >> 11);
    }
    int operator()(int m) {
        if (m <= 1) return 0;
        return (int)(((uint64_t)next() * (uint32_t)m) >> 32);
    }
};

static int n, m;
static long long L0, B;
static double Q;
static vector<long long> o, pin, pout;
static vector<double> S, R;
static vector<vector<int>> succ, pred;
static vector<int> wl, wr;
static vector<int> p, pos, bestP;
static vector<long long> PO, PP;
static long long C;
static double G, E;
static double bestF;
static chrono::steady_clock::time_point T0;
static double LIMIT;
static Rng rng(1);

static double elapsed() {
    return chrono::duration<double>(chrono::steady_clock::now() - T0).count();
}
static inline double Sg(int a, int b) { return S[(size_t)a * n + b]; }
static inline double Rg(int a, int b) { return R[(size_t)a * n + b]; }

static double trueF() {
    return log(Q + G) - (double)C / (double)B - 0.002 * E;
}
static double pointsOf(double g, long long cost, double e) {
    double U = Q + 100.0 * (n - 1);
    return 100.0 * (Q + g) / U * exp(-(double)cost / (double)B) * exp(-0.002 * e);
}

static void recompute() {
    PO[0] = PP[0] = 0;
    for (int k = 0; k < n; k++) {
        pos[p[k]] = k;
        PO[k + 1] = PO[k] + o[p[k]];
        PP[k + 1] = PP[k] + pin[p[k]];
    }
    __int128 cost = 0, ctx = L0;
    G = 0;
    E = 0;
    for (int k = 0; k < n; k++) {
        int a = p[k];
        cost += (__int128)pin[a] * ctx + (__int128)pout[a] * o[a];
        ctx += o[a];
        if (k + 1 < n) {
            G += Sg(a, p[k + 1]);
            E += Rg(a, p[k + 1]);
        }
    }
    C = (long long)cost;
}

static bool windows_of(const vector<int>& q) {
    for (int k = 0; k < n; k++) {
        int a = q[k];
        if (k < wl[a] || k > wr[a]) return false;
    }
    return true;
}
static bool prec_of(const vector<int>& q) {
    vector<int> ps(n);
    for (int k = 0; k < n; k++) ps[q[k]] = k;
    for (int u = 0; u < n; u++)
        for (int v : succ[u])
            if (ps[u] >= ps[v]) return false;
    return true;
}
static void metrics(const vector<int>& q, long long& cost, double& g, double& e) {
    __int128 cc = 0, ctx = L0;
    g = 0;
    e = 0;
    for (int k = 0; k < n; k++) {
        int a = q[k];
        cc += (__int128)pin[a] * ctx + (__int128)pout[a] * o[a];
        ctx += o[a];
        if (k + 1 < n) {
            g += Sg(a, q[k + 1]);
            e += Rg(a, q[k + 1]);
        }
    }
    cost = (long long)cc;
}

static bool bridge_delta(int a, int b, int c, int d, long long& dC, double& dG, double& dE) {
    if (!(0 <= a && a < b && b < c && c < d && d <= n)) return false;
    long long OB = PO[b] - PO[a], OC = PO[c] - PO[b], OD = PO[d] - PO[c];
    long long PB = PP[b] - PP[a], PC = PP[c] - PP[b], PD = PP[d] - PP[c];
    __int128 dc = (__int128)OD * (PB + PC) - (__int128)OB * (PC + PD) + (__int128)OC * (PB - PD);
    if (dc > LLONG_MAX || dc < LLONG_MIN) return false;
    dC = (long long)dc;
    dG = 0;
    dE = 0;
    auto acc = [&](int u, int v, int s) {
        dG += s * Sg(u, v);
        dE += s * Rg(u, v);
    };
    if (a > 0) {
        acc(p[a - 1], p[c], +1);
        acc(p[a - 1], p[a], -1);
    }
    acc(p[d - 1], p[b], +1);
    acc(p[b - 1], p[b], -1);
    acc(p[c - 1], p[a], +1);
    acc(p[c - 1], p[c], -1);
    if (d < n) {
        acc(p[b - 1], p[d], +1);
        acc(p[d - 1], p[d], -1);
    }
    return true;
}

static bool windows_bridge(int a, int b, int c, int d) {
    int shiftD = c - a;
    for (int k = c; k < d; k++) {
        int nk = k - shiftD;
        if (nk < wl[p[k]] || nk > wr[p[k]]) return false;
    }
    int shiftB = d - b;
    for (int k = a; k < b; k++) {
        int nk = k + shiftB;
        if (nk < wl[p[k]] || nk > wr[p[k]]) return false;
    }
    int shiftC = (d - c) - (b - a);
    for (int k = b; k < c; k++) {
        int nk = k + shiftC;
        if (nk < wl[p[k]] || nk > wr[p[k]]) return false;
    }
    return true;
}
static bool prec_bridge(int a, int b, int c, int d) {
    for (int k = a; k < b; k++)
        for (int v : succ[p[k]]) {
            int pv = pos[v];
            if (pv >= b && pv < d) return false;
        }
    for (int k = b; k < c; k++)
        for (int v : succ[p[k]]) {
            int pv = pos[v];
            if (pv >= c && pv < d) return false;
        }
    return true;
}

static vector<int> bridge_perm(int a, int b, int c, int d) {
    vector<int> np;
    np.reserve(n);
    np.insert(np.end(), p.begin(), p.begin() + a);
    np.insert(np.end(), p.begin() + c, p.begin() + d);
    np.insert(np.end(), p.begin() + b, p.begin() + c);
    np.insert(np.end(), p.begin() + a, p.begin() + b);
    np.insert(np.end(), p.begin() + d, p.end());
    return np;
}

// Final index `to` after removing `from` (erase then insert).
static bool reloc_delta(int from, int to, long long& dC, double& dG, double& dE) {
    if (from == to || from < 0 || to < 0 || from >= n || to >= n) return false;
    int x = p[from];
    if (to > from) {
        long long OM = PO[to + 1] - PO[from + 1];
        long long PM = PP[to + 1] - PP[from + 1];
        __int128 dc = (__int128)pin[x] * OM - (__int128)o[x] * PM;
        if (dc > LLONG_MAX || dc < LLONG_MIN) return false;
        dC = (long long)dc;
        int Bnode = p[from + 1];
        int Z = p[to];
        int A = from ? p[from - 1] : -1;
        int D = to + 1 < n ? p[to + 1] : -1;
        dG = Sg(Z, x) - Sg(x, Bnode);
        dE = Rg(Z, x) - Rg(x, Bnode);
        if (A >= 0) {
            dG += Sg(A, Bnode) - Sg(A, x);
            dE += Rg(A, Bnode) - Rg(A, x);
        }
        if (D >= 0) {
            dG += Sg(x, D) - Sg(Z, D);
            dE += Rg(x, D) - Rg(Z, D);
        }
    } else {
        long long OM = PO[from] - PO[to];
        long long PM = PP[from] - PP[to];
        __int128 dc = (__int128)o[x] * PM - (__int128)pin[x] * OM;
        if (dc > LLONG_MAX || dc < LLONG_MIN) return false;
        dC = (long long)dc;
        int Y = p[to];
        int W = p[from - 1];
        int A = to ? p[to - 1] : -1;
        int Bn = from + 1 < n ? p[from + 1] : -1;
        dG = Sg(x, Y) - Sg(W, x);
        dE = Rg(x, Y) - Rg(W, x);
        if (A >= 0) {
            dG += Sg(A, x) - Sg(A, Y);
            dE += Rg(A, x) - Rg(A, Y);
        }
        if (Bn >= 0) {
            dG += Sg(W, Bn) - Sg(x, Bn);
            dE += Rg(W, Bn) - Rg(x, Bn);
        }
    }
    return true;
}

static bool reloc_windows_prec(int from, int to) {
    int x = p[from];
    if (to < wl[x] || to > wr[x]) return false;
    if (to > from) {
        for (int k = from + 1; k <= to; k++) {
            int nk = k - 1;
            if (nk < wl[p[k]] || nk > wr[p[k]]) return false;
        }
        for (int v : succ[x]) {
            int pv = pos[v];
            if (pv > from && pv <= to) return false;
        }
    } else {
        for (int k = to; k < from; k++) {
            int nk = k + 1;
            if (nk < wl[p[k]] || nk > wr[p[k]]) return false;
        }
        for (int v : pred[x]) {
            int pv = pos[v];
            if (pv >= to && pv < from) return false;
        }
    }
    return true;
}

static vector<int> reloc_perm(int from, int to) {
    vector<int> q = p;
    int x = q[from];
    q.erase(q.begin() + from);
    q.insert(q.begin() + to, x);
    return q;
}

static int run_checks() {
    int bad = 0, testedR = 0, testedB = 0;
    auto near = [](double a, double b) { return fabs(a - b) <= 1e-6 * max(1.0, fabs(b)); };
    for (int t = 0; t < 400; t++) {
        int from = rng(n), to = rng(n);
        if (from == to) continue;
        long long dC;
        double dG, dE;
        if (!reloc_delta(from, to, dC, dG, dE)) {
            bad++;
            continue;
        }
        vector<int> q = reloc_perm(from, to);
        long long cost;
        double g, e;
        metrics(q, cost, g, e);
        testedR++;
        if (cost - C != dC || !near(g - G, dG) || !near(e - E, dE)) {
            fprintf(stderr, "RELOC mismatch from %d to %d dC %lld got %lld dG %.6f got %.6f dE %.6f got %.6f\n",
                    from, to, dC, cost - C, dG, g - G, dE, e - E);
            bad++;
            if (bad > 8) break;
        }
        bool ok = reloc_windows_prec(from, to);
        bool okB = windows_of(q) && prec_of(q);
        if (ok != okB) {
            fprintf(stderr, "RELOC feas mismatch from %d to %d form %d brute %d\n", from, to, (int)ok, (int)okB);
            bad++;
        }
    }
    for (int t = 0; t < 300; t++) {
        int a = rng(n - 3);
        int b = a + 1 + rng(n - 2 - a);
        int c = b + 1 + rng(n - 1 - b);
        int d = c + 1 + rng(n - c);
        long long dC;
        double dG, dE;
        if (!bridge_delta(a, b, c, d, dC, dG, dE)) {
            bad++;
            continue;
        }
        vector<int> q = bridge_perm(a, b, c, d);
        if ((int)q.size() != n) {
            bad++;
            continue;
        }
        long long cost;
        double g, e;
        metrics(q, cost, g, e);
        testedB++;
        if (cost - C != dC || !near(g - G, dG) || !near(e - E, dE)) {
            fprintf(stderr, "BRIDGE mismatch %d %d %d %d dC %lld got %lld dG %.6f got %.6f\n", a, b, c, d, dC,
                    cost - C, dG, g - G);
            bad++;
            if (bad > 8) break;
        }
        bool ok = windows_bridge(a, b, c, d) && prec_bridge(a, b, c, d);
        bool okB = windows_of(q) && prec_of(q);
        if (ok != okB) {
            fprintf(stderr, "BRIDGE feas mismatch %d %d %d %d form %d brute %d\n", a, b, c, d, (int)ok, (int)okB);
            bad++;
        }
    }
    fprintf(stderr, "CHECK reloc %d bridge %d bad %d\n", testedR, testedB, bad);
    return bad ? 1 : 0;
}

static const int K = 8;
static vector<int> cand;

static void build_cand() {
    cand.assign((size_t)n * K, 0);
    vector<int> id(n);
    for (int u = 0; u < n; u++) {
        int c = 0;
        for (int v = 0; v < n; v++)
            if (v != u) id[c++] = v;
        int k = min(K, c);
        partial_sort(id.begin(), id.begin() + k, id.begin() + c, [&](int a, int b) {
            double sa = Sg(u, a), sb = Sg(u, b);
            if (sa != sb) return sa > sb;
            double ra = Rg(u, a), rb = Rg(u, b);
            if (ra != rb) return ra < rb;
            return a < b;
        });
        for (int t = 0; t < k; t++) cand[(size_t)u * K + t] = id[t];
    }
}

struct Mv {
    int from = -1, to = -1;
    long long dC = 0;
    double dG = 0, dE = 0, dF = 0;
};

static void consider_reloc(Mv& best, int from, int to, long long dC, double dG, double dE) {
    __int128 nC = (__int128)C + dC;
    if (nC < 0 || nC > B) return;
    double H = Q + G;
    if (H + dG <= 1e-9) return;
    double pen = (double)dC / (double)B + 0.002 * dE;
    double lin = dG / H - pen;
    if (lin <= best.dF) return;
    double dF = log1p(dG / H) - pen;
    if (dF > best.dF) best = Mv{from, to, dC, dG, dE, dF};
}

static Mv best_reloc() {
    Mv best;
    static vector<int> succStamp, predStamp;
    if ((int)succStamp.size() != n) {
        succStamp.assign(n, 0);
        predStamp.assign(n, 0);
    }
    int gen = 1;
    for (int from = 0; from < n; from++) {
        if ((from & 31) == 0 && elapsed() >= LIMIT) break;
        int x = p[from];
        if (++gen == 0) {
            fill(succStamp.begin(), succStamp.end(), 0);
            fill(predStamp.begin(), predStamp.end(), 0);
            gen = 1;
        }
        for (int v : succ[x]) succStamp[v] = gen;
        for (int v : pred[x]) predStamp[v] = gen;
        if (from + 1 < n) {
            int Bnode = p[from + 1];
            int A = from ? p[from - 1] : -1;
            long long OM = 0, PM = 0;
            long long px = pin[x], ox = o[x];
            for (int to = from + 1; to < n; to++) {
                int y = p[to];
                if (to > wr[x]) break;
                if (to - 1 < wl[y]) break;
                if (succStamp[y] == gen) break;
                OM += o[y];
                PM += pin[y];
                __int128 dcw = (__int128)px * OM - (__int128)ox * PM;
                if (dcw > LLONG_MAX || dcw < LLONG_MIN) continue;
                long long dC = (long long)dcw;
                int Z = y;
                int D = to + 1 < n ? p[to + 1] : -1;
                double dG = Sg(Z, x) - Sg(x, Bnode);
                double dE = Rg(Z, x) - Rg(x, Bnode);
                if (A >= 0) {
                    dG += Sg(A, Bnode) - Sg(A, x);
                    dE += Rg(A, Bnode) - Rg(A, x);
                }
                if (D >= 0) {
                    dG += Sg(x, D) - Sg(Z, D);
                    dE += Rg(x, D) - Rg(Z, D);
                }
                consider_reloc(best, from, to, dC, dG, dE);
            }
        }
        if (from > 0) {
            long long OM = 0, PM = 0;
            long long px = pin[x], ox = o[x];
            int W = p[from - 1];
            int Bn = from + 1 < n ? p[from + 1] : -1;
            for (int to = from - 1; to >= 0; --to) {
                int y = p[to];
                if (to < wl[x]) break;
                if (to + 1 > wr[y]) break;
                if (predStamp[y] == gen) break;
                OM += o[y];
                PM += pin[y];
                __int128 dcw = (__int128)ox * PM - (__int128)px * OM;
                if (dcw > LLONG_MAX || dcw < LLONG_MIN) continue;
                long long dC = (long long)dcw;
                int Y = y;
                int A = to ? p[to - 1] : -1;
                double dG = Sg(x, Y) - Sg(W, x);
                double dE = Rg(x, Y) - Rg(W, x);
                if (A >= 0) {
                    dG += Sg(A, x) - Sg(A, Y);
                    dE += Rg(A, x) - Rg(A, Y);
                }
                if (Bn >= 0) {
                    dG += Sg(W, Bn) - Sg(x, Bn);
                    dE += Rg(W, Bn) - Rg(x, Bn);
                }
                consider_reloc(best, from, to, dC, dG, dE);
            }
        }
    }
    return best;
}

static void apply_reloc(int from, int to) {
    int x = p[from];
    p.erase(p.begin() + from);
    p.insert(p.begin() + to, x);
}

static void note_best() {
    double f = trueF();
    if (C <= B && f > bestF) {
        bestF = f;
        bestP = p;
    }
}

static int descent(int cap) {
    int moves = 0;
    while (moves < cap && elapsed() < LIMIT) {
        Mv mv = best_reloc();
        if (mv.from < 0 || mv.dF <= 1e-12) break;
        double before = trueF();
        vector<int> old = p;
        apply_reloc(mv.from, mv.to);
        recompute();
        double after = trueF();
        if (!(C <= B && windows_of(p) && prec_of(p) && after > before + 1e-12)) {
            p.swap(old);
            recompute();
            break;
        }
        note_best();
        moves++;
    }
    return moves;
}

// Length in 1..maxL. Mostly short (1..8); sometimes the whole legal range (anywhere).
static int sample_len(int maxL) {
    if (maxL < 1) return -1;
    if ((rng.next() % 10) < 7) {
        int cap = maxL < 8 ? maxL : 8;
        return 1 + rng(cap);
    }
    return 1 + rng(maxL);
}

static bool propose(int type, int u, int v, int& a, int& b, int& c, int& d) {
    int iu = pos[u], iv = pos[v];
    if (iv == iu + 1) return false;
    if (type == 0) {
        // A-D realises u -> v (v currently after u).
        if (iv < iu + 3) return false;
        a = iu + 1;
        c = iv;
        int lenB = sample_len(c - a - 1);
        int lenD = sample_len(n - c);
        if (lenB < 0 || lenD < 0) return false;
        b = a + lenB;
        d = c + lenD;
    } else if (type == 1) {
        // B-E realises u -> v.
        if (iv < iu + 3) return false;
        b = iu + 1;
        d = iv;
        int lenB = sample_len(b);
        int lenC = sample_len(d - b - 1);
        if (lenB < 0 || lenC < 0) return false;
        a = b - lenB;
        c = b + lenC;
    } else if (type == 2) {
        // C-B realises u -> v (v currently before u).
        if (iu + 1 >= n || iu < iv + 1) return false;
        a = iv;
        c = iu + 1;
        if (c < a + 2) return false;
        int lenB = sample_len(c - a - 1);
        int lenD = sample_len(n - c);
        if (lenB < 0 || lenD < 0) return false;
        b = a + lenB;
        d = c + lenD;
    } else {
        // D-C realises u -> v.
        if (iu < iv + 1 || iv < 1 || iu + 1 > n) return false;
        b = iv;
        d = iu + 1;
        if (d < b + 2) return false;
        int lenB = sample_len(b);
        int lenC = sample_len(d - b - 1);
        if (lenB < 0 || lenC < 0) return false;
        a = b - lenB;
        c = b + lenC;
    }
    return 0 <= a && a < b && b < c && c < d && d <= n;
}

static bool kick() {
    for (int att = 0; att < 6000 && elapsed() < LIMIT; att++) {
        int u = rng(n);
        int v = cand[(size_t)u * K + rng(K)];
        int a, b, c, d;
        if (!propose(rng(4), u, v, a, b, c, d)) continue;
        long long dC;
        double dG, dE;
        if (!bridge_delta(a, b, c, d, dC, dG, dE)) continue;
        __int128 nC = (__int128)C + dC;
        if (nC < 0 || nC > B) continue;
        if (Q + G + dG <= 1e-9) continue;
        if (!windows_bridge(a, b, c, d) || !prec_bridge(a, b, c, d)) continue;
        p = bridge_perm(a, b, c, d);
        recompute();
        if (C > B || !windows_of(p) || !prec_of(p)) return false;
        return true;
    }
    return false;
}

static bool load_init(const char* path) {
    FILE* f = fopen(path, "r");
    if (!f) return false;
    p.assign(n, 0);
    for (int k = 0; k < n; k++) {
        int x;
        if (fscanf(f, "%d", &x) != 1) {
            fclose(f);
            return false;
        }
        p[k] = x - 1;
    }
    fclose(f);
    vector<char> seen(n, 0);
    for (int k = 0; k < n; k++) {
        if (p[k] < 0 || p[k] >= n || seen[p[k]]) return false;
        seen[p[k]] = 1;
    }
    return true;
}

int main(int argc, char** argv) {
    if (argc != 3) {
        fprintf(stderr, "usage: dbrel instance.in init.out\n");
        return 2;
    }
    FILE* in = freopen(argv[1], "r", stdin);
    if (!in) {
        fprintf(stderr, "cannot open %s\n", argv[1]);
        return 2;
    }
    n = (int)numll();
    L0 = numll();
    B = numll();
    o.assign(n, 0);
    pin.assign(n, 0);
    pout.assign(n, 0);
    Q = 0;
    for (int i = 0; i < n; i++) {
        double q = num();
        o[i] = numll();
        pin[i] = numll();
        pout[i] = numll();
        Q += q;
    }
    S.assign((size_t)n * n, 0);
    R.assign((size_t)n * n, 0);
    for (size_t i = 0; i < S.size(); i++) S[i] = num();
    for (size_t i = 0; i < R.size(); i++) R[i] = num();
    m = (int)numll();
    succ.assign(n, {});
    pred.assign(n, {});
    for (int k = 0; k < m; k++) {
        int u = (int)numll() - 1, v = (int)numll() - 1;
        succ[u].push_back(v);
        pred[v].push_back(u);
    }
    wl.assign(n, 0);
    wr.assign(n, n - 1);
    for (int i = 0; i < n; i++) {
        wl[i] = (int)numll() - 1;
        wr[i] = (int)numll() - 1;
    }
    if (!load_init(argv[2])) {
        fprintf(stderr, "bad init\n");
        return 1;
    }
    pos.assign(n, 0);
    PO.assign(n + 1, 0);
    PP.assign(n + 1, 0);
    recompute();
    if (C > B || !windows_of(p) || !prec_of(p)) {
        fprintf(stderr, "init infeasible cost %lld B %lld\n", C, B);
        return 1;
    }
    uint64_t seed = 1;
    if (getenv("DB_SEED")) seed = strtoull(getenv("DB_SEED"), nullptr, 10);
    rng = Rng(seed ^ 0xD1B54A32D192ED03ULL);
    LIMIT = getenv("DB_LIMIT") ? atof(getenv("DB_LIMIT")) : 20.0;
    int cap = getenv("DB_CAP") ? atoi(getenv("DB_CAP")) : 400;

    if (getenv("DB_CHECK")) return run_checks();

    build_cand();
    bestF = trueF();
    bestP = p;
    double initPts = pointsOf(G, C, E);
    T0 = chrono::steady_clock::now();
    int polish = descent(100000000);
    double polishPts = pointsOf(G, C, bestF == trueF() ? E : E);
    // points of the archived best
    {
        vector<int> cur = p;
        p = bestP;
        recompute();
        polishPts = pointsOf(G, C, E);
        p.swap(cur);
        recompute();
    }
    fprintf(stderr, "polish moves %d init %.6f polish %.6f elapsed %.2f\n", polish, initPts, polishPts, elapsed());

    int kicks = 0, kickMoves = 0, attempts = 0;
    while (elapsed() < LIMIT) {
        p = bestP;
        recompute();
        attempts++;
        if (!kick()) continue;
        kicks++;
        int mv = descent(cap);
        kickMoves += mv;
        if (kicks <= 5 || kicks % 10 == 0) {
            vector<int> cur = p;
            p = bestP;
            recompute();
            fprintf(stderr, "kick %d moves %d best %.6f elapsed %.2f\n", kicks, mv, pointsOf(G, C, E), elapsed());
            p.swap(cur);
            recompute();
        }
    }
    p = bestP;
    recompute();
    double pts = pointsOf(G, C, E);
    fprintf(stderr, "DONE kicks %d attempts %d kick_moves %d polish %d pts %.10f F %.8f elapsed %.2f feasible %d\n",
            kicks, attempts, kickMoves, polish, pts, trueF(), elapsed(),
            (int)(C <= B && windows_of(p) && prec_of(p)));
    for (int k = 0; k < n; k++) {
        if (k) putchar(' ');
        printf("%d", bestP[k] + 1);
    }
    putchar('\n');
    return 0;
}
