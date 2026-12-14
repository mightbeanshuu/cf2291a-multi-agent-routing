// ICPC 2026 Online Challenge 2 (Huawei) - A. Multi-Agent Collaboration Routing
// Single-file solver: feasibility-guarded constructions + budget-feasibility search
// + simulated annealing with incremental O(1)/O(small) move evaluation.
// (pasted by user 10 Dec 2026 for benchmarking; source unknown)
#include <bits/stdc++.h>
#include <chrono>
#include <queue>
#include <numeric>
#include <cmath>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

static const int MAXN = 512;
static const int MAXM = 1 << 16;

static int N;
static ll L0, B;
static double Qv[MAXN], Qsum;
static ll O[MAXN], PIN[MAXN], POUT[MAXN];
struct Wt { double s, r; };
static Wt W[MAXN][MAXN];
static int lo0[MAXN], hi0[MAXN];
static int lo_[MAXN], hi_[MAXN];
static int Mcnt, eu[MAXM], ev[MAXM];
static int sOff[MAXN + 2], sAdj[MAXM + 1], pOff[MAXN + 2], pAdj[MAXM + 1];

struct Cfg {
    int moves = 511;
    int adaptive = 1;
    int restarts = 1;
    double tl = 4.20;
    ull seed = 20260101ULL;
    int constructOnly = 0;
    double alpha = 0.5;
    double beta = 0.02;
    double reheat = 0.5;
    int verbose = 0;
    int selftest = 0;
    int mc = 0;
    int noc = 0;
} cfg;

static chrono::steady_clock::time_point T_START;
static inline double nowSec() {
    return chrono::duration<double>(chrono::steady_clock::now() - T_START).count();
}

struct Rng {
    ull a, b;
    static ull sm(ull& x) {
        x += 0x9e3779b97f4a7c15ULL; ull z = x;
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
        z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
        return z ^ (z >> 31);
    }
    void seed(ull s) { a = sm(s); b = sm(s); if (!a && !b) a = 1; }
    inline ull next() {
        ull s0 = a, s1 = b, r = s0 + s1;
        s1 ^= s0;
        a = ((s0 << 24) | (s0 >> 40)) ^ s1 ^ (s1 << 16);
        b = (s1 << 37) | (s1 >> 27);
        return r;
    }
    inline int below(int n) { return (int)(((unsigned __int128)next() * (ull)n) >> 64); }
    inline double uni() { return (next() >> 11) * (1.0 / 9007199254740992.0); }
};

static char* ibuf; static size_t ilen, ipos;
static void readAll() {
    size_t cap = 1 << 22; ibuf = (char*)malloc(cap); ilen = 0;
    for (;;) {
        if (ilen == cap) { cap <<= 1; ibuf = (char*)realloc(ibuf, cap); }
        size_t r = fread(ibuf + ilen, 1, cap - ilen, stdin);
        if (r == 0) break;
        ilen += r;
    }
    ipos = 0;
}
static inline void skipws() { while (ipos < ilen && (ibuf[ipos] == ' ' || ibuf[ipos] == '\n' || ibuf[ipos] == '\r' || ibuf[ipos] == '\t')) ipos++; }
static ll readInt() {
    skipws(); bool neg = false;
    if (ipos < ilen && ibuf[ipos] == '-') { neg = true; ipos++; }
    ll v = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') v = v * 10 + (ibuf[ipos++] - '0');
    return neg ? -v : v;
}
static double readReal() {
    skipws();
    ll ip = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') ip = ip * 10 + (ibuf[ipos++] - '0');
    if (ipos < ilen && ibuf[ipos] == '.') {
        ipos++;
        ll fp = 0, sc = 1;
        while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') { fp = fp * 10 + (ibuf[ipos++] - '0'); sc *= 10; }
        return ((double)ip * (double)sc + (double)fp) / (double)sc;
    }
    return (double)ip;
}

static bool validateFull(const vector<int>& perm, ll& cost, double& G, double& E) {
    if ((int)perm.size() != N) return false;
    static int pos[MAXN];
    static char seen[MAXN];
    memset(seen, 0, sizeof(seen));
    for (int k = 0; k < N; k++) {
        int a = perm[k];
        if (a < 0 || a >= N || seen[a]) return false;
        seen[a] = 1; pos[a] = k;
        if (k < lo0[a] || k > hi0[a]) return false;
    }
    for (int i = 0; i < Mcnt; i++) if (pos[eu[i]] >= pos[ev[i]]) return false;
    cost = 0; G = 0; E = 0;
    ll ctx = L0;
    for (int k = 0; k < N; k++) {
        int a = perm[k];
        cost += PIN[a] * ctx + POUT[a] * O[a];
        ctx += O[a];
        if (k + 1 < N) { G += W[a][perm[k + 1]].s; E += W[a][perm[k + 1]].r; }
    }
    return cost <= B;
}
static long double officialScore(ll cost, double G, double E) {
    long double upper = (long double)Qsum + 100.0L * (N - 1);
    long double quality = upper == 0 ? 1.0L : ((long double)Qsum + G) / upper;
    return 100.0L * quality * expl(-(long double)cost / (long double)B) * expl(-0.002L * E);
}

