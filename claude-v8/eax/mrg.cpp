// Link-union merge ("tour merging") for 2291A.
// Beam/DP over prefixes (placed set, last) where transitions last->e are restricted to links
// appearing in the parents (+ optional extra candidate links / Smith-frontier jumps).
// Dominance on (set,last) is exact, so with unbounded width this is the exact optimum of the
// linearised objective over the union graph. Parent prefixes are always retained -> result >= best parent (linearised).
// Usage: mrg WIDTH parent1.out parent2.out ...   (instance on stdin)  env: MRG_F (extra W-cands), MRG_J (frontier jumps),
//        MRG_LAM (potential mix in/out), MRG_POT (0/1), MRG_GREF (G for linearisation; default best parent G)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef unsigned long long ull;
static double envd(const char* k, double d) { const char* v = getenv(k); return v ? atof(v) : d; }
static char* buf; static size_t bp = 0, bl = 0;
static inline void skip() { while (bp < bl && (buf[bp] == ' ' || buf[bp] == '\n' || buf[bp] == '\r' || buf[bp] == '\t')) bp++; }
static inline ll readInt() { skip(); bool neg = false; if (buf[bp] == '-') { neg = true; bp++; } ll v = 0; while (bp < bl && buf[bp] >= '0' && buf[bp] <= '9') v = v * 10 + (buf[bp++] - '0'); return neg ? -v : v; }
static inline double readD() {
    skip(); bool neg = false; if (buf[bp] == '-') { neg = true; bp++; }
    double v = 0; while (bp < bl && buf[bp] >= '0' && buf[bp] <= '9') v = v * 10 + (buf[bp++] - '0');
    if (bp < bl && buf[bp] == '.') { bp++; double f = 0.1; while (bp < bl && buf[bp] >= '0' && buf[bp] <= '9') { v += (buf[bp++] - '0') * f; f *= 0.1; } }
    if (bp < bl && (buf[bp] == 'e' || buf[bp] == 'E')) { bp++; ll e = readInt(); v *= pow(10.0, (double)e); }
    return neg ? -v : v;
}
static int n; static ll Lc, Bud; static double Qs;
static vector<ll> o, pin, pout; static vector<double> q;
static vector<float> S, R, W;
static vector<vector<int>> pred, succ;
static vector<int> wl, wr; // 1-based adjusted
static vector<int> rk, sm; // Smith rank (0-based), sm[rank]=agent

struct Ev { ll C; double G, E; };
static Ev evalOrd(const vector<int>& a) {
    Ev z{0, 0, 0}; ll T = Lc;
    for (int k = 0; k < n; k++) { int u = a[k]; z.C += pin[u] * T + pout[u] * o[u]; T += o[u]; if (k) { z.G += S[(size_t)a[k - 1] * n + u]; z.E += R[(size_t)a[k - 1] * n + u]; } }
    return z;
}
static double scoreOf(const Ev& z) { if (z.C > Bud) return 0; return 100.0 * (Qs + z.G) / (Qs + 100.0 * (n - 1)) * exp(-(double)z.C / Bud) * exp(-0.002 * z.E); }
static bool feasible(const vector<int>& a) {
    if ((int)a.size() != n) return false;
    vector<int> ps(n, -1); for (int k = 0; k < n; k++) { if (a[k] < 0 || a[k] >= n || ps[a[k]] >= 0) return false; ps[a[k]] = k + 1; }
    for (int u = 0; u < n; u++) { if (ps[u] < wl[u] || ps[u] > wr[u]) return false; for (int p : pred[u]) if (ps[p] >= ps[u]) return false; }
    return evalOrd(a).C <= Bud;
}

const int NW = 8; // 512 bits, indexed by Smith rank
struct St { ull bits[NW]; ull h; double v; double reg; double pen; int last; int fr; }; // fr = lowest unplaced rank
struct Cand { int par; int e; double v; double reg; ull h; double pen; };

