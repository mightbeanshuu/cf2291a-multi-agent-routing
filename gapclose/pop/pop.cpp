// Population search for CF 2291A.
// 24 feasible permutations. Diverse randomized greedy seeds.
// Order crossover and directed edge recombination, then window/precedence repair.
// Mutation: or-opt (adjacent block relocate) and double-bridge.
// A move is kept only when the true score F = log(Q+G) - Cost/B - 0.002*E improves,
// except kicks, which may worsen and are then re-optimized; the offspring replaces
// the worst parent only when it is feasible and strictly better.
#include <algorithm>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
using namespace std;

static constexpr int MAXN = 500;
static constexpr int POPN = 24;
static constexpr int KC = 28;

static int n, m;
static long long L0, B;
static double Qsum, invB;
static long long Cfix;
static long long olen[MAXN], pin[MAXN], pout[MAXN];
static double S[MAXN * MAXN], risk[MAXN * MAXN];
static int wl[MAXN], wr[MAXN];
static vector<int> succ[MAXN], pred[MAXN];
static bitset<MAXN> mustAfter[MAXN];

static int p[MAXN], pos[MAXN];
static long long PO[MAXN + 1], PP[MAXN + 1];
static double G, E, curF;
static long long C;

static int candOut[MAXN][KC], candIn[MAXN][KC];
static int nOut[MAXN], nIn[MAXN];

static int popo[POPN][MAXN];
static double popF[POPN];
static uint64_t popH[POPN];

static int bestP[MAXN];
static double bestF = -1e300, bestG, bestE, bestPts;
static double accLam = 1.0;
static double popLam[POPN];
static long long bestC;

static uint64_t rngs = 0x9E3779B97F4A7C15ULL;
static inline uint32_t rnd() {
    rngs ^= rngs << 7;
    rngs ^= rngs >> 9;
    rngs ^= rngs << 8;
    return (uint32_t)(rngs >> 32);
}
static inline int ri(int m) {
    if (m <= 1) return 0;
    return (int)(((uint64_t)rnd() * (uint32_t)m) >> 32);
}

static chrono::steady_clock::time_point T0;
static double LIMIT = 45.0;
static int doCheck = 0;
static long long accepts = 0, kids = 0, trials = 0;

static double elapsed() {
    return chrono::duration<double>(chrono::steady_clock::now() - T0).count();
}
static inline double sv(int a, int b) { return S[a * MAXN + b]; }
static inline double rv(int a, int b) { return risk[a * MAXN + b]; }
static inline double Fof(double g, long long c, double e) {
    return log(Qsum + g) - (double)c * invB - 0.002 * e;
}
// Move acceptance can use a tilted cost weight. The stored best and replacement use Fof.
static inline double Facc(double g, long long c, double e) {
    return log(Qsum + g) - accLam * (double)c * invB - 0.002 * e;
}
static inline double points_of(double g, long long c, double e) {
    double U = Qsum + 100.0 * (n - 1);
    if (U <= 0) return 100.0 * exp(-(double)c * invB) * exp(-0.002 * e);
    return 100.0 * (Qsum + g) / U * exp(-(double)c * invB) * exp(-0.002 * e);
}

static int gc() {
    static char b[1 << 16];
    static size_t zp = 0, zz = 0;
    if (zp == zz) {
        zz = fread(b, 1, sizeof b, stdin);
        zp = 0;
        if (!zz) return -1;
    }
    return b[zp++];
}
static double numd() {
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
        double d = 0.1;
        while ((c = gc()) >= '0' && c <= '9') {
            x += (c - '0') * d;
            d *= 0.1;
        }
    }
    return x;
}
static long long numll() {
    int c;
    do c = gc();
    while (c >= 0 && c <= 32);
    long long v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + c - '0';
        c = gc();
    }
    return v;
}

static void rebuild() {
    G = E = 0;
    long long var = 0, ctx = 0;
    PO[0] = PP[0] = 0;
    for (int k = 0; k < n; k++) {
        int a = p[k];
        pos[a] = k;
        PO[k + 1] = PO[k] + olen[a];
        PP[k + 1] = PP[k] + pin[a];
        var += pin[a] * ctx;
        ctx += olen[a];
        if (k + 1 < n) {
            G += sv(a, p[k + 1]);
            E += rv(a, p[k + 1]);
        }
    }
    C = Cfix + var;
    curF = (Qsum + G > 0) ? Facc(G, C, E) : -1e300;
}

static bool windows_ok() {
    static int ps[MAXN];
    for (int k = 0; k < n; k++) {
        int a = p[k];
        if (k < wl[a] || k > wr[a]) return false;
        ps[a] = k;
    }
    if (m) {
        for (int u = 0; u < n; u++)
            for (int v : succ[u])
                if (ps[u] >= ps[v]) return false;
    }
    static uint8_t seen[MAXN];
    memset(seen, 0, n);
    for (int k = 0; k < n; k++) {
        if (p[k] < 0 || p[k] >= n || seen[p[k]]) return false;
        seen[p[k]] = 1;
    }
    return true;
}

static uint64_t hash_of(const int* a) {
    uint64_t h = 1469598103934665603ULL;
    for (int i = 0; i < n; i++) {
        h ^= (uint64_t)a[i] + 1;
        h *= 1099511628211ULL;
    }
    return h;
}

static void note() {
    if (C > B || Qsum + G <= 1e-9) return;
    double f = Fof(G, C, E);
    if (f > bestF) {
        bestF = f;
        bestG = G;
        bestE = E;
        bestC = C;
        bestPts = points_of(G, C, E);
        memcpy(bestP, p, (size_t)n * sizeof(int));
    }
}

// EDF feasibility of the unplaced set on positions k0..n-1 (release times wl, deadlines wr).
static bool edf_ok(const uint8_t* placed, int k0) {
    static int rem[MAXN];
    int nr = 0;
    for (int i = 0; i < n; i++)
        if (!placed[i]) rem[nr++] = i;
    sort(rem, rem + nr, [](int a, int b) {
        if (wl[a] != wl[b]) return wl[a] < wl[b];
        return a < b;
    });
    static int hq[MAXN];
    int hs = 0;
    auto push = [&](int id) {
        int i = hs++;
        hq[i] = id;
        while (i) {
            int par = (i - 1) / 2;
            if (wr[hq[par]] <= wr[hq[i]]) break;
            swap(hq[par], hq[i]);
            i = par;
        }
    };
    auto pop = [&]() {
        int ret = hq[0];
        hq[0] = hq[--hs];
        int i = 0;
        while (true) {
            int l = i * 2 + 1, r = l + 1, best = i;
            if (l < hs && wr[hq[l]] < wr[hq[best]]) best = l;
            if (r < hs && wr[hq[r]] < wr[hq[best]]) best = r;
            if (best == i) break;
            swap(hq[best], hq[i]);
            i = best;
        }
        return ret;
    };
    int j = 0;
    for (int k = k0; k < n; k++) {
        while (j < nr && wl[rem[j]] <= k) push(rem[j++]);
        if (!hs) return false;
        int id = pop();
        if (wr[id] < k) return false;
    }
    return true;
}