static inline double objF(ll cost, double G, double E) {
    double qg = Qsum + G; if (qg < 1e-9) qg = 1e-9;
    return log(qg) - (double)cost / (double)B - 0.002 * E;
}

struct State {
    int p[MAXN], pos[MAXN];
    ll PO[MAXN + 1], PP[MAXN + 1];
    ll cost; double G, E;
    void set(const int* perm) { for (int k = 0; k < N; k++) p[k] = perm[k]; recompute(); }
    void recompute() {
        PO[0] = PP[0] = 0; cost = 0; G = E = 0;
        for (int k = 0; k < N; k++) {
            int a = p[k]; pos[a] = k;
            cost += PIN[a] * (L0 + PO[k]) + POUT[a] * O[a];
            PO[k + 1] = PO[k] + O[a]; PP[k + 1] = PP[k] + PIN[a];
            if (k + 1 < N) { G += W[a][p[k + 1]].s; E += W[a][p[k + 1]].r; }
        }
    }
    void recomputeGE() {
        G = E = 0;
        for (int k = 0; k + 1 < N; k++) { G += W[p[k]][p[k + 1]].s; E += W[p[k]][p[k + 1]].r; }
    }
};

static const int KC = 12;
static int candPred[MAXN][KC], candSucc[MAXN][KC], nCand;
static void buildCandLists() {
    nCand = min(KC, N - 1);
    double riskW = 0.002 * (Qsum + 60.0 * (N - 1));
    vector<pair<double, int>> v;
    for (int x = 0; x < N; x++) {
        v.clear();
        for (int y = 0; y < N; y++) if (y != x) v.push_back({-(W[y][x].s - riskW * W[y][x].r), y});
        partial_sort(v.begin(), v.begin() + nCand, v.end());
        for (int i = 0; i < nCand; i++) candPred[x][i] = v[i].second;
        v.clear();
        for (int y = 0; y < N; y++) if (y != x) v.push_back({-(W[x][y].s - riskW * W[x][y].r), y});
        partial_sort(v.begin(), v.begin() + nCand, v.end());
        for (int i = 0; i < nCand; i++) candSucc[x][i] = v[i].second;
    }
}

static const int NT = 9;
struct SAStats { ll iters = 0, acc = 0, imp = 0; };
static SAStats gStats;

