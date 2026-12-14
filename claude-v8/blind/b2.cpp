// blind solver b2: Smith-rank relabel, regret beam with NN candidates + NN-guided SA
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

static double CLK = 1.0;
static chrono::steady_clock::time_point T0;
static double elapsed() { return chrono::duration<double>(chrono::steady_clock::now() - T0).count() * CLK; }
static inline int imin(int a, int b) { return a < b ? a : b; }
static inline int imax(int a, int b) { return a > b ? a : b; }

static char* buf; static size_t bufp = 0, bufn = 0;
static void skipws() { while (bufp < bufn && (buf[bufp] == ' ' || buf[bufp] == '\n' || buf[bufp] == '\r' || buf[bufp] == '\t')) bufp++; }
static ll readInt() { skipws(); ll v = 0; while (bufp < bufn && buf[bufp] >= '0' && buf[bufp] <= '9') v = v * 10 + (buf[bufp++] - '0'); return v; }
static double readDbl() {
    skipws(); ll ip = 0; while (bufp < bufn && buf[bufp] >= '0' && buf[bufp] <= '9') ip = ip * 10 + (buf[bufp++] - '0');
    ll fr = 0, sc = 1;
    if (bufp < bufn && buf[bufp] == '.') { bufp++; while (bufp < bufn && buf[bufp] >= '0' && buf[bufp] <= '9') { fr = fr * 10 + (buf[bufp++] - '0'); sc *= 10; } }
    return (double)ip + (double)fr / (double)sc;
}

// all arrays in Smith-rank space
static int n, M, WD; static ll L0, Bud, gC0 = 0; static bool gRev = false;
static vector<int> orig;        // orig[k] = original id of rank k
static vector<ll> Ov, Pi, Po;
static vector<float> Sm, Rm, Wm; // Wm = S - rho*R
static vector<int> Lw, Rw;
static vector<vector<int>> succ, pred;
static vector<ull> predmask;
static double Qsum; static ll minC;
static double gKappa, gRho;
static vector<vector<int>> outNN, inNN;
static vector<int> byR, bRstart;
static vector<ll> gPPr, gPOr;
static vector<double> potU, potV; // w(i,j) <= potU[i]+potV[j]


static inline float S_(int i, int j) { return Sm[(size_t)i * n + j]; }
static inline float R_(int i, int j) { return Rm[(size_t)i * n + j]; }
static inline float W_(int i, int j) { return Wm[(size_t)i * n + j]; }

static double evalPerm(const vector<int>& p, ll* costOut, bool* valid, double* Gout = nullptr, double* Eout = nullptr) {
    ll ctx = L0, cost = gC0; double G = 0, E = 0;
    for (int k = 0; k < n; k++) { int a = p[k]; cost += Pi[a] * ctx + Po[a] * Ov[a]; ctx += Ov[a]; if (k + 1 < n) { G += S_(a, p[k + 1]); E += R_(a, p[k + 1]); } }
    if (costOut) *costOut = cost;
    if (Gout) *Gout = G;
    if (Eout) *Eout = E;
    if (valid) {
        bool ok = cost <= Bud && (int)p.size() == n; vector<int> ps(n, -1);
        if (ok) for (int k = 0; k < n; k++) { int a = p[k]; if (a < 0 || a >= n || ps[a] >= 0) { ok = false; break; } ps[a] = k; if (k + 1 < Lw[a] || k + 1 > Rw[a]) ok = false; }
        if (ok) for (int u = 0; u < n; u++) for (int v : succ[u]) if (ps[u] >= ps[v]) ok = false;
        *valid = ok;
    }
    if (Qsum + G <= 0) return -1e18;
    return log(Qsum + G) - (double)cost / (double)Bud - 0.002 * E;
}


static vector<float> gRE; static int gPotMode = 1; static double gAlpha = 1.0, gNNA = 0;
static void buildRE(int mode) {
    gRE.clear();
    if (mode < 3) return;
    gRE.assign((size_t)n * n, 0.f);
    double alpha = 1.0;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
        if (i == j) continue;
        double r = 0;
        if (j < i) { ll rg = Ov[i] * Pi[j] - Ov[j] * Pi[i]; if (rg > 0) r += (double)rg; }
        else { for (int m = i + 1; m < j; m++) { ll c1 = Ov[m] * Pi[i] - Ov[i] * Pi[m], c2 = Ov[j] * Pi[m] - Ov[m] * Pi[j]; r += (double)(c1 < c2 ? c1 : c2); } }
        gRE[(size_t)i * n + j] = (float)(alpha * gKappa * r);
    }
}
// assignment on node subset; writes potU/potV for those nodes
static double hungarianSubset(const vector<int>& nodes, int mode) {
    int N = (int)nodes.size(); const double INF = 1e18;
    if (N < 2) { for (int x : nodes) { potU[x] = 0; potV[x] = 0; } return 0; }
    vector<double> u(N + 1, 0), v(N + 1, 0), minv(N + 1); vector<int> pm(N + 1, 0), way(N + 1, 0); vector<char> used(N + 1);
    vector<double> C((size_t)N * N);
    for (int a = 0; a < N; a++) for (int b = 0; b < N; b++) {
        int i = nodes[a], j = nodes[b];
        if (i == j) { C[(size_t)a * N + b] = 1e9; continue; }
        double w = W_(i, j);
        if (mode >= 3) w -= gAlpha * gRE[(size_t)i * n + j];
        if (mode == 2 && i > j) { ll rg = Ov[i] * Pi[j] - Ov[j] * Pi[i]; if (rg > 0) w -= gKappa * (double)rg; }
        C[(size_t)a * N + b] = -w;
    }
    for (int i = 1; i <= N; i++) {
        pm[0] = i; int j0 = 0;
        for (int j = 0; j <= N; j++) { minv[j] = INF; used[j] = 0; }
        do {
            used[j0] = 1; int i0 = pm[j0], j1 = 0; double delta = INF;
            const double* row = &C[(size_t)(i0 - 1) * N];
            double ui = u[i0];
            for (int j = 1; j <= N; j++) if (!used[j]) {
                double cur = row[j - 1] - ui - v[j];
                if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                if (minv[j] < delta) { delta = minv[j]; j1 = j; }
            }
            for (int j = 0; j <= N; j++) if (used[j]) { u[pm[j]] += delta; v[j] -= delta; } else minv[j] -= delta;
            j0 = j1;
        } while (pm[j0] != 0);
        do { int j1 = way[j0]; pm[j0] = pm[j1]; j0 = j1; } while (j0);
    }
    double tot = 0;
    for (int a = 0; a < N; a++) { potU[nodes[a]] = -u[a + 1]; potV[nodes[a]] = -v[a + 1]; tot += potU[nodes[a]] + potV[nodes[a]]; }
    return tot;
}
static void computePotentials(int mode) {
    potU.assign(n, 0); potV.assign(n, 0);
    if (mode == 0) return;
    buildRE(mode);
    vector<int> all(n); iota(all.begin(), all.end(), 0);
    double tot = hungarianSubset(all, mode);
    fprintf(stderr, "assignment bound %.1f\n", tot);
}