// Or-opt as an adjacent block exchange: [a,b) and [b,c) swap order.
// mode 0: accept only when true F improves. mode 1: kick (any legal budget-feasible move).
// mode 2: Metropolis on true F at temperature T.
static bool consider(int a, int b, int c, int mode, double T = 0) {
    trials++;
    if (a < 0 || !(a < b && b < c && c <= n)) return false;
    int left = b - a, right = c - b;
    for (int k = a; k < b; k++) {
        int np = k + right, u = p[k];
        if (np < wl[u] || np > wr[u]) return false;
    }
    for (int k = b; k < c; k++) {
        int np = k - left, u = p[k];
        if (np < wl[u] || np > wr[u]) return false;
    }
    if (m) {
        bitset<MAXN> rb;
        for (int k = b; k < c; k++) rb.set(p[k]);
        for (int k = a; k < b; k++)
            if ((mustAfter[p[k]] & rb).any()) return false;
    }
    long long oa = PO[b] - PO[a], pa = PP[b] - PP[a];
    long long ob = PO[c] - PO[b], pb = PP[c] - PP[b];
    long long dC = ob * pa - oa * pb;
    long long nC = C + dC;
    if (nC > B || nC < 0) return false;
    int x = a ? p[a - 1] : -1;
    int af = p[a], al = p[b - 1], bf = p[b], bl = p[c - 1];
    int y = c < n ? p[c] : -1;
    double dG = 0, dE = 0;
    if (x >= 0) {
        dG += sv(x, bf) - sv(x, af);
        dE += rv(x, bf) - rv(x, af);
    }
    dG += sv(bl, af) - sv(al, bf);
    dE += rv(bl, af) - rv(al, bf);
    if (y >= 0) {
        dG += sv(al, y) - sv(bl, y);
        dE += rv(al, y) - rv(bl, y);
    }
    double nG = G + dG, nE = E + dE;
    if (Qsum + nG <= 1e-9) return false;
    double nF = Facc(nG, nC, nE);
    double dF = nF - curF;
    bool take = false;
    if (mode == 1) take = true;
    else if (dF > 1e-15) take = true;
    else if (mode == 2 && T > 0) {
        double u = ((rnd() + 1.0) / 4294967296.0);
        if (dF > T * log(u)) take = true;
    }
    if (!take) return false;
    rotate(p + a, p + b, p + c);
    for (int k = a; k < c; k++) pos[p[k]] = k;
    for (int k = a; k < c; k++) {
        PO[k + 1] = PO[k] + olen[p[k]];
        PP[k + 1] = PP[k] + pin[p[k]];
    }
    if (doCheck) {
        double g1 = nG, e1 = nE, f1 = nF;
        long long c1 = nC;
        G = nG;
        E = nE;
        C = nC;
        curF = nF;
        rebuild();
        if (c1 != C || fabs(g1 - G) > 1e-4 || fabs(e1 - E) > 1e-4 || fabs(f1 - curF) > 1e-6) {
            fprintf(stderr, "MISMATCH g %.6f %.6f e %.6f %.6f c %lld %lld\n", g1, G, e1, E, c1, C);
            exit(1);
        }
    } else {
        G = nG;
        E = nE;
        C = nC;
        curF = nF;
    }
    accepts++;
    note();
    return true;
}

// Place the segment that starts at v (length len) so that it begins immediately after u.
static bool realize(int u, int v, int len, int mode, double T = 0) {
    if (u == v) return false;
    int iu = pos[u], iv = pos[v];
    if (iv == iu + 1 && len <= 1) return false;
    if (len < 1) len = 1;
    if (iv > iu) {
        if (iv + len > n) len = n - iv;
        if (len < 1 || iu + 1 >= iv) return false;
        return consider(iu + 1, iv, iv + len, mode, T);
    }
    if (iv + len > iu) len = 1;
    if (iv + len - 1 >= iu) {
        if (!(iv + 1 < iu + 1)) return false;
        return consider(iv, iv + 1, iu + 1, mode, T);
    }
    if (!(iv + len < iu + 1)) return false;
    return consider(iv, iv + len, iu + 1, mode, T);
}

static void random_oropt(bool longm) {
    int len = longm ? (4 + ri(min(28, max(1, n / 3)))) : (1 + ri(ri(2) ? 4 : 8));
    if (len >= n) len = n - 1;
    if (len < 1) return;
    int s = ri(n - len + 1);
    if (ri(2) == 0) {
        int room = n - (s + len);
        if (!room) return;
        int cap = longm ? room : min(room, 32);
        int d = 1 + ri(cap);
        if (!longm && ri(2)) d = 1 + ri(min(cap, 8));
        consider(s, s + len, s + len + d, 0);
    } else {
        if (!s) return;
        int cap = longm ? s : min(s, 32);
        int d = 1 + ri(cap);
        if (!longm && ri(2)) d = 1 + ri(min(cap, 8));
        consider(s - d, s, s + len, 0);
    }
}

static void guided_sweep() {
    static int ordU[MAXN];
    static const int lens[] = {1, 2, 3, 4, 6, 8};
    for (int i = 0; i < n; i++) ordU[i] = i;
    for (int i = n - 1; i > 0; i--) {
        int j = ri(i + 1);
        swap(ordU[i], ordU[j]);
    }
    for (int oi = 0; oi < n; oi++) {
        int u = ordU[oi];
        for (int t = 0; t < nOut[u]; t++) {
            int v = candOut[u][t];
            if (pos[v] == pos[u] + 1) continue;
            for (int len : lens)
                if (realize(u, v, len, 0)) break;
        }
        for (int t = 0; t < nIn[u]; t++) {
            int v = candIn[u][t];
            if (pos[u] == pos[v] + 1) continue;
            for (int len : lens)
                if (realize(v, u, len, 0)) break;
        }
    }
}

