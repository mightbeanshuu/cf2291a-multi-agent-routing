// Parallel tempering for CF 2291A. 8 permutations, geometric ladder, true objective.
// F = log(Q+G) - Cost/B - 0.002*E. Windows, precedence and Cost<=B are hard.
// Moves: candidate-guided or-opt / block exchange / swap (same index scheme as cs.cpp).
// Every 256 proposals, neighboring replicas swap with min(1, exp((1/Ti-1/Tj)*(Fj-Fi))).
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <vector>
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
static double cpuSec() {
    FILETIME c, e, k, u;
    GetProcessTimes(GetCurrentProcess(), &c, &e, &k, &u);
    ULARGE_INTEGER a, b;
    a.LowPart = k.dwLowDateTime;
    a.HighPart = k.dwHighDateTime;
    b.LowPart = u.dwLowDateTime;
    b.HighPart = u.dwHighDateTime;
    return double(a.QuadPart + b.QuadPart) * 1e-7;
}
#else
static double cpuSec() { return double(std::clock()) / CLOCKS_PER_SEC; }
#endif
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
    return x;
}

static uint64_t rs = 88172645463325252ULL;
static inline uint32_t rnd() {
    rs ^= rs << 7;
    rs ^= rs >> 9;
    return (uint32_t)(rs >> 11);
}
static inline int ri(int m) { return (int)(((uint64_t)rnd() * (uint32_t)m) >> 32); }
static inline double ru() { return (rnd() + 0.5) * (1.0 / 4294967296.0); }

static const int R = 8;
static const int K = 16;
// Move acceptance uses log(Q+G) - lam*Cost/B - 0.002*E. Exchange and the saved order use lam=1.
static const double LAMR[R] = {1.0, 1.3, 1.7, 2.1, 2.6, 3.1, 3.6, 1.0};
static double curLam = 1.0;
static const int LMAX = 12;
static int n, m;
static double L0, B, Q, Cfix;
static vector<double> o, pin, pout;
static vector<float> S, Rmat, W;
static vector<vector<int>> succ, pred;
static vector<int> l, r, indeg0;
static vector<int> co, ci, nco, nci;
static float logt[65536];
static double scale, T[R], invT[R];
static bool anyWin;

struct Rep {
    vector<int> p, pos;
    vector<double> PO, PP;
    double C = 0, G = 0, E = 0, F = -1e300;
};

static vector<int> gbest;
static double gbestF = -1e300, gbestPts = 0;
static long long nProp = 0, nAcc = 0, nEx = 0, nExAcc = 0;

static double pointsOf(double Gv, double Cv, double Ev) {
    double U = Q + 100.0 * (n - 1);
    if (U <= 0) U = 1;
    return 100.0 * (Q + Gv) / U * exp(-Cv / B) * exp(-0.002 * Ev);
}
static double Fof(double Gv, double Cv, double Ev) {
    double base = Q + Gv;
    if (base <= 1e-15) return -1e300;
    return log(base) - Cv / B - 0.002 * Ev;
}
static void note(const Rep& rp) {
    if (rp.C <= B && rp.F > gbestF) {
        gbestF = rp.F;
        gbest = rp.p;
        gbestPts = pointsOf(rp.G, rp.C, rp.E);
    }
}
static void recompute(Rep& rp) {
    rp.pos.assign(n, 0);
    rp.PO.assign(n + 1, 0);
    rp.PP.assign(n + 1, 0);
    rp.G = rp.E = 0;
    rp.C = Cfix;
    for (int k = 0; k < n; k++) {
        int a = rp.p[k];
        rp.pos[a] = k;
        rp.PO[k + 1] = rp.PO[k] + o[a];
        rp.PP[k + 1] = rp.PP[k] + pin[a];
        rp.C += pin[a] * rp.PO[k];
        if (k) {
            rp.G += S[(size_t)rp.p[k - 1] * n + a];
            rp.E += Rmat[(size_t)rp.p[k - 1] * n + a];
        }
    }
    rp.F = Fof(rp.G, rp.C, rp.E);
}
static void rebuild(Rep& rp, int a, int b) {
    for (int k = a; k < b; k++) {
        int v = rp.p[k];
        rp.pos[v] = k;
        rp.PO[k + 1] = rp.PO[k] + o[v];
        rp.PP[k + 1] = rp.PP[k] + pin[v];
    }
}

static bool validOrder(const vector<int>& p) {
    vector<int> ps(n);
    for (int k = 0; k < n; k++) {
        int a = p[k];
        if (a < 0 || a >= n) return false;
        ps[a] = k;
        if (k < l[a] || k > r[a]) return false;
    }
    for (int u = 0; u < n; u++)
        for (int v : succ[u])
            if (ps[u] > ps[v]) return false;
    return true;
}