// ---------------- beam ----------------
static int gWmax = 20000, gWfix = 0; static ll gSAit = 0; static double gKmul = 2, gRmul = 1;
struct St { ull set[8]; ull hash; ll reg; double G, E, sc; int last; double Pin, Pout; };
static int gPK = 6; static double gPen = 2, gPenDef = 5;
static vector<vector<int>> pkIn, pkOut, revIn, revOut; static vector<vector<float>> rcIn, rcOut;
static inline bool inSet(const ull* st, int a) { return st[a >> 6] >> (a & 63) & 1; }
static inline double penIn(int x, const ull* st, int lastAv) {
    const vector<int>& L = pkIn[x];
    for (int j = 0; j < (int)L.size(); j++) { int y = L[j]; if (!inSet(st, y) || y == lastAv) return rcIn[x][j]; }
    return rcIn[x].back() + gPenDef;
}
static inline double penOut(int y, const ull* st, int extra) {
    const vector<int>& L = pkOut[y];
    for (int j = 0; j < (int)L.size(); j++) { int x = L[j]; if (!inSet(st, x) && x != extra) return rcOut[y][j]; }
    return rcOut[y].back() + gPenDef;
}
static void buildPen() {
    pkIn.assign(n, {}); pkOut.assign(n, {}); revIn.assign(n, {}); revOut.assign(n, {}); rcIn.assign(n, {}); rcOut.assign(n, {});
    if (gPK <= 0) return;
    int K = gPK < n - 1 ? gPK : n - 1; vector<int> id(n);
    for (int x = 0; x < n; x++) {
        int m = 0; for (int y = 0; y < n; y++) if (y != x) id[m++] = y;
        auto wm = [&](int i, int j) -> double { double w = W_(i, j); if (gPotMode >= 3 && !gRE.empty()) w -= gAlpha * gRE[(size_t)i * n + j]; if (gPotMode == 2 && i > j) { ll rg = Ov[i] * Pi[j] - Ov[j] * Pi[i]; if (rg > 0) w -= gKappa * (double)rg; } return w; };
        auto rin = [&](int y) { return potU[y] + potV[x] - wm(y, x); };
        partial_sort(id.begin(), id.begin() + K, id.begin() + m, [&](int a, int b) { return rin(a) < rin(b); });
        for (int j = 0; j < K; j++) { pkIn[x].push_back(id[j]); rcIn[x].push_back((float)rin(id[j])); revIn[id[j]].push_back(x); }
        m = 0; for (int y = 0; y < n; y++) if (y != x) id[m++] = y;
        auto rout = [&](int y) { return potU[x] + potV[y] - wm(x, y); };
        partial_sort(id.begin(), id.begin() + K, id.begin() + m, [&](int a, int b) { return rout(a) < rout(b); });
        for (int j = 0; j < K; j++) { pkOut[x].push_back(id[j]); rcOut[x].push_back((float)rout(id[j])); revOut[id[j]].push_back(x); }
    }
}
struct Child { double sc; ll dreg; ull key; int par; int x; double base; double pin, pout; };
static vector<double> gBonus;
static double gTau = 0, gLC = 0; static int gPC = 0; static int gCkN = 0; static double gCk0 = 0.3, gCk1 = 0.9;
static vector<ull> Zs, Zl;

