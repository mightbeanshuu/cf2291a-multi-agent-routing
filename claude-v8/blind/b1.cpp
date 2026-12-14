// blind solver b1: Smith-regret beam search + segment-move SA
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

static double CLK = 1.0;
static chrono::steady_clock::time_point T0;
static double elapsed() { return chrono::duration<double>(chrono::steady_clock::now() - T0).count() * CLK; }

static inline int imin(int a, int b) { return a < b ? a : b; }
static inline int imax(int a, int b) { return a > b ? a : b; }

// ---------------- input ----------------
static char* buf; static size_t bufp = 0, bufn = 0;
static void skipws() { while (bufp < bufn && (buf[bufp] == ' ' || buf[bufp] == '\n' || buf[bufp] == '\r' || buf[bufp] == '\t')) bufp++; }
static ll readInt() { skipws(); ll v = 0; while (bufp < bufn && buf[bufp] >= '0' && buf[bufp] <= '9') v = v * 10 + (buf[bufp++] - '0'); return v; }
static double readDbl() {
    skipws(); ll ip = 0; while (bufp < bufn && buf[bufp] >= '0' && buf[bufp] <= '9') ip = ip * 10 + (buf[bufp++] - '0');
    double v = (double)ip;
    if (bufp < bufn && buf[bufp] == '.') { bufp++; double sc = 0.1; while (bufp < bufn && buf[bufp] >= '0' && buf[bufp] <= '9') { v += (buf[bufp++] - '0') * sc; sc *= 0.1; } }
    return v;
}

static int n, M; static ll L0, Bud;
static vector<double> Qv; static vector<ll> Ov, Pi, Po;
static vector<float> Sm, Rm; // n*n
static vector<int> Lw, Rw;   // 1-based positions
static vector<vector<int>> succ, pred;
static vector<ull> adjb;     // n * WD bits: adjb[u*WD + v/64] bit => edge u->v
static int WD;
static double Qsum;
static ll minC; // cost of unconstrained Smith order
static vector<int> srank, sorder; // smith rank, order
static vector<ull> predmask; // n*WD

static inline float S_(int i, int j) { return Sm[(size_t)i * n + j]; }
static inline float R_(int i, int j) { return Rm[(size_t)i * n + j]; }

static double fullScore(const vector<int>& p, ll* costOut = nullptr, bool* valid = nullptr) {
    ll ctx = L0, cost = 0; double G = 0, E = 0;
    for (int k = 0; k < n; k++) { int a = p[k]; cost += Pi[a] * ctx + Po[a] * Ov[a]; ctx += Ov[a]; if (k + 1 < n) { G += S_(a, p[k + 1]); E += R_(a, p[k + 1]); } }
    if (costOut) *costOut = cost;
    if (valid) {
        bool ok = cost <= Bud; vector<int> ps(n, -1);
        for (int k = 0; k < n; k++) { int a = p[k]; if (a < 0 || a >= n || ps[a] >= 0) { ok = false; break; } ps[a] = k; if (k + 1 < Lw[a] || k + 1 > Rw[a]) ok = false; }
        if (ok) for (int u = 0; u < n; u++) for (int v : succ[u]) if (ps[u] >= ps[v]) ok = false;
        *valid = ok;
    }
    if (Qsum + G <= 0) return -1e18;
    return log(Qsum + G) - (double)cost / (double)Bud - 0.002 * E;
}

// ---------------- beam ----------------
struct St {
    ull set[8];
    ull hash;
    ll reg;
    double G, E, sc;
    int last, front;
};
struct Child { double sc; int par; int x; ull key; };

static vector<ull> Zs, Zl;
static vector<int> byR; // agents sorted by deadline r