// Full short or-opt neighborhood. Repeating this until it stops is a true local optimum
// for segment length <= maxLen (distance capped for the longer segments).
static bool exhaustive_once(int maxLen) {
    bool any = false;
    for (int len = 1; len <= maxLen; len++) {
        int maxd = (len <= 2) ? n : (len <= 4 ? 40 : 20);
        for (int s = 0; s + len <= n; s++) {
            int room = n - (s + len);
            int D = room < maxd ? room : maxd;
            for (int d = 1; d <= D; d++) {
                if (consider(s, s + len, s + len + d, 0)) {
                    any = true;
                    break;
                }
            }
            D = s < maxd ? s : maxd;
            for (int d = 1; d <= D; d++) {
                if (consider(s - d, s, s + len, 0)) {
                    any = true;
                    break;
                }
            }
        }
    }
    return any;
}

static void hillclimb() {
    for (int pass = 0; pass < 20 && elapsed() < LIMIT; pass++) {
        long long a0 = accepts;
        guided_sweep();
        int trials = (pass < 2) ? 2500 : 1200;
        for (int t = 0; t < trials && elapsed() < LIMIT; t++) {
            if (ri(100) < 55) {
                int u = ri(n);
                if (nOut[u] > 0 && ri(2)) {
                    int v = candOut[u][ri(nOut[u])];
                    realize(u, v, 1 + ri(6), 0);
                } else if (nIn[u] > 0) {
                    int v = candIn[u][ri(nIn[u])];
                    realize(v, u, 1 + ri(6), 0);
                }
            } else {
                random_oropt(false);
            }
        }
        if (accepts == a0) {
            for (int t = 0; t < 800 && elapsed() < LIMIT; t++) random_oropt(true);
            if (accepts == a0) break;
        }
    }
}

// Cooling or-opt chain on true F. Restores the best feasible state seen during the chain.
static void metro_burst(int ntry, double T0, double T1) {
    if (ntry < 1 || elapsed() >= LIMIT) return;
    if (T1 < 1e-8) T1 = 1e-8;
    if (T0 < T1) T0 = T1;
    int champ[MAXN];
    memcpy(champ, p, (size_t)n * sizeof(int));
    double champTrue = (C <= B && Qsum + G > 1e-9) ? Fof(G, C, E) : -1e300;
    for (int t = 0; t < ntry && elapsed() < LIMIT; t++) {
        double frac = (double)t / (double)ntry;
        double T = T0 * pow(T1 / T0, frac);
        int len = 1 + (ri(6) == 0 ? 2 + ri(8) : ri(3));
        if (len >= n) continue;
        int s = ri(n - len + 1);
        bool moved = false;
        if (ri(100) < 62 && nOut[p[s]] > 0) {
            int v = candOut[p[s]][ri(min(10, nOut[p[s]]))];
            moved = realize(p[s], v, len, 2, T);
        }
        if (!moved && ri(2) == 0) {
            int room = n - (s + len);
            if (room > 0) {
                int cap = min(room, ri(4) ? 20 : room);
                int d = 1 + ri(cap);
                moved = consider(s, s + len, s + len + d, 2, T);
            }
        } else if (!moved && s > 0) {
            int cap = min(s, ri(4) ? 20 : s);
            int d = 1 + ri(cap);
            moved = consider(s - d, s, s + len, 2, T);
        }
        if (moved && C <= B && Qsum + G > 1e-9) {
            double tf = Fof(G, C, E);
            if (tf > champTrue) {
                champTrue = tf;
                memcpy(champ, p, (size_t)n * sizeof(int));
            }
        }
    }
    memcpy(p, champ, (size_t)n * sizeof(int));
    rebuild();
}

static bool double_bridge(bool kick) {
    if (n < 4) return false;
    int best[MAXN];
    double bestLocal = -1e300;
    int found = 0;
    int choice[40][MAXN];
    double choiceF[40];
    int nc = 0;
    for (int t = 0; t < 80 && nc < 40; t++) {
        int lb = 1 + ri(max(1, n / 4));
        int lc = 1 + ri(max(1, n / 4));
        int ld = 1 + ri(max(1, n / 4));
        if (lb + lc + ld > n) {
            lb = lc = ld = 1;
        }
        int rest = n - lb - lc - ld;
        int la = ri(rest + 1);
        int c0 = la, c1 = c0 + lb, c2 = c1 + lc, c3 = c2 + ld;
        static int buf[MAXN];
        int z = 0;
        for (int i = 0; i < c0; i++) buf[z++] = p[i];
        for (int i = c2; i < c3; i++) buf[z++] = p[i];
        for (int i = c1; i < c2; i++) buf[z++] = p[i];
        for (int i = c0; i < c1; i++) buf[z++] = p[i];
        for (int i = c3; i < n; i++) buf[z++] = p[i];
        if (z != n) continue;
        bool ok = true;
        for (int i = 0; i < n; i++) {
            int a = buf[i];
            if (i < wl[a] || i > wr[a]) {
                ok = false;
                break;
            }
        }
        if (!ok) continue;
        if (m) {
            static int ps[MAXN];
            for (int i = 0; i < n; i++) ps[buf[i]] = i;
            for (int u = 0; u < n && ok; u++)
                for (int v : succ[u])
                    if (ps[u] >= ps[v]) ok = false;
            if (!ok) continue;
        }
        double g = 0, e = 0;
        long long var = 0, ctx = 0;
        for (int i = 0; i < n; i++) {
            int a = buf[i];
            var += pin[a] * ctx;
            ctx += olen[a];
            if (i + 1 < n) {
                g += sv(a, buf[i + 1]);
                e += rv(a, buf[i + 1]);
            }
        }
        long long cost = Cfix + var;
        if (cost > B || Qsum + g <= 1e-9) continue;
        double f = Fof(g, cost, e);
        if (nc < 40) {
            memcpy(choice[nc], buf, n * sizeof(int));
            choiceF[nc] = f;
            nc++;
        }
        if (f > bestLocal) {
            bestLocal = f;
            memcpy(best, buf, n * sizeof(int));
            found = 1;
        }
    }
    if (!found) return false;
    if (!kick) {
        if (bestLocal <= curF + 1e-15) return false;
        memcpy(p, best, n * sizeof(int));
        rebuild();
        note();
        return true;
    }
    int pick = ri(nc);
    memcpy(p, choice[pick], n * sizeof(int));
    rebuild();
    note();
    return true;
}

static void force_segment() {
    for (int attempt = 0; attempt < 40; attempt++) {
        int len = 2 + ri(min(36, max(2, n / 5)));
        if (len >= n) len = n / 2;
        int s = ri(n - len + 1);
        if (ri(2) == 0 && s + len < n) {
            int d = 1 + ri(n - (s + len));
            if (consider(s, s + len, s + len + d, 1)) return;
        } else if (s > 0) {
            int d = 1 + ri(s);
            if (consider(s - d, s, s + len, 1)) return;
        }
    }
}