static double runSA(State& st, int mode, double tEnd, double T0, double T1, bool calib,
                    int* bestOut, double* meanNegOut, Rng& rng) {
    const int n = N;
    if (n < 2) { for (int k = 0; k < n; k++) bestOut[k] = st.p[k]; return 0; }
    int* p = st.p; int* pos = st.pos; ll* PO = st.PO; ll* PP = st.PP;
    static int bestP[MAXN], tmp[MAXN];
    double curF = mode == 0 ? objF(st.cost, st.G, st.E) : -(double)st.cost / (double)B;
    double bestF = curF; bool pending = true;
    for (int k = 0; k < n; k++) bestP[k] = p[k];
    double wts[NT], cum[NT];
    ll tries[NT] = {0}, imps[NT] = {0}, accs[NT] = {0};
    for (int t = 0; t < NT; t++) wts[t] = (cfg.moves >> t & 1) ? 1.0 : 0.0;
    {
        static const double prior[NT] = {0.16, 0.16, 0.09, 0.10, 0.10, 0.06, 0.06, 0.135, 0.135};
        for (int t = 0; t < NT; t++) wts[t] = wts[t] > 0 ? prior[t] : 0.0;
    }
    auto buildCum = [&]() {
        double s = 0; for (int t = 0; t < NT; t++) { s += wts[t]; cum[t] = s; }
        if (s <= 0) { wts[3] = 1; cum[0] = cum[1] = cum[2] = 0; for (int t = 3; t < NT; t++) cum[t] = 1; }
    };
    buildCum();
    double sumNeg = 0; ll cntNeg = 0;
    const double tStart = nowSec();
    double T = calib ? 1e-18 : T0;
    double invB = 1.0 / (double)B;
    ll it = 0;

    auto dist = [&]() -> int {
        int r = rng.below(100);
        if (r < 65) return 1 + rng.below(6);
        if (r < 90) return 1 + rng.below(30);
        return 1 + rng.below(n);
    };

    for (;;) {
        if ((it & 511) == 0) {
            double now = nowSec();
            if (now >= tEnd) break;
            if (!calib) {
                double fr = (now - tStart) / max(1e-9, tEnd - tStart);
                if (fr > 1) fr = 1;
                T = T0 * pow(T1 / T0, fr);
            }
            if ((it & 16383) == 0 && it > 0) {
                st.recomputeGE();
                curF = mode == 0 ? objF(st.cost, st.G, st.E) : -(double)st.cost / (double)B;
                if (cfg.adaptive && !calib) {
                    double tot = 0, sc[NT];
                    for (int t = 0; t < NT; t++) {
                        if (!(cfg.moves >> t & 1)) { sc[t] = 0; continue; }
                        sc[t] = (imps[t] + 0.3 * accs[t] + 1.0) / (tries[t] + 100.0);
                        tot += sc[t];
                    }
                    for (int t = 0; t < NT; t++) {
                        if (!(cfg.moves >> t & 1)) { wts[t] = 0; continue; }
                        double nw = 0.04 + 0.96 * sc[t] / tot;
                        wts[t] = 0.5 * wts[t] + 0.5 * nw;
                        imps[t] >>= 1; accs[t] >>= 1; tries[t] >>= 1;
                    }
                    buildCum();
                }
            }
        }
        it++;
        double u = rng.uni() * cum[NT - 1];
        int type = 0; while (type < NT - 1 && u >= cum[type]) type++;
        tries[type]++;
        ll dc = 0; double dG = 0, dE = 0;
        int a = 0, e = 0, k = 0, m = 0, len = 0;
        int si = 0, sj = 0;
        int c3[3]; int var3 = 0;

        auto edgeW = [&](int x, int y, double& s, double& r) {
            if (x < 0 || y < 0) return;
            s += W[x][y].s; r += W[x][y].r;
        };

        const bool isEx = (type <= 3 || type >= 7);
        if (isEx) {
            if (type == 0) { k = 1; m = min(dist(), n - 1); a = rng.below(n - m); }
            else if (type == 1) { m = 1; k = min(dist(), n - 1); a = rng.below(n - k); }
            else if (type == 2) {
                k = 2 + rng.below(4); if (k >= n) continue;
                m = min(dist(), n - k); a = rng.below(n - k - m + 1);
            } else if (type == 3) { k = m = 1; a = rng.below(n - 1); }
            else {
                int x = rng.below(n), y = (type == 7 ? candPred : candSucc)[x][rng.below(nCand)];
                int px = pos[x], py = pos[y];
                if (type == 7) {
                    if (px == py + 1) continue;
                    if (px > py) { a = py + 1; k = px - py - 1; m = 1; }
                    else { a = px; k = 1; m = py - px; }
                } else {
                    if (px == py - 1) continue;
                    if (px < py) { a = px; k = 1; m = py - px - 1; }
                    else { a = py; k = px - py; m = 1; }
                }
                if (k < 1 || m < 1) continue;
            }
            e = a + k + m - 1;
            const int mid = a + k;
            bool ok = true;
            for (int i = 0; i < k && ok; i++) { int x = p[a + i]; if (a + m + i > hi_[x]) ok = false; }
            if (!ok) continue;
            for (int j = 0; j < m && ok; j++) { int x = p[mid + j]; if (a + j < lo_[x]) ok = false; }
            if (!ok) continue;
            for (int i = 0; i < k && ok; i++) {
                int x = p[a + i];
                for (int q = sOff[x]; q < sOff[x + 1]; q++) { int ps = pos[sAdj[q]]; if (ps >= mid && ps <= e) { ok = false; break; } }
            }
            if (!ok) continue;
            ll soM = PO[e + 1] - PO[mid], soB = PO[mid] - PO[a];
            ll spM = PP[e + 1] - PP[mid], spB = PP[mid] - PP[a];
            dc = soM * spB - soB * spM;
            int prev = a > 0 ? p[a - 1] : -1, next = e < n - 1 ? p[e + 1] : -1;
            int b0 = p[a], bl = p[mid - 1], m0 = p[mid], ml = p[e];
            double os = 0, orr = 0, ns = 0, nr = 0;
            edgeW(prev, b0, os, orr); edgeW(bl, m0, os, orr); edgeW(ml, next, os, orr);
            edgeW(prev, m0, ns, nr); edgeW(ml, b0, ns, nr); edgeW(bl, next, ns, nr);
            dG = ns - os; dE = nr - orr;
        } else if (type == 4) {
            if (n < 3) continue;
            int d = 2 + min(dist() - 1, n - 3);
            si = rng.below(n - d); sj = si + d;
            int x = p[si], y = p[sj];
            if (sj > hi_[x] || si < lo_[y]) continue;
            bool ok = true;
            for (int q = sOff[x]; q < sOff[x + 1]; q++) { int ps = pos[sAdj[q]]; if (ps <= sj) { ok = false; break; } }
            if (!ok) continue;
            for (int q = pOff[y]; q < pOff[y + 1]; q++) { int ps = pos[pAdj[q]]; if (ps >= si) { ok = false; break; } }
            if (!ok) continue;
            ll soM = PO[sj] - PO[si + 1], spM = PP[sj] - PP[si + 1];
            dc = (O[y] - O[x]) * spM + (PIN[x] - PIN[y]) * soM + O[y] * PIN[x] - O[x] * PIN[y];
            int px = p[si - (si > 0)], nx = p[si + 1], py = p[sj - 1], ny = sj < n - 1 ? p[sj + 1] : -1;
            int pxv = si > 0 ? px : -1;
            double os = 0, orr = 0, ns = 0, nr = 0;
            edgeW(pxv, x, os, orr); edgeW(x, nx, os, orr); edgeW(py, y, os, orr); edgeW(y, ny, os, orr);
            edgeW(pxv, y, ns, nr); edgeW(y, nx, ns, nr); edgeW(py, x, ns, nr); edgeW(x, ny, ns, nr);
            dG = ns - os; dE = nr - orr;
        } else if (type == 5) {
            int mx = (rng.below(100) < 85) ? 10 : 40;
            len = 2 + rng.below(min(mx, n - 1)); a = rng.below(n - len + 1); e = a + len - 1;
            bool ok = true;
            for (int q = a; q <= e && ok; q++) {
                int x = p[q]; int np_ = a + e - q;
                if (np_ < lo_[x] || np_ > hi_[x]) { ok = false; break; }
                for (int t = sOff[x]; t < sOff[x + 1]; t++) { int ps = pos[sAdj[t]]; if (ps >= a && ps <= e) { ok = false; break; } }
            }
            if (!ok) continue;
            for (int q = 0; q < len; q++) tmp[q] = p[e - q];
        } else {
            if (n < 3) continue;
            int w = 3 + rng.below(min(30, n - 2));
            int i0 = rng.below(n - w + 1);
            int j0 = 1 + rng.below(w - 1), k0 = 1 + rng.below(w - 1);
            if (j0 == k0) continue;
            if (j0 > k0) swap(j0, k0);
            c3[0] = i0; c3[1] = i0 + j0; c3[2] = i0 + k0;
            var3 = rng.below(2);
            int np3[3];
            if (var3 == 0) { np3[0] = c3[1]; np3[1] = c3[2]; np3[2] = c3[0]; }
            else { np3[0] = c3[2]; np3[1] = c3[0]; np3[2] = c3[1]; }
            int ag[3] = {p[c3[0]], p[c3[1]], p[c3[2]]};
            bool ok = true;
            for (int t = 0; t < 3; t++) if (np3[t] < lo_[ag[t]] || np3[t] > hi_[ag[t]]) ok = false;
            if (!ok) continue;
            int oldpos[3] = {c3[0], c3[1], c3[2]};
            for (int t = 0; t < 3; t++) pos[ag[t]] = np3[t];
            for (int t = 0; t < 3 && ok; t++) {
                int x = ag[t];
                for (int q = sOff[x]; q < sOff[x + 1]; q++) if (pos[sAdj[q]] <= pos[x]) { ok = false; break; }
                if (!ok) break;
                for (int q = pOff[x]; q < pOff[x + 1]; q++) if (pos[pAdj[q]] >= pos[x]) { ok = false; break; }
            }
            for (int t = 0; t < 3; t++) pos[ag[t]] = oldpos[t];
            if (!ok) continue;
            a = c3[0]; e = c3[2]; len = e - a + 1;
            for (int q = 0; q < len; q++) tmp[q] = p[a + q];
            for (int t = 0; t < 3; t++) tmp[np3[t] - a] = ag[t];
        }
        if (type == 5 || type == 6) {
            ll oc = 0, nc2 = 0, so = 0, sn = 0;
            for (int q = 0; q < len; q++) {
                int x = p[a + q]; oc += PIN[x] * so; so += O[x];
                int y = tmp[q]; nc2 += PIN[y] * sn; sn += O[y];
            }
            dc = nc2 - oc;
            double os = 0, orr = 0, ns = 0, nr = 0;
            int q0 = max(a - 1, 0), q1 = min(e, n - 2);
            for (int q = q0; q <= q1; q++) {
                int x0 = p[q], y0 = p[q + 1];
                os += W[x0][y0].s; orr += W[x0][y0].r;
                int x1 = (q < a) ? p[q] : tmp[q - a];
                int y1 = (q + 1 > e) ? p[q + 1] : tmp[q + 1 - a];
                ns += W[x1][y1].s; nr += W[x1][y1].r;
            }
            dG = ns - os; dE = nr - orr;
        }
        ll nc = st.cost + dc;
        double dF;
        if (mode == 0) {
            if (nc > B) continue;
            double q0 = Qsum + st.G, q1 = Qsum + st.G + dG;
            if (q0 < 1e-9) q0 = 1e-9;
            if (q1 < 1e-9) q1 = 1e-9;
            dF = log(q1 / q0) - (double)dc * invB - 0.002 * dE;
        } else dF = -(double)dc * invB;
        if (dF < 0) {
            if (calib) { sumNeg += -dF; cntNeg++; continue; }
            if (dF < -25.0 * T) continue;
            if (rng.uni() >= exp(dF / T)) continue;
        } else if (calib && dF <= 0) continue;
        if (pending && dF < 0) {
            for (int q = 0; q < n; q++) bestP[q] = p[q];
            pending = false;
        }
        gStats.acc++; accs[type]++;
        if (dF > 1e-12) { gStats.imp++; imps[type]++; }
        if (isEx) {
            const int mid = a + k;
            for (int j = 0; j < m; j++) tmp[j] = p[mid + j];
            for (int i = 0; i < k; i++) tmp[m + i] = p[a + i];
            for (int q = 0; q < k + m; q++) { p[a + q] = tmp[q]; pos[tmp[q]] = a + q; }
            for (int q = a; q <= e; q++) { PO[q + 1] = PO[q] + O[p[q]]; PP[q + 1] = PP[q] + PIN[p[q]]; }
        } else if (type == 4) {
            int x = p[si], y = p[sj];
            p[si] = y; p[sj] = x; pos[y] = si; pos[x] = sj;
            for (int q = si; q <= sj; q++) { PO[q + 1] = PO[q] + O[p[q]]; PP[q + 1] = PP[q] + PIN[p[q]]; }
        } else {
            for (int q = 0; q < len; q++) { p[a + q] = tmp[q]; pos[tmp[q]] = a + q; }
            for (int q = a; q <= e; q++) { PO[q + 1] = PO[q] + O[p[q]]; PP[q + 1] = PP[q] + PIN[p[q]]; }
        }
        st.cost = nc; st.G += dG; st.E += dE; curF += dF;
        if (curF > bestF + 1e-13) {
            bestF = curF; pending = true;
            if (mode == 1 && st.cost <= B) { break; }
        }
    }
    gStats.iters += it;
    if (pending) for (int q = 0; q < n; q++) bestP[q] = p[q];
    for (int q = 0; q < n; q++) bestOut[q] = bestP[q];
    if (meanNegOut) *meanNegOut = cntNeg ? sumNeg / cntNeg : 0.0;
    return bestF;
}