// returns best final permutation found; empty if beam died
static double gKappa, gRho; // score = G - rho*E - kappa*reg
static vector<int> runBeam(int W, int K, int H, double tEnd, double* outScore) {
    vector<St> cur(1), nxt;
    memset(cur[0].set, 0, sizeof(cur[0].set));
    cur[0].hash = 0; cur[0].reg = 0; cur[0].G = cur[0].E = cur[0].sc = 0; cur[0].last = -1; cur[0].front = 0;
    vector<vector<int>> parA(n), agA(n);
    vector<Child> ch; ch.reserve((size_t)W * (K + 8));
    vector<int> cand; cand.reserve(n);
    vector<ll> cP(n), cO(n);
    vector<char> isCand(n, 0);
    unordered_map<ull, int> seen; seen.reserve(W * 4);
    for (int d = 0; d < n; d++) {
        int posn = d + 1; // 1-based position being filled
        ch.clear();
        for (int si = 0; si < (int)cur.size(); si++) {
            const St& s = cur[si];
            // deadline tightness: walk byR
            int tight = INT_MAX; int j = 0; bool dead = false;
            for (int t = 0; t < n; t++) {
                int a = byR[t];
                if (s.set[a >> 6] >> (a & 63) & 1) continue;
                int r = Rw[a];
                if (r > posn + H + j && j > 0) break;
                if (r < posn + j) { dead = true; break; }
                if (r == posn + j) { tight = r; break; }
                j++;
            }
            if (dead) continue;
            // candidates: first K unplaced in smith order (eligible), plus urgent ones (r <= posn+2)
            cand.clear();
            ll sumP = 0, sumO = 0; int cnt = 0;
            int fr = s.front;
            for (int k = fr; k < n; k++) {
                int a = sorder[k];
                if (s.set[a >> 6] >> (a & 63) & 1) continue;
                bool ok = Lw[a] <= posn && Rw[a] <= tight;
                if (ok) { const ull* pm = &predmask[(size_t)a * WD]; for (int w = 0; w < WD; w++) if (pm[w] & ~s.set[w]) { ok = false; break; } }
                if (ok) { cand.push_back(a); cP[a] = sumP; cO[a] = sumO; cnt++; }
                sumP += Pi[a]; sumO += Ov[a];
                if (cnt >= K && Rw[a] > posn + 1) {
                    // continue scanning only if there may be urgent elements: handled below
                    break;
                }
            }
            // urgent elements outside scanned range: those with r == tight-limited small deadlines
            // (scan byR for r <= posn + 1)
            for (int t = 0; t < n; t++) {
                int a = byR[t];
                if (Rw[a] > posn + 1) break;
                if (s.set[a >> 6] >> (a & 63) & 1) continue;
                bool found = false; for (int c : cand) if (c == a) { found = true; break; }
                if (found) continue;
                bool ok = Lw[a] <= posn && Rw[a] <= tight;
                if (ok) { const ull* pm = &predmask[(size_t)a * WD]; for (int w = 0; w < WD; w++) if (pm[w] & ~s.set[w]) { ok = false; break; } }
                if (!ok) continue;
                // compute sums of unplaced before a in smith order
                ll sp = 0, so = 0; for (int k = fr; k < srank[a]; k++) { int b = sorder[k]; if (s.set[b >> 6] >> (b & 63) & 1) continue; sp += Pi[b]; so += Ov[b]; }
                cand.push_back(a); cP[a] = sp; cO[a] = so;
            }
            for (int a : cand) {
                ll dreg = Ov[a] * cP[a] - Pi[a] * cO[a];
                ll nreg = s.reg + dreg;
                if (minC + nreg > Bud) continue;
                double sc = s.sc - gKappa * (double)dreg;
                if (s.last >= 0) sc += S_(s.last, a) - gRho * R_(s.last, a);
                ch.push_back({sc, si, a, (s.hash ^ Zs[a]) * 0x9E3779B97F4A7C15ULL ^ Zl[a]});
            }
        }
        if (ch.empty()) { *outScore = -1e18; return {}; }
        size_t keep = (size_t)W * 2; if (keep > ch.size()) keep = ch.size();
        if (keep < ch.size()) nth_element(ch.begin(), ch.begin() + keep, ch.end(), [](const Child& a, const Child& b) { return a.sc > b.sc; });
        sort(ch.begin(), ch.begin() + keep, [](const Child& a, const Child& b) { return a.sc > b.sc; });
        nxt.clear(); seen.clear();
        parA[d].clear(); agA[d].clear();
        for (size_t i = 0; i < keep && (int)nxt.size() < W; i++) {
            const Child& c = ch[i];
            if (!seen.emplace(c.key, 1).second) continue;
            const St& p = cur[c.par];
            St s;
            memcpy(s.set, p.set, sizeof(s.set));
            s.set[c.x >> 6] |= 1ULL << (c.x & 63);
            s.hash = p.hash ^ Zs[c.x];
            s.reg = p.reg + (Ov[c.x] * cP[0] * 0); // placeholder, recomputed below
            // recompute dreg exactly: need sums; store via score diff instead
            s.last = c.x; s.sc = c.sc;
            s.G = p.G + (p.last >= 0 ? S_(p.last, c.x) : 0);
            s.E = p.E + (p.last >= 0 ? R_(p.last, c.x) : 0);
            // regret: derive from score: sc = p.sc - kappa*dreg + edge => dreg
            s.reg = p.reg; // fixed below
            int fr = p.front; while (fr < n && ((s.set[sorder[fr] >> 6] >> (sorder[fr] & 63)) & 1)) fr++;
            s.front = fr;
            nxt.push_back(s);
            parA[d].push_back(c.par); agA[d].push_back(c.x);
        }
        // exact regret recompute for new states (sum over unplaced before x in smith order)
        for (size_t i = 0; i < nxt.size(); i++) {
            St& s = nxt[i]; const St& p = cur[parA[d][i]]; int a = s.last;
            ll sp = 0, so = 0; for (int k = p.front; k < srank[a]; k++) { int b = sorder[k]; if (p.set[b >> 6] >> (b & 63) & 1) continue; sp += Pi[b]; so += Ov[b]; }
            s.reg = p.reg + Ov[a] * sp - Pi[a] * so;
        }
        swap(cur, nxt);
        if (d % 16 == 0 && elapsed() > tEnd) { /* keep going but caller adapts */ }
    }
    // pick best by exact score
    double best = -1e18; int bi = -1;
    for (int i = 0; i < (int)cur.size(); i++) {
        double f = log(Qsum + cur[i].G) - (double)(minC + cur[i].reg) / (double)Bud - 0.002 * cur[i].E;
        if (f > best) { best = f; bi = i; }
    }
    vector<int> perm(n);
    int idx = bi;
    for (int d = n - 1; d >= 0; d--) { perm[d] = agA[d][idx]; idx = parA[d][idx]; }
    *outScore = best;
    return perm;
}

