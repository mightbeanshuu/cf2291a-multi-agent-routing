// Specialist for clustered and sparse families of Codeforces 2291A.
// Clustered: communities on S>=50, short tours, run-length interleave, true-F search.
// Sparse: mutual-best / top-3 chains, regret-aware best-slot insertion, multi-start.
// Both finish with true-F insertion and segment search. Hard windows, precedence, Cost<=B.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <numeric>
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

static uint64_t rs = 0x9E3779B97F4A7C15ULL;
static inline uint32_t rnd() {
    rs ^= rs << 7;
    rs ^= rs >> 9;
    return (uint32_t)(rs >> 11);
}
static inline int ri(int m) { return (int)(((uint64_t)rnd() * (uint32_t)m) >> 32); }
static double wall() {
    using clk = chrono::steady_clock;
    static auto t0 = clk::now();
    return chrono::duration<double>(clk::now() - t0).count();
}

static const int MAXN = 512;
static int n;
static double L0, B, Qsum;
static double O[MAXN], pin[MAXN], pout[MAXN], qv[MAXN];
static float S[MAXN * MAXN], R[MAXN * MAXN];
static int Lw[MAXN], Rw[MAXN];
static vector<int> succ[MAXN], pred[MAXN];
static int indeg0[MAXN];
static int rankS[MAXN], byrank[MAXN];
static int cid[MAXN];
static vector<int> members[MAXN];
static int ncl;
static vector<int> tightIds;
static bool anyWin, anyPred;
static int topk[MAXN][24];
static int ntop[MAXN];
static const int TOPN = 16;

static inline float Sv(int a, int b) { return S[(size_t)a * n + b]; }
static inline float Rv(int a, int b) { return R[(size_t)a * n + b]; }

struct Sol {
    int p[MAXN];
    int pos[MAXN];
    double PO[MAXN + 1], PP[MAXN + 1];
    double C, G, E;
    void place_from(const vector<int>& seq) {
        for (int k = 0; k < n; k++) {
            p[k] = seq[k];
            pos[seq[k]] = k;
        }
        recompute();
    }
    void recompute() {
        PO[0] = PP[0] = 0;
        C = G = E = 0;
        for (int k = 0; k < n; k++) {
            int a = p[k];
            pos[a] = k;
            C += pin[a] * (L0 + PO[k]) + pout[a] * O[a];
            PO[k + 1] = PO[k] + O[a];
            PP[k + 1] = PP[k] + pin[a];
            if (k) {
                G += Sv(p[k - 1], a);
                E += Rv(p[k - 1], a);
            }
        }
    }
    double F() const {
        if (Qsum + G <= 0) return -1e300;
        return log(Qsum + G) - C / B - 0.002 * E;
    }
    double points() const {
        if (C > B + 1e-6) return -1;
        double U = Qsum + 100.0 * (n - 1);
        if (U <= 0) return 100.0 * exp(-C / B) * exp(-0.002 * E);
        return 100.0 * (Qsum + G) / U * exp(-C / B) * exp(-0.002 * E);
    }
    bool windows_ok() const {
        for (int k = 0; k < n; k++)
            if (k < Lw[p[k]] || k > Rw[p[k]]) return false;
        return true;
    }
    bool pred_ok() const {
        if (!anyPred) return true;
        for (int u = 0; u < n; u++)
            for (int v : succ[u])
                if (pos[u] > pos[v]) return false;
        return true;
    }
    bool feasible() const { return C <= B + 1e-3 && windows_ok() && pred_ok(); }
};

static bool win_shift_ok(const Sol& s, int i, int j) {
    // relocate p[i] so it is removed and the gap closes, then inserted at index j in the SHORTER array.
    // We encode j as the destination index in the original array's "insert before j" after removal,
    // with j in [0, n] and j != i && j != i+1 (no-op range).
    // New index of the moved agent: j if j < i else j-1, where j is insert-before in the removed sequence
    // and j ranges over 0..n except i (inserting at i means no move) — caller passes j in 0..n, j!=i, j!=i+1.
    int a = s.p[i];
    int na = (j <= i) ? j : j - 1;
    if (na < Lw[a] || na > Rw[a]) return false;
    if (!anyWin && !anyPred) return true;
    if (anyWin) {
        for (int b : tightIds) {
            int k = s.pos[b];
            int nk = k;
            if (j > i) {
                if (k > i && k < j) nk = k - 1;
            } else {
                if (k >= j && k < i) nk = k + 1;
            }
            if (b == a) nk = na;
            if (nk < Lw[b] || nk > Rw[b]) return false;
        }
    }
    if (anyPred) {
        // moved agent a goes to na; everyone strictly between shifts by 1
        auto npos = [&](int x) {
            int k = s.pos[x];
            if (x == a) return na;
            if (j > i) {
                if (k > i && k < j) return k - 1;
            } else if (k >= j && k < i) return k + 1;
            return k;
        };
        for (int v : succ[a])
            if (npos(a) > npos(v)) return false;
        for (int u : pred[a])
            if (npos(u) > npos(a)) return false;
        // shifted agents can violate too
        if (j > i) {
            for (int k = i + 1; k < j; k++) {
                int b = s.p[k];
                for (int v : succ[b])
                    if (npos(b) > npos(v)) return false;
                for (int u : pred[b])
                    if (npos(u) > npos(b)) return false;
            }
        } else {
            for (int k = j; k < i; k++) {
                int b = s.p[k];
                for (int v : succ[b])
                    if (npos(b) > npos(v)) return false;
                for (int u : pred[b])
                    if (npos(u) > npos(b)) return false;
            }
        }
    }
    return true;
}