static void force_elite() {
    for (int attempt = 0; attempt < 24; attempt++) {
        int u = ri(n);
        if (!nOut[u]) continue;
        int v = candOut[u][ri(min(4, nOut[u]))];
        if (realize(u, v, 1 + ri(4), 1)) return;
    }
}

// Ratio-greedy fallback (Smith order inside the critical deadline set), random ties.
static void build_ratio() {
    uint8_t used[MAXN] = {};
    int deg[MAXN];
    for (int i = 0; i < n; i++) deg[i] = (int)pred[i].size();
    static int cnt[MAXN + 1];
    for (int t = 0; t < n; t++) {
        memset(cnt, 0, (n + 1) * sizeof(int));
        for (int u = 0; u < n; u++)
            if (!used[u]) cnt[wr[u]]++;
        int c = 0, dcrit = -1;
        for (int d = t; d < n; d++) {
            c += cnt[d];
            if (c >= d - t + 1) {
                dcrit = d;
                break;
            }
        }
        int pool[MAXN], np = 0;
        for (int u = 0; u < n; u++) {
            if (used[u] || deg[u] || wl[u] > t || wr[u] < t) continue;
            if (dcrit >= 0 && wr[u] > dcrit) continue;
            pool[np++] = u;
        }
        int best = -1;
        if (np) {
            sort(pool, pool + np, [](int a, int b) {
                __int128 xa = (__int128)olen[a] * pin[b];
                __int128 xb = (__int128)olen[b] * pin[a];
                if (xa != xb) return xa < xb;
                return a < b;
            });
            int rcl = min(np, 1 + ri(3));
            best = pool[ri(rcl)];
        }
        if (best < 0) {
            for (int u = 0; u < n; u++)
                if (!used[u] && !deg[u] && wl[u] <= t && wr[u] >= t && (best < 0 || wr[u] < wr[best])) best = u;
        }
        if (best < 0) {
            for (int u = 0; u < n; u++)
                if (!used[u] && (best < 0 || wr[u] < wr[best] || (wr[u] == wr[best] && wl[u] < wl[best]))) best = u;
        }
        used[best] = 1;
        p[t] = best;
        for (int v : succ[best]) deg[v]--;
    }
}

// One cost-aware completion of the suffix. Windows and precedence only (no nested EDF).
// Returns true F of the finished tour, or -1e300 if it breaks a window, precedence, or the budget.
static double complete_F(const int* prefix, int k, const uint8_t* placed0, const int* npred0, const int* srt,
                         double wS, double wR, double wC, double H) {
    int tmp[MAXN];
    memcpy(tmp, prefix, (size_t)k * sizeof(int));
    uint8_t placed[MAXN];
    memcpy(placed, placed0, n);
    int npred[MAXN];
    memcpy(npred, npred0, (size_t)n * sizeof(int));
    int pr = (k > 0) ? prefix[k - 1] : -1;
    for (int t = k; t < n; t++) {
        int pick = -1;
        int urg = -1;
        for (int u = 0; u < n; u++) {
            if (placed[u] || npred[u] || wl[u] > t || wr[u] < t) continue;
            if (wr[u] <= t && (urg < 0 || wr[u] < wr[urg])) urg = u;
        }
        if (urg >= 0) {
            pick = urg;
        } else {
            double sumPin = 0, sumO = 0, best = -1e300;
            for (int idx = 0; idx < n; idx++) {
                int v = srt[idx];
                if (placed[v]) continue;
                if (!npred[v] && wl[v] <= t && wr[v] >= t) {
                    double inv = (olen[v] * sumPin - sumO * (double)pin[v]) * invB;
                    double link = (pr < 0) ? 0.0 : wS * sv(pr, v) / H - wR * 0.002 * rv(pr, v);
                    double sc = link - wC * inv;
                    if (sc > best) {
                        best = sc;
                        pick = v;
                    }
                }
                sumPin += (double)pin[v];
                sumO += (double)olen[v];
            }
        }
        if (pick < 0) {
            for (int u = 0; u < n; u++)
                if (!placed[u] && !npred[u] && wl[u] <= t && wr[u] >= t) {
                    pick = u;
                    break;
                }
        }
        if (pick < 0) {
            for (int u = 0; u < n; u++)
                if (!placed[u]) {
                    pick = u;
                    break;
                }
        }
        tmp[t] = pick;
        placed[pick] = 1;
        for (int w : succ[pick]) npred[w]--;
        pr = pick;
    }
    static int ps[MAXN];
    double g = 0, e = 0;
    long long var = 0, ctx = 0;
    for (int i = 0; i < n; i++) {
        int a = tmp[i];
        if (i < wl[a] || i > wr[a]) return -1e300;
        ps[a] = i;
        var += pin[a] * ctx;
        ctx += olen[a];
        if (i + 1 < n) {
            g += sv(a, tmp[i + 1]);
            e += rv(a, tmp[i + 1]);
        }
    }
    if (m) {
        for (int u = 0; u < n; u++)
            for (int v : succ[u])
                if (ps[u] >= ps[v]) return -1e300;
    }
    long long cost = Cfix + var;
    if (cost > B || Qsum + g <= 1e-9) return -1e300;
    return Fof(g, cost, e);
}