static bool feasibleAfter(int t, int c, const char* done) {
    static int head[MAXN + 2], nxt[MAXN];
    for (int s = 0; s <= N; s++) head[s] = -1;
    for (int i = 0; i < N; i++) {
        if (done[i] || i == c) continue;
        int r = max(lo_[i], t + 1);
        if (r > hi_[i]) return false;
        nxt[i] = head[r]; head[r] = i;
    }
    priority_queue<int, vector<int>, greater<int>> pq;
    for (int s = t + 1; s < N; s++) {
        for (int i = head[s]; i >= 0; i = nxt[i]) pq.push(hi_[i]);
        if (pq.empty()) return false;
        int d = pq.top(); pq.pop();
        if (d < s) return false;
    }
    return true;
}

static bool construct(int mode, Rng& rng, double noise, vector<int>& out, double tAbort = 1e18) {
    static int rc[MAXN]; static char done[MAXN];
    for (int i = 0; i < N; i++) { rc[i] = pOff[i + 1] - pOff[i]; done[i] = 0; }
    out.assign(N, 0);
    ll Tcur = L0; double Gcur = 0; int prev = -1; ll spRem = 0;
    for (int i = 0; i < N; i++) spRem += PIN[i];
    vector<pair<double, int>> cand;
    for (int t = 0; t < N; t++) {
        if ((t & 15) == 0 && nowSec() > tAbort) return false;
        cand.clear();
        int edf = -1;
        for (int i = 0; i < N; i++) {
            if (done[i] || rc[i] != 0 || lo_[i] > t) continue;
            if (edf < 0 || hi_[i] < hi_[edf]) edf = i;
            double key;
            if (mode == 0) key = hi_[i];
            else if (mode == 1) key = (double)O[i] / (double)PIN[i];
            else if (mode == 2) key = ((double)O[i] / (double)PIN[i] + 1e-3) * (1.0 + noise * (2 * rng.uni() - 1));
            else if (mode == 3) {
                double s = 0, r = 0; if (prev >= 0) { s = W[prev][i].s; r = W[prev][i].r; }
                double dcost = (double)(PIN[i] * Tcur + POUT[i] * O[i] + O[i] * (spRem - PIN[i]));
                double sc = s / (Qsum + Gcur + 1e-9) - 0.002 * r - dcost / (double)B;
                key = -sc * (1.0 + noise * (2 * rng.uni() - 1) * 0.5) - noise * rng.uni() * 1e-3;
            } else {
                double ratio = (double)O[i] / (double)PIN[i];
                key = ratio * (1.0 + noise * (2 * rng.uni() - 1)) + 1e-3 * hi_[i] * rng.uni() * noise;
            }
            cand.push_back({key, i});
        }
        if (edf < 0) return false;
        sort(cand.begin(), cand.end());
        int pick = -1;
        for (auto& pr : cand) {
            int c = pr.second;
            if (c == edf || feasibleAfter(t, c, done)) { pick = c; break; }
        }
        if (pick < 0) return false;
        out[t] = pick; done[pick] = 1;
        for (int q = sOff[pick]; q < sOff[pick + 1]; q++) rc[sAdj[q]]--;
        if (prev >= 0) Gcur += W[prev][pick].s;
        Tcur += O[pick]; spRem -= PIN[pick]; prev = pick;
    }
    return true;
}