// Relocate agent at i to insert-before index j in the removed sequence (j in [0,n], j!=i, j!=i+1).
// Returns new F, or -1e300 if illegal. Does not modify s.
static double try_relocate(const Sol& s, int i, int j, double& dC, double& dG, double& dE) {
    if (j == i || j == i + 1) return -1e300;
    if (!win_shift_ok(s, i, j)) return -1e300;
    int x = s.p[i];
    double nC, nG, nE;
    if (j > i) {
        // block exchange Lb=i, Mb=i+1, Rb=j
        double OB = s.PO[i + 1] - s.PO[i];
        double PB = s.PP[i + 1] - s.PP[i];
        double OC = s.PO[j] - s.PO[i + 1];
        double PC = s.PP[j] - s.PP[i + 1];
        dC = OC * PB - OB * PC;
        int a = i ? s.p[i - 1] : -1;
        int b = s.p[i + 1];
        int c2 = s.p[j - 1];
        int d = j < n ? s.p[j] : -1;
        dG = 0;
        dE = 0;
        if (a >= 0) {
            dG += Sv(a, b) - Sv(a, x);
            dE += Rv(a, b) - Rv(a, x);
        }
        dG += Sv(c2, x) - Sv(x, b);
        dE += Rv(c2, x) - Rv(x, b);
        if (d >= 0) {
            dG += Sv(x, d) - Sv(c2, d);
            dE += Rv(x, d) - Rv(c2, d);
        }
    } else {
        // insert before j < i: Lb=j, Mb=i, Rb=i+1
        double OB = s.PO[i] - s.PO[j];
        double PB = s.PP[i] - s.PP[j];
        double OC = s.PO[i + 1] - s.PO[i];
        double PC = s.PP[i + 1] - s.PP[i];
        dC = OC * PB - OB * PC;
        int a = j ? s.p[j - 1] : -1;
        int b1 = s.p[j];
        int c2 = s.p[i - 1];
        int d = i + 1 < n ? s.p[i + 1] : -1;
        dG = 0;
        dE = 0;
        if (a >= 0) {
            dG += Sv(a, x) - Sv(a, b1);
            dE += Rv(a, x) - Rv(a, b1);
        }
        dG += Sv(x, b1) - Sv(c2, x);
        dE += Rv(x, b1) - Rv(c2, x);
        if (d >= 0) {
            dG += Sv(c2, d) - Sv(x, d);
            dE += Rv(c2, d) - Rv(x, d);
        }
    }
    nC = s.C + dC;
    if (nC > B) return -1e300;
    nG = s.G + dG;
    nE = s.E + dE;
    if (Qsum + nG <= 0) return -1e300;
    return log(Qsum + nG) - nC / B - 0.002 * nE;
}

static void apply_relocate(Sol& s, int i, int j, double dC, double dG, double dE) {
    int x = s.p[i];
    if (j > i) {
        // shift [i+1, j) left, put x at j-1
        for (int k = i; k < j - 1; k++) {
            s.p[k] = s.p[k + 1];
            s.pos[s.p[k]] = k;
        }
        s.p[j - 1] = x;
        s.pos[x] = j - 1;
        for (int k = i; k < n; k++) {
            s.PO[k + 1] = s.PO[k] + O[s.p[k]];
            s.PP[k + 1] = s.PP[k] + pin[s.p[k]];
        }
    } else {
        for (int k = i; k > j; k--) {
            s.p[k] = s.p[k - 1];
            s.pos[s.p[k]] = k;
        }
        s.p[j] = x;
        s.pos[x] = j;
        for (int k = j; k < n; k++) {
            s.PO[k + 1] = s.PO[k] + O[s.p[k]];
            s.PP[k + 1] = s.PP[k] + pin[s.p[k]];
        }
    }
    s.C += dC;
    s.G += dG;
    s.E += dE;
}

static vector<int> feasible_priority(const vector<int>& priority) {
    vector<int> pr(n, n + 1);
    for (int i = 0; i < (int)priority.size() && i < n; i++) pr[priority[i]] = i;
    vector<char> used(n, 0);
    vector<int> p;
    p.reserve(n);
    vector<int> cnt(n + 1, 0);
    for (int t = 0; t < n; t++) {
        fill(cnt.begin(), cnt.end(), 0);
        for (int u = 0; u < n; u++)
            if (!used[u]) cnt[Rw[u]]++;
        int c = 0, dcrit = n - 1;
        for (int d = t; d < n; d++) {
            c += cnt[d];
            if (c >= d - t + 1) {
                dcrit = d;
                break;
            }
        }
        int best = -1;
        for (int u = 0; u < n; u++) {
            if (used[u] || Lw[u] > t || Rw[u] < t || Rw[u] > dcrit) continue;
            if (best < 0 || pr[u] < pr[best]) best = u;
        }
        if (best < 0) {
            for (int u = 0; u < n; u++)
                if (!used[u] && Lw[u] <= t && Rw[u] >= t && (best < 0 || Rw[u] < Rw[best])) best = u;
        }
        if (best < 0) {
            for (int u = 0; u < n; u++)
                if (!used[u]) {
                    best = u;
                    break;
                }
        }
        used[best] = 1;
        p.push_back(best);
    }
    return p;
}