static vector<int> runBeam(int W0, int K0, int C1, int H, double tBudget, double* outScore, int* widthUsed) {
    double tStart = elapsed();
    vector<St> cur(1), nxt;
    memset(&cur[0], 0, sizeof(St)); cur[0].last = -1;
    const bool usePen = gPK > 0 && (int)pkIn.size() == n && !pkIn[0].empty();
    if (usePen) { double a = 0, b = 0; for (int x = 0; x < n; x++) { a += penIn(x, cur[0].set, -1); b += penOut(x, cur[0].set, -1); } cur[0].Pin = a; cur[0].Pout = b; }
    static vector<double> afterV; static vector<int> afterS; afterV.assign(n, 0); afterS.assign(n, 0); int afterG = 0;
    vector<vector<int>> parA(n), agA(n);
    vector<Child> ch;
    vector<int> cand; cand.reserve(n);
    vector<int> stamp(n, 0); int stampv = 0;
    vector<ll> cP(n), cO(n);
    vector<int> tightList; tightList.reserve(n);
    int HS = 1; while (HS < W0 * 8) HS <<= 1;
    vector<ull> htab; vector<int> hgen; int gen = 0;
    double W = W0; int maxW = 0; int lastCk = -1;
    for (int d = 0; d < n; d++) {
        double td0 = elapsed();
        int posn = d + 1;
        int Wi = (int)W; if (Wi < 1) Wi = 1; if (Wi > maxW) maxW = Wi;
        ch.clear();
        for (int si = 0; si < (int)cur.size(); si++) {
            const St& s = cur[si];
            int tight = INT_MAX; bool dead = false; int j = 0; tightList.clear();
            for (int t = bRstart[posn]; t < n; t++) {
                int a = byR[t];
                if (s.set[a >> 6] >> (a & 63) & 1) continue;
                int r = Rw[a];
                if (r > posn + j + H) break;
                tightList.push_back(a);
                if (r < posn + j) { dead = true; break; }
                if (r == posn + j) { tight = r; break; }
                j++;
            }
            if (dead) continue;
            stampv++; cand.clear();
            auto eligible = [&](int a) -> bool {
                if (Lw[a] > posn || Rw[a] > tight) return false;
                const ull* pm = &predmask[(size_t)a * WD];
                for (int w = 0; w < WD; w++) if (pm[w] & ~s.set[w]) return false;
                return true;
            };
            if (tight != INT_MAX) {
                for (int a : tightList) if (Rw[a] <= tight && eligible(a)) { stamp[a] = stampv; cand.push_back(a); }
            } else {
                // smith front
                int got = 0, scanned = 0;
                for (int w = 0; w < WD && got < K0 && scanned < 3 * K0 + 8; w++) {
                    ull z = ~s.set[w]; if (w == WD - 1 && (n & 63)) z &= (1ULL << (n & 63)) - 1;
                    while (z && got < K0 && scanned < 3 * K0 + 8) {
                        int a = (w << 6) | __builtin_ctzll(z); z &= z - 1; scanned++;
                        if (eligible(a)) { stamp[a] = stampv; cand.push_back(a); got++; }
                    }
                }
                if (s.last >= 0) {
                    int got2 = 0;
                    for (int a : outNN[s.last]) {
                        if (got2 >= C1) break;
                        if (s.set[a >> 6] >> (a & 63) & 1) continue;
                        if (stamp[a] == stampv) { got2++; continue; }
                        if (eligible(a)) { stamp[a] = stampv; cand.push_back(a); got2++; }
                    }
                }
                // urgent ones close to deadline
                for (int a : tightList) if (Rw[a] <= posn + 1 && stamp[a] != stampv && eligible(a)) { stamp[a] = stampv; cand.push_back(a); }
            }
            if (cand.empty()) continue;
            {
                // sort candidates by rank (short list)
                for (size_t i = 1; i < cand.size(); i++) { int v = cand[i]; size_t j = i; while (j > 0 && cand[j - 1] > v) { cand[j] = cand[j - 1]; j--; } cand[j] = v; }
                int f = 0; { int w = 0; while (w < WD && s.set[w] == ~0ULL) w++; f = (w << 6) + (w < WD ? __builtin_ctzll(~s.set[w]) : 0); }
                // iterate placed bits in [f, maxcand)
                int mr = cand.back();
                ll jp = 0, jo = 0; size_t ci = 0;
                int w = f >> 6; ull z = s.set[w] & (~0ULL << (f & 63));
                while (ci < cand.size()) {
                    int b;
                    while (!z && w < (mr >> 6)) { w++; z = s.set[w]; }
                    b = z ? (w << 6) | __builtin_ctzll(z) : INT_MAX;
                    while (ci < cand.size() && cand[ci] < b) { int a = cand[ci++]; cP[a] = gPPr[a] - gPPr[f] - jp; cO[a] = gPOr[a] - gPOr[f] - jo; }
                    if (b == INT_MAX) break;
                    z &= z - 1; jp += Pi[b]; jo += Ov[b];
                }
            }
            double Pb = 0; int tr = posn < n ? posn : n - 1;
            if (gTau > 0) {
                for (int w = 0; w <= ((posn - 1) >> 6) && w < WD; w++) {
                    ull z = ~s.set[w];
                    while (z) { int a = (w << 6) | __builtin_ctzll(z); if (a >= posn) { z = 0; break; } z &= z - 1; ll b = Ov[tr] * Pi[a] - Ov[a] * Pi[tr]; if (b > 0) Pb += (double)b; }
                }
            }
            double Dl = 0; afterG++;
            if (usePen && s.last >= 0) {
                for (int x : revIn[s.last]) { if (inSet(s.set, x)) continue; double bf = penIn(x, s.set, s.last), af = penIn(x, s.set, -1); Dl += af - bf; afterV[x] = af; afterS[x] = afterG; }
            }
            for (int a : cand) {
                ll dreg = Ov[a] * cP[a] - Pi[a] * cO[a];
                if (minC + s.reg + dreg > Bud) continue;
                double sc = s.sc - gKappa * (double)dreg;
                if (s.last >= 0) sc += W_(s.last, a) - potU[s.last] - potV[a]; else sc -= potV[a];
                double key = sc;
                if (!gBonus.empty()) { sc += gBonus[a]; key = sc; }
                if (gTau > 0) { double pb = Pb; if (a < posn) { ll b = Ov[tr] * Pi[a] - Ov[a] * Pi[tr]; if (b > 0) pb -= (double)b; } key -= gTau * gKappa * pb; }
                double cpin = 0, cpout = 0;
                if (usePen) {
                    double pa = afterS[a] == afterG ? afterV[a] : penIn(a, s.set, s.last);
                    cpin = s.Pin + Dl - pa;
                    cpout = s.Pout - (s.last >= 0 ? penOut(s.last, s.set, -1) : 0.0);
                    for (int y : revOut[a]) { if (y == a || inSet(s.set, y)) continue; cpout += penOut(y, s.set, a) - penOut(y, s.set, -1); }
                    key -= gPen * 0.5 * (cpin + cpout);
                }
                ch.push_back({key, dreg, ((s.hash ^ Zs[a]) * 0x9E3779B97F4A7C15ULL) ^ Zl[a], si, a, sc, cpin, cpout});
            }
        }
        if (ch.empty()) { *outScore = -1e18; return {}; }
        size_t keep = (size_t)Wi * (gPC ? 4 : 3) / 2 + 16; if (keep > ch.size()) keep = ch.size();
        auto cmp = [](const Child& a, const Child& b) { return a.sc > b.sc; };
        static vector<int> pcnt; if (gPC) pcnt.assign(cur.size(), 0);
        static vector<int> lcnt; if (gLC > 0) lcnt.assign(n, 0);
        if (keep < ch.size()) nth_element(ch.begin(), ch.begin() + keep, ch.end(), cmp);
        sort(ch.begin(), ch.begin() + keep, cmp);
        int need = 1; while (need < (int)keep * 2) need <<= 1;
        if ((int)htab.size() < need) { htab.assign(need, 0); hgen.assign(need, 0); gen = 0; }
        gen++;
        int hm = (int)htab.size() - 1;
        nxt.clear(); parA[d].clear(); agA[d].clear();
        for (size_t i = 0; i < keep && (int)nxt.size() < Wi; i++) {
            const Child& c = ch[i];
            int h = (int)(c.key >> 20) & hm; bool dup = false;
            while (hgen[h] == gen) { if (htab[h] == c.key) { dup = true; break; } h = (h + 1) & hm; }
            if (dup) continue;
            if (gPC) { if (pcnt[c.par] >= gPC) continue; pcnt[c.par]++; }
            if (gLC > 0) { int cap = (int)(gLC * Wi / n) + 1; if (lcnt[c.x] >= cap) continue; lcnt[c.x]++; }
            hgen[h] = gen; htab[h] = c.key;
            const St& p = cur[c.par];
            St s;
            memcpy(s.set, p.set, sizeof(s.set));
            s.set[c.x >> 6] |= 1ULL << (c.x & 63);
            s.hash = p.hash ^ Zs[c.x];
            s.reg = p.reg + c.dreg;
            s.last = c.x; s.sc = c.base; s.Pin = c.pin; s.Pout = c.pout;
            s.G = p.G + (p.last >= 0 ? S_(p.last, c.x) : 0);
            s.E = p.E + (p.last >= 0 ? R_(p.last, c.x) : 0);
            nxt.push_back(s);
            parA[d].push_back(c.par); agA[d].push_back(c.x);
        }
        swap(cur, nxt);
        if (gPotMode && gCkN > 0 && d + 1 < n - 2) {
            // checkpoint at evenly spaced fractions in [gCk0, gCk1]
            double fr = (double)(d + 1) / n;
            int idx = (int)((fr - gCk0) / (gCk1 - gCk0) * gCkN);
            if (fr >= gCk0 && idx < gCkN && idx > lastCk) {
                lastCk = idx;
                static vector<char> inU; inU.assign(n, 0);
                for (auto& s : cur) { inU[s.last] = 1; for (int w = 0; w < WD; w++) { ull z = ~s.set[w]; if (w == WD - 1 && (n & 63)) z &= (1ULL << (n & 63)) - 1; while (z) { int a = (w << 6) | __builtin_ctzll(z); z &= z - 1; inU[a] = 1; } } }
                vector<int> U; for (int a = 0; a < n; a++) if (inU[a]) U.push_back(a);
                hungarianSubset(U, gPotMode);
                for (auto& s : cur) {
                    double phi = potU[s.last];
                    for (int w = 0; w < WD; w++) { ull z = ~s.set[w]; if (w == WD - 1 && (n & 63)) z &= (1ULL << (n & 63)) - 1; while (z) { int a = (w << 6) | __builtin_ctzll(z); z &= z - 1; phi += potU[a] + potV[a]; } }
                    s.sc = s.G - gRho * s.E - gKappa * (double)s.reg + phi;
                }
            }
        }
        // adapt width
        double now = elapsed(); double used = now - td0;
        double remain = tBudget - (now - tStart);
        int remD = n - d - 1;
        if (remD > 0 && used > 1e-6 && !gWfix) {
            double target = remain / remD;
            // later depths are cheaper (fewer candidates); mild correction
            double ratio = target / used; if (ratio > 1.3) ratio = 1.3; if (ratio < 0.7) ratio = 0.7;
            W = W * ratio; if (W < 8) W = 8; if (W > gWmax) W = gWmax;
        }
    }
    double best = -1e18; int bi = -1;
    for (int i = 0; i < (int)cur.size(); i++) {
        double f = log(Qsum + cur[i].G) - (double)(minC + cur[i].reg) / (double)Bud - 0.002 * cur[i].E;
        if (f > best) { best = f; bi = i; }
    }
    vector<int> perm(n);
    int idx = bi;
    { vector<int> rk(n); for (int d = n - 1; d >= 0; d--) { rk[d] = idx; perm[d] = agA[d][idx]; idx = parA[d][idx]; }
      if (getenv("B_DBG")) { fprintf(stderr, "anc ranks:"); for (int d = 0; d < n; d += 10) fprintf(stderr, " %d", rk[d]); fprintf(stderr, " | final %d\n", bi); } }
    { ll c; double G, E; double f = evalPerm(perm, &c, nullptr, &G, &E); fprintf(stderr, "check: cost %lld vs %lld, G %.3f vs %.3f, E %.3f vs %.3f f %.6f vs %.6f\n", c, minC + cur[bi].reg, G, cur[bi].G, E, cur[bi].E, f, best); }
    *outScore = best; if (widthUsed) *widthUsed = maxW;
    return perm;
}