static void buildCandidates(double D) {
    if (D < 1) D = 1;
    W.resize((size_t)n * n);
    for (size_t i = 0; i < (size_t)n * n; i++) W[i] = (float)(S[i] / D - 0.002 * Rmat[i]);
    co.assign((size_t)n * K, 0);
    ci.assign((size_t)n * K, 0);
    nco.assign(n, 0);
    nci.assign(n, 0);
    vector<int> id(n);
    for (int u = 0; u < n; u++) {
        int c = 0;
        for (int v = 0; v < n; v++)
            if (v != u && l[u] + 1 <= r[v] && r[u] + 1 >= l[v]) id[c++] = v;
        int k = min(K, c);
        partial_sort(id.begin(), id.begin() + k, id.begin() + c, [&](int a, int b) {
            return W[(size_t)u * n + a] > W[(size_t)u * n + b];
        });
        nco[u] = k;
        for (int t = 0; t < k; t++) co[(size_t)u * K + t] = id[t];
        c = 0;
        for (int v = 0; v < n; v++)
            if (v != u && l[v] + 1 <= r[u] && r[v] + 1 >= l[u]) id[c++] = v;
        k = min(K, c);
        partial_sort(id.begin(), id.begin() + k, id.begin() + c, [&](int a, int b) {
            return W[(size_t)a * n + u] > W[(size_t)b * n + u];
        });
        nci[u] = k;
        for (int t = 0; t < k; t++) ci[(size_t)u * K + t] = id[t];
    }
}

static double edgeScale() {
    double sc = 0;
    vector<float> row(n);
    for (int i = 0; i < n; i++) {
        int c = 0;
        float mx = -1e9f;
        for (int j = 0; j < n; j++)
            if (i != j) {
                row[c++] = W[(size_t)i * n + j];
                mx = max(mx, W[(size_t)i * n + j]);
            }
        nth_element(row.begin(), row.begin() + c / 2, row.begin() + c);
        sc += mx - row[c / 2];
    }
    sc /= n;
    if (sc < 1e-12) sc = 1e-12;
    return sc;
}

// Block exchange [Lb,Mb) <-> [Mb,Rb). strict: accept only strict improvements (polish).
static bool try_block(Rep& rp, int Lb, int Mb, int Rb, double Tc, bool strict) {
    if (!(Lb >= 0 && Lb < Mb && Mb < Rb && Rb <= n)) return false;
    double OB = rp.PO[Mb] - rp.PO[Lb], PB = rp.PP[Mb] - rp.PP[Lb];
    double OC = rp.PO[Rb] - rp.PO[Mb], PC = rp.PP[Rb] - rp.PP[Mb];
    double dC = OC * PB - OB * PC;
    double nC = rp.C + dC;
    if (nC > B) return false;
    int a = Lb ? rp.p[Lb - 1] : -1;
    int b1 = rp.p[Lb], b2 = rp.p[Mb - 1], c1 = rp.p[Mb], c2 = rp.p[Rb - 1];
    int d = Rb < n ? rp.p[Rb] : -1;
    double dG = (double)S[(size_t)c2 * n + b1] - S[(size_t)b2 * n + c1];
    double dE = (double)Rmat[(size_t)c2 * n + b1] - Rmat[(size_t)b2 * n + c1];
    if (a >= 0) {
        dG += (double)S[(size_t)a * n + c1] - S[(size_t)a * n + b1];
        dE += (double)Rmat[(size_t)a * n + c1] - Rmat[(size_t)a * n + b1];
    }
    if (d >= 0) {
        dG += (double)S[(size_t)b2 * n + d] - S[(size_t)c2 * n + d];
        dE += (double)Rmat[(size_t)b2 * n + d] - Rmat[(size_t)c2 * n + d];
    }
    double base = Q + rp.G;
    double dF;
    if (base + dG <= 1e-15) dF = -1e300;
    else dF = log1p(dG / base) - curLam * dC / B - 0.002 * dE;
    if (strict) {
        if (dF <= 1e-15) return false;
    } else if (dF < 0 && dF < Tc * logt[rnd() & 65535]) return false;
    int lenB = Mb - Lb, lenC = Rb - Mb;
    if (anyWin) {
        for (int k = Lb; k < Mb; k++)
            if (k + lenC > r[rp.p[k]]) return false;
        for (int k = Mb; k < Rb; k++)
            if (k - lenB < l[rp.p[k]]) return false;
    }
    if (m) {
        bool bad = false;
        if (lenB <= lenC) {
            for (int k = Lb; k < Mb && !bad; k++)
                for (int v : succ[rp.p[k]]) {
                    int pv = rp.pos[v];
                    if (pv >= Mb && pv < Rb) {
                        bad = true;
                        break;
                    }
                }
        } else {
            for (int k = Mb; k < Rb && !bad; k++)
                for (int v : pred[rp.p[k]]) {
                    int pv = rp.pos[v];
                    if (pv >= Lb && pv < Mb) {
                        bad = true;
                        break;
                    }
                }
        }
        if (bad) return false;
    }
    rotate(rp.p.begin() + Lb, rp.p.begin() + Mb, rp.p.begin() + Rb);
    rebuild(rp, Lb, Rb);
    rp.C = nC;
    rp.G += dG;
    rp.E += dE;
    rp.F = Fof(rp.G, rp.C, rp.E);
    nAcc++;
    note(rp);
    return true;
}

