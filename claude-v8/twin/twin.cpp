// twin.cpp: lean single-permutation local search for CF 2291A.
// Objective (max): F = log(Q+G) - C/B - 0.002E. SA in linearised S-units:
//   dS = dG - mu*dE - cm*kap*dC,  mu = 0.002(Q+G), kap = (Q+G)/B, cm = cost multiplier (annealed to 1).
// Primitive: X=[a,b) M=[b,c) Y=[c,d) -> Y M X, exact O(1) cost delta (twin-exchange lemma).
// Hard: windows, precedence, budget. Anti-stranding band on |pos - ref rank| for moved short segments.
#include <bits/stdc++.h>
#include <random>
#include <map>
#include <fstream>
#include <unordered_map>
#include <iostream>
#include <iterator>
using namespace std;
typedef long long ll;

static int n, M;
static ll L0, Bud;
static vector<ll> O, P, Pout;
static double Qs;
static vector<float> SR;  // interleaved S,R
static vector<vector<int>> succ, pred;
static vector<int> lw, rw, rk, ref_;
static vector<int> ord_, pos_;
static vector<ll> PO, PP;
static double G, E;
static ll C;
static bool hard = false;

static uint64_t rs = 88172645463325252ull;
static inline uint64_t rnd() { rs ^= rs << 7; rs ^= rs >> 9; return rs; }
static inline int rint(int k) { return (int)(((rnd() >> 32) * (uint64_t)k) >> 32); }
static inline double rdbl() { return (rnd() >> 11) * (1.0 / 9007199254740992.0); }

static inline const float* sr(int a, int b) { return &SR[2 * ((size_t)a * n + b)]; }

static double Fof(double g, ll c, double e) { return log(Qs + g) - (double)c / Bud - 0.002 * e; }

static void rebuild() {
    PO.assign(n + 1, 0); PP.assign(n + 1, 0);
    G = E = 0; C = 0; ll ctx = L0;
    for (int k = 0; k < n; k++) {
        int a = ord_[k]; pos_[a] = k;
        PO[k + 1] = PO[k] + O[a]; PP[k + 1] = PP[k] + P[a];
        C += P[a] * ctx + Pout[a] * O[a]; ctx += O[a];
        if (k + 1 < n) { const float* q = sr(a, ord_[k + 1]); G += q[0]; E += q[1]; }
    }
}

struct Dl { double dG, dE; ll dC; };
static inline Dl delta(int a, int b, int c, int d) {
    ll OX = PO[b] - PO[a], PX = PP[b] - PP[a];
    ll OM = PO[c] - PO[b], PM = PP[c] - PP[b];
    ll OY = PO[d] - PO[c], PY = PP[d] - PP[c];
    Dl r;
    r.dC = OM * (PX - PY) - PM * (OX - OY) + OY * PX - OX * PY;
    int p = a > 0 ? ord_[a - 1] : -1, s = d < n ? ord_[d] : -1;
    int x0 = ord_[a], x1 = ord_[b - 1], y0 = ord_[c], y1 = ord_[d - 1];
    double g = 0, e = 0;
    const float* q;
    if (p >= 0) { q = sr(p, y0); g += q[0]; e += q[1]; q = sr(p, x0); g -= q[0]; e -= q[1]; }
    if (s >= 0) { q = sr(x1, s); g += q[0]; e += q[1]; q = sr(y1, s); g -= q[0]; e -= q[1]; }
    if (b == c) { q = sr(y1, x0); g += q[0]; e += q[1]; q = sr(x1, y0); g -= q[0]; e -= q[1]; }
    else {
        int m0 = ord_[b], m1 = ord_[c - 1];
        q = sr(y1, m0); g += q[0]; e += q[1]; q = sr(m1, x0); g += q[0]; e += q[1];
        q = sr(x1, m0); g -= q[0]; e -= q[1]; q = sr(m1, y0); g -= q[0]; e -= q[1];
    }
    r.dG = g; r.dE = e;
    return r;
}