static void insertion_pass(Sol& s, const vector<int>& order, int neigh) {
    // For each agent, try every slot (or a band) and take the best improving relocate.
    for (int a : order) {
        int i = s.pos[a];
        double baseF = s.F();
        double bestF = baseF;
        int bestJ = -1;
        double bdC = 0, bdG = 0, bdE = 0;
        auto consider = [&](int j) {
            if (j < 0 || j > n) return;
            double dC, dG, dE;
            double f = try_relocate(s, i, j, dC, dG, dE);
            if (f > bestF + 1e-12) {
                bestF = f;
                bestJ = j;
                bdC = dC;
                bdG = dG;
                bdE = dE;
            }
        };
        if (neigh <= 0) {
            for (int j = 0; j <= n; j++) consider(j);
        } else {
            for (int d = -neigh; d <= neigh; d++) consider(i + d);
            for (int t = 0; t < ntop[a]; t++) {
                int b = topk[a][t];
                int pb = s.pos[b];
                consider(pb);      // insert before b (after removal index)
                consider(pb + 1);  // insert after b, approximate
            }
            // also slots just after current predecessor candidates: position of partner
            for (int t = 0; t < ntop[a]; t++) {
                int b = topk[a][t];
                consider(s.pos[b] + 1);
            }
        }
        if (bestJ >= 0) apply_relocate(s, i, bestJ, bdC, bdG, bdE);
    }
}

static void build_topk(double cR) {
    vector<pair<float, int>> cand;
    cand.reserve(n);
    for (int a = 0; a < n; a++) {
        cand.clear();
        for (int b = 0; b < n; b++)
            if (a != b) cand.push_back({Sv(a, b) - (float)cR * Rv(a, b), b});
        int k = min(TOPN, n - 1);
        nth_element(cand.begin(), cand.begin() + k, cand.end(),
                    [](auto& x, auto& y) { return x.first > y.first; });
        sort(cand.begin(), cand.begin() + k, [](auto& x, auto& y) { return x.first > y.first; });
        ntop[a] = k;
        for (int t = 0; t < k; t++) topk[a][t] = cand[t].second;
    }
}

static int uf_parent[MAXN];
static int uf_find(int x) {
    while (uf_parent[x] != x) {
        uf_parent[x] = uf_parent[uf_parent[x]];
        x = uf_parent[x];
    }
    return x;
}

static void detect_clusters(double& frac50, double& recip) {
    for (int i = 0; i < n; i++) uf_parent[i] = i;
    long long dir = 0, und = 0, both = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            bool a = Sv(i, j) >= 50.f, b = Sv(j, i) >= 50.f;
            if (a) dir++;
            if (b) dir++;
            if (a || b) {
                und++;
                int x = uf_find(i), y = uf_find(j);
                if (x != y) uf_parent[y] = x;
            }
            if (a && b) both++;
        }
    }
    // also count directed properly: the loops above counted each directed once. Good.
    frac50 = (n > 1) ? (double)dir / (double)n / (double)(n - 1) : 0;
    recip = und ? (double)both / (double)und : 0;
    ncl = 0;
    vector<int> mapc(n, -1);
    for (int i = 0; i < n; i++) members[i].clear();
    for (int i = 0; i < n; i++) {
        int r = uf_find(i);
        if (mapc[r] < 0) mapc[r] = ncl++;
        cid[i] = mapc[r];
        members[cid[i]].push_back(i);
    }
    for (int c = 0; c < ncl; c++) {
        sort(members[c].begin(), members[c].end(), [](int a, int b) {
            double x = O[a] * pin[b], y = O[b] * pin[a];
            if (x != y) return x < y;
            return a < b;
        });
    }
}