// Greedy whose choice at each position is the one with the best cost-aware completion.
// Width 1: a rollout, not a prefix beam. Randomises near-ties.
static void rollout_seed(int id) {
    double wS = 0.85 + (id % 4) * 0.12;
    double wR = 0.9 + (id % 3) * 0.35;
    double wC = 1.05 + (id % 5) * 0.22;
    double H = Qsum + 70.0 * (n - 1);
    if (H < 1) H = 1;
    int rcl = (n >= 380) ? 2 : 3;
    static int srt[MAXN];
    for (int i = 0; i < n; i++) srt[i] = i;
    sort(srt, srt + n, [](int a, int b) {
        __int128 xa = (__int128)olen[a] * pin[b];
        __int128 xb = (__int128)olen[b] * pin[a];
        if (xa != xb) return xa < xb;
        return a < b;
    });
    uint8_t placed[MAXN] = {};
    int npred[MAXN];
    for (int i = 0; i < n; i++) npred[i] = (int)pred[i].size();
    for (int k = 0; k < n; k++) {
        if (elapsed() > LIMIT * 0.55) {
            // Finish with the same myopic rule if the rollout budget is spent.
            int pick = -1;
            double best = -1e300, sumPin = 0, sumO = 0;
            int pr = k ? p[k - 1] : -1;
            int urg = -1;
            for (int u = 0; u < n; u++)
                if (!placed[u] && !npred[u] && wl[u] <= k && wr[u] <= k && (urg < 0 || wr[u] < wr[urg])) urg = u;
            if (urg >= 0) pick = urg;
            else {
                for (int idx = 0; idx < n; idx++) {
                    int v = srt[idx];
                    if (placed[v]) continue;
                    if (!npred[v] && wl[v] <= k && wr[v] >= k) {
                        double inv = (olen[v] * sumPin - sumO * (double)pin[v]) * invB;
                        double link = (pr < 0) ? 0.0 : wS * sv(pr, v) / H - wR * 0.002 * rv(pr, v);
                        double sc = link - wC * inv;
                        if (sc > best) {
                            best = sc;
                            pick = v;
                        }
                    }
                    sumPin += (double)pin[v];
                    sumO += (double)olen[v];
                }
            }
            if (pick < 0) {
                for (int u = 0; u < n; u++)
                    if (!placed[u]) {
                        pick = u;
                        break;
                    }
            }
            placed[pick] = 1;
            p[k] = pick;
            for (int w : succ[pick]) npred[w]--;
            continue;
        }
        struct Sc {
            double s;
            int v;
        };
        Sc sc[MAXN];
        int ns = 0;
        int pr = k ? p[k - 1] : -1;
        int urgN = 0;
        for (int u = 0; u < n; u++)
            if (!placed[u] && !npred[u] && wl[u] <= k && wr[u] <= k) urgN++;
        double sumPin = 0, sumO = 0;
        if (urgN) {
            for (int u = 0; u < n; u++)
                if (!placed[u] && !npred[u] && wl[u] <= k && wr[u] <= k) {
                    double link = (pr < 0) ? 0.0 : wS * sv(pr, u) / H - wR * 0.002 * rv(pr, u);
                    sc[ns].s = link;
                    sc[ns].v = u;
                    ns++;
                }
        } else {
            for (int idx = 0; idx < n; idx++) {
                int v = srt[idx];
                if (placed[v]) continue;
                if (!npred[v] && wl[v] <= k && wr[v] >= k) {
                    double inv = (olen[v] * sumPin - sumO * (double)pin[v]) * invB;
                    double link = (pr < 0) ? 0.0 : wS * sv(pr, v) / H - wR * 0.002 * rv(pr, v);
                    sc[ns].s = link - wC * inv + 1e-7 * (int)(rnd() & 255);
                    sc[ns].v = v;
                    ns++;
                }
                sumPin += (double)pin[v];
                sumO += (double)olen[v];
            }
        }
        if (!ns) {
            int pick = -1;
            for (int u = 0; u < n; u++)
                if (!placed[u]) {
                    pick = u;
                    break;
                }
            placed[pick] = 1;
            p[k] = pick;
            for (int w : succ[pick]) npred[w]--;
            continue;
        }
        int lim = ns < rcl ? ns : rcl;
        for (int i = 0; i < lim; i++) {
            int bi = i;
            for (int j = i + 1; j < ns; j++)
                if (sc[j].s > sc[bi].s) bi = j;
            swap(sc[i], sc[bi]);
        }
        int pick = sc[0].v;
        double bestF = -1e300;
        int feasN = 0;
        for (int i = 0; i < lim; i++) {
            int v = sc[i].v;
            placed[v] = 1;
            bool ok = (k + 1 >= n) || edf_ok(placed, k + 1);
            if (ok) {
                p[k] = v;
                for (int w : succ[v]) npred[w]--;
                double f = (k + 1 >= n) ? 0.0 : complete_F(p, k + 1, placed, npred, srt, wS, wR, wC, H);
                if (k + 1 >= n) {
                    rebuild();
                    f = (C <= B) ? curF : -1e300;
                }
                for (int w : succ[v]) npred[w]++;
                if (f > bestF) {
                    bestF = f;
                    pick = v;
                }
                feasN++;
            }
            placed[v] = 0;
        }
        if (!feasN) pick = sc[0].v;
        // Near-tie: keep the rollout choice. Commit.
        placed[pick] = 1;
        p[k] = pick;
        for (int w : succ[pick]) npred[w]--;
        (void)bestF;
    }
}

// Link-aware greedy. Random tie-break inside a restricted candidate list.
static void greedy_seed(int id) {
    double wS = 0.75 + (id % 5) * 0.15;
    double wR = 0.8 + ((id / 5) % 4) * 0.35;
    double wC = 0.9 + (id % 8) * 0.28;
    double noise = (id % 4 == 0) ? 0.0 : (0.00012 * (1 + (id % 5)));
    int rcl = 1 + (id % 5 == 0 ? 0 : (id % 4));
    double H = Qsum + 70.0 * (n - 1);
    if (H < 1) H = 1;
    rngs ^= (uint64_t)(id + 1) * 0xD1B54A32D192ED03ULL;

    static int srt[MAXN];
    for (int i = 0; i < n; i++) srt[i] = i;
    sort(srt, srt + n, [](int a, int b) {
        __int128 xa = (__int128)olen[a] * pin[b];
        __int128 xb = (__int128)olen[b] * pin[a];
        if (xa != xb) return xa < xb;
        return a < b;
    });

    uint8_t placed[MAXN] = {};
    int npred[MAXN];
    for (int i = 0; i < n; i++) npred[i] = (int)pred[i].size();
    int prev = -1;
    for (int k = 0; k < n; k++) {
        int urgent[MAXN], nu = 0, readyN = 0;
        for (int u = 0; u < n; u++) {
            if (placed[u] || npred[u] || wl[u] > k || wr[u] < k) continue;
            readyN++;
            if (wr[u] <= k) urgent[nu++] = u;
        }
        double sumPin = 0, sumO = 0;
        struct Sc {
            double s;
            int v;
        };
        static Sc sc[MAXN];
        int ns = 0;
        const int* base = (nu ? urgent : nullptr);
        int nb = nu;
        if (!nu) {
            for (int idx = 0; idx < n; idx++) {
                int v = srt[idx];
                if (placed[v]) continue;
                if (!npred[v] && wl[v] <= k && wr[v] >= k) {
                    double inv = (olen[v] * sumPin - sumO * (double)pin[v]) * invB;
                    double link = 0;
                    if (prev >= 0) link = wS * sv(prev, v) / H - wR * 0.002 * rv(prev, v);
                    sc[ns].s = link - wC * inv + noise * ((rnd() >> 8) * (1.0 / 16777216.0));
                    sc[ns].v = v;
                    ns++;
                }
                sumPin += (double)pin[v];
                sumO += (double)olen[v];
            }
        } else {
            for (int i = 0; i < nu; i++) {
                int v = urgent[i];
                double link = 0;
                if (prev >= 0) link = wS * sv(prev, v) / H - wR * 0.002 * rv(prev, v);
                sc[ns].s = link + noise * ((rnd() >> 8) * (1.0 / 16777216.0));
                sc[ns].v = v;
                ns++;
            }
        }
        (void)base;
        (void)nb;
        (void)readyN;
        int pick = -1;
        if (ns) {
            sort(sc, sc + ns, [](const Sc& a, const Sc& b) { return a.s > b.s; });
            int lim = min(ns, max(rcl, 1));
            int feas[8], nf = 0;
            int cap = min(lim, 8);
            // collect up to cap EDF-feasible agents, scanning a few extra if needed
            for (int i = 0; i < ns && nf < cap; i++) {
                int v = sc[i].v;
                placed[v] = 1;
                bool ok = (k + 1 >= n) || edf_ok(placed, k + 1);
                placed[v] = 0;
                if (ok) feas[nf++] = v;
                if (i >= lim + 6 && nf) break;
            }
            if (nf) pick = feas[ri(nf)];
        }
        if (pick < 0) {
            for (int u = 0; u < n; u++) {
                if (placed[u] || npred[u] || wl[u] > k || wr[u] < k) continue;
                if (pick < 0 || wr[u] < wr[pick]) pick = u;
            }
        }
        if (pick < 0) {
            for (int u = 0; u < n; u++)
                if (!placed[u] && (pick < 0 || wr[u] < wr[pick])) pick = u;
        }
        placed[pick] = 1;
        p[k] = pick;
        prev = pick;
        for (int w : succ[pick]) npred[w]--;
    }
}