static bool feasible(int a, int b, int c, int d) {
    int lx = b - a, lm = c - b, ly = d - c;
    for (int i = c; i < d; i++) { int np = a + (i - c); int v = ord_[i]; if (np < lw[v] || np > rw[v]) return false; }
    for (int i = a; i < b; i++) { int np = d - lx + (i - a); int v = ord_[i]; if (np < lw[v] || np > rw[v]) return false; }
    if (lm && ly != lx) for (int i = b; i < c; i++) { int np = i + ly - lx; int v = ord_[i]; if (np < lw[v] || np > rw[v]) return false; }
    if (lx <= ly) {
        for (int i = a; i < b; i++) for (int w : succ[ord_[i]]) { int pw = pos_[w]; if (pw >= b && pw < d) return false; }
        if (lm) for (int i = c; i < d; i++) for (int w : pred[ord_[i]]) { int pw = pos_[w]; if (pw >= b && pw < c) return false; }
    } else {
        for (int i = c; i < d; i++) for (int w : pred[ord_[i]]) { int pw = pos_[w]; if (pw >= a && pw < c) return false; }
        if (lm) for (int i = a; i < b; i++) for (int w : succ[ord_[i]]) { int pw = pos_[w]; if (pw >= b && pw < c) return false; }
    }
    return true;
}

static int tmpb[1024];
static void apply(int a, int b, int c, int d) {
    int t = 0;
    for (int i = c; i < d; i++) tmpb[t++] = ord_[i];
    for (int i = b; i < c; i++) tmpb[t++] = ord_[i];
    for (int i = a; i < b; i++) tmpb[t++] = ord_[i];
    for (int i = a; i < d; i++) {
        int v = tmpb[i - a]; ord_[i] = v; pos_[v] = i;
        PO[i + 1] = PO[i] + O[v]; PP[i + 1] = PP[i] + P[v];
    }
}

// ---------- starts ----------
static vector<int> L2, R2, smith;
static bool edfFeasible(int k0, const vector<char>& placed) {
    static vector<int> rem; rem.clear();
    for (int i = 0; i < n; i++) if (!placed[i]) rem.push_back(i);
    sort(rem.begin(), rem.end(), [](int x, int y) { return L2[x] < L2[y]; });
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    size_t j = 0;
    for (int k = k0; k < n; k++) {
        while (j < rem.size() && L2[rem[j]] <= k) { pq.push({R2[rem[j]], rem[j]}); j++; }
        if (pq.empty()) return false;
        auto t = pq.top(); pq.pop();
        if (t.first < k) return false;
    }
    return true;
}
static void prepWindows() {
    vector<int> indeg(n, 0), topo;
    for (int i = 0; i < n; i++) indeg[i] = pred[i].size();
    for (int i = 0; i < n; i++) if (!indeg[i]) topo.push_back(i);
    for (size_t h = 0; h < topo.size(); h++) for (int w : succ[topo[h]]) if (--indeg[w] == 0) topo.push_back(w);
    L2 = lw; R2 = rw;
    for (int u : topo) for (int w : succ[u]) L2[w] = max(L2[w], L2[u] + 1);
    for (int h = n - 1; h >= 0; h--) { int u = topo[h]; for (int w : succ[u]) R2[u] = min(R2[u], R2[w] - 1); }
}
// mode 0: Smith + EDF repair. mode 1: greedy among next K Smith ranks by link - kap*inversion.
static vector<int> buildStart(int mode, int K, double mu, double kap) {
    vector<char> placed(n, 0);
    vector<int> npred(n), res;
    for (int i = 0; i < n; i++) npred[i] = pred[i].size();
    int prev = -1;
    vector<pair<double, int>> sc;
    for (int k = 0; k < n; k++) {
        int pick = -1;
        for (int v : smith) if (!placed[v] && !npred[v] && R2[v] <= k) { pick = v; break; }  // urgent
        if (pick < 0) {
            sc.clear();
            ll sumP = 0, sumO = 0; int seen = 0;
            for (int idx = 0; idx < n; idx++) {
                int v = smith[idx];
                if (placed[v]) continue;
                if (!npred[v] && L2[v] <= k) {
                    double s;
                    if (mode == 0) s = -(double)seen;
                    else {
                        double inv = (double)(O[v] * sumP - sumO * P[v]);
                        double link = 0;
                        if (prev >= 0) { const float* q = sr(prev, v); link = q[0] - mu * q[1]; }
                        s = link - kap * inv;
                    }
                    sc.push_back({s, v});
                    if ((int)sc.size() >= K) break;
                }
                seen++;
                sumP += P[v]; sumO += O[v];
            }
            sort(sc.begin(), sc.end(), [](const pair<double, int>& x, const pair<double, int>& y) { return x.first > y.first; });
            for (auto& pr : sc) {
                int v = pr.second;
                placed[v] = 1; bool ok = edfFeasible(k + 1, placed); placed[v] = 0;
                if (ok) { pick = v; break; }
            }
            if (pick < 0) {  // wider search
                for (int v : smith) if (!placed[v] && !npred[v] && L2[v] <= k) {
                    placed[v] = 1; bool ok = edfFeasible(k + 1, placed); placed[v] = 0;
                    if (ok) { pick = v; break; }
                }
            }
            if (pick < 0) {
                for (int v = 0; v < n; v++) if (!placed[v] && !npred[v] && L2[v] <= k && (pick < 0 || R2[v] < R2[pick])) pick = v;
            }
            if (pick < 0) for (int v = 0; v < n; v++) if (!placed[v] && !npred[v]) { pick = v; break; }
        }
        placed[pick] = 1; res.push_back(pick); prev = pick;
        for (int w : succ[pick]) npred[w]--;
    }
    return res;
}