// Held-Karp reorder of a contiguous run [a,b) on linearised true F. Positions fixed.
static void hk_run(vector<int>& seq, int a, int b, double Dlin) {
    int L = b - a;
    if (L <= 1 || L > 9) return;
    int agents[12];
    for (int i = 0; i < L; i++) agents[i] = seq[a + i];
    int prev = a ? seq[a - 1] : -1;
    int nxt = b < n ? seq[b] : -1;
    double P0 = 0;
    for (int k = 0; k < a; k++) P0 += O[seq[k]];
    const int MS = 1 << 9;
    static double dpC[MS][9], dpG[MS][9], dpE[MS][9], dpO[MS][9];
    static int par[MS][9];
    int Nmask = 1 << L;
    const double NEG = 1e300;
    for (int m = 0; m < Nmask; m++)
        for (int i = 0; i < L; i++) dpC[m][i] = NEG;
    for (int i = 0; i < L; i++) {
        int m = 1 << i;
        int posi = a + 0;
        if (posi < Lw[agents[i]] || posi > Rw[agents[i]]) continue;
        double g = 0, e = 0;
        if (prev >= 0) {
            g = Sv(prev, agents[i]);
            e = Rv(prev, agents[i]);
        }
        dpC[m][i] = pin[agents[i]] * (L0 + P0);
        dpG[m][i] = g;
        dpE[m][i] = e;
        dpO[m][i] = O[agents[i]];
        par[m][i] = -1;
    }
    for (int mask = 0; mask < Nmask; mask++) {
        int pc = __builtin_popcount((unsigned)mask);
        for (int last = 0; last < L; last++) {
            if (dpC[mask][last] >= NEG / 2) continue;
            double oso = dpO[mask][last];
            double bg = dpG[mask][last], be = dpE[mask][last], bc = dpC[mask][last];
            for (int nx = 0; nx < L; nx++) {
                if (mask & (1 << nx)) continue;
                int posi = a + pc;
                if (posi < Lw[agents[nx]] || posi > Rw[agents[nx]]) continue;
                int m2 = mask | (1 << nx);
                double g = bg + Sv(agents[last], agents[nx]);
                double e = be + Rv(agents[last], agents[nx]);
                double c = bc + pin[agents[nx]] * (L0 + P0 + oso);
                double sc = g / Dlin - c / B - 0.002 * e;
                if (dpC[m2][nx] >= NEG / 2 ||
                    sc > dpG[m2][nx] / Dlin - dpC[m2][nx] / B - 0.002 * dpE[m2][nx]) {
                    dpC[m2][nx] = c;
                    dpG[m2][nx] = g;
                    dpE[m2][nx] = e;
                    dpO[m2][nx] = oso + O[agents[nx]];
                    par[m2][nx] = last;
                }
            }
        }
    }
    int full = (1 << L) - 1;
    int best = -1;
    double bestsc = -1e300;
    for (int last = 0; last < L; last++) {
        if (dpC[full][last] >= NEG / 2) continue;
        double g = dpG[full][last], e = dpE[full][last], c = dpC[full][last];
        if (nxt >= 0) {
            g += Sv(agents[last], nxt);
            e += Rv(agents[last], nxt);
        }
        double sc = g / Dlin - c / B - 0.002 * e;
        if (sc > bestsc) {
            bestsc = sc;
            best = last;
        }
    }
    if (best < 0) return;
    int order[12];
    int mask = full, cur = best, len = 0;
    while (cur != -1) {
        order[len++] = agents[cur];
        int p = par[mask][cur];
        mask ^= 1 << cur;
        cur = p;
    }
    for (int i = 0; i < L; i++) seq[a + i] = order[L - 1 - i];
}

static vector<int> interleave(int run, const vector<int>& perm, const vector<vector<int>>& orders) {
    vector<int> cur(ncl, 0), seq;
    seq.reserve(n);
    while ((int)seq.size() < n) {
        for (int ci : perm) {
            if (cur[ci] >= (int)orders[ci].size()) continue;
            int take = min(run, (int)orders[ci].size() - cur[ci]);
            for (int k = 0; k < take; k++) seq.push_back(orders[ci][cur[ci] + k]);
            cur[ci] += take;
        }
    }
    return seq;
}

static void hk_all_runs(vector<int>& seq, double Dlin) {
    int i = 0;
    while (i < n) {
        int j = i + 1;
        while (j < n && cid[seq[j]] == cid[seq[i]]) j++;
        int a = i;
        while (a < j) {
            int b = min(j, a + 8);
            hk_run(seq, a, b, Dlin);
            a = b;
        }
        i = j;
    }
}

static vector<int> cluster_start(double Dlin) {
    vector<vector<int>> orders(ncl);
    for (int c = 0; c < ncl; c++) orders[c] = members[c];
    vector<int> perm(ncl);
    iota(perm.begin(), perm.end(), 0);
    sort(perm.begin(), perm.end(), [&](int a, int b) {
        double ma = 0, mb = 0;
        for (int x : orders[a]) ma += rankS[x];
        for (int x : orders[b]) mb += rankS[x];
        ma /= max<size_t>(1, orders[a].size());
        mb /= max<size_t>(1, orders[b].size());
        return ma < mb;
    });
    auto eval = [&](int run, const vector<int>& pr) {
        auto seq = interleave(run, pr, orders);
        hk_all_runs(seq, Dlin);
        auto feas = feasible_priority(seq);
        Sol s;
        s.place_from(feas);
        return s;
    };
    Sol best = eval(7, perm);
    for (int run = 5; run <= 11; run++) {
        Sol s = eval(run, perm);
        if (s.feasible() && s.F() > best.F()) best = s;
    }
    // small permutation search: adjacent swaps and a few random swaps
    vector<int> bp = perm;
    for (int it = 0; it < 40; it++) {
        vector<int> pr = bp;
        if (ri(3) == 0 && ncl >= 2) {
            int i = ri(ncl - 1);
            swap(pr[i], pr[i + 1]);
        } else if (ncl >= 2) {
            int i = ri(ncl), j = ri(ncl);
            swap(pr[i], pr[j]);
        }
        int run = 5 + ri(7);
        Sol s = eval(run, pr);
        if (s.feasible() && s.F() > best.F() + 1e-9) {
            best = s;
            bp = pr;
        }
    }
    vector<int> out(n);
    for (int i = 0; i < n; i++) out[i] = best.p[i];
    return out;
}