// ---------------- SA ----------------
static double gLam = 1.0, gLam0 = 1.0;
static int gL1 = 3, gL2 = 4, gD = 30, gP3 = 0, gNN3 = 8, gPS = 0;
static ull rng_s = 88172645463325252ULL;
static inline ull xrnd() { rng_s ^= rng_s << 7; rng_s ^= rng_s >> 9; return rng_s; }
static inline double urnd() { return (xrnd() >> 11) * (1.0 / 9007199254740992.0); }

struct SA {
    vector<int> p, ps; vector<ll> PO, PP;
    ll cost; double G, E, cur;
    bool hasWin;
    void init(const vector<int>& p0) {
        p = p0; ps.assign(n, 0); PO.assign(n + 1, 0); PP.assign(n + 1, 0); rebuild(0, n - 1);
        cur = evalPerm(p, &cost, nullptr, &G, &E);
        hasWin = false; for (int i = 0; i < n; i++) if (Lw[i] > 1 || Rw[i] < n) hasWin = true;
    }
    void rebuild(int a, int b) { for (int k = a; k <= b; k++) { PO[k + 1] = PO[k] + Ov[p[k]]; PP[k + 1] = PP[k] + Pi[p[k]]; ps[p[k]] = k; } }
    inline int at(int k) const { return (k < 0 || k >= n) ? -1 : p[k]; }
    inline double s2(int a, int b) const { return (a < 0 || b < 0) ? 0.0 : (double)S_(a, b); }
    inline double r2(int a, int b) const { return (a < 0 || b < 0) ? 0.0 : (double)R_(a, b); }
    // move block X=[a,b] to after position c (c>b) or before position c (c<a)
    // returns true if applied
    bool tryMove(int a, int b, int c, double T) {
        bool fwd = c > b;
        int y0, y1;
        if (fwd) { y0 = b + 1; y1 = c; } else { y0 = c; y1 = a - 1; }
        if (y0 > y1 || y0 < 0 || y1 >= n) return false;
        ll OX = PO[b + 1] - PO[a], PX = PP[b + 1] - PP[a];
        ll OY = PO[y1 + 1] - PO[y0], PY = PP[y1 + 1] - PP[y0];
        ll dc = fwd ? (OY * PX - OX * PY) : (OX * PY - OY * PX);
        ll ncost = cost + dc; if (ncost > Bud) return false;
        double dG, dE;
        if (fwd) {
            int pa = at(a - 1), xa = p[a], xb = p[b], ya = p[y0], yb = p[y1], nb = at(y1 + 1);
            dG = -s2(pa, xa) - s2(xb, ya) - s2(yb, nb) + s2(pa, ya) + s2(yb, xa) + s2(xb, nb);
            dE = -r2(pa, xa) - r2(xb, ya) - r2(yb, nb) + r2(pa, ya) + r2(yb, xa) + r2(xb, nb);
        } else {
            int pa = at(y0 - 1), ya = p[y0], yb = p[y1], xa = p[a], xb = p[b], nb = at(b + 1);
            dG = -s2(pa, ya) - s2(yb, xa) - s2(xb, nb) + s2(pa, xa) + s2(xb, ya) + s2(yb, nb);
            dE = -r2(pa, ya) - r2(yb, xa) - r2(xb, nb) + r2(pa, xa) + r2(xb, ya) + r2(yb, nb);
        }
        double nf = log(Qsum + G + dG) - gLam * (double)ncost / Bud - 0.002 * (E + dE);
        double df = nf - cur;
        if (df < 0 && urnd() >= exp(df / T)) return false;
        int lx = b - a + 1, ly = y1 - y0 + 1;
        // constraints
        if (hasWin) {
            if (fwd) {
                for (int k = a; k <= b; k++) if (k + ly + 1 > Rw[p[k]]) return false;
                for (int k = y0; k <= y1; k++) if (k - lx + 1 < Lw[p[k]]) return false;
            } else {
                for (int k = a; k <= b; k++) if (k - ly + 1 < Lw[p[k]]) return false;
                for (int k = y0; k <= y1; k++) if (k + lx + 1 > Rw[p[k]]) return false;
            }
        }
        if (M) {
            if (fwd) { for (int k = a; k <= b; k++) for (int s : succ[p[k]]) if (ps[s] <= y1 && ps[s] > b) return false; }
            else { for (int k = a; k <= b; k++) for (int q : pred[p[k]]) if (ps[q] >= y0 && ps[q] < a) return false; }
        }
        if (fwd) { rotate(p.begin() + a, p.begin() + b + 1, p.begin() + y1 + 1); rebuild(a, y1); }
        else { rotate(p.begin() + y0, p.begin() + a, p.begin() + b + 1); rebuild(y0, b); }
        cost = ncost; G += dG; E += dE; cur = nf;
        return true;
    }
    bool trySwap(int a, int c, double T) {
        if (a > c) swap(a, c);
        if (a == c) return false;
        int x = p[a], y = p[c];
        ll OY = PO[c] - PO[a + 1], PY = PP[c] - PP[a + 1];
        ll dc = (Ov[y] * Pi[x] - Ov[x] * Pi[y]) + (Ov[y] * PY - OY * Pi[y]) + (OY * Pi[x] - Ov[x] * PY);
        ll ncost = cost + dc; if (ncost > Bud) return false;
        int pa = at(a - 1), nb = at(c + 1);
        double dG, dE;
        if (c == a + 1) {
            dG = -s2(pa, x) - s2(x, y) - s2(y, nb) + s2(pa, y) + s2(y, x) + s2(x, nb);
            dE = -r2(pa, x) - r2(x, y) - r2(y, nb) + r2(pa, y) + r2(y, x) + r2(x, nb);
        } else {
            int a1 = p[a + 1], c1 = p[c - 1];
            dG = -s2(pa, x) - s2(x, a1) - s2(c1, y) - s2(y, nb) + s2(pa, y) + s2(y, a1) + s2(c1, x) + s2(x, nb);
            dE = -r2(pa, x) - r2(x, a1) - r2(c1, y) - r2(y, nb) + r2(pa, y) + r2(y, a1) + r2(c1, x) + r2(x, nb);
        }
        double nf = log(Qsum + G + dG) - gLam * (double)ncost / Bud - 0.002 * (E + dE);
        double df = nf - cur;
        if (df < 0 && urnd() >= exp(df / T)) return false;
        if (c + 1 > Rw[x] || c + 1 < Lw[x] || a + 1 < Lw[y] || a + 1 > Rw[y]) return false;
        if (M) {
            for (int s : succ[x]) if (ps[s] <= c) return false;
            for (int q : pred[y]) if (ps[q] >= a) return false;
        }
        swap(p[a], p[c]); rebuild(a, c);
        cost = ncost; G += dG; E += dE; cur = nf;
        return true;
    }
};