static double envd(const char* k, double d) { const char* s = getenv(k); return s ? atof(s) : d; }
static double cpu() { return (double)clock() / CLOCKS_PER_SEC; }

int main() {
    double TL = envd("TW_SEC", 3.3);
    if (getenv("TW_SEED")) rs ^= (uint64_t)atoll(getenv("TW_SEED")) * 0x9E3779B97F4A7C15ull;
    for (int i = 0; i < 10; i++) rnd();
    double tau0 = envd("TW_T0", 20), tau1 = envd("TW_T1", 1.5);
    double band0 = envd("TW_BAND0", 30), band1 = envd("TW_BAND1", 150);
    double cm0 = envd("TW_CM0", 1.0), cm1 = envd("TW_CM1", 1.0);
    int KC = (int)envd("TW_K", 8), CW = (int)envd("TW_CW", 100);
    double pO3 = envd("TW_PO3", 0.0); double pOr = envd("TW_POR", 0.35), pTw = envd("TW_PTW", 0.35), pX = envd("TW_PX", 0.2);  // rest: random Or-opt
    int LM = (int)envd("TW_LM", 8), DR = (int)envd("TW_D", 30);
    int startMode = (int)envd("TW_START", 1), startK = (int)envd("TW_SK", 16);
    int refMode = (int)envd("TW_REF", 0);
    int twBest = (int)envd("TW_TWBEST", 1);

    // input
    string all((istreambuf_iterator<char>(cin)), istreambuf_iterator<char>());
    const char* p = all.c_str();
    auto skip = [&]() { while (*p && (*p == ' ' || *p == '\n' || *p == '\r' || *p == '\t')) p++; };
    auto rdll = [&]() { skip(); ll v = 0; while (*p >= '0' && *p <= '9') v = v * 10 + (*p++ - '0'); return v; };
    auto rdd = [&]() { skip(); double v = 0; while (*p >= '0' && *p <= '9') v = v * 10 + (*p++ - '0');
        if (*p == '.') { p++; double f = 0.1; while (*p >= '0' && *p <= '9') { v += f * (*p++ - '0'); f *= 0.1; } } return v; };
    n = rdll(); L0 = rdll(); Bud = rdll();
    O.resize(n); P.resize(n); Pout.resize(n);
    Qs = 0;
    for (int i = 0; i < n; i++) { Qs += rdd(); O[i] = rdll(); P[i] = rdll(); Pout[i] = rdll(); }
    SR.resize(2 * (size_t)n * n);
    for (size_t i = 0; i < (size_t)n * n; i++) SR[2 * i] = (float)rdd();
    for (size_t i = 0; i < (size_t)n * n; i++) SR[2 * i + 1] = (float)rdd();
    M = rdll();
    succ.assign(n, {}); pred.assign(n, {});
    for (int i = 0; i < M; i++) { int u = rdll() - 1, v = rdll() - 1; succ[u].push_back(v); pred[v].push_back(u); }
    lw.resize(n); rw.resize(n);
    for (int i = 0; i < n; i++) { lw[i] = rdll() - 1; rw[i] = rdll() - 1; }
    { string().swap(all); }
    if (n == 1) { printf("1\n"); return 0; }
    if (Qs <= 0) Qs = 1e-9;

    smith.resize(n); rk.resize(n);
    iota(smith.begin(), smith.end(), 0);
    stable_sort(smith.begin(), smith.end(), [](int x, int y) { return (__int128)O[x] * P[y] < (__int128)O[y] * P[x]; });
    for (int i = 0; i < n; i++) rk[smith[i]] = i;
    prepWindows();
    ord_.resize(n); pos_.assign(n, 0);

    double QG = Qs + 70.0 * (n - 1);
    double MUX = envd("TW_MUX", 1.0); double mu = MUX * 0.002 * QG, kap = QG / Bud;

    // diagnostics mode: evaluate an order file
    if (getenv("TW_EVAL")) {
        FILE* fi = fopen(getenv("TW_EVAL"), "r");
        for (int k = 0; k < n; k++) { int x; if (fscanf(fi, "%d", &x) != 1) return 1; ord_[k] = x - 1; }
        fclose(fi); rebuild();
        double md = 0; int mx = 0; for (int k = 0; k < n; k++) { int dd = abs(k - rk[ord_[k]]); md += dd; mx = max(mx, dd); }
        double U = Qs + 100.0 * (n - 1);
        fprintf(stderr, "EVAL score %.4f cB %.4f Gpl %.3f E %.2f mdisp %.1f maxdisp %d\n",
                100.0 * (Qs + G) / U * exp(-(double)C / Bud - 0.002 * E), (double)C / Bud, G / (n - 1), E, md / n, mx);
        return 0;
    }

    vector<int> st0 = buildStart(0, n, mu, kap);
    ord_ = st0; rebuild(); ll C0 = C; double F0 = Fof(G, C, E), G0 = G;
    vector<int> st1 = buildStart(1, startK, mu, kap);
    ord_ = st1; rebuild(); ll C1 = C; double F1 = Fof(G, C, E), G1 = G;
    if (startMode == 0 || (C1 > Bud && C0 <= Bud)) ord_ = st0;
    else ord_ = st1;
    if (getenv("TW_INIT")) {
        FILE* fi = fopen(getenv("TW_INIT"), "r");
        if (fi) { for (int k = 0; k < n; k++) { int x; if (fscanf(fi, "%d", &x) == 1) ord_[k] = x - 1; } fclose(fi); }
    }
    rebuild();
    hard = (C <= Bud);
    ref_.resize(n);
    if (refMode == 1) for (int k = 0; k < n; k++) ref_[st0[k]] = k; else ref_ = rk;

    // candidate lists (top-K successors / predecessors by S - mu R within Smith-rank window CW)
    vector<int> cs((size_t)n * KC), cp((size_t)n * KC);
    {
        vector<pair<float, int>> v;
        for (int u = 0; u < n; u++) {
            for (int dir = 0; dir < 2; dir++) {
                int cw = CW;
                for (;;) {
                    v.clear();
                    for (int w = 0; w < n; w++) if (w != u && abs(rk[w] - rk[u]) <= cw) {
                        const float* q = dir == 0 ? sr(u, w) : sr(w, u);
                        v.push_back({-(float)(q[0] - mu * q[1]), w});
                    }
                    if ((int)v.size() >= min(KC, n - 1)) break;
                    cw *= 2;
                }
                int k = min(KC, (int)v.size());
                partial_sort(v.begin(), v.begin() + k, v.end());
                for (int j = 0; j < KC; j++) (dir == 0 ? cs : cp)[(size_t)u * KC + j] = v[j % k].second;
            }
        }
    }

    // log table for Metropolis
    static float lt[65536];
    for (int i = 0; i < 65536; i++) lt[i] = (float)log((i + 0.5) / 65536.0);

    double T = tau0, band = band0, cm = cm0;
    double curF = Fof(G, C, E);
    vector<int> bestOrd = ord_;
    double bestF = hard ? curF : -1e18;
    double startF = curF;
    ll it = 0, acc = 0, prop = 0, nst[6] = {0}, nac[6] = {0};
    double t0 = cpu(), span = max(1e-3, TL - t0);
    double el = t0, fr = 0;
    int mt = 0;
    int bnd = (int)band;

    // band check on a segment [s,e) moving by shift
    auto bandOK = [&](int s, int e, int shift) -> bool {
        if (e - s > 8) return true;
        for (int i = s; i < e; i++) {
            int r = ref_[ord_[i]];
            int nd = abs(i + shift - r);
            if (nd > bnd && nd > abs(i - r)) return false;
        }
        return true;
    };
    auto moveBand = [&](int a, int b, int c, int d) -> bool {
        return bandOK(a, b, d - b) && bandOK(c, d, a - c);
    };
    // build exchange of two disjoint intervals
    auto mk = [&](int i1, int l1, int i2, int l2, int& a, int& b, int& c, int& d) -> bool {
        if (i1 > i2) { swap(i1, i2); swap(l1, l2); }
        if (i1 < 0 || i2 + l2 > n || i1 + l1 > i2) return false;
        a = i1; b = i1 + l1; c = i2; d = i2 + l2;
        return true;
    };
    double lin_kap = kap;
    auto score = [&](const Dl& dl) -> double { return dl.dG - mu * dl.dE - cm * lin_kap * (double)dl.dC; };

    int LMAX = (int)envd("TW_L", 3); int geo = (int)envd("TW_GEO", 0);
    auto rlen = [&]() -> int { if (!geo) return 1 + rint(LMAX); int l = 1; while (l < LMAX && (rnd() & 1)) l++; return l; };
    auto gen = [&](int& a, int& b, int& c, int& d) -> bool {
        double r = rdbl();
        if (r < pO3) {  // sequential or-3opt: adjacent segment swap with TWO candidate-guided new links
            mt = 4;
            int i = rint(n - 1);           // break link ord[i] -> ord[i+1]
            int pi_ = ord_[i], qi = ord_[i + 1];
            int x = cs[(size_t)pi_ * KC + rint(KC)], px = pos_[x];   // new link pi_ -> x
            int y = cp[(size_t)qi * KC + rint(KC)], py = pos_[y];    // new link y -> qi
            if (px > i + 1) {  // A [i+1..px-1] [px..py] B  -> A [px..py] [i+1..px-1] B
                if (py < px || py >= n) return false;
                a = i + 1; b = px; c = px; d = py + 1;
            } else if (px <= i) {  // [px..py] [py+1..i] qi -> [py+1..i] [px..py] qi
                if (py < px || py >= i) return false;
                a = px; b = py + 1; c = b; d = i + 1;
            } else return false;
            return a < b && b <= c && c < d && moveBand(a, b, c, d);
        }
        r = (r - pO3) / (1 - pO3);
        if (r < pOr) {  // guided Or-opt
            mt = 0;
            int x = rint(n), t = rint(4), len = rlen();
            int px = pos_[x];
            if (t < 2) {  // want u -> x, u = good predecessor
                int u = cp[(size_t)x * KC + rint(KC)], pu = pos_[u];
                if (pu == px - 1) return false;
                if (t == 0) {  // move segment starting at x to right after u
                    if (px > pu) { a = pu + 1; b = px; c = px; d = px + len; if (d > n) return false; }
                    else { if (px + len > pu) return false; a = px; b = px + len; c = b; d = pu + 1; }
                } else {  // move segment ending at u to right before x
                    if (pu < px) { a = pu - len + 1; if (a < 0) return false; b = pu + 1; c = b; d = px; }
                    else { if (pu - len + 1 <= px) return false; a = px; b = pu - len + 1; c = b; d = pu + 1; }
                }
            } else {  // want x -> w
                int w = cs[(size_t)x * KC + rint(KC)], pw = pos_[w];
                if (pw == px + 1) return false;
                if (t == 2) {  // move segment starting at w to right after x
                    if (pw > px) { a = px + 1; b = pw; c = pw; d = pw + len; if (d > n) return false; }
                    else { if (pw + len > px) return false; a = pw; b = pw + len; c = b; d = px + 1; }
                } else {  // move segment ending at x to right before w
                    if (px < pw) { a = px - len + 1; if (a < 0) return false; b = px + 1; c = b; d = pw; }
                    else { if (px - len + 1 <= pw) return false; a = pw; b = px - len + 1; c = b; d = px + 1; }
                }
            }
            return a < b && b <= c && c < d && moveBand(a, b, c, d);
        } else if (r < pOr + pTw) {  // guided twin exchange
            mt = 1;
            int x = rint(n), t = rint(4);
            int px = pos_[x];
            int u, pu;
            // generic: segment A anchored at 'pa' (start if fwd, end if !fwd) goes to slot anchored at 'ps'
            int pa, ps; bool fwd;
            if (t < 2) {
                u = cp[(size_t)x * KC + rint(KC)]; pu = pos_[u];
                if (pu == px - 1) return false;
                if (t == 0) { pa = px; ps = pu + 1; fwd = true; if (px > pu && false) {} }
                else { pa = pu; ps = px - 1; fwd = false; }
            } else {
                u = cs[(size_t)x * KC + rint(KC)]; pu = pos_[u];  // want x -> u
                if (pu == px + 1) return false;
                if (t == 2) { pa = pu; ps = px + 1; fwd = true; }
                else { pa = px; ps = pu - 1; fwd = false; }
            }
            // anchor of the fixed partner: for fwd, the fixed agent sits at ps-1 and must not be inside A; for !fwd at ps+1
            double bestv = -1e300; int ba = -1, bb = 0, bc = 0, bd = 0;
            int lmax = twBest ? 3 : 1;
            int la0 = twBest ? 1 : 1 + rint(3), lb0 = twBest ? 1 : 1 + rint(3);
            for (int la = la0; la <= (twBest ? lmax : la0); la++)
                for (int lb = lb0; lb <= (twBest ? lmax : lb0); lb++) {
                    int i1, i2, A, Bq, Cq, Dq;
                    if (fwd) {
                        i1 = pa; i2 = ps;
                        int fixedp = ps - 1;
                        if (fixedp >= i1 && fixedp < i1 + la) continue;
                    } else {
                        i1 = pa - la + 1; i2 = ps - lb + 1;
                        int fixedp = ps + 1;
                        if (fixedp >= i1 && fixedp < i1 + la) continue;
                    }
                    if (!mk(i1, la, i2, lb, A, Bq, Cq, Dq)) continue;
                    if (!moveBand(A, Bq, Cq, Dq)) continue;
                    Dl dl = delta(A, Bq, Cq, Dq);
                    if (hard && C + dl.dC > Bud) continue;
                    double v = score(dl);
                    if (v > bestv) { bestv = v; ba = A; bb = Bq; bc = Cq; bd = Dq; }
                }
            if (ba < 0) return false;
            a = ba; b = bb; c = bc; d = bd;
            return true;
        } else if (r < pOr + pTw + pX) {  // local exchange X M Y with short M
            mt = 2;
            int lx = rlen(), lm = rint(LM + 1), ly = rlen();
            int tot = lx + lm + ly;
            if (tot > n) return false;
            a = rint(n - tot + 1); b = a + lx; c = b + lm; d = c + ly;
            return moveBand(a, b, c, d);
        } else {  // random Or-opt
            mt = 3;
            int len = rlen();
            int i = rint(n - len + 1);
            int j = i + rint(2 * DR + 1) - DR;
            if (j < 0 || j >= n) return false;
            if (j >= i + len) { a = i; b = i + len; c = b; d = j + 1; }
            else if (j < i) { a = j; b = i; c = i; d = i + len; }
            else return false;
            return moveBand(a, b, c, d);
        }
    };

    ll lastRefresh = 0;
    while (true) {
        if ((it & 1023) == 0) {
            el = cpu();
            if (el > TL) break;
            fr = (el - t0) / span;
            T = tau0 * pow(tau1 / tau0, fr);
            band = band0 + (band1 - band0) * fr; bnd = (int)band;
            cm = cm0 + (cm1 - cm0) * fr;
            if (acc - lastRefresh > 2000) {  // refresh linearisation
                lastRefresh = acc;
                double qg = Qs + G; mu = MUX * 0.002 * qg; lin_kap = qg / Bud;
            }
        }
        it++;
        int a, b, c, d;
        if (!gen(a, b, c, d)) continue;
        prop++; nst[mt]++;
        Dl dl = (mt == 1 && twBest) ? delta(a, b, c, d) : delta(a, b, c, d);
        ll nC = C + dl.dC;
        double ds;
        if (hard) { if (nC > Bud) continue; ds = score(dl); }
        else {  // soft budget while infeasible
            double pen = 20.0 * (Qs + G) * ((double)max(0LL, nC - Bud) - (double)max(0LL, C - Bud)) / Bud;
            ds = score(dl) - pen;
        }
        if (ds < 0 && ds < T * lt[rnd() & 65535]) continue;
        if (!feasible(a, b, c, d)) continue;
        apply(a, b, c, d);
        G += dl.dG; E += dl.dE; C = nC; acc++; nac[mt]++;
        if (!hard && C <= Bud) hard = true;
        if (hard && ds > -1e-9) {
            curF = Fof(G, C, E);
            if (curF > bestF) { bestF = curF; bestOrd = ord_; }
        }
        if ((acc & 4095) == 0) { rebuild(); }
    }
    // final: also check current
    if (hard) { curF = Fof(G, C, E); if (curF > bestF) { bestF = curF; bestOrd = ord_; } }
    { double U = Qs + 100.0 * (n - 1); fprintf(stderr, "CUR score %.4f cB %.4f Gpl %.3f E %.2f\n", 100.0 * (Qs + G) / U * exp(-(double)C / Bud - 0.002 * E), (double)C / Bud, G / (n - 1), E); }
    if (bestF < -1e17) bestOrd = ord_;
    ord_ = bestOrd; rebuild();
    string out;
    for (int k = 0; k < n; k++) { out += to_string(ord_[k] + 1); out += (k + 1 < n ? ' ' : '\n'); }
    fputs(out.c_str(), stdout);
    double U = Qs + 100.0 * (n - 1);
    double pts = 100.0 * (Qs + G) / U * exp(-(double)C / Bud) * exp(-0.002 * E);
    double md = 0; int mx = 0; for (int k = 0; k < n; k++) { int dd = abs(k - rk[ord_[k]]); md += dd; mx = max(mx, dd); }
    fprintf(stderr, "TW score %.4f cB %.4f Gpl %.3f E %.2f mdisp %.1f maxdisp %d Mprop/s %.2f it %lld prop %lld acc %lld | start0 cB %.4f Gpl %.2f F %.5f start1 cB %.4f Gpl %.2f F %.5f | acc %lld/%lld %lld/%lld %lld/%lld %lld/%lld o3 %lld/%lld\n",
            pts, (double)C / Bud, G / (n - 1), E, md / n, mx, prop / max(1e-9, el - t0) / 1e6, it, prop, acc,
            (double)C0 / Bud, G0 / (n - 1), F0, (double)C1 / Bud, G1 / (n - 1), F1,
            nac[0], nst[0], nac[1], nst[1], nac[2], nst[2], nac[3], nst[3], nac[4], nst[4]);
    (void)startF;
}