int main(int argc, char** argv) {
    if (argc < 3) { fprintf(stderr, "usage: mrg WIDTH parents...\n"); return 1; }
    int WIDTH = atoi(argv[1]);
    { size_t cap = 1 << 24; buf = (char*)malloc(cap); size_t r; while ((r = fread(buf + bl, 1, cap - bl, stdin)) > 0) { bl += r; if (bl == cap) { cap *= 2; buf = (char*)realloc(buf, cap); } } }
    n = (int)readInt(); Lc = readInt(); Bud = readInt();
    q.resize(n); o.resize(n); pin.resize(n); pout.resize(n); Qs = 0;
    for (int i = 0; i < n; i++) { q[i] = readD(); o[i] = readInt(); pin[i] = readInt(); pout[i] = readInt(); Qs += q[i]; }
    S.resize((size_t)n * n); R.resize((size_t)n * n); W.resize((size_t)n * n);
    for (size_t i = 0; i < (size_t)n * n; i++) S[i] = (float)readD();
    for (size_t i = 0; i < (size_t)n * n; i++) R[i] = (float)readD();
    int m = (int)readInt(); pred.assign(n, {}); succ.assign(n, {});
    for (int i = 0; i < m; i++) { int u = (int)readInt() - 1, v = (int)readInt() - 1; succ[u].push_back(v); pred[v].push_back(u); }
    wl.resize(n); wr.resize(n); for (int i = 0; i < n; i++) { wl[i] = (int)readInt(); wr[i] = (int)readInt(); }
    // adjust windows by precedence
    { vector<int> deg(n), top; for (int i = 0; i < n; i++) { deg[i] = pred[i].size(); if (!deg[i]) top.push_back(i); }
      for (size_t t = 0; t < top.size(); t++) for (int v : succ[top[t]]) if (!--deg[v]) top.push_back(v);
      for (int u : top) for (int v : succ[u]) wl[v] = max(wl[v], wl[u] + 1);
      for (int t = (int)top.size() - 1; t >= 0; t--) for (int v : succ[top[t]]) wr[top[t]] = min(wr[top[t]], wr[v] - 1); }
    sm.resize(n); iota(sm.begin(), sm.end(), 0);
    sort(sm.begin(), sm.end(), [&](int a, int b) { __int128 x = (__int128)o[a] * pin[b], y = (__int128)o[b] * pin[a]; return x != y ? x < y : a < b; });
    rk.resize(n); for (int i = 0; i < n; i++) rk[sm[i]] = i;
    // parents
    vector<vector<int>> par;
    double bestSc = -1; int bestP = -1;
    for (int i = 2; i < argc; i++) {
        FILE* f = fopen(argv[i], "r"); if (!f) continue; vector<int> a; int v; while (fscanf(f, "%d", &v) == 1) a.push_back(v - 1); fclose(f);
        if (!feasible(a)) { fprintf(stderr, "parent %s infeasible, skipped\n", argv[i]); continue; }
        bool dup = false; for (auto& p : par) if (p == a) dup = true; if (dup) continue;
        Ev z = evalOrd(a); double sc = scoreOf(z);
        if (sc > bestSc) { bestSc = sc; bestP = par.size(); }
        par.push_back(a);
    }
    int K = par.size(); if (!K) return 1;
    Ev zb = evalOrd(par[bestP]);
    double Gref = envd("MRG_GREF", zb.G);
    double alpha = 1.0 / (Qs + Gref);
    for (size_t i = 0; i < (size_t)n * n; i++) W[i] = (float)(alpha * S[i] - 0.002 * R[i]);
    double invB = 1.0 / Bud;
    // Smith cost
    ll Csm = evalOrd(sm).C;
    // allowed successor lists
    int F = (int)envd("MRG_F", 0), J = (int)envd("MRG_J", 0), BAND = (int)envd("MRG_BAND", 120);
    vector<vector<int>> nx(n + 1); // nx[n] = allowed first elements
    for (auto& p : par) { for (int k = 0; k + 1 < n; k++) nx[p[k]].push_back(p[k + 1]); nx[n].push_back(p[0]); }
    if (F > 0) {
        vector<pair<float, int>> v;
        for (int a = 0; a < n; a++) { v.clear(); for (int b = 0; b < n; b++) if (b != a && abs(rk[a] - rk[b]) <= BAND) v.push_back({-W[(size_t)a * n + b], b});
            int k = min((int)v.size(), F); partial_sort(v.begin(), v.begin() + k, v.end()); for (int t = 0; t < k; t++) nx[a].push_back(v[t].second); }
    }
    for (auto& l : nx) { sort(l.begin(), l.end()); l.erase(unique(l.begin(), l.end()), l.end()); }
    // potentials
    double LAM = envd("MRG_LAM", 1.0); int POT = (int)envd("MRG_POT", 1);
    vector<double> bi(n, -1e9), bo(n, -1e9);
    for (int a = 0; a < n; a++) for (int b : nx[a]) { double w = W[(size_t)a * n + b]; bi[b] = max(bi[b], w); bo[a] = max(bo[a], w); }
    for (int a = 0; a < n; a++) { if (bi[a] < -1e8) bi[a] = 0; if (bo[a] < -1e8) bo[a] = 0; if (!POT) bi[a] = bo[a] = 0; }
    vector<double> pe(n); for (int a = 0; a < n; a++) pe[a] = LAM * bi[a] + (1 - LAM) * bo[a];
    // union predecessor lists and orphan penalties
    double ORPH = envd("MRG_ORPH", 0);
    vector<vector<int>> pv(n); for (int a = 0; a < n; a++) for (int b : nx[a]) pv[b].push_back(a);
    vector<double> openPen(n, 0);
    for (int s2 = 0; s2 < n; s2++) { double sum = 0; int c = 0; for (int a = 0; a < n; a++) if (a != s2 && abs(rk[a] - rk[s2]) <= 30) { sum += W[(size_t)a * n + s2]; c++; } openPen[s2] = ORPH * max(0.0, bi[s2] - (c ? sum / c : 0)); }
    // zobrist
    vector<ull> zob(n), zl(n + 1); { mt19937_64 g(777); for (auto& z : zob) z = g(); for (auto& z : zl) z = g(); }
    // parent prefix keys
    vector<vector<ull>> pkey(K, vector<ull>(n + 1));
    for (int p = 0; p < K; p++) { ull h = 0; for (int k = 0; k < n; k++) { h ^= zob[par[p][k]]; pkey[p][k + 1] = h ^ zl[par[p][k]]; } }
    // deadline order
    vector<int> dOrd(n); iota(dOrd.begin(), dOrd.end(), 0); sort(dOrd.begin(), dOrd.end(), [&](int a, int b) { return wr[a] < wr[b]; });
    vector<int> dStart(n + 2, n); for (int P = n + 1; P >= 0; P--) { int i = 0; (void)i; }
    { int idx = 0; for (int P = 0; P <= n + 1; P++) { while (idx < n && wr[dOrd[idx]] < P) idx++; dStart[P] = idx; } }
    // beam
    vector<St> cur, nxt; cur.reserve(WIDTH + K + 4); nxt.reserve(WIDTH + K + 4);
    St s0; memset(s0.bits, 0, sizeof s0.bits); s0.h = 0; s0.v = 0; s0.reg = 0; s0.pen = 0; s0.last = n; s0.fr = 0;
    cur.push_back(s0);
    vector<vector<pair<int, int>>> back(n + 1); // per depth: (parent index, element)
    vector<Cand> cands; vector<int> htab; vector<int> sel;
    auto placed = [&](const St& s, int a) { int r = rk[a]; return (s.bits[r >> 6] >> (r & 63)) & 1ULL; };
    long long nCand = 0, nDead = 0;
    auto t0 = chrono::steady_clock::now();
    vector<int> opts; opts.reserve(256);
    for (int k = 0; k < n; k++) {
        int P = k + 1; // position being filled (1-based)
        cands.clear();
        size_t hs = 1; while (hs < (size_t)cur.size() * 16) hs <<= 1; htab.assign(hs, -1); size_t HM = hs - 1;
        for (int si = 0; si < (int)cur.size(); si++) {
            const St& s = cur[si];
            opts.clear();
            for (int e : nx[s.last]) opts.push_back(e);
            // frontier jumps: J lowest unplaced Smith ranks
            if (J > 0) { int c = 0; for (int r = s.fr; r < n && c < J; r++) if (!((s.bits[r >> 6] >> (r & 63)) & 1ULL)) { opts.push_back(sm[r]); c++; } }
            int added = 0;
            for (int pass = 0; pass < 2; pass++) {
                if (pass == 1) { if (added) break; opts.clear(); int c = 0; for (int r = s.fr; r < n && c < 4; r++) if (!((s.bits[r >> 6] >> (r & 63)) & 1ULL)) { opts.push_back(sm[r]); c++; } }
                for (int e : opts) {
                    if (placed(s, e)) continue;
                    if (P < wl[e] || P > wr[e]) continue;
                    bool ok = true; for (int p : pred[e]) if (!placed(s, p)) { ok = false; break; } if (!ok) continue;
                    // deadline (Hall) check on remaining after placing e
                    { int cnt = 0; for (int i = dStart[P]; i < n; i++) { int u = dOrd[i]; int sl = wr[u] - P; if (sl > 70) break; if (u == e || placed(s, u)) continue; cnt++; if (cnt > sl) { ok = false; break; } } }
                    if (!ok) continue;
                    // regret increment: unplaced (excl e) with rank < rank(e)
                    int re = rk[e]; ll PINb = 0, Ob = 0;
                    for (int w = s.fr >> 6; w <= (re >> 6); w++) {
                        ull z = ~s.bits[w];
                        if (w == (re >> 6)) z &= (re & 63) ? ((1ULL << (re & 63)) - 1) : 0ULL;
                        if (w == (s.fr >> 6)) z &= ~0ULL << (s.fr & 63);
                        while (z) { int b = __builtin_ctzll(z); z &= z - 1; int u = sm[(w << 6) + b]; PINb += pin[u]; Ob += o[u]; }
                    }
                    double dreg = (double)o[e] * PINb - (double)pin[e] * Ob;
                    double nreg = s.reg + dreg;
                    if (Csm + nreg > Bud) continue;
                    double wv = s.last < n ? W[(size_t)s.last * n + e] : 0.0; double npen = s.pen;
                    if (ORPH > 0 && s.last < n) { // successors of last that lose their last union in-link become orphans
                        for (int t2 : nx[s.last]) { if (t2 == e || placed(s, t2)) continue; bool alive = false; for (int p2 : pv[t2]) if (p2 != s.last && p2 != e && !placed(s, p2)) { alive = true; break; } if (!alive && pv[t2].size()) npen += openPen[t2]; }
                    }
                    double nv = s.v + wv - pe[e];
                    ull h = s.h ^ zob[e]; ull key = h ^ zl[e];
                    double val = nv - nreg * invB;
                    size_t hp = (key * 0x9E3779B97F4A7C15ULL) >> 20 & HM;
                    while (htab[hp] >= 0) { Cand& c = cands[htab[hp]]; if (((c.h ^ zl[c.e]) == key) && c.e == e) break; hp = (hp + 1) & HM; }
                    added++; nCand++;
                    if (htab[hp] < 0) { htab[hp] = cands.size(); cands.push_back({si, e, nv, nreg, h, npen}); }
                    else { Cand& c = cands[htab[hp]]; if (val > c.v - c.reg * invB) { c.par = si; c.v = nv; c.reg = nreg; c.pen = npen; } }
                }
            }
            if (!added) nDead++;
        }
        if (cands.empty()) { fprintf(stderr, "beam died at depth %d\n", k); return 2; }
        // select
        int nc = cands.size(); sel.resize(nc); iota(sel.begin(), sel.end(), 0);
        auto valf = [&](int i) { const Cand& c = cands[i]; return c.v - c.reg * invB - c.pen + (1 - LAM) * (POT ? bo[c.e] : 0); };
        int keep = min(nc, WIDTH);
        if (keep < nc) nth_element(sel.begin(), sel.begin() + keep, sel.end(), [&](int a, int b) { return valf(a) > valf(b); });
        vector<char> chosen; // retain parent prefixes
        sel.resize(keep);
        {
            vector<int> extra;
            for (int p = 0; p < (getenv("MRG_NORET") ? 0 : K); p++) {
                ull key = pkey[p][k + 1]; int e = par[p][k];
                size_t hp = (key * 0x9E3779B97F4A7C15ULL) >> 20 & HM;
                while (htab[hp] >= 0) { Cand& c = cands[htab[hp]]; if (((c.h ^ zl[c.e]) == key) && c.e == e) break; hp = (hp + 1) & HM; }
                if (htab[hp] >= 0) extra.push_back(htab[hp]);
            }
            if (!extra.empty()) {
                unordered_set<int> in(sel.begin(), sel.end());
                for (int x : extra) if (!in.count(x)) { sel.push_back(x); in.insert(x); }
            }
        }
        nxt.clear(); back[k + 1].clear();
        for (int i : sel) {
            const Cand& c = cands[i]; const St& s = cur[c.par];
            St t; memcpy(t.bits, s.bits, sizeof t.bits); int r = rk[c.e]; t.bits[r >> 6] |= 1ULL << (r & 63);
            t.h = c.h; t.v = c.v; t.reg = c.reg; t.pen = c.pen; t.last = c.e; t.fr = s.fr;
            while (t.fr < n && ((t.bits[t.fr >> 6] >> (t.fr & 63)) & 1ULL)) t.fr++;
            nxt.push_back(t); back[k + 1].push_back({c.par, c.e});
        }
        swap(cur, nxt);
    }
    // best final
    int bi2 = -1; double bv = -1e300; vector<int> bestOrd;
    double bestScore = -1;
    // evaluate top few by exact score
    vector<int> idx(cur.size()); iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int a, int b) { return cur[a].v - cur[a].reg * invB > cur[b].v - cur[b].reg * invB; });
    for (int t = 0; t < (int)idx.size() && t < 50; t++) {
        int i = idx[t]; vector<int> ord(n); int c = i;
        for (int k = n; k >= 1; k--) { ord[k - 1] = back[k][c].second; c = back[k][c].first; }
        if (!feasible(ord)) continue;
        Ev zz = evalOrd(ord); double sc = scoreOf(zz);
        if (getenv("MRG_DBG") && t < 8) { double sw = 0; for (int k = 0; k + 1 < n; k++) sw += W[(size_t)ord[k] * n + ord[k + 1]]; double spe = 0; for (int k = 1; k < n; k++) spe += pe[ord[k]];
            fprintf(stderr, "top%d val=%.6f v=%.6f sumW-pe=%.6f reg=%.0f exactReg=%lld score=%.4f Flin=%.6f\n", t, cur[i].v - cur[i].reg * invB, cur[i].v, sw - spe - pe[ord[0]], cur[i].reg, zz.C - Csm, sc, sw - (zz.C - Csm) * invB); }
        if (sc > bestScore) { bestScore = sc; bestOrd = ord; bi2 = i; bv = cur[i].v; }
    }
    (void)bv; (void)bi2;
    double secs = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    // link stats
    set<pair<int, int>> pl; for (int k = 0; k + 1 < n; k++) pl.insert({par[bestP][k], par[bestP][k + 1]});
    int shared = 0; for (int k = 0; k + 1 < n && !bestOrd.empty(); k++) shared += pl.count({bestOrd[k], bestOrd[k + 1]});
    int ul = 0; for (int a = 0; a < n; a++) ul += nx[a].size();
    fprintf(stderr, "K=%d unionLinks=%d bestParent=%.4f merged=%.4f gain=%+.3f%% sharedWithBest=%d cand=%lld dead=%lld t=%.1fs\n",
            K, ul, bestSc, bestScore, 100 * (bestScore / bestSc - 1), shared, nCand, nDead, secs);
    if (bestOrd.empty()) bestOrd = par[bestP];
    string s; for (int k = 0; k < n; k++) { s += to_string(bestOrd[k] + 1); s += (k + 1 < n ? ' ' : '\n'); }
    fputs(s.c_str(), stdout);
}