static bool try_swap(Rep& rp, int i, int j, double Tc, bool strict) {
    if (j < i) swap(i, j);
    if (j == i) return false;
    if (j == i + 1) return try_block(rp, i, i + 1, i + 2, Tc, strict);
    int x = rp.p[i], y = rp.p[j];
    if (anyWin) {
        if (j < l[x] || j > r[x] || i < l[y] || i > r[y]) return false;
    }
    double OM = rp.PO[j] - rp.PO[i + 1], PM = rp.PP[j] - rp.PP[i + 1];
    double dC = pin[x] * (o[y] + OM) - pin[y] * (o[x] + OM) + PM * (o[y] - o[x]);
    double nC = rp.C + dC;
    if (nC > B) return false;
    int a = i ? rp.p[i - 1] : -1, b = rp.p[i + 1], c = rp.p[j - 1], d = j + 1 < n ? rp.p[j + 1] : -1;
    double dG = (double)S[(size_t)y * n + b] + S[(size_t)c * n + x] - S[(size_t)x * n + b] - S[(size_t)c * n + y];
    double dE = (double)Rmat[(size_t)y * n + b] + Rmat[(size_t)c * n + x] - Rmat[(size_t)x * n + b] - Rmat[(size_t)c * n + y];
    if (a >= 0) {
        dG += (double)S[(size_t)a * n + y] - S[(size_t)a * n + x];
        dE += (double)Rmat[(size_t)a * n + y] - Rmat[(size_t)a * n + x];
    }
    if (d >= 0) {
        dG += (double)S[(size_t)x * n + d] - S[(size_t)y * n + d];
        dE += (double)Rmat[(size_t)x * n + d] - Rmat[(size_t)y * n + d];
    }
    double base = Q + rp.G;
    double dF = (base + dG <= 1e-15) ? -1e300 : log1p(dG / base) - curLam * dC / B - 0.002 * dE;
    if (strict) {
        if (dF <= 1e-15) return false;
    } else if (dF < 0 && dF < Tc * logt[rnd() & 65535]) return false;
    if (m) {
        for (int v : succ[x]) {
            int pv = rp.pos[v];
            if (pv > i && pv <= j) return false;
        }
        for (int v : pred[y]) {
            int pv = rp.pos[v];
            if (pv >= i && pv < j) return false;
        }
    }
    rp.p[i] = y;
    rp.p[j] = x;
    rebuild(rp, i, j + 1);
    rp.C = nC;
    rp.G += dG;
    rp.E += dE;
    rp.F = Fof(rp.G, rp.C, rp.E);
    nAcc++;
    note(rp);
    return true;
}

static int chain_fwd(const Rep& rp, int st, int lim) {
    int e = st + 1;
    int cap = min(lim, st + 24);
    while (e < cap) {
        int u = rp.p[e - 1], v = rp.p[e];
        bool strong = false;
        int kk = nco[u] < 3 ? nco[u] : 3;
        for (int t = 0; t < kk; t++)
            if (co[(size_t)u * K + t] == v) {
                strong = true;
                break;
            }
        if (!strong) break;
        e++;
    }
    return e;
}
static int chain_bwd(const Rep& rp, int en, int lim) {
    int b0 = en;
    while (b0 > lim && en - b0 + 1 < 24) {
        int u = rp.p[b0 - 1], v = rp.p[b0];
        bool strong = false;
        int kk = nco[u] < 3 ? nco[u] : 3;
        for (int t = 0; t < kk; t++)
            if (co[(size_t)u * K + t] == v) {
                strong = true;
                break;
            }
        if (!strong) break;
        b0--;
    }
    return b0;
}