// Mutual-best and top-3 chains on high (S - cR), Smith-distance limited. Returns paths (len>=2) and the covered set.
static vector<vector<int>> make_chains(double cR, int DIST, int K, int maxlen) {
    vector<vector<pair<double, int>>> tops(n);
    vector<int> best(n, -1);
    for (int a = 0; a < n; a++) {
        vector<pair<double, int>> cand;
        for (int b = 0; b < n; b++) {
            if (a == b || Sv(a, b) < 50.f) continue;
            if (abs(rankS[a] - rankS[b]) > DIST) continue;
            cand.push_back({Sv(a, b) - cR * Rv(a, b), b});
        }
        sort(cand.begin(), cand.end(), [](auto& x, auto& y) { return x.first > y.first; });
        if ((int)cand.size() > K) cand.resize(K);
        tops[a] = cand;
        if (!cand.empty()) best[a] = cand[0].second;
    }
    vector<int> pre(n, -1);
    vector<double> prev(n, -1e300);
    for (int b = 0; b < n; b++) {
        for (int a = 0; a < n; a++) {
            if (a == b || Sv(a, b) < 50.f) continue;
            if (abs(rankS[a] - rankS[b]) > DIST) continue;
            double v = Sv(a, b) - cR * Rv(a, b);
            if (v > prev[b]) {
                prev[b] = v;
                pre[b] = a;
            }
        }
    }
    struct E {
        double v;
        int a, b;
    };
    vector<E> edges;
    for (int a = 0; a < n; a++)
        for (auto& e : tops[a]) {
            double bonus = (pre[e.second] == a && best[a] == e.second) ? 8.0 : 0.0;
            edges.push_back({e.first + bonus, a, e.second});
        }
    sort(edges.begin(), edges.end(), [](auto& x, auto& y) { return x.v > y.v; });
    vector<int> nxt(n, -1), prv(n, -1), headsz(n, 1);
    auto head = [&](int x) {
        while (prv[x] != -1) x = prv[x];
        return x;
    };
    for (auto& e : edges) {
        if (nxt[e.a] != -1 || prv[e.b] != -1) continue;
        int ha = head(e.a), hb = head(e.b);
        if (ha == hb) continue;
        int sz = 0;
        for (int x = ha; x != -1; x = nxt[x]) sz++;
        int szb = 0;
        for (int x = hb; x != -1; x = nxt[x]) szb++;
        if (sz + szb > maxlen) continue;
        nxt[e.a] = e.b;
        prv[e.b] = e.a;
    }
    vector<vector<int>> paths;
    for (int a = 0; a < n; a++)
        if (prv[a] == -1) {
            vector<int> path;
            for (int x = a; x != -1; x = nxt[x]) path.push_back(x);
            if ((int)path.size() > 1) paths.push_back(path);
        }
    sort(paths.begin(), paths.end(), [](auto& A, auto& B) {
        double ma = 0, mb = 0;
        for (int x : A) ma += rankS[x];
        for (int x : B) mb += rankS[x];
        return ma / A.size() < mb / B.size();
    });
    return paths;
}

static vector<int> chain_order(const vector<vector<int>>& paths) {
    vector<char> in(n, 0);
    vector<int> seq;
    for (auto& pth : paths)
        for (int a : pth) {
            seq.push_back(a);
            in[a] = 1;
        }
    for (int a : byrank)
        if (!in[a]) seq.push_back(a);
    return feasible_priority(seq);
}

static void polish_insert(Sol& s, double deadline, int passes, bool guided_only) {
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    int pass = 0;
    while (pass < passes && wall() < deadline) {
        // alternate orders
        if (pass % 5 == 1) {
            sort(order.begin(), order.end(), [&](int a, int b) {
                return Sv(a, topk[a][0]) - 40 * Rv(a, topk[a][0]) >
                       Sv(b, topk[b][0]) - 40 * Rv(b, topk[b][0]);
            });
        } else if (pass % 5 == 2) {
            for (int i = n - 1; i > 0; i--) swap(order[i], order[ri(i + 1)]);
        } else if (pass % 5 == 3) {
            sort(order.begin(), order.end(), [](int a, int b) { return rankS[a] < rankS[b]; });
        } else if (pass % 5 == 4) {
            sort(order.begin(), order.end(), [](int a, int b) { return rankS[a] > rankS[b]; });
        }
        double before = s.F();
        insertion_pass(s, order, guided_only ? 24 : 0);
        // periodic exact rebuild to kill drift
        if ((pass % 3) == 2) {
            vector<int> seq(s.p, s.p + n);
            s.place_from(seq);
        }
        pass++;
        if (s.F() <= before + 1e-9 && pass > 2) {
            // one guided sweep then stop if still flat
            insertion_pass(s, order, 16);
            vector<int> seq(s.p, s.p + n);
            s.place_from(seq);
            if (s.F() <= before + 1e-9) break;
        }
    }
}