static vector<int> runSA(const vector<int>& p0, double tEnd, double T0s, double T1s, int D, ll* itOut) {
    SA sa; sa.init(p0);
    double best = sa.cur; vector<int> bestp = sa.p;
    double tStart = elapsed(); double T = T0s;
    ll it = 0; int NNc = outNN.empty() ? 0 : (int)outNN[0].size();
    while (true) {
        if ((it & 511) == 0) {
            double t = elapsed(); if (gSAit ? it >= gSAit : t > tEnd) break; if (gSAit) t = tStart + (tEnd - tStart) * (double)it / gSAit;
            double fr = (t - tStart) / (tEnd - tStart); T = T0s * pow(T1s / T0s, fr);
            if (gLam0 < 1.0) { double nl = gLam0 + (1.0 - gLam0) * (fr / 0.8 < 1 ? fr / 0.8 : 1.0); if (nl != gLam) { gLam = nl; sa.cur = log(Qsum + sa.G) - gLam * (double)sa.cost / Bud - 0.002 * sa.E; } }
        }
        it++;
        unsigned r = xrnd() % 100;
        bool acc = false;
        if ((int)r >= 100 - gPS) {
            int x = xrnd() % n; int px = sa.ps[x]; if (px == 0) continue;
            int a = sa.p[px - 1]; int y = outNN[a][xrnd() % gNN3]; int py = sa.ps[y];
            if (py == px || py == px - 1) continue;
            acc = sa.trySwap(px, py, T);
        } else if ((int)r < gP3) {
            // sequential or-3opt: new edge a->v via NN, second new edge via NN of the segment end
            int ua = xrnd() % n; int v = outNN[ua][xrnd() % gNN3];
            int pa = sa.ps[ua], pv = sa.ps[v];
            if (pv > pa + 1) {
                // X = [pa+1, pv-1] moved after k, where p[k+1] = t in NN(p[pv-1]), pos(t) > pv
                int e = sa.p[pv - 1]; int t = outNN[e][xrnd() % gNN3]; int pt = sa.ps[t];
                if (pt <= pv) continue;
                acc = sa.tryMove(pa + 1, pv - 1, pt - 1, T);
            } else if (pv < pa) {
                // X = [pv, m] moved after pa, p[m+1] = t in NN(p[pv-1]) with pv < pos(t) <= pa
                if (pv == 0) continue;
                int e = sa.p[pv - 1]; int t = outNN[e][xrnd() % gNN3]; int pt = sa.ps[t];
                if (pt <= pv || pt > pa) continue;
                acc = sa.tryMove(pv, pt - 1, pa, T);
            } else continue;
        } else if (r < 45) {
            // NN-guided insertion: put segment starting at v right after u (v in outNN[u]) or segment ending at u right before v
            int u = xrnd() % n; int v = outNN[u][xrnd() % NNc];
            int pu = sa.ps[u], pv = sa.ps[v];
            int len = 1 + (int)(xrnd() % gL1);
            if (xrnd() & 1) {
                // move X = [pv, pv+len-1] to after pu
                int a = pv, b = pv + len - 1; if (b >= n) continue;
                if (pu >= a && pu <= b) continue;
                if (pu > b) acc = sa.tryMove(a, b, pu, T);
                else { if (pu + 1 == a) continue; acc = sa.tryMove(a, b, pu + 1, T); }
            } else {
                // move X = [pu-len+1, pu] to before pv
                int b = pu, a = pu - len + 1; if (a < 0) continue;
                if (pv >= a && pv <= b) continue;
                if (pv < a) acc = sa.tryMove(a, b, pv, T);
                else { if (pv - 1 == b) continue; acc = sa.tryMove(a, b, pv - 1, T); }
            }
        } else if (r < 85) {
            int len = 1 + (int)(xrnd() % gL2); if (len >= n) len = 1;
            int a = xrnd() % (n - len + 1), b = a + len - 1;
            int dd = 1 + (int)(xrnd() % D);
            int c = (xrnd() & 1) ? b + dd : a - dd;
            if (c < 0 || c >= n) continue;
            acc = sa.tryMove(a, b, c, T);
        } else {
            int a = xrnd() % n; int dd = 1 + (int)(xrnd() % D); int c = a + dd; if (c >= n) continue;
            acc = sa.trySwap(a, c, T);
        }
        if (acc) { double tf = gLam == 1.0 ? sa.cur : log(Qsum + sa.G) - (double)sa.cost / Bud - 0.002 * sa.E; if (tf > best) { best = tf; bestp = sa.p; } }
        if (getenv("B_DBG") && (it % 1000000) == 0) { ll c; bool v; double f = evalPerm(sa.p, &c, &v); fprintf(stderr, "it %lld cur %.6f true %.6f valid %d T %.2e best %.6f\n", it, sa.cur, f, (int)v, T, best); }
    }
    if (itOut) *itOut = it;
    return bestp;
}