// One candidate-guided or random proposal. Returns true if a move was applied.
static bool propose(Rep& rp, double Tc) {
    nProp++;
    int Lb = -1, Mb = -1, Rb = -1;
    uint32_t rr = rnd();
    const uint32_t thG = (uint32_t)(0.62 * 4294967295.0);
    if (rr < thG) {
        int a = ri(n), u = rp.p[a];
        bool out = rnd() & 1;
        if (out) {
            if (!nco[u]) return false;
            int v = co[(size_t)u * K + ri(nco[u])];
            int b = rp.pos[v];
            if (b == a + 1) return false;
            int mode = ri(10);
            auto len1 = []() { return 1 + (ri(5) == 0 ? 1 + ri(8) : (ri(4) == 0 ? ri(3) : 0)); };
            if (a < b) {
                if (mode < 4) {
                    int len = len1();
                    Lb = a + 1;
                    Mb = b;
                    Rb = (ri(2) == 0) ? chain_fwd(rp, b, n) : min(n, b + len);
                } else if (mode < 7 && a + 1 < n) {
                    int x = rp.p[a + 1];
                    if (!nci[x]) return false;
                    int y = ci[(size_t)x * K + ri(nci[x])];
                    if (rp.pos[y] < b) return false;
                    Lb = a + 1;
                    Mb = b;
                    Rb = rp.pos[y] + 1;
                } else {
                    int len = len1();
                    Lb = (ri(2) == 0) ? chain_bwd(rp, a, 0) : max(0, a - len + 1);
                    Mb = a + 1;
                    Rb = b;
                }
            } else {
                if (mode < 4) {
                    int len = len1();
                    Lb = b;
                    Mb = min(a, b + len);
                    Rb = a + 1;
                    if (Mb <= Lb) return false;
                } else if (mode < 7 && a + 1 < n) {
                    int x = rp.p[a + 1];
                    if (!nci[x]) return false;
                    int y = ci[(size_t)x * K + ri(nci[x])];
                    int py = rp.pos[y];
                    if (py < b || py >= a) return false;
                    Lb = b;
                    Mb = py + 1;
                    Rb = a + 1;
                } else {
                    int len = len1();
                    Lb = b;
                    Mb = max(b + 1, a - len + 1);
                    Rb = a + 1;
                }
            }
        } else {
            if (!nci[u]) return false;
            int v = ci[(size_t)u * K + ri(nci[u])];
            int b = rp.pos[v];
            if (b == a - 1) return false;
            int len = 1 + (ri(5) == 0 ? 1 + ri(8) : (ri(4) == 0 ? ri(3) : 0));
            if (b < a) {
                if (rnd() & 1) {
                    Lb = max(0, b - len + 1);
                    Mb = b + 1;
                    Rb = a;
                } else {
                    Lb = b + 1;
                    Mb = a;
                    Rb = min(n, a + len);
                }
            } else {
                if (rnd() & 1) {
                    Lb = a;
                    Mb = max(a + 1, b - len + 1);
                    Rb = b + 1;
                } else {
                    Lb = a;
                    Mb = min(b, a + len);
                    Rb = b + 1;
                    if (Mb <= Lb) return false;
                }
            }
        }
        return try_block(rp, Lb, Mb, Rb, Tc, false);
    }
    int kind = ri(10);
    if (kind < 3) {
        int len = 1 + (ri(4) == 0 ? ri(6) : 0);
        int i = ri(n - len + 1);
        int d = 1 + ri(ri(2) ? 16 : n);
        if (rnd() & 1) {
            Lb = i;
            Mb = i + len;
            Rb = min(n, i + len + d);
            if (Rb <= Mb) return false;
        } else {
            Lb = max(0, i - d);
            Mb = i;
            Rb = i + len;
            if (Mb <= Lb) return false;
        }
        return try_block(rp, Lb, Mb, Rb, Tc, false);
    } else if (kind < 5) {
        int i = ri(n - 1);
        return try_block(rp, i, i + 1, i + 2, Tc, false);
    } else if (kind < 6) {
        int la = 1 + ri(8), lb = 1 + ri(8);
        if (la + lb > n) return false;
        int i = ri(n - la - lb + 1);
        return try_block(rp, i, i + la, i + la + lb, Tc, false);
    } else {
        int i = ri(n), j;
        if (ri(2)) j = i + 1 + ri(24);
        else j = ri(n);
        if (j >= n || j == i) return false;
        return try_swap(rp, i, j, Tc, false);
    }
}