// Rebuild a feasible order that follows prefPos as closely as constraints allow.
static void repair_from_rank(const int* rank) {
    uint8_t placed[MAXN] = {};
    int npred[MAXN];
    for (int i = 0; i < n; i++) npred[i] = (int)pred[i].size();
    for (int k = 0; k < n; k++) {
        int pool[MAXN], np = 0, urg[MAXN], nu = 0;
        for (int u = 0; u < n; u++) {
            if (placed[u] || npred[u] || wl[u] > k || wr[u] < k) continue;
            pool[np++] = u;
            if (wr[u] <= k) urg[nu++] = u;
        }
        int* src = nu ? urg : pool;
        int ns = nu ? nu : np;
        sort(src, src + ns, [&](int a, int b) {
            if (rank[a] != rank[b]) return rank[a] < rank[b];
            return a < b;
        });
        int pick = -1;
        int tested = 0;
        for (int i = 0; i < ns; i++) {
            int v = src[i];
            placed[v] = 1;
            bool ok = (k + 1 >= n) || edf_ok(placed, k + 1);
            placed[v] = 0;
            if (ok) {
                pick = v;
                break;
            }
            if (++tested >= 6 && nu == 0) break;
        }
        if (pick < 0) {
            for (int i = 0; i < ns; i++) {
                int v = src[i];
                placed[v] = 1;
                bool ok = (k + 1 >= n) || edf_ok(placed, k + 1);
                placed[v] = 0;
                if (ok) {
                    pick = v;
                    break;
                }
            }
        }
        if (pick < 0 && ns) pick = src[0];
        if (pick < 0) {
            for (int u = 0; u < n; u++)
                if (!placed[u]) {
                    pick = u;
                    break;
                }
        }
        placed[pick] = 1;
        p[k] = pick;
        for (int w : succ[pick]) npred[w]--;
    }
    rebuild();
}

static void order_crossover(const int* A, const int* B) {
    int i = ri(n), j = ri(n);
    if (i > j) swap(i, j);
    int child[MAXN];
    uint8_t used[MAXN] = {};
    for (int k = i; k <= j; k++) {
        child[k] = A[k];
        used[A[k]] = 1;
    }
    int pc = (j + 1) % n;
    for (int t = 0; t < n; t++) {
        int v = B[(j + 1 + t) % n];
        if (!used[v]) {
            child[pc] = v;
            used[v] = 1;
            pc = (pc + 1) % n;
        }
    }
    int rank[MAXN];
    for (int k = 0; k < n; k++) rank[child[k]] = k;
    repair_from_rank(rank);
}

// Directed edge recombination: walk parent successors, repair by the same decoder.
static void edge_recombine(const int* A, const int* B) {
    int nextA[MAXN], nextB[MAXN];
    for (int i = 0; i < n; i++) nextA[i] = nextB[i] = -1;
    for (int i = 0; i + 1 < n; i++) {
        nextA[A[i]] = A[i + 1];
        nextB[B[i]] = B[i + 1];
    }
    int seq[MAXN];
    uint8_t used[MAXN] = {};
    int prev = -1;
    double H = Qsum + 70.0 * (n - 1);
    if (H < 1) H = 1;
    for (int k = 0; k < n; k++) {
        int opts[2], no = 0;
        if (prev >= 0) {
            int a = nextA[prev], b = nextB[prev];
            if (a >= 0 && !used[a]) opts[no++] = a;
            if (b >= 0 && !used[b] && b != a) opts[no++] = b;
        }
        int pick = -1;
        if (no == 1) pick = opts[0];
        else if (no == 2) {
            double m0 = sv(prev, opts[0]) / H - 0.002 * rv(prev, opts[0]);
            double m1 = sv(prev, opts[1]) / H - 0.002 * rv(prev, opts[1]);
            if (fabs(m0 - m1) < 1e-6) pick = opts[ri(2)];
            else pick = (m0 > m1) ? opts[0] : opts[1];
        } else {
            double best = -1e300;
            int top[3], nt = 0;
            for (int v = 0; v < n; v++) {
                if (used[v]) continue;
                double m = (prev < 0) ? 0.0 : sv(prev, v) / H - 0.002 * rv(prev, v);
                m += 1e-9 * ri(1024);
                if (nt < 3) {
                    top[nt++] = v;
                    if (m > best) best = m;
                } else {
                    int worst = 0;
                    for (int t = 1; t < 3; t++) {
                        double mt = (prev < 0) ? 0 : sv(prev, top[t]) / H - 0.002 * rv(prev, top[t]);
                        double mw = (prev < 0) ? 0 : sv(prev, top[worst]) / H - 0.002 * rv(prev, top[worst]);
                        if (mt < mw) worst = t;
                    }
                    double mw = (prev < 0) ? 0 : sv(prev, top[worst]) / H - 0.002 * rv(prev, top[worst]);
                    if (m > mw) top[worst] = v;
                }
            }
            (void)best;
            if (nt) pick = top[ri(nt)];
        }
        if (pick < 0) {
            for (int v = 0; v < n; v++)
                if (!used[v]) {
                    pick = v;
                    break;
                }
        }
        seq[k] = pick;
        used[pick] = 1;
        prev = pick;
    }
    int rank[MAXN];
    for (int k = 0; k < n; k++) rank[seq[k]] = k;
    repair_from_rank(rank);
}