// ---------------- window re-optimization ----------------
struct WSt { ull mask; double sc; ll reg; int last; int par; };
static int gWW = 300; static ll gWLit = 0; static double gProbeThr = 0.5, gProbeBF = 0.45, gWLfrac = -1;
// re-optimize p[s..s+L-1]; returns true if improved (p updated)
static bool windowOpt(vector<int>& p, int s, int L, double& curF, ll& curCost, double& curG, double& curE) {
    if (L < 3 || s < 0 || s + L > n) return false;
    int e[64]; for (int i = 0; i < L; i++) e[i] = p[s + i];
    sort(e, e + L);
    int prevA = s > 0 ? p[s - 1] : -1, nextA = s + L < n ? p[s + L] : -1;
    double Qg = Qsum + curG; double kap = Qg / (double)Bud, rho = 0.002 * Qg;
    static float wl[64][64]; static float wpv[64], wnx[64]; static ull pm[64];
    for (int i = 0; i < L; i++) {
        for (int j = 0; j < L; j++) wl[i][j] = (i == j) ? 0.f : (float)(S_(e[i], e[j]) - rho * R_(e[i], e[j]));
        wpv[i] = prevA >= 0 ? (float)(S_(prevA, e[i]) - rho * R_(prevA, e[i])) : 0.f;
        wnx[i] = nextA >= 0 ? (float)(S_(e[i], nextA) - rho * R_(e[i], nextA)) : 0.f;
        pm[i] = 0;
        for (int q : pred[e[i]]) { for (int j = 0; j < L; j++) if (e[j] == q) pm[i] |= 1ULL << j; }
    }
    // current ordering value (for reference): compute in same linear units
    static vector<WSt> lay[65];
    static vector<pair<double, pair<int, int>>> chl; // score, (parent, x)
    static vector<ll> chreg;
    lay[0].assign(1, WSt{0, 0.0, 0, -1, -1});
    static vector<ull> hkey; static vector<int> hgen2; static int g2 = 0;
    if (hkey.empty()) { hkey.assign(1 << 16, 0); hgen2.assign(1 << 16, 0); }
    ll Pa[64], Oa[64];
    for (int d = 0; d < L; d++) {
        int posn = s + d + 1;
        chl.clear(); chreg.clear();
        for (int si = 0; si < (int)lay[d].size(); si++) {
            const WSt& st = lay[d][si];
            ll sp = 0, so = 0;
            for (int x = 0; x < L; x++) {
                if (st.mask >> x & 1) continue;
                Pa[x] = sp; Oa[x] = so; sp += Pi[e[x]]; so += Ov[e[x]];
            }
            for (int x = 0; x < L; x++) {
                if (st.mask >> x & 1) continue;
                int a = e[x];
                if (Lw[a] > posn || Rw[a] < posn) continue;
                if (pm[x] & ~st.mask) continue;
                ll dreg = Ov[a] * Pa[x] - Pi[a] * Oa[x];
                double sc = st.sc - kap * (double)dreg + (d == 0 ? wpv[x] : wl[st.last][x]);
                if (d == L - 1) sc += wnx[x];
                chl.push_back({sc, {si, x}}); chreg.push_back(st.reg + dreg);
            }
        }
        if (chl.empty()) return false;
        // select top W with dedupe
        vector<int> idx(chl.size()); iota(idx.begin(), idx.end(), 0);
        size_t keep = (size_t)gWW * 2; if (keep > idx.size()) keep = idx.size();
        auto cmp = [&](int a, int b) { return chl[a].first > chl[b].first; };
        if (keep < idx.size()) nth_element(idx.begin(), idx.begin() + keep, idx.end(), cmp);
        sort(idx.begin(), idx.begin() + keep, cmp);
        g2++; int hm = (int)hkey.size() - 1;
        lay[d + 1].clear();
        for (size_t t = 0; t < keep && (int)lay[d + 1].size() < gWW; t++) {
            int ci = idx[t]; int si = chl[ci].second.first, x = chl[ci].second.second;
            ull nm = lay[d][si].mask | (1ULL << x);
            ull key = (nm * 0x9E3779B97F4A7C15ULL) ^ ((ull)(x + 1) * 0xC2B2AE3D27D4EB4FULL);
            int h = (int)(key >> 40) & hm; bool dup = false;
            while (hgen2[h] == g2) { if (hkey[h] == key) { dup = true; break; } h = (h + 1) & hm; }
            if (dup) continue;
            hgen2[h] = g2; hkey[h] = key;
            lay[d + 1].push_back(WSt{nm, chl[ci].first, chreg[ci], x, si});
        }
    }
    // reconstruct best
    const WSt* bst = &lay[L][0];
    int order[64]; int si = 0;
    for (int d = L; d >= 1; d--) { const WSt& st = lay[d][si]; order[d - 1] = e[st.last]; si = st.par; }
    (void)bst;
    // compare exactly
    bool same = true; for (int i = 0; i < L; i++) if (order[i] != p[s + i]) { same = false; break; }
    if (same) return false;
    // exact delta: internal cost delta + edges
    vector<int> old(p.begin() + s, p.begin() + s + L);
    auto segVal = [&](const int* q, double& g, double& ee, ll& c) {
        g = 0; ee = 0; c = 0; ll oo = 0;
        for (int i = 0; i < L; i++) { c += oo * Pi[q[i]]; oo += Ov[q[i]]; }
        if (prevA >= 0) { g += S_(prevA, q[0]); ee += R_(prevA, q[0]); }
        if (nextA >= 0) { g += S_(q[L - 1], nextA); ee += R_(q[L - 1], nextA); }
        for (int i = 0; i + 1 < L; i++) { g += S_(q[i], q[i + 1]); ee += R_(q[i], q[i + 1]); }
    };
    double g0, e0, g1, e1; ll c0, c1;
    segVal(old.data(), g0, e0, c0); segVal(order, g1, e1, c1);
    double nG = curG + g1 - g0, nE = curE + e1 - e0; ll nC = curCost + c1 - c0;
    if (nC > Bud) return false;
    double nf = log(Qsum + nG) - (double)nC / Bud - 0.002 * nE;
    if (nf <= curF + 1e-12) return false;
    for (int i = 0; i < L; i++) p[s + i] = order[i];
    curF = nf; curCost = nC; curG = nG; curE = nE;
    return true;
}

static vector<int> runWLNS(vector<int> p, double tEnd, int Lmin, int Lmax, ll* cnt, ll* imp) {
    ll cost; double G, E; double f = evalPerm(p, &cost, nullptr, &G, &E);
    ll c = 0, im = 0;
    while (elapsed() < tEnd) {
        int L = Lmin + (int)(xrnd() % (Lmax - Lmin + 1)); if (L > n) L = n;
        int s = (int)(xrnd() % (n - L + 1));
        if (windowOpt(p, s, L, f, cost, G, E)) im++;
        c++;
        if (gWLit && c >= gWLit) break;
    }
    if (cnt) *cnt = c; if (imp) *imp = im;
    return p;
}