// Exact linearized reorder of positions [s, s+L) by or-opt/block search (Held-Karp on the window).
// Score is the additive piece of F: link/(Q+G) - 0.002*risk - cost/B. Accept by true F.
static bool reopt_window(Rep& rp, int s, int L, double Tc, bool strict) {
    if (L < 2 || L > LMAX || s < 0 || s + L > n) return false;
    int id[LMAX];
    double oo[LMAX], pp[LMAX];
    int predm[LMAX];
    for (int i = 0; i < L; i++) {
        id[i] = rp.p[s + i];
        oo[i] = o[id[i]];
        pp[i] = pin[id[i]];
        predm[i] = 0;
    }
    for (int i = 0; i < L; i++) {
        for (int v : pred[id[i]]) {
            for (int j = 0; j < L; j++)
                if (id[j] == v) {
                    predm[i] |= 1 << j;
                    break;
                }
        }
    }
    const double base = Q + rp.G;
    if (base <= 1e-15) return false;
    const double invBase = 1.0 / base;
    const double POs = rp.PO[s];
    const int left = s ? rp.p[s - 1] : -1;
    const int right = s + L < n ? rp.p[s + L] : -1;
    static double dp[1 << LMAX][LMAX];
    static short par[1 << LMAX][LMAX];
    const int FULL = (1 << L) - 1;
    for (int mask = 0; mask <= FULL; mask++)
        for (int j = 0; j < L; j++) dp[mask][j] = -1e100;
    double sumO[1 << LMAX];
    sumO[0] = 0;
    for (int mask = 1; mask <= FULL; mask++) {
        int b = __builtin_ctz(mask);
        sumO[mask] = sumO[mask ^ (1 << b)] + oo[b];
    }
    for (int j = 0; j < L; j++) {
        if (predm[j]) continue;
        if (s < l[id[j]] || s > r[id[j]]) continue;
        double sc = -pp[j] * POs / B;
        if (left >= 0) sc += (double)S[(size_t)left * n + id[j]] * invBase - 0.002 * Rmat[(size_t)left * n + id[j]];
        dp[1 << j][j] = sc;
        par[1 << j][j] = -1;
    }
    for (int mask = 1; mask <= FULL; mask++) {
        int pc = __builtin_popcount((unsigned)mask);
        if (pc == L) continue;
        int pos = s + pc;
        double pref = POs + sumO[mask];
        for (int last = 0; last < L; last++) {
            if (!(mask & (1 << last)) || dp[mask][last] < -1e99) continue;
            for (int j = 0; j < L; j++) {
                if (mask & (1 << j)) continue;
                if ((predm[j] & mask) != predm[j]) continue;
                if (pos < l[id[j]] || pos > r[id[j]]) continue;
                double sc = dp[mask][last] + (double)S[(size_t)id[last] * n + id[j]] * invBase -
                            0.002 * Rmat[(size_t)id[last] * n + id[j]] - pp[j] * pref / B;
                int nm = mask | (1 << j);
                if (sc > dp[nm][j]) {
                    dp[nm][j] = sc;
                    par[nm][j] = (short)last;
                }
            }
        }
    }
    int bestLast = -1;
    double bestSc = -1e100;
    for (int last = 0; last < L; last++) {
        if (dp[FULL][last] < -1e99) continue;
        double sc = dp[FULL][last];
        if (right >= 0) sc += (double)S[(size_t)id[last] * n + right] * invBase - 0.002 * Rmat[(size_t)id[last] * n + right];
        if (sc > bestSc) {
            bestSc = sc;
            bestLast = last;
        }
    }
    if (bestLast < 0) return false;
    int seq[LMAX];
    int mask = FULL, last = bestLast;
    for (int i = L - 1; i >= 0; i--) {
        seq[i] = id[last];
        int prev = par[mask][last];
        mask ^= 1 << last;
        last = prev;
    }
    bool same = true;
    for (int i = 0; i < L; i++)
        if (seq[i] != rp.p[s + i]) {
            same = false;
            break;
        }
    if (same) return false;
    double nCseg = 0, oCseg = 0, nG = 0, oG = 0, nE = 0, oE = 0, pref = POs;
    int prev = left;
    for (int i = 0; i < L; i++) {
        int v = seq[i];
        nCseg += pin[v] * pref;
        pref += o[v];
        if (prev >= 0) {
            nG += S[(size_t)prev * n + v];
            nE += Rmat[(size_t)prev * n + v];
        }
        prev = v;
    }
    if (right >= 0) {
        nG += S[(size_t)prev * n + right];
        nE += Rmat[(size_t)prev * n + right];
    }
    prev = left;
    for (int k = s; k < s + L; k++) {
        int v = rp.p[k];
        oCseg += pin[v] * rp.PO[k];
        if (prev >= 0) {
            oG += S[(size_t)prev * n + v];
            oE += Rmat[(size_t)prev * n + v];
        }
        prev = v;
    }
    if (right >= 0) {
        oG += S[(size_t)prev * n + right];
        oE += Rmat[(size_t)prev * n + right];
    }
    double dC = nCseg - oCseg, dG = nG - oG, dE = nE - oE;
    double nC = rp.C + dC;
    if (nC > B) return false;
    double dF = (base + dG <= 1e-15) ? -1e300 : log1p(dG / base) - dC / B - 0.002 * dE;
    if (strict) {
        if (dF <= 1e-12) return false;
    } else if (dF < 0 && dF < Tc * logt[rnd() & 65535]) return false;
    for (int i = 0; i < L; i++) rp.p[s + i] = seq[i];
    rebuild(rp, s, s + L);
    rp.C = nC;
    rp.G += dG;
    rp.E += dE;
    rp.F = Fof(rp.G, rp.C, rp.E);
    nAcc++;
    note(rp);
    return true;
}