// ---------------- SA ----------------
static ull rng_s = 88172645463325252ULL;
static inline ull xrnd() { rng_s ^= rng_s << 7; rng_s ^= rng_s >> 9; return rng_s; }
static inline double urnd() { return (xrnd() >> 11) * (1.0 / 9007199254740992.0); }

static inline bool hasEdge(int u, int v) { return adjb[(size_t)u * WD + (v >> 6)] >> (v & 63) & 1; }

static vector<int> runSA(vector<int> p, double tEnd, double T0s, double T1s) {
    vector<int> ps(n); for (int k = 0; k < n; k++) ps[p[k]] = k;
    vector<ll> PO(n + 1), PP(n + 1);
    auto rebuild = [&](int a, int b) { for (int k = a; k <= b; k++) { PO[k + 1] = PO[k] + Ov[p[k]]; PP[k + 1] = PP[k] + Pi[p[k]]; ps[p[k]] = k; } };
    PO[0] = PP[0] = 0; rebuild(0, n - 1);
    ll cost; double G = 0, E = 0;
    fullScore(p, &cost);
    for (int k = 0; k + 1 < n; k++) { G += S_(p[k], p[k + 1]); E += R_(p[k], p[k + 1]); }
    double cur = log(Qsum + G) - (double)cost / Bud - 0.002 * E;
    double best = cur; vector<int> bestp = p;
    const int D = imin(n - 1, 40);
    double tStart = elapsed(); double T = T0s;
    ll it = 0;
    auto S2 = [&](int a, int b) -> double { return (a < 0 || b < 0) ? 0.0 : (double)S_(a, b); };
    auto R2 = [&](int a, int b) -> double { return (a < 0 || b < 0) ? 0.0 : (double)R_(a, b); };
    auto at = [&](int k) -> int { return (k < 0 || k >= n) ? -1 : p[k]; };
    vector<int> tmp(n);
    while (true) {
        if ((it & 255) == 0) {
            double t = elapsed(); if (t > tEnd) break;
            double fr = (t - tStart) / (tEnd - tStart); T = T0s * pow(T1s / T0s, fr);
        }
        it++;
        int typ = xrnd() % 4;
        if (typ < 3) {
            // segment move: X=[a,b], len 1..3, shift by d
            int len = 1 + (int)(xrnd() % 3); if (len > n - 1) len = 1;
            int a = xrnd() % (n - len + 1), b = a + len - 1;
            int dd = 1 + (int)(xrnd() % D);
            bool fwd = xrnd() & 1;
            int y0, y1;
            if (fwd) { y0 = b + 1; y1 = b + dd; if (y1 >= n) continue; }
            else { y1 = a - 1; y0 = a - dd; if (y0 < 0) continue; }
            ll OX = PO[b + 1] - PO[a], PX = PP[b + 1] - PP[a];
            ll OY = PO[y1 + 1] - PO[y0], PY = PP[y1 + 1] - PP[y0];
            ll dc = fwd ? (OY * PX - OX * PY) : (OX * PY - OY * PX);
            ll ncost = cost + dc; if (ncost > Bud) continue;
            // window check
            bool ok = true; int lx = b - a + 1, ly = y1 - y0 + 1;
            if (fwd) {
                for (int k = a; k <= b && ok; k++) { int e = p[k]; int np = k + ly + 1; if (np > Rw[e]) ok = false; }
                for (int k = y0; k <= y1 && ok; k++) { int e = p[k]; int np = k - lx + 1; if (np < Lw[e]) ok = false; }
                if (ok && M) for (int k = a; k <= b && ok; k++) for (int q = y0; q <= y1; q++) if (hasEdge(p[k], p[q])) { ok = false; break; }
            } else {
                for (int k = a; k <= b && ok; k++) { int e = p[k]; int np = k - ly + 1; if (np < Lw[e]) ok = false; }
                for (int k = y0; k <= y1 && ok; k++) { int e = p[k]; int np = k + lx + 1; if (np > Rw[e]) ok = false; }
                if (ok && M) for (int k = a; k <= b && ok; k++) for (int q = y0; q <= y1; q++) if (hasEdge(p[q], p[k])) { ok = false; break; }
            }
            if (!ok) continue;
            double dG, dE;
            if (fwd) {
                int pa = at(a - 1), xa = p[a], xb = p[b], ya = p[y0], yb = p[y1], nb = at(y1 + 1);
                dG = -S2(pa, xa) - S2(xb, ya) - S2(yb, nb) + S2(pa, ya) + S2(yb, xa) + S2(xb, nb);
                dE = -R2(pa, xa) - R2(xb, ya) - R2(yb, nb) + R2(pa, ya) + R2(yb, xa) + R2(xb, nb);
            } else {
                int pa = at(y0 - 1), ya = p[y0], yb = p[y1], xa = p[a], xb = p[b], nb = at(b + 1);
                dG = -S2(pa, ya) - S2(yb, xa) - S2(xb, nb) + S2(pa, xa) + S2(xb, ya) + S2(yb, nb);
                dE = -R2(pa, ya) - R2(yb, xa) - R2(xb, nb) + R2(pa, xa) + R2(xb, ya) + R2(yb, nb);
            }
            double nf = log(Qsum + G + dG) - (double)ncost / Bud - 0.002 * (E + dE);
            double df = nf - cur;
            if (df >= 0 || urnd() < exp(df / T)) {
                // apply rotation
                int s0 = fwd ? a : y0, s1 = fwd ? y1 : b;
                if (fwd) rotate(p.begin() + a, p.begin() + b + 1, p.begin() + y1 + 1);
                else rotate(p.begin() + y0, p.begin() + a, p.begin() + b + 1);
                rebuild(s0, s1);
                cost = ncost; G += dG; E += dE; cur = nf;
                if (cur > best) { best = cur; bestp = p; }
            }
        } else {
            // swap positions a < c
            int a = xrnd() % n; int dd = 1 + (int)(xrnd() % D); int c = a + dd; if (c >= n) continue;
            int x = p[a], y = p[c];
            if (c + 1 > Rw[x] || c + 1 < Lw[x] || a + 1 < Lw[y] || a + 1 > Rw[y]) continue;
            bool ok = true;
            if (M) { for (int k = a + 1; k <= c && ok; k++) if (hasEdge(x, p[k])) ok = false; for (int k = a; k < c && ok; k++) if (hasEdge(p[k], y)) ok = false; }
            if (!ok) continue;
            ll OY = PO[c] - PO[a + 1], PY = PP[c] - PP[a + 1];
            ll dc = (Ov[y] * Pi[x] - Ov[x] * Pi[y]) + (Ov[y] * PY - OY * Pi[y]) + (OY * Pi[x] - Ov[x] * PY);
            ll ncost = cost + dc; if (ncost > Bud) continue;
            double dG, dE;
            int pa = at(a - 1), nb = at(c + 1);
            if (dd == 1) {
                dG = -S2(pa, x) - S2(x, y) - S2(y, nb) + S2(pa, y) + S2(y, x) + S2(x, nb);
                dE = -R2(pa, x) - R2(x, y) - R2(y, nb) + R2(pa, y) + R2(y, x) + R2(x, nb);
            } else {
                int a1 = p[a + 1], c1 = p[c - 1];
                dG = -S2(pa, x) - S2(x, a1) - S2(c1, y) - S2(y, nb) + S2(pa, y) + S2(y, a1) + S2(c1, x) + S2(x, nb);
                dE = -R2(pa, x) - R2(x, a1) - R2(c1, y) - R2(y, nb) + R2(pa, y) + R2(y, a1) + R2(c1, x) + R2(x, nb);
            }
            double nf = log(Qsum + G + dG) - (double)ncost / Bud - 0.002 * (E + dE);
            double df = nf - cur;
            if (df >= 0 || urnd() < exp(df / T)) {
                swap(p[a], p[c]); rebuild(a, c);
                cost = ncost; G += dG; E += dE; cur = nf;
                if (cur > best) { best = cur; bestp = p; }
            }
        }
    }
    fprintf(stderr, "SA iters %lld best %.6f\n", it, best);
    return bestp;
}