// Proxy-guided segment search (fast). Incumbent tracked on true F.
static float logt[65536];
static int logt_ready = 0;
static void anneal(Sol& s, double deadline) {
    if (!logt_ready) {
        for (int i = 0; i < 65536; i++) logt[i] = (float)log((i + 0.5) / 65536.0);
        logt_ready = 1;
    }
    double D = max(1.0, Qsum + 0.85 * 100.0 * (n - 1));
    vector<float> W((size_t)n * n);
    auto buildW = [&]() {
        double invD = 1.0 / D;
        for (int i = 0; i < n * n; i++) W[i] = (float)(S[i] * invD - 0.002f * R[i]);
    };
    buildW();
    double scale = 0;
    vector<float> row(n);
    for (int i = 0; i < n; i++) {
        int c = 0;
        float mx = -1e9f;
        for (int j = 0; j < n; j++)
            if (i != j) {
                float w = W[(size_t)i * n + j];
                row[c++] = w;
                if (w > mx) mx = w;
            }
        nth_element(row.begin(), row.begin() + c / 2, row.begin() + c);
        scale += mx - row[c / 2];
    }
    scale = max(1e-6, scale / n);
    const double T0 = scale, T1 = 0.01 * scale;
    const double tA = wall();
    const double budget = max(0.05, deadline - tA);
    double T = T0, wc = 1.6, lamB = 4.0;
    long long it = 0, accN = 0;
    double bestF = s.feasible() ? s.F() : -1e300;
    int bestp[MAXN];
    memcpy(bestp, s.p, sizeof(int) * n);
    auto wOf = [&](int a, int b) -> double { return a < 0 || b < 0 ? 0.0 : (double)W[(size_t)a * n + b]; };
    auto save = [&]() {
        if (s.C <= B && s.F() > bestF) {
            bestF = s.F();
            memcpy(bestp, s.p, sizeof(int) * n);
        }
    };
    while (true) {
        if ((it & 2047) == 0) {
            double el = wall() - tA;
            if (el >= budget) break;
            double f = el / budget;
            T = T0 * pow(T1 / T0, f);
            wc = f < 0.3 ? 1.6 - 0.6 * (f / 0.3) : 1.0;
            lamB = 4.0 * pow(80.0, f);
            if (it && (it & ((1 << 20) - 1)) == 0) {
                D = Qsum + max(s.G, 1.0);
                buildW();
            }
        }
        it++;
        int Lb, Mb, Rb;
        int kind = ri(10);
        if (kind < 6) {
            int a = ri(n);
            int u = s.p[a];
            if (!ntop[u]) continue;
            int v = topk[u][ri(min(8, ntop[u]))];
            int b = s.pos[v];
            if (abs(b - a) <= 1) continue;
            if (b > a) {
                if (ri(2)) { Lb = a + 1; Mb = b; Rb = b + 1; }
                else {
                    int len = 1 + (ri(5) == 0 ? ri(3) : 0);
                    Lb = max(0, a - len + 1); Mb = a + 1; Rb = b + 1;
                }
            } else {
                if (ri(2)) { Lb = b; Mb = b + 1; Rb = a; }
                else { Lb = b; Mb = a; Rb = min(n, a + 1 + (ri(4) == 0 ? ri(3) : 0)); }
            }
        } else if (kind < 8) {
            int len = 1 + (ri(4) == 0 ? ri(4) : 0);
            int i = ri(n - len + 1);
            int d = 1 + ri(ri(2) ? 20 : 64);
            if (ri(2)) { Lb = i; Mb = i + len; Rb = min(n, i + len + d); }
            else { Lb = max(0, i - d); Mb = i; Rb = i + len; }
        } else {
            int i = ri(n), j = ri(n);
            if (i == j) continue;
            if (i > j) swap(i, j);
            if (j > i + 48 && ri(3)) j = min(n - 1, i + 1 + ri(32));
            if (j == i + 1) { Lb = i; Mb = i + 1; Rb = i + 2; }
            else {
                int x = s.p[i], y = s.p[j];
                if (Lw[y] > i || Rw[y] < i || Lw[x] > j || Rw[x] < j) continue;
                if (anyPred) {
                    bool bad = false;
                    for (int v : succ[x]) { int pv = s.pos[v]; if (pv > i && pv <= j) { bad = true; break; } }
                    if (!bad) for (int v : pred[y]) { int pv = s.pos[v]; if (pv >= i && pv < j) { bad = true; break; } }
                    if (bad) continue;
                }
                int a = i ? s.p[i - 1] : -1, b = s.p[i + 1], c = s.p[j - 1], d = j + 1 < n ? s.p[j + 1] : -1;
                double dW = wOf(y, b) + wOf(c, x) - wOf(x, b) - wOf(c, y);
                if (a >= 0) dW += wOf(a, y) - wOf(a, x);
                if (d >= 0) dW += wOf(x, d) - wOf(y, d);
                double OM = s.PO[j] - s.PO[i + 1], PM = s.PP[j] - s.PP[i + 1];
                double dC = pin[x] * (O[y] + OM) - pin[y] * (O[x] + OM) + PM * (O[y] - O[x]);
                double pen = lamB * (max(0.0, s.C + dC - B) - max(0.0, s.C - B)) / B;
                double delta = dW - wc * dC / B - pen;
                if (delta < T * logt[rnd() & 65535]) continue;
                double dG = (double)Sv(y, b) + Sv(c, x) - Sv(x, b) - Sv(c, y);
                double dE = (double)Rv(y, b) + Rv(c, x) - Rv(x, b) - Rv(c, y);
                if (a >= 0) { dG += Sv(a, y) - Sv(a, x); dE += Rv(a, y) - Rv(a, x); }
                if (d >= 0) { dG += Sv(x, d) - Sv(y, d); dE += Rv(x, d) - Rv(y, d); }
                double nC = s.C + dC;
                s.p[i] = y; s.p[j] = x; s.pos[y] = i; s.pos[x] = j;
                s.C = nC; s.G += dG; s.E += dE;
                for (int k = i; k < n; k++) { s.PO[k + 1] = s.PO[k] + O[s.p[k]]; s.PP[k + 1] = s.PP[k] + pin[s.p[k]]; }
                accN++;
                if (nC <= B) save();
                continue;
            }
        }
        if (!(Lb >= 0 && Lb < Mb && Mb < Rb && Rb <= n)) continue;
        int lenB = Mb - Lb, lenC = Rb - Mb;
        bool bad = false;
        if (anyWin) {
            for (int k = Lb; k < Mb && !bad; k++) { int a = s.p[k]; if (k + lenC < Lw[a] || k + lenC > Rw[a]) bad = true; }
            for (int k = Mb; k < Rb && !bad; k++) { int a = s.p[k]; if (k - lenB < Lw[a] || k - lenB > Rw[a]) bad = true; }
        }
        if (bad) continue;
        if (anyPred) {
            if (lenB <= lenC) {
                for (int k = Lb; k < Mb && !bad; k++)
                    for (int v : succ[s.p[k]]) { int pv = s.pos[v]; if (pv >= Mb && pv < Rb) { bad = true; break; } }
            } else {
                for (int k = Mb; k < Rb && !bad; k++)
                    for (int v : pred[s.p[k]]) { int pv = s.pos[v]; if (pv >= Lb && pv < Mb) { bad = true; break; } }
            }
            if (bad) continue;
        }
        double OB = s.PO[Mb] - s.PO[Lb], PB = s.PP[Mb] - s.PP[Lb];
        double OC = s.PO[Rb] - s.PO[Mb], PC = s.PP[Rb] - s.PP[Mb];
        double dC = OC * PB - OB * PC;
        int a = Lb ? s.p[Lb - 1] : -1;
        int b1 = s.p[Lb], b2 = s.p[Mb - 1], c1 = s.p[Mb], c2 = s.p[Rb - 1];
        int d = Rb < n ? s.p[Rb] : -1;
        double dW = wOf(c2, b1) - wOf(b2, c1);
        if (a >= 0) dW += wOf(a, c1) - wOf(a, b1);
        if (d >= 0) dW += wOf(b2, d) - wOf(c2, d);
        double pen = lamB * (max(0.0, s.C + dC - B) - max(0.0, s.C - B)) / B;
        double delta = dW - wc * dC / B - pen;
        if (delta < T * logt[rnd() & 65535]) continue;
        double nC = s.C + dC;
        double dG = (double)Sv(c2, b1) - Sv(b2, c1);
        double dE = (double)Rv(c2, b1) - Rv(b2, c1);
        if (a >= 0) { dG += Sv(a, c1) - Sv(a, b1); dE += Rv(a, c1) - Rv(a, b1); }
        if (d >= 0) { dG += Sv(b2, d) - Sv(c2, d); dE += Rv(b2, d) - Rv(c2, d); }
        rotate(s.p + Lb, s.p + Mb, s.p + Rb);
        for (int k = Lb; k < Rb; k++) s.pos[s.p[k]] = k;
        s.C = nC; s.G += dG; s.E += dE;
        for (int k = Lb; k < n; k++) { s.PO[k + 1] = s.PO[k] + O[s.p[k]]; s.PP[k + 1] = s.PP[k] + pin[s.p[k]]; }
        accN++;
        if (nC <= B) save();
        if ((it & 1048575) == 0) {
            vector<int> seq(s.p, s.p + n);
            s.place_from(seq);
            save();
        }
    }
    fprintf(stderr, "anneal iters=%lld acc=%lld\n", it, accN);
    if (bestF > -1e200) {
        vector<int> seq(bestp, bestp + n);
        s.place_from(seq);
    }
}