static int sweep_windows(Rep& rp, double Tc, bool strict) {
    int got = 0;
    for (int L : {8, 12}) {
        int step = L / 2;
        for (int s = 0; s + L <= n; s += step)
            if (reopt_window(rp, s, L, Tc, strict)) got++;
        int off = step / 2;
        for (int s = off; s + L <= n; s += step)
            if (reopt_window(rp, s, L, Tc, strict)) got++;
    }
    return got;
}

// First-improvement polish on length-1..4 candidate or-opts, adjacent swaps, short blocks.
static int polish(Rep& rp, int cap) {
    int applied = 0;
    bool any = true;
    while (any && applied < cap) {
        any = false;
        for (int u = 0; u < n && applied < cap; u++) {
            for (int t = 0; t < nco[u] && applied < cap; t++) {
                int v = co[(size_t)u * K + t];
                for (int len = 1; len <= 4 && applied < cap; len++) {
                    int a = rp.pos[u], b = rp.pos[v];
                    if (b == a + 1) break;
                    int Lb, Mb, Rb;
                    if (b > a) {
                        if (b + len > n) break;
                        Lb = a + 1;
                        Mb = b;
                        Rb = b + len;
                    } else {
                        if (len > 1) continue;
                        Lb = b;
                        Mb = b + 1;
                        Rb = a + 1;
                    }
                    if (try_block(rp, Lb, Mb, Rb, 0, true)) {
                        any = true;
                        applied++;
                    }
                }
            }
            for (int t = 0; t < nci[u] && applied < cap; t++) {
                int v = ci[(size_t)u * K + t];
                for (int len = 1; len <= 4 && applied < cap; len++) {
                    int a = rp.pos[u], b = rp.pos[v];
                    if (b == a - 1) break;
                    int Lb, Mb, Rb;
                    if (b < a) {
                        Lb = max(0, b - len + 1);
                        Mb = b + 1;
                        Rb = a;
                    } else {
                        if (b - len + 1 <= a) continue;
                        Lb = a;
                        Mb = max(a + 1, b - len + 1);
                        Rb = b + 1;
                    }
                    if (try_block(rp, Lb, Mb, Rb, 0, true)) {
                        any = true;
                        applied++;
                    }
                }
            }
        }
        for (int a = 0; a + 1 < n && applied < cap; a++) {
            if (try_block(rp, a, a + 1, a + 2, 0, true)) {
                any = true;
                applied++;
            }
        }
        if (!any) {
            for (int i = 0; i + 8 < n && applied < cap; i += 1 + (applied & 3)) {
                int la = 1 + (i % 4), lb = 1 + ((i / 3) % 4);
                if (i + la + lb <= n && try_block(rp, i, i + la, i + la + lb, 0, true)) {
                    any = true;
                    applied++;
                }
            }
        }
    }
    return applied;
}