static void save_pop(int i) {
    memcpy(popo[i], p, (size_t)n * sizeof(int));
    popF[i] = (C <= B && Qsum + G > 1e-9) ? Fof(G, C, E) : -1e300;
    popLam[i] = accLam;
    popH[i] = hash_of(p);
}

static void load_arr(const int* a) {
    memcpy(p, a, n * sizeof(int));
    rebuild();
}

static int tournament() {
    int a = ri(POPN), b = ri(POPN), c = ri(POPN);
    if (popF[b] > popF[a]) a = b;
    if (popF[c] > popF[a]) a = c;
    return a;
}

static void consider_pop() {
    note();
    if (C > B || !windows_ok() || Qsum + G <= 1e-9) return;
    double trueF = Fof(G, C, E);
    uint64_t h = hash_of(p);
    for (int i = 0; i < POPN; i++)
        if (popH[i] == h) return;
    int w = 0;
    for (int i = 1; i < POPN; i++)
        if (popF[i] < popF[w]) w = i;
    if (trueF > popF[w] + 1e-15) save_pop(w);
}

static void intensify_offspring() {
    if (C > B || !windows_ok()) return;
    hillclimb();
    int champ[MAXN];
    memcpy(champ, p, (size_t)n * sizeof(int));
    double champTrue = (C <= B && Qsum + G > 1e-9) ? Fof(G, C, E) : -1e300;
    for (int k = 0; k < 2 && elapsed() < LIMIT; k++) {
        load_arr(champ);
        if (k == 1) {
            double_bridge(true);
            if (ri(2)) force_segment();
        }
        if (C > B || !windows_ok()) load_arr(champ);
        metro_burst(50000, 0.02, 0.0002);
        if (C <= B && windows_ok() && Qsum + G > 1e-9 && Fof(G, C, E) > champTrue) {
            champTrue = Fof(G, C, E);
            memcpy(champ, p, (size_t)n * sizeof(int));
        }
        if (C <= B && windows_ok()) hillclimb();
        if (C <= B && windows_ok() && Qsum + G > 1e-9 && Fof(G, C, E) > champTrue) {
            champTrue = Fof(G, C, E);
            memcpy(champ, p, (size_t)n * sizeof(int));
        }
    }
    load_arr(champ);
    consider_pop();
}

static void build_candidates() {
    double H = Qsum + 70.0 * (n - 1);
    if (H < 1) H = 1;
    vector<pair<double, int>> row;
    row.reserve(n);
    for (int u = 0; u < n; u++) {
        row.clear();
        for (int v = 0; v < n; v++) {
            if (v == u) continue;
            if (wr[v] < wl[u] + 1) continue;
            if (m && mustAfter[v].test(u)) continue;
            double merit = sv(u, v) / H - 0.002 * rv(u, v);
            row.push_back({-merit, v});
        }
        if ((int)row.size() < 2) {
            row.clear();
            for (int v = 0; v < n; v++)
                if (v != u) {
                    double merit = sv(u, v) / H - 0.002 * rv(u, v);
                    row.push_back({-merit, v});
                }
        }
        int k = min(KC, (int)row.size());
        partial_sort(row.begin(), row.begin() + k, row.end());
        nOut[u] = k;
        for (int t = 0; t < k; t++) candOut[u][t] = row[t].second;
        row.clear();
        for (int v = 0; v < n; v++) {
            if (v == u) continue;
            if (wr[u] < wl[v] + 1) continue;
            if (m && mustAfter[u].test(v)) continue;
            double merit = sv(v, u) / H - 0.002 * rv(v, u);
            row.push_back({-merit, v});
        }
        if ((int)row.size() < 2) {
            row.clear();
            for (int v = 0; v < n; v++)
                if (v != u) {
                    double merit = sv(v, u) / H - 0.002 * rv(v, u);
                    row.push_back({-merit, v});
                }
        }
        k = min(KC, (int)row.size());
        partial_sort(row.begin(), row.begin() + k, row.end());
        nIn[u] = k;
        for (int t = 0; t < k; t++) candIn[u][t] = row[t].second;
    }
}

static void read_input() {
    n = (int)numll();
    L0 = numll();
    B = numll();
    Qsum = 0;
    Cfix = 0;
    for (int i = 0; i < n; i++) {
        double q = numd();
        olen[i] = numll();
        pin[i] = numll();
        pout[i] = numll();
        Qsum += q;
        Cfix += pout[i] * olen[i] + pin[i] * L0;
    }
    if (Qsum <= 0) Qsum = 1e-9;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) S[i * MAXN + j] = numd();
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) risk[i * MAXN + j] = numd();
    m = (int)numll();
    for (int i = 0; i < n; i++) {
        succ[i].clear();
        pred[i].clear();
        mustAfter[i].reset();
    }
    for (int k = 0; k < m; k++) {
        int u = (int)numll() - 1, v = (int)numll() - 1;
        succ[u].push_back(v);
        pred[v].push_back(u);
    }
    for (int i = 0; i < n; i++) {
        wl[i] = (int)numll() - 1;
        wr[i] = (int)numll() - 1;
    }
    int indeg[MAXN] = {};
    for (int i = 0; i < n; i++) indeg[i] = (int)pred[i].size();
    int top[MAXN], nt = 0;
    for (int i = 0; i < n; i++)
        if (!indeg[i]) top[nt++] = i;
    for (int h = 0; h < nt; h++)
        for (int v : succ[top[h]])
            if (--indeg[v] == 0) top[nt++] = v;
    for (int i = 0; i < nt; i++)
        for (int v : succ[top[i]]) wl[v] = max(wl[v], wl[top[i]] + 1);
    for (int i = nt - 1; i >= 0; i--)
        for (int v : succ[top[i]]) wr[top[i]] = min(wr[top[i]], wr[v] - 1);
    if (m) {
        for (int s = 0; s < n; s++) {
            int st[MAXN], sp = 0;
            for (int v : succ[s]) {
                if (!mustAfter[s].test(v)) {
                    mustAfter[s].set(v);
                    st[sp++] = v;
                }
            }
            while (sp) {
                int u = st[--sp];
                for (int v : succ[u])
                    if (!mustAfter[s].test(v)) {
                        mustAfter[s].set(v);
                        st[sp++] = v;
                    }
            }
        }
    }
    invB = 1.0 / (double)B;
}