static void parseArgs(int argc, char** argv) {
    for (int i = 1; i < argc; i++) {
        string s = argv[i]; size_t eq = s.find('='); if (eq == string::npos) continue;
        string k = s.substr(0, eq), v = s.substr(eq + 1);
        if (k == "m") cfg.moves = atoi(v.c_str());
        else if (k == "a") cfg.adaptive = atoi(v.c_str());
        else if (k == "r") cfg.restarts = atoi(v.c_str());
        else if (k == "tl") cfg.tl = atof(v.c_str());
        else if (k == "seed") cfg.seed = strtoull(v.c_str(), 0, 10);
        else if (k == "co") cfg.constructOnly = atoi(v.c_str());
        else if (k == "alpha") cfg.alpha = atof(v.c_str());
        else if (k == "beta") cfg.beta = atof(v.c_str());
        else if (k == "rh") cfg.reheat = atof(v.c_str());
        else if (k == "v") cfg.verbose = atoi(v.c_str());
        else if (k == "noc") cfg.noc = atoi(v.c_str());
        else if (k == "mc") cfg.mc = atoi(v.c_str());
    }
    if (const char* s = getenv("ROUTE_SEED")) cfg.seed = strtoull(s, 0, 10) * 1000003ULL + 20260101ULL;  // local harness hook
}