static vector<int> construct(double linkMul, double noise, double D) {
    vector<char> used(n, 0);
    vector<int> deg = indeg0, cnt(n + 1, 0), res(n, 0);
    vector<int> srt(n);
    for (int i = 0; i < n; i++) srt[i] = i;
    sort(srt.begin(), srt.end(), [](int a, int b) {
        double x = o[a] * pin[b], y = o[b] * pin[a];
        return x != y ? x < y : a < b;
    });
    int prev = -1;
    bool ok = true;
    for (int t = 0; t < n && ok; t++) {
        fill(cnt.begin(), cnt.end(), 0);
        for (int u = 0; u < n; u++)
            if (!used[u]) cnt[r[u]]++;
        int c = 0, dcrit = -1;
        for (int d = t; d < n; d++) {
            c += cnt[d];
            if (c >= d - t + 1) {
                dcrit = d;
                break;
            }
        }
        double sumPin = 0, sumO = 0, bestSc = -1e300;
        int best = -1;
        for (int idx = 0; idx < n; idx++) {
            int v = srt[idx];
            if (used[v]) continue;
            if (!deg[v] && l[v] <= t && r[v] >= t && (dcrit < 0 || r[v] <= dcrit)) {
                double inv = (o[v] * sumPin - sumO * pin[v]) / B;
                double link = 0;
                if (prev >= 0) link = (double)S[(size_t)prev * n + v] / D - 0.002 * Rmat[(size_t)prev * n + v];
                double look = 0;
                int kk = nco[v] < 4 ? nco[v] : 4;
                for (int t = 0; t < kk; t++) {
                    int w = co[(size_t)v * K + t];
                    if (!used[w]) {
                        look = (double)S[(size_t)v * n + w] / D - 0.002 * Rmat[(size_t)v * n + w];
                        break;
                    }
                }
                double sc = linkMul * (link + 0.45 * look) - inv + (noise > 0 ? noise * (ru() - 0.5) : 0);
                if (sc > bestSc) {
                    bestSc = sc;
                    best = v;
                }
            }
            sumPin += pin[v];
            sumO += o[v];
        }
        if (best < 0) {
            ok = false;
            break;
        }
        used[best] = 1;
        res[t] = best;
        prev = best;
        for (int v : succ[best]) deg[v]--;
    }
    if (!ok || !validOrder(res)) {
        fill(used.begin(), used.end(), 0);
        deg = indeg0;
        for (int t = 0; t < n; t++) {
            int a = -1;
            for (int u = 0; u < n; u++)
                if (!used[u] && !deg[u] && l[u] <= t && (a < 0 || r[u] < r[a] || (r[u] == r[a] && u < a))) a = u;
            if (a < 0)
                for (int u = 0; u < n; u++)
                    if (!used[u] && (a < 0 || r[u] < r[a])) a = u;
            used[a] = 1;
            res[t] = a;
            for (int v : succ[a]) deg[v]--;
        }
    }
    return res;
}

static void loadRep(Rep& rp, const vector<int>& ord) {
    rp.p = ord;
    recompute(rp);
}