static void consider(Sol& best, Sol& s, const char* tag) {
    vector<int> seq(s.p, s.p + n);
    s.place_from(seq);
    if (!s.feasible()) return;
    fprintf(stderr, "%s pts=%.4f C/B=%.4f mS=%.2f mR=%.3f\n", tag, s.points(), s.C / B,
            s.G / max(1, n - 1), s.E / max(1, n - 1));
    if (s.F() > best.F()) best = s;
}

int main() {
    n = (int)num();
    L0 = num();
    B = num();
    Qsum = 0;
    for (int i = 0; i < n; i++) {
        qv[i] = num();
        O[i] = num();
        pin[i] = num();
        pout[i] = num();
        Qsum += qv[i];
    }
    for (int i = 0; i < n * n; i++) S[i] = (float)num();
    for (int i = 0; i < n * n; i++) R[i] = (float)num();
    int m = (int)num();
    for (int k = 0; k < m; k++) {
        int u = (int)num() - 1, v = (int)num() - 1;
        succ[u].push_back(v);
        pred[v].push_back(u);
        indeg0[v]++;
    }
    anyPred = m > 0;
    anyWin = false;
    for (int i = 0; i < n; i++) {
        Lw[i] = (int)num() - 1;
        Rw[i] = (int)num() - 1;
        if (Lw[i] > 0 || Rw[i] < n - 1) {
            anyWin = true;
            tightIds.push_back(i);
        }
    }
    // tighten windows along DAG
    if (anyPred) {
        vector<int> top, deg(indeg0, indeg0 + n);
        for (int i = 0; i < n; i++)
            if (!deg[i]) top.push_back(i);
        for (size_t t = 0; t < top.size(); t++)
            for (int v : succ[top[t]])
                if (!--deg[v]) top.push_back(v);
        for (int u : top)
            for (int v : succ[u]) Lw[v] = max(Lw[v], Lw[u] + 1);
        for (int t = n - 1; t >= 0; t--)
            for (int v : succ[top[t]]) Rw[top[t]] = min(Rw[top[t]], Rw[v] - 1);
        tightIds.clear();
        for (int i = 0; i < n; i++)
            if (Lw[i] > 0 || Rw[i] < n - 1) tightIds.push_back(i);
    }
    iota(byrank, byrank + n, 0);
    stable_sort(byrank, byrank + n, [](int a, int b) {
        double x = O[a] * pin[b], y = O[b] * pin[a];
        if (x != y) return x < y;
        return a < b;
    });
    for (int i = 0; i < n; i++) rankS[byrank[i]] = i;

    double frac50 = 0, recip = 0;
    detect_clusters(frac50, recip);
    bool clustered = recip > 0.55 && ncl >= 3 && ncl <= n / 4;
    bool sparse = !clustered && frac50 < 0.20 && recip < 0.30;
    fprintf(stderr, "n=%d frac50=%.4f recip=%.3f ncl=%d regime=%s\n", n, frac50, recip, ncl,
            clustered ? "cluster" : sparse ? "sparse" : "dense");

    double cR = 0.002 * (Qsum + 80.0 * (n - 1));
    build_topk(cR);

    const double LIMIT = 28.0;
    Sol best;
    best.C = 1e300;
    best.G = 0;
    best.E = 0;
    // dummy infeasible
    {
        vector<int> sm(byrank, byrank + n);
        auto fs = feasible_priority(sm);
        Sol s;
        s.place_from(fs);
        consider(best, s, "smith");
    }

    if (clustered && wall() < 8) {
        double Dlin = Qsum + 70.0 * (n - 1);
        auto seq = cluster_start(Dlin);
        Sol s;
        s.place_from(seq);
        consider(best, s, "cluster");
        // insertion polish a few passes on the cluster start
        double cut = min(LIMIT * 0.35, wall() + 6.0);
        polish_insert(s, cut, 6, false);
        consider(best, s, "cluster+ins");
    }

    if ((sparse || !clustered) && wall() < 3.5) {
        // multi-start chains: several (c, dist, K, maxlen), each followed by insertion
        struct Cfg {
            double c;
            int dist, K, len;
        };
        Cfg cfgs[] = {{cR, 80, 3, 6}, {cR, 120, 3, 8}, {cR * 0.7, 80, 3, 5},
                      {cR * 1.2, 60, 2, 4}, {40, 100, 3, 6}};
        for (auto cfg : cfgs) {
            if (wall() > 3.2) break;
            auto paths = make_chains(cfg.c, cfg.dist, cfg.K, cfg.len);
            auto seq = chain_order(paths);
            Sol s;
            s.place_from(seq);
            consider(best, s, "chain");
            double cut = wall() + 0.35;
            polish_insert(s, cut, 1, true);
            consider(best, s, "chain+ins");
        }
    }

    // more insertion multi-starts from smith and from best, random orders
    if (wall() < 4.5) {
        Sol s = best;
        polish_insert(s, min(4.5, wall() + 0.8), 2, false);
        consider(best, s, "best+ins");
    }
    for (int ms = 0; ms < 1 && wall() < 5.0; ms++) {
        vector<int> sm(byrank, byrank + n);
        for (int i = n - 1; i > 0; i--) swap(sm[i], sm[ri(i + 1)]);
        // lightly perturbed smith priority
        auto seq = feasible_priority(sm);
        Sol s;
        s.place_from(seq);
        polish_insert(s, wall() + 0.8, 3, true);
        consider(best, s, "rand+guided");
    }

    fprintf(stderr, "before anneal specialist=%.4f t=%.2f\n", best.feasible()?best.points():-1, wall());
    {
        vector<int> sm(byrank, byrank + n);
        auto fs = feasible_priority(sm);
        Sol s; s.place_from(fs);
        // Sparse: the cheap Smith seed anneals higher than a strong-edge seed.
        // Clustered: if the interleave is already ahead of Smith, anneal that.
        anneal(s, LIMIT);
        consider(best, s, "anneal");
    }
    // if anneal wrecked a better saved best, consider() keeps the max
    if (!best.feasible()) {
        vector<int> sm(byrank, byrank + n);
        auto fs = feasible_priority(sm);
        best.place_from(fs);
    }
    fprintf(stderr, "FINAL pts=%.6f F=%.6f C/B=%.4f feasible=%d t=%.2f\n", best.points(), best.F(),
            best.C / B, (int)best.feasible(), wall());
    for (int k = 0; k < n; k++) printf("%d%c", best.p[k] + 1, k + 1 == n ? '\n' : ' ');
    return 0;
}