int main(int argc, char** argv) {
    T_START = chrono::steady_clock::now();
    parseArgs(argc, argv);
    readAll();
    N = (int)readInt(); L0 = readInt(); B = readInt();
    if (N < 1) return 0;
    if (N > MAXN) N = MAXN;
    Qsum = 0;
    for (int i = 0; i < N; i++) { Qv[i] = readReal(); O[i] = readInt(); PIN[i] = readInt(); POUT[i] = readInt(); Qsum += Qv[i]; }
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) W[i][j].s = readReal();
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) W[i][j].r = readReal();
    Mcnt = (int)readInt();
    if (Mcnt < 0) Mcnt = 0;
    if (Mcnt > MAXM) Mcnt = MAXM;
    {
        vector<int> sc(N + 1, 0), pc(N + 1, 0);
        for (int i = 0; i < Mcnt; i++) { eu[i] = (int)readInt() - 1; ev[i] = (int)readInt() - 1; sc[eu[i]]++; pc[ev[i]]++; }
        sOff[0] = pOff[0] = 0;
        for (int i = 0; i < N; i++) { sOff[i + 1] = sOff[i] + sc[i]; pOff[i + 1] = pOff[i] + pc[i]; }
        vector<int> sf(sOff, sOff + N), pf(pOff, pOff + N);
        for (int i = 0; i < Mcnt; i++) { sAdj[sf[eu[i]]++] = ev[i]; pAdj[pf[ev[i]]++] = eu[i]; }
    }
    for (int i = 0; i < N; i++) { lo0[i] = (int)readInt() - 1; hi0[i] = (int)readInt() - 1; }
    if (N == 1) { printf("1\n"); return 0; }
    if (cfg.mc) B = 1;

    vector<int> topo; topo.reserve(N);
    {
        vector<int> d(N); for (int i = 0; i < N; i++) d[i] = pOff[i + 1] - pOff[i];
        for (int i = 0; i < N; i++) if (!d[i]) topo.push_back(i);
        for (size_t h = 0; h < topo.size(); h++) {
            int u = topo[h];
            for (int q = sOff[u]; q < sOff[u + 1]; q++) if (--d[sAdj[q]] == 0) topo.push_back(sAdj[q]);
        }
    }
    for (int i = 0; i < N; i++) { lo_[i] = lo0[i]; hi_[i] = hi0[i]; }
    if ((int)topo.size() == N) {
        for (int u : topo) for (int q = sOff[u]; q < sOff[u + 1]; q++) lo_[sAdj[q]] = max(lo_[sAdj[q]], lo_[u] + 1);
        for (int h = N - 1; h >= 0; h--) { int u = topo[h]; for (int q = sOff[u]; q < sOff[u + 1]; q++) hi_[u] = min(hi_[u], hi_[sAdj[q]] - 1); }
    }
    bool windowsOk = true;
    for (int i = 0; i < N; i++) if (lo_[i] > hi_[i] || lo_[i] < 0 || hi_[i] >= N) windowsOk = false;
    if (!windowsOk) { for (int i = 0; i < N; i++) { lo_[i] = lo0[i]; hi_[i] = hi0[i]; } }

    Rng rng; rng.seed(cfg.seed);
    buildCandLists();

    struct Cand { vector<int> p; ll cost; double G, E; bool feas; double F; };
    vector<Cand> cands;
    auto addCand = [&](const vector<int>& perm) {
        ll c; double g, e;
        bool okb = validateFull(perm, c, g, e);
        if (!okb) {
            static int ps[MAXN]; bool s = (int)perm.size() == N; vector<char> seen(N, 0);
            if (!s) return false;
            for (int k = 0; k < N; k++) { int a = perm[k]; if (a < 0 || a >= N || seen[a] || k < lo0[a] || k > hi0[a]) return false; seen[a] = 1; ps[a] = k; }
            for (int i = 0; i < Mcnt; i++) if (ps[eu[i]] >= ps[ev[i]]) return false;
            c = 0; g = 0; e = 0; ll ctx = L0;
            for (int k = 0; k < N; k++) { int a = perm[k]; c += PIN[a] * ctx + POUT[a] * O[a]; ctx += O[a]; if (k + 1 < N) { g += W[a][perm[k + 1]].s; e += W[a][perm[k + 1]].r; } }
        }
        cands.push_back({perm, c, g, e, c <= B, objF(c, g, e)});
        return true;
    };

    {
        vector<int> out;
        int modes[4] = {0, 1, 3, 3};
        for (int mi = 0; mi < (cfg.noc ? 1 : 4); mi++) {
            if (construct(modes[mi], rng, mi == 3 ? 0.3 : 0.0, out, 0.9)) addCand(out);
        }
        double tCons = min(0.35, cfg.tl * 0.08);
        int made = 0;
        while (!cfg.noc && nowSec() < tCons && made < 60) {
            int md = (made % 3 == 0) ? 2 : (made % 3 == 1 ? 4 : 3);
            if (construct(md, rng, 0.15 + 0.6 * rng.uni(), out, 0.9)) addCand(out);
            made++;
        }
    }
    if (cands.empty()) {
        for (int attempt = 0; attempt < 2 && cands.empty(); attempt++) {
            vector<int> rc(N), ord; vector<char> dn(N, 0);
            for (int i = 0; i < N; i++) rc[i] = pOff[i + 1] - pOff[i];
            for (int t = 0; t < N; t++) {
                int best = -1;
                for (int i = 0; i < N; i++) {
                    if (dn[i] || rc[i] != 0) continue;
                    if (attempt == 0 && lo_[i] > t) continue;
                    if (best < 0 || hi_[i] < hi_[best]) best = i;
                }
                if (best < 0) break;
                dn[best] = 1; ord.push_back(best);
                for (int q = sOff[best]; q < sOff[best + 1]; q++) rc[sAdj[q]]--;
            }
            if ((int)ord.size() == N) addCand(ord);
        }
    }
    if (cands.empty()) {
        vector<int> ord = topo;
        if ((int)ord.size() != N) { ord.resize(N); iota(ord.begin(), ord.end(), 0); }
        string os; for (int k = 0; k < N; k++) { os += to_string(ord[k] + 1); os += (k + 1 < N ? ' ' : '\n'); }
        fputs(os.c_str(), stdout);
        return 0;
    }
    int bi = -1, lc = 0;
    for (int i = 0; i < (int)cands.size(); i++) {
        if (cands[i].cost < cands[lc].cost) lc = i;
        if (cands[i].feas && (bi < 0 || cands[i].F > cands[bi].F)) bi = i;
    }
    double deadline = min(cfg.tl, 0.3 + 0.03 * N);
    State st;
    static int outBuf[MAXN];
    vector<int> gbest;
    double gbestF = -1e300; bool haveFeas = false;
    ll initFeas = bi >= 0;

    const double feasEnd = cfg.tl + 0.25;
    if (bi < 0) {
        State cur; cur.set(cands[lc].p.data());
        vector<int> bestCostPerm(cur.p, cur.p + N); ll bestCost = cur.cost;
        int round = 0;
        while (bestCost > B) {
            double mn = 0, now = nowSec();
            if (now >= feasEnd) break;
            if (round > 0 && round % 3 == 0) {
                vector<int> o2;
                if (construct(2, rng, 0.8, o2, feasEnd)) { cur.set(o2.data()); }
                else cur.set(bestCostPerm.data());
            } else if (round > 0) cur.set(bestCostPerm.data());
            runSA(cur, 1, min(now + (round == 0 ? 0.04 : 0.25), feasEnd), 1e-18, 1e-18, true, outBuf, &mn, rng);
            cur.set(outBuf);
            if (cur.cost < bestCost) { bestCost = cur.cost; bestCostPerm.assign(cur.p, cur.p + N); }
            if (bestCost <= B) break;
            double T0 = max(1e-9, cfg.alpha * 2.0 * mn), T1 = max(1e-10, cfg.beta * mn);
            now = nowSec();
            runSA(cur, 1, min(feasEnd, now + (round == 0 ? 0.3 : 0.4)), T0, T1, false, outBuf, nullptr, rng);
            cur.set(outBuf);
            if (cur.cost < bestCost) { bestCost = cur.cost; bestCostPerm.assign(cur.p, cur.p + N); }
            round++;
        }
        if (cfg.mc) { fprintf(stderr, "MINCOST %lld\n", bestCost); return 0; }
        addCand(bestCostPerm);
        bi = -1;
        for (int i = 0; i < (int)cands.size(); i++) {
            if (cands[i].feas && (bi < 0 || cands[i].F > cands[bi].F)) bi = i;
            if (cands[i].cost < cands[lc].cost) lc = i;
        }
    }
    if (bi < 0) bi = lc;

    gbest = cands[bi].p; gbestF = cands[bi].feas ? cands[bi].F : -1e300; haveFeas = cands[bi].feas;

    if (!cfg.constructOnly && haveFeas) {
        st.set(gbest.data());
        double mn = 0;
        double now = nowSec();
        double tcal = min(deadline - 0.05, now + 0.05);
        double f0 = runSA(st, 0, tcal, 1e-18, 1e-18, true, outBuf, &mn, rng);
        st.set(outBuf);
        if (f0 > gbestF) { gbestF = f0; gbest.assign(st.p, st.p + N); }
        if (mn <= 0) mn = 1e-3;
        double T0 = cfg.alpha * mn, T1 = cfg.beta * mn;
        now = nowSec();
        int R = max(1, cfg.restarts);
        double span = deadline - now;
        for (int r = 0; r < R; r++) {
            double te = (r == R - 1) ? deadline : now + span * (r + 1) / R;
            double tt0 = (r == 0) ? T0 : T0 * cfg.reheat;
            if (r > 0) st.set(gbest.data());
            double bf = runSA(st, 0, te, tt0, T1, false, outBuf, nullptr, rng);
            if (bf > gbestF) { gbestF = bf; gbest.assign(outBuf, outBuf + N); }
            st.set(gbest.data());
            if (nowSec() >= deadline) break;
        }
    }

    vector<vector<int>> order;
    order.push_back(gbest);
    for (auto& c : cands) order.push_back(c.p);
    vector<int> ans; ll fc = 0; double fg = 0, fe = 0; bool found = false; long double bestPts = -1;
    for (auto& v : order) {
        ll c; double g, e;
        if (!validateFull(v, c, g, e)) continue;
        long double pts = officialScore(c, g, e);
        if (!(pts == pts)) continue;
        if (!found || pts > bestPts) { found = true; bestPts = pts; ans = v; fc = c; fg = g; fe = e; }
    }
    if (!found) { ans = cands[lc].p; validateFull(ans, fc, fg, fe); }
    string os; os.reserve(N * 4);
    for (int k = 0; k < N; k++) { os += to_string(ans[k] + 1); os += (k + 1 < N ? ' ' : '\n'); }
    fputs(os.c_str(), stdout);
    return 0;
}