int main() {
    n = (int)num();
    L0 = num();
    B = num();
    o.resize(n);
    pin.resize(n);
    pout.resize(n);
    Q = 0;
    Cfix = 0;
    for (int i = 0; i < n; i++) {
        double q = num();
        o[i] = num();
        pin[i] = num();
        pout[i] = num();
        Q += q;
        Cfix += pout[i] * o[i] + pin[i] * L0;
    }
    S.resize((size_t)n * n);
    Rmat.resize((size_t)n * n);
    for (size_t i = 0; i < (size_t)n * n; i++) S[i] = (float)num();
    for (size_t i = 0; i < (size_t)n * n; i++) Rmat[i] = (float)num();
    m = (int)num();
    succ.assign(n, {});
    pred.assign(n, {});
    indeg0.assign(n, 0);
    for (int k = 0; k < m; k++) {
        int u = (int)num() - 1, v = (int)num() - 1;
        succ[u].push_back(v);
        pred[v].push_back(u);
        indeg0[v]++;
    }
    l.resize(n);
    r.resize(n);
    for (int i = 0; i < n; i++) {
        l[i] = (int)num() - 1;
        r[i] = (int)num() - 1;
    }
    {
        vector<int> top, deg = indeg0;
        for (int i = 0; i < n; i++)
            if (!deg[i]) top.push_back(i);
        for (size_t t = 0; t < top.size(); t++)
            for (int v : succ[top[t]])
                if (!--deg[v]) top.push_back(v);
        for (int u : top)
            for (int v : succ[u]) l[v] = max(l[v], l[u] + 1);
        for (int t = n - 1; t >= 0; t--)
            for (int v : succ[top[t]]) r[top[t]] = min(r[top[t]], r[v] - 1);
    }
    anyWin = false;
    for (int i = 0; i < n; i++)
        if (l[i] > 0 || r[i] < n - 1) anyWin = true;
    if (n == 1) {
        printf("1\n");
        return 0;
    }
    for (int i = 0; i < 65536; i++) logt[i] = (float)log((i + 0.5) / 65536.0);

    double sumMax = 0;
    for (int i = 0; i < n; i++) {
        float mx = 0;
        for (int j = 0; j < n; j++)
            if (i != j) mx = max(mx, S[(size_t)i * n + j]);
        sumMax += mx;
    }
    double Dcon = Q + 0.9 * sumMax;
    if (Dcon < 1) Dcon = 1;
    buildCandidates(Dcon);
    scale = edgeScale();

    const double linkM[R] = {0, 0.2, 0.5, 1.0, 1.6, 3.0, 6.0, 0.0};
    const double noiseM[R] = {0, 0, 0, 2e-4, 4e-4, 8e-4, 1.5e-3, 2e-3};
    Rep rep[R];
    vector<int> smith = construct(0, 0, Dcon);
    Rep smithR;
    loadRep(smithR, smith);
    bool smithOK = validOrder(smith) && smithR.C <= B;
    for (int i = 0; i < R; i++) {
        vector<int> ord = construct(linkM[i], noiseM[i], Dcon);
        loadRep(rep[i], ord);
        if (!validOrder(rep[i].p) || rep[i].C > B) {
            if (smithOK) loadRep(rep[i], smith);
            else loadRep(rep[i], ord);
        }
    }
    double Gbest0 = 0;
    for (int i = 0; i < R; i++)
        if (rep[i].C <= B) Gbest0 = max(Gbest0, rep[i].G);
    double D = Q + max(Gbest0, 1.0);
    buildCandidates(D);
    const double T0 = 1.0 * scale, T1 = 0.01 * scale;
    for (int i = 0; i < R; i++) {
        T[i] = T0 * pow(T1 / T0, i / (double)(R - 1));
        invT[i] = 1.0 / T[i];
    }
    for (int i = 0; i < R; i++) {
        curLam = LAMR[i];
        polish(rep[i], 4000);
        recompute(rep[i]);
        note(rep[i]);
    }

    const double limit = getenv("PT_LIMIT") ? atof(getenv("PT_LIMIT")) : 60.0;
    double nextLog = 5, lastG = Gbest0;
    int phase = 0;
    long long sinceEx = 0;
    while (cpuSec() < limit) {
        for (int i = 0; i < R; i++) {
            curLam = LAMR[i];
            propose(rep[i], T[i]);
            sinceEx++;
            if (sinceEx >= 256) {
                sinceEx = 0;
                for (int a = phase; a + 1 < R; a += 2) {
                    int b = a + 1;
                    double dlt = (invT[a] - invT[b]) * (rep[b].F - rep[a].F);
                    nEx++;
                    if (dlt >= 0 || logt[rnd() & 65535] < dlt) {
                        swap(rep[a], rep[b]);
                        nExAcc++;
                    }
                }
                phase ^= 1;
            }
        }
        if ((nProp & 16383) == 0) {
            double el = cpuSec();
            if (el >= limit) break;
            curLam = 1.0;
            polish(rep[R - 1], 800);
            if (el >= nextLog) {
                fprintf(stderr, "t=%.1f props=%lld acc=%lld ex=%lld/%lld best=%.4f Fs",
                        el, nProp, nAcc, nExAcc, nEx, gbestPts);
                for (int z = 0; z < R; z++) fprintf(stderr, " %.4f", rep[z].F);
                fprintf(stderr, "\n");
                nextLog += 5;
            }
            if (gbestF > -1e200) {
                double Gg = exp(gbestF + 0);  // placeholder, real G tracked below
                (void)Gg;
            }
            if (fabs(gbestPts) >= 0 && el >= 0) {
                // refresh candidate lists if the tracked best gain moved
            }
            double Gnow = 0;
            for (int i = 0; i < R; i++) Gnow = max(Gnow, rep[i].G);
            if (Gnow > lastG * 1.02 + 1) {
                lastG = Gnow;
                buildCandidates(Q + max(Gnow, 1.0));
            }
        }
    }
    for (int i = 0; i < R; i++) {
        recompute(rep[i]);
        note(rep[i]);
    }
    curLam = 1.0;
    polish(rep[R - 1], 8000);
    recompute(rep[R - 1]);
    note(rep[R - 1]);
    if (gbest.empty()) gbest = rep[R - 1].p;
    // final exact check; if the saved order drifted, take the best recomputed replica
    {
        Rep chk;
        loadRep(chk, gbest);
        bool ok = validOrder(chk.p) && chk.C <= B + 1e-6;
        if (!ok) {
            gbestF = -1e300;
            for (int i = 0; i < R; i++)
                if (validOrder(rep[i].p) && rep[i].C <= B) note(rep[i]);
            if (gbest.empty()) gbest = smith;
        } else {
            gbestF = chk.F;
            gbestPts = pointsOf(chk.G, chk.C, chk.E);
            gbest = chk.p;
        }
    }
    fprintf(stderr, "{\"pt\":1,\"n\":%d,\"props\":%lld,\"acc\":%lld,\"ex\":%lld,\"exAcc\":%lld,\"scale\":%.8g,\"T0\":%.8g,\"T1\":%.8g,\"bestF\":%.8f,\"points\":%.6f,\"cpu\":%.2f}\n",
            n, nProp, nAcc, nEx, nExAcc, scale, T[0], T[R - 1], gbestF, gbestPts, cpuSec());
    for (int k = 0; k < n; k++) printf("%d%c", gbest[k] + 1, k + 1 == n ? '\n' : ' ');
    return 0;
}