int main() {
    T0 = chrono::steady_clock::now();
    if (const char* e = getenv("ROUTE_CLOCK")) CLK = atof(e);
    double TL = 4.75;
    if (const char* e = getenv("ROUTE_TL")) TL = atof(e);
    // read all stdin
    { size_t cap = 1 << 20; buf = (char*)malloc(cap); size_t r; while ((r = fread(buf + bufn, 1, cap - bufn, stdin)) > 0) { bufn += r; if (bufn == cap) { cap *= 2; buf = (char*)realloc(buf, cap); } } }
    n = (int)readInt(); L0 = readInt(); Bud = readInt();
    Qv.resize(n); Ov.resize(n); Pi.resize(n); Po.resize(n);
    for (int i = 0; i < n; i++) { Qv[i] = readDbl(); Ov[i] = readInt(); Pi[i] = readInt(); Po[i] = readInt(); }
    Sm.resize((size_t)n * n); Rm.resize((size_t)n * n);
    for (size_t i = 0; i < (size_t)n * n; i++) Sm[i] = (float)readDbl();
    for (size_t i = 0; i < (size_t)n * n; i++) Rm[i] = (float)readDbl();
    M = (int)readInt();
    succ.assign(n, {}); pred.assign(n, {});
    WD = (n + 63) / 64;
    adjb.assign((size_t)n * WD, 0); predmask.assign((size_t)n * WD, 0);
    for (int i = 0; i < M; i++) { int u = (int)readInt() - 1, v = (int)readInt() - 1; if (hasEdge(u, v)) continue; succ[u].push_back(v); pred[v].push_back(u); adjb[(size_t)u * WD + (v >> 6)] |= 1ULL << (v & 63); predmask[(size_t)v * WD + (u >> 6)] |= 1ULL << (u & 63); }
    Lw.resize(n); Rw.resize(n);
    for (int i = 0; i < n; i++) { Lw[i] = (int)readInt(); Rw[i] = (int)readInt(); }
    Qsum = 0; for (double q : Qv) Qsum += q;
    if (n == 1) { puts("1"); return 0; }
    // topo order & window propagation
    {
        vector<int> indeg(n, 0), topo; for (int u = 0; u < n; u++) for (int v : succ[u]) indeg[v]++;
        for (int u = 0; u < n; u++) if (!indeg[u]) topo.push_back(u);
        for (size_t i = 0; i < topo.size(); i++) for (int v : succ[topo[i]]) if (--indeg[v] == 0) topo.push_back(v);
        // ancestor / descendant counts via bitsets
        vector<vector<ull>> anc(n, vector<ull>(WD, 0)), des(n, vector<ull>(WD, 0));
        for (int u : topo) for (int v : succ[u]) { for (int w = 0; w < WD; w++) anc[v][w] |= anc[u][w]; anc[v][u >> 6] |= 1ULL << (u & 63); }
        for (int i = n - 1; i >= 0; i--) { int u = topo[i]; for (int v : succ[u]) { for (int w = 0; w < WD; w++) des[u][w] |= des[v][w]; des[u][v >> 6] |= 1ULL << (v & 63); } }
        for (int u = 0; u < n; u++) { int ca = 0, cd = 0; for (int w = 0; w < WD; w++) { ca += __builtin_popcountll(anc[u][w]); cd += __builtin_popcountll(des[u][w]); } Lw[u] = imax(Lw[u], ca + 1); Rw[u] = imin(Rw[u], n - cd); }
        for (int it = 0; it < 3; it++) {
            for (int u : topo) for (int v : succ[u]) Lw[v] = imax(Lw[v], Lw[u] + 1);
            for (int i = n - 1; i >= 0; i--) { int u = topo[i]; for (int v : succ[u]) Rw[u] = imin(Rw[u], Rw[v] - 1); }
        }
    }
    // smith order
    sorder.resize(n); iota(sorder.begin(), sorder.end(), 0);
    stable_sort(sorder.begin(), sorder.end(), [](int a, int b) { return (__int128)Ov[a] * Pi[b] < (__int128)Ov[b] * Pi[a]; });
    srank.resize(n); for (int k = 0; k < n; k++) srank[sorder[k]] = k;
    { vector<int> p = sorder; fullScore(p, &minC); }
    byR.resize(n); iota(byR.begin(), byR.end(), 0); stable_sort(byR.begin(), byR.end(), [](int a, int b) { return Rw[a] < Rw[b]; });
    Zs.resize(n); Zl.resize(n); { mt19937_64 g(12345); for (int i = 0; i < n; i++) { Zs[i] = g(); Zl[i] = g(); } }

    int W = 3000, K = 24, H = 64;
    if (const char* e = getenv("B_W")) W = atoi(e);
    if (const char* e = getenv("B_K")) K = atoi(e);
    double saFrac = 0.4; if (const char* e = getenv("B_SA")) saFrac = atof(e);
    // estimate Qg via quick narrow beam
    double Qg = Qsum + 90.0 * (n - 1);
    gKappa = Qg / (double)Bud; gRho = 0.002 * Qg;
    double sc0; vector<int> p0 = runBeam(50, K, H, TL, &sc0);
    if (!p0.empty()) { double G = 0; for (int k = 0; k + 1 < n; k++) G += S_(p0[k], p0[k + 1]); Qg = Qsum + G; gKappa = Qg / (double)Bud; gRho = 0.002 * Qg; }
    double tb = elapsed();
    double sc1; vector<int> p1 = runBeam(W, K, H, TL, &sc1);
    double tb2 = elapsed();
    fprintf(stderr, "beam W=%d time %.3f score %.6f (narrow %.6f)\n", W, tb2 - tb, sc1, sc0);
    vector<int> best = p1.empty() ? p0 : p1;
    if (best.empty()) { // fallback: EDF-ish
        best = sorder;
    }
    double T0s = 3e-4, T1s = 3e-6;
    if (const char* e = getenv("B_T0")) T0s = atof(e);
    if (const char* e = getenv("B_T1")) T1s = atof(e);
    bool v; fullScore(best, nullptr, &v);
    if (v) best = runSA(best, TL - 0.05, T0s, T1s);
    for (int k = 0; k < n; k++) printf("%d%c", best[k] + 1, k + 1 < n ? ' ' : '\n');
    double f = fullScore(best, nullptr, &v);
    fprintf(stderr, "final %.6f valid %d time %.3f\n", f, (int)v, elapsed());
}