// Diverse feasible greedy: synergy minus a scaled residual-mass cost, random near-ties.
// cost term matches (O_u * remaining pin - pin_u * remaining O) / B.
static void nn_seed(int id) {
    static const double pressures[] = {0.0, 0.05, 0.1, 0.2, 0.4, 0.8, 1.2, 2.0};
    double cp = pressures[id % 8];
    if ((id / 8) % 2) cp *= 0.5 + 0.15 * (id % 5);
    double H = Qsum + 60.0 * (n - 1);
    if (H < 1) H = 1;
    int rcl = 1 + (id % 4 == 0 ? 0 : (id % 3));
    uint8_t placed[MAXN] = {};
    int npred[MAXN];
    for (int i = 0; i < n; i++) npred[i] = (int)pred[i].size();
    long long remO = 0, remP = 0;
    for (int i = 0; i < n; i++) {
        remO += olen[i];
        remP += pin[i];
    }
    int prev = -1;
    for (int k = 0; k < n; k++) {
        int urg[MAXN], nu = 0;
        struct Sc {
            double s;
            int v;
        };
        Sc sc[MAXN];
        int ns = 0;
        for (int u = 0; u < n; u++) {
            if (placed[u] || npred[u] || wl[u] > k || wr[u] < k) continue;
            if (wr[u] <= k) urg[nu++] = u;
            double link = (prev < 0) ? 0.0 : sv(prev, u) / H - 0.002 * rv(prev, u);
            double inv = (double)(olen[u] * remP - pin[u] * remO) * invB;
            double noise = 1e-8 * (int)(rnd() & 1023);
            sc[ns].s = link - cp * inv + noise;
            sc[ns].v = u;
            ns++;
        }
        int pick = -1;
        if (nu) {
            pick = urg[ri(nu)];
            double best = -1e300;
            for (int i = 0; i < nu; i++) {
                int v = urg[i];
                double link = (prev < 0) ? 0.0 : sv(prev, v) / H - 0.002 * rv(prev, v);
                double noise = 1e-8 * (int)(rnd() & 1023);
                if (link + noise > best) {
                    best = link + noise;
                    pick = v;
                }
            }
        } else if (ns) {
            int lim = ns < rcl ? ns : rcl;
            for (int i = 0; i < lim; i++) {
                int bi = i;
                for (int j = i + 1; j < ns; j++)
                    if (sc[j].s > sc[bi].s) bi = j;
                swap(sc[i], sc[bi]);
            }
            int feas[8], nf = 0;
            for (int i = 0; i < ns && nf < lim; i++) {
                int v = sc[i].v;
                placed[v] = 1;
                bool ok = (k + 1 >= n) || edf_ok(placed, k + 1);
                placed[v] = 0;
                if (ok) feas[nf++] = v;
                if (i > lim + 8 && nf) break;
            }
            if (nf) pick = feas[ri(nf)];
            else pick = sc[0].v;
        }
        if (pick < 0) {
            for (int u = 0; u < n; u++)
                if (!placed[u]) {
                    pick = u;
                    break;
                }
        }
        placed[pick] = 1;
        p[k] = pick;
        prev = pick;
        remO -= olen[pick];
        remP -= pin[pick];
        for (int w : succ[pick]) npred[w]--;
    }
}

int main() {
    read_input();
    if (getenv("POP_SEC")) LIMIT = atof(getenv("POP_SEC"));
    if (getenv("POP_CHECK")) doCheck = atoi(getenv("POP_CHECK"));
    if (getenv("POP_SEED")) rngs ^= (uint64_t)atoll(getenv("POP_SEED")) * 0x9E3779B97F4A7C15ULL;
    T0 = chrono::steady_clock::now();
    if (n <= 1) {
        printf("1\n");
        return 0;
    }
    build_candidates();

    for (int i = 0; i < POPN && elapsed() < LIMIT; i++) {
        if (i % 6 == 0) nn_seed(i);
        else if (i % 6 == 1) build_ratio();
        else greedy_seed(i);
        accLam = (i % 3 == 0) ? 0.55 : (i % 3 == 1) ? 1.0 : 1.65;
        rebuild();
        if (C > B || !windows_ok()) {
            build_ratio();
            rebuild();
        }
        if (C <= B && windows_ok()) hillclimb();
        if (C > B || !windows_ok()) {
            build_ratio();
            rebuild();
        }
        save_pop(i);
        note();
        fprintf(stderr, "seed %d pts=%.3f best=%.3f t=%.2f\n", i,
                (C <= B) ? points_of(G, C, E) : -1.0, bestPts, elapsed());
    }
    // If seeding was cut short, fill the rest from the best so far.
    for (int i = 0; i < POPN; i++) {
        if (popF[i] == 0 && popH[i] == 0) {
            load_arr(bestP);
            save_pop(i);
        }
    }

    double nextLog = 1.0;
    fprintf(stderr, "t=%.2f init best=%.4f F=%.6f\n", elapsed(), bestPts, bestF);

    while (elapsed() < LIMIT) {
        if (elapsed() >= nextLog) {
            fprintf(stderr, "t=%.2f best=%.4f F=%.6f kids=%lld acc=%lld trials=%lld G=%.1f E=%.2f C/B=%.4f\n",
                    elapsed(), bestPts, bestF, kids, accepts, trials, bestG, bestE, (double)bestC * invB);
            nextLog += 3.0;
        }
        int a = tournament();
        int b = tournament();
        if (a == b) b = (b + 1) % POPN;
        if (ri(10) < 7) order_crossover(popo[a], popo[b]);
        else edge_recombine(popo[a], popo[b]);
        accLam = (ri(3) == 0) ? popLam[a] : (ri(2) ? popLam[b] : ((a + kids) % 3 == 0 ? 0.55 : (a % 3 == 1 ? 1.0 : 1.65)));
        rebuild();
        kids++;
        if (C > B || !windows_ok()) continue;
        intensify_offspring();
    }
    fprintf(stderr, "t=%.2f FINAL best=%.4f F=%.6f kids=%lld acc=%lld G=%.1f E=%.2f C/B=%.4f\n",
            elapsed(), bestPts, bestF, kids, accepts, bestG, bestE, (double)bestC * invB);
    for (int i = 0; i < n; i++) {
        if (i) putchar(' ');
        printf("%d", bestP[i] + 1);
    }
    putchar('\n');
    return 0;
}