int main() {
    T0 = chrono::steady_clock::now();
    if (const char* e = getenv("ROUTE_CLOCK")) CLK = atof(e);
    double TL = 4.75; if (const char* e = getenv("ROUTE_TL")) TL = atof(e);
    { size_t cap = 1 << 22; buf = (char*)malloc(cap); size_t r; while ((r = fread(buf + bufn, 1, cap - bufn, stdin)) > 0) { bufn += r; if (bufn == cap) { cap *= 2; buf = (char*)realloc(buf, cap); } } }
    n = (int)readInt(); L0 = readInt(); Bud = readInt();
    vector<double> Q0(n); vector<ll> O0(n), P0(n), PO0(n);
    for (int i = 0; i < n; i++) { Q0[i] = readDbl(); O0[i] = readInt(); P0[i] = readInt(); PO0[i] = readInt(); }
    vector<float> S0((size_t)n * n), R0((size_t)n * n);
    for (size_t i = 0; i < (size_t)n * n; i++) S0[i] = (float)readDbl();
    for (size_t i = 0; i < (size_t)n * n; i++) R0[i] = (float)readDbl();
    M = (int)readInt();
    vector<pair<int, int>> ed(M);
    for (int i = 0; i < M; i++) { int u = (int)readInt() - 1, v = (int)readInt() - 1; ed[i] = {u, v}; }
    vector<int> L00(n), R00(n);
    for (int i = 0; i < n; i++) { L00[i] = (int)readInt(); R00[i] = (int)readInt(); }
    Qsum = 0; for (double q : Q0) Qsum += q;
    if (getenv("B_REV")) {
        gRev = true;
        ll c0 = 0; for (int i = 0; i < n; i++) c0 += P0[i] * L0 + PO0[i] * O0[i];
        gC0 = c0; L0 = 0;
        for (int i = 0; i < n; i++) { swap(O0[i], P0[i]); PO0[i] = 0; }
        vector<float> T((size_t)n * n);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) T[(size_t)j * n + i] = S0[(size_t)i * n + j];
        S0.swap(T);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) T[(size_t)j * n + i] = R0[(size_t)i * n + j];
        R0.swap(T);
        for (auto& e : ed) swap(e.first, e.second);
        for (int i = 0; i < n; i++) { int l = L00[i], r = R00[i]; L00[i] = n + 1 - r; R00[i] = n + 1 - l; }
    }
    if (n == 1) { puts("1"); return 0; }
    // smith relabel
    orig.resize(n); iota(orig.begin(), orig.end(), 0);
    stable_sort(orig.begin(), orig.end(), [&](int a, int b) { return (ll)O0[a] * P0[b] < (ll)O0[b] * P0[a]; });
    vector<int> rk(n); for (int k = 0; k < n; k++) rk[orig[k]] = k;
    Ov.resize(n); Pi.resize(n); Po.resize(n); Lw.resize(n); Rw.resize(n);
    for (int k = 0; k < n; k++) { int o = orig[k]; Ov[k] = O0[o]; Pi[k] = P0[o]; Po[k] = PO0[o]; Lw[k] = L00[o]; Rw[k] = R00[o]; }
    Sm.resize((size_t)n * n); Rm.resize((size_t)n * n);
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) { Sm[(size_t)i * n + j] = S0[(size_t)orig[i] * n + orig[j]]; Rm[(size_t)i * n + j] = R0[(size_t)orig[i] * n + orig[j]]; }
    { vector<float>().swap(S0); vector<float>().swap(R0); }
    WD = (n + 63) / 64;
    succ.assign(n, {}); pred.assign(n, {}); predmask.assign((size_t)n * WD, 0);
    {
        vector<ull> adj((size_t)n * WD, 0);
        for (auto& e : ed) { int u = rk[e.first], v = rk[e.second]; if (adj[(size_t)u * WD + (v >> 6)] >> (v & 63) & 1) continue; adj[(size_t)u * WD + (v >> 6)] |= 1ULL << (v & 63); succ[u].push_back(v); pred[v].push_back(u); predmask[(size_t)v * WD + (u >> 6)] |= 1ULL << (u & 63); }
    }
    M = 0; for (int u = 0; u < n; u++) M += (int)succ[u].size();
    // window propagation
    {
        vector<int> indeg(n, 0), topo; for (int u = 0; u < n; u++) for (int v : succ[u]) indeg[v]++;
        for (int u = 0; u < n; u++) if (!indeg[u]) topo.push_back(u);
        for (size_t i = 0; i < topo.size(); i++) for (int v : succ[topo[i]]) if (--indeg[v] == 0) topo.push_back(v);
        if (M) {
            vector<vector<ull>> anc(n, vector<ull>(WD, 0)), des(n, vector<ull>(WD, 0));
            for (int u : topo) for (int v : succ[u]) { for (int w = 0; w < WD; w++) anc[v][w] |= anc[u][w]; anc[v][u >> 6] |= 1ULL << (u & 63); }
            for (int i = n - 1; i >= 0; i--) { int u = topo[i]; for (int v : succ[u]) { for (int w = 0; w < WD; w++) des[u][w] |= des[v][w]; des[u][v >> 6] |= 1ULL << (v & 63); } }
            for (int u = 0; u < n; u++) { int ca = 0, cd = 0; for (int w = 0; w < WD; w++) { ca += __builtin_popcountll(anc[u][w]); cd += __builtin_popcountll(des[u][w]); } Lw[u] = imax(Lw[u], ca + 1); Rw[u] = imin(Rw[u], n - cd); }
            for (int it = 0; it < 4; it++) {
                for (int u : topo) for (int v : succ[u]) Lw[v] = imax(Lw[v], Lw[u] + 1);
                for (int i = n - 1; i >= 0; i--) { int u = topo[i]; for (int v : succ[u]) Rw[u] = imin(Rw[u], Rw[v] - 1); }
            }
        }
    }
    { vector<int> id(n); iota(id.begin(), id.end(), 0); evalPerm(id, &minC, nullptr); }
    byR.resize(n); iota(byR.begin(), byR.end(), 0); stable_sort(byR.begin(), byR.end(), [](int a, int b) { return Rw[a] < Rw[b]; });
    bRstart.assign(n + 2, n);
    { int t = 0; for (int pp = 1; pp <= n + 1; pp++) { while (t < n && Rw[byR[t]] < pp) t++; bRstart[pp] = t; } }
    gPPr.assign(n + 1, 0); gPOr.assign(n + 1, 0); for (int k = 0; k < n; k++) { gPPr[k + 1] = gPPr[k] + Pi[k]; gPOr[k + 1] = gPOr[k] + Ov[k]; }
    Zs.resize(n); Zl.resize(n); { ull sd = 12345; if (const char* e = getenv("ROUTE_SEED")) sd += 1000003ULL * (ull)atoll(e); rng_s ^= sd * 0x9E3779B97F4A7C15ULL; mt19937_64 g(sd); for (int i = 0; i < n; i++) { Zs[i] = g(); Zl[i] = g(); } }

    int K0 = 16, C1 = 12, NNC = 24, H = 64;
    if (const char* e = getenv("B_K")) K0 = atoi(e);
    if (const char* e = getenv("B_C")) C1 = atoi(e);
    double beamFrac = 0.88; if (const char* e = getenv("B_BF")) beamFrac = atof(e);
    auto setWeights = [&](double Qg) {
        gKappa = gKmul * Qg / (double)Bud; gRho = gRmul * 0.002 * Qg;
        Wm.resize((size_t)n * n);
        for (size_t i = 0; i < (size_t)n * n; i++) Wm[i] = Sm[i] - (float)gRho * Rm[i];
        outNN.assign(n, {}); inNN.assign(n, {});
        int C = imin(NNC, n - 1);
        vector<int> id(n);
        for (int u = 0; u < n; u++) {
            int m = 0; for (int v = 0; v < n; v++) if (v != u) id[m++] = v;
            partial_sort(id.begin(), id.begin() + C, id.begin() + m, [&](int a, int b) { return W_(u, a) > W_(u, b); });
            outNN[u].assign(id.begin(), id.begin() + C);
            m = 0; for (int v = 0; v < n; v++) if (v != u) id[m++] = v;
            partial_sort(id.begin(), id.begin() + C, id.begin() + m, [&](int a, int b) { return W_(a, u) > W_(b, u); });
            inNN[u].assign(id.begin(), id.begin() + C);
        }
    };
    if (const char* e = getenv("B_KM")) gKmul = atof(e);
    if (const char* e = getenv("B_RM")) gRmul = atof(e);
    if (const char* e = getenv("B_WFIX")) gWfix = atoi(e);
    if (const char* e = getenv("B_TAU")) gTau = atof(e);
    if (const char* e = getenv("B_PC")) gPC = atoi(e);
    if (const char* e = getenv("B_LC")) gLC = atof(e);
    if (const char* e = getenv("B_PK")) gPK = atoi(e);
    if (const char* e = getenv("B_PTHR")) gProbeThr = atof(e);
    if (const char* e = getenv("B_PBF")) gProbeBF = atof(e);
    if (const char* e = getenv("B_PEN")) gPen = atof(e);
    if (const char* e = getenv("B_PENDEF")) gPenDef = atof(e);
    if (const char* e = getenv("B_CKN")) gCkN = atoi(e);
    if (const char* e = getenv("B_CK0")) gCk0 = atof(e);
    if (const char* e = getenv("B_CK1")) gCk1 = atof(e);
    if (const char* e = getenv("B_SAIT")) gSAit = atoll(e);
    int potMode = 3; if (const char* e = getenv("B_POT")) potMode = atoi(e);
    double Qg = Qsum + 90.0 * (n - 1);
    setWeights(Qg); computePotentials(0);
    double sc0; int wu;
    vector<int> p0 = runBeam(30, K0, C1, H, 0.02, &sc0, &wu);
    if (p0.empty()) p0 = runBeam(30, K0, C1, n, 0.05, &sc0, &wu);
    if (!p0.empty()) { double G; evalPerm(p0, nullptr, nullptr, &G); Qg = Qsum + G; setWeights(Qg); }
    if (const char* e = getenv("B_ALPHA")) gAlpha = atof(e);
    if (const char* e = getenv("B_NNA")) gNNA = atof(e);

    gPotMode = potMode; computePotentials(potMode); buildPen();
    if (gNNA > 0) {
        if (gRE.empty()) buildRE(3);
        int C = imin(NNC, n - 1); vector<int> id(n);
        auto key = [&](int u, int v) { return W_(u, v) - gNNA * gRE[(size_t)u * n + v]; };
        for (int u = 0; u < n; u++) {
            int m = 0; for (int v = 0; v < n; v++) if (v != u) id[m++] = v;
            partial_sort(id.begin(), id.begin() + C, id.begin() + m, [&](int a, int b) { return key(u, a) > key(u, b); });
            outNN[u].assign(id.begin(), id.begin() + C);
            m = 0; for (int v = 0; v < n; v++) if (v != u) id[m++] = v;
            partial_sort(id.begin(), id.begin() + C, id.begin() + m, [&](int a, int b) { return key(a, u) > key(b, u); });
            inNN[u].assign(id.begin(), id.begin() + C);
        }
    }
    double tb = elapsed();
    double probeRate = 0;
    if (!p0.empty() && !getenv("B_NOPROBE")) {
        ll wc = 0, wi = 0; ll sv = gWLit; gWLit = 24;
        vector<int> q = runWLNS(p0, TL, 16, 32, &wc, &wi); gWLit = sv;
        probeRate = wc ? (double)wi / wc : 0;
        fprintf(stderr, "probe WLNS on narrow: %lld/%lld\n", wi, wc);
        if (probeRate >= gProbeThr) { beamFrac = gProbeBF; gWLfrac = 0.9; }
        tb = elapsed();
    }
    double beamBudget = (TL - tb) * beamFrac;
    gBonus.assign(n, 0.0);
    int nIt = 1; if (const char* e = getenv("B_IT")) nIt = atoi(e);
    double gam = 1.0; if (const char* e = getenv("B_GAM")) gam = atof(e);
    double sc1; vector<int> p1 = runBeam(gWfix ? gWfix : 300, K0, C1, H, beamBudget / nIt, &sc1, &wu);
    if (p1.empty()) p1 = runBeam(100, K0, C1, n, beamBudget * 0.3, &sc1, &wu);
    for (int it = 1; it < nIt && !p1.empty(); it++) {
        // bonus for nodes entered by a high reduced-cost edge
        vector<int> ps(n); for (int k = 0; k < n; k++) ps[p1[k]] = k;
        for (int k = 1; k < n; k++) {
            int a = p1[k - 1], x = p1[k];
            double rc = potU[a] + potV[x] - W_(a, x);
            gBonus[x] += gam * rc;
        }
        double scb; int wub;
        vector<int> pb = runBeam(gWfix ? gWfix : 300, K0, C1, H, beamBudget / nIt, &scb, &wub);
        fprintf(stderr, "beam iter %d score %.6f (prev best %.6f)\n", it, scb, sc1);
        if (!pb.empty() && scb > sc1) { sc1 = scb; p1 = pb; }
    }
    double tb2 = elapsed();
    fprintf(stderr, "beam W=%d time %.3f score %.6f (narrow %.6f)\n", wu, tb2 - tb, sc1, sc0);
    vector<int> best = p1.empty() ? p0 : p1;
    if (getenv("B_NOBEAM")) best = p0;
    bool v = false;
    if (!best.empty()) evalPerm(best, nullptr, &v);
    if (!v) { fprintf(stderr, "beam invalid!\n"); best.resize(n); iota(best.begin(), best.end(), 0); }
    double T0s = 2e-4, T1s = 2e-6;
    if (const char* e = getenv("B_T0")) T0s = atof(e);
    if (const char* e = getenv("B_T1")) T1s = atof(e);
    if (const char* e = getenv("B_L1")) gL1 = atoi(e);
    if (const char* e = getenv("B_L2")) gL2 = atoi(e);
    if (const char* e = getenv("B_D")) gD = atoi(e);
    if (const char* e = getenv("B_P3")) gP3 = atoi(e);
    if (const char* e = getenv("B_NN3")) gNN3 = atoi(e);
    if (const char* e = getenv("B_PS")) gPS = atoi(e);
    if (const char* e = getenv("B_LAM0")) { gLam0 = atof(e); gLam = gLam0; }
    ll its = 0;
    double wl = 0.5; if (const char* e = getenv("B_WL")) wl = atof(e);
    if (gWLfrac > 0) wl = gWLfrac;
    if (const char* e = getenv("B_WW")) gWW = atoi(e);
    if (const char* e = getenv("B_WLIT")) gWLit = atoll(e);
    int Lmin = 16, Lmax = 32; if (const char* e = getenv("B_LMIN")) Lmin = atoi(e); if (const char* e = getenv("B_LMAX")) Lmax = atoi(e);
    if (wl > 0) {
        ll wc = 0, wi = 0; double f0 = evalPerm(best, nullptr, nullptr);
        double tw = elapsed() + (TL - 0.03 - elapsed()) * wl;
        vector<int> q = runWLNS(best, tw, Lmin, Lmax, &wc, &wi);
        bool v2; double f1 = evalPerm(q, nullptr, &v2);
        fprintf(stderr, "WLNS windows %lld improved %lld  %.6f -> %.6f valid %d\n", wc, wi, f0, f1, (int)v2);
        if (v2) best = q;
    }
    evalPerm(best, nullptr, &v);
    if (v) {
        vector<int> q = runSA(best, TL - 0.03, T0s, T1s, imin(n - 1, gD), &its);
        bool v2; evalPerm(q, nullptr, &v2);
        if (v2) best = q; else fprintf(stderr, "SA produced invalid!\n");
    }
    if (gRev) reverse(best.begin(), best.end());
    for (int k = 0; k < n; k++) printf("%d%c", orig[best[k]] + 1, k + 1 < n ? ' ' : '\n');
    if (gRev) reverse(best.begin(), best.end());
    double f = evalPerm(best, nullptr, &v);
    fprintf(stderr, "SA its %lld final %.6f valid %d time %.3f\n", its, f, (int)v, elapsed());
}
