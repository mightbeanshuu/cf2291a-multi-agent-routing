// Clean-room iterated local search (GILS-RVND style) for 2291A.
// Objective: maximise F = ln(Q+G) - Cost/B - 0.002E.
// Moves: or-opt (seg 1..3, both directions), segment exchange (1..3 x 1..3, incl. swap),
// target-centric insertion. O(1) cost deltas via prefix sums of o and pin.
// Usage: ils [timeLimitSec] [seed] [initOrderFile]  (input on stdin, output on stdout)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef unsigned long long ull;

static double TL = 4.6;
static chrono::steady_clock::time_point T0;
static inline double elapsed() { return chrono::duration<double>(chrono::steady_clock::now() - T0).count(); }

// ---------------- parameters (env-overridable for tuning) ----------------
static int P_D = 120;         // max scan distance
static double P_T0 = 3e-3;    // start temperature (acceptance)
static double P_T1 = 1e-6;    // end temperature
static int P_KMIN = 2, P_KMAX = 4; // perturbation moves
static int P_PR = 12;         // perturbation radius (positions)
static int P_INIT = 1;        // 0 = EDF/Smith, 1 = greedy
static double P_LAM = 1.0;    // greedy regret multiplier
static int P_RESTART = 4000;
static int P_KS = 3, P_KX = 3;  // iterations without best improvement -> restart from best
static double envd(const char* k, double d) { const char* v = getenv(k); return v ? atof(v) : d; }

// ---------------- data ----------------
static int n, N1;
static ll Lc, Bud;
static vector<double> q;
static vector<ll> o, pin, pout;
static vector<float> Sm, Rm, Wm;
static vector<vector<int>> pred, succ;
static vector<int> wl, wr;
static vector<int> x, pos;
static vector<ll> PO, PP;
static double Qs, G, E, alpha, invB;
static ll C;
static mt19937_64 rng(12345);
static inline double urand() { return (rng() >> 11) * (1.0 / 9007199254740992.0); }
static inline int irand(int a, int b) { return a + (int)(rng() % (ull)(b - a + 1)); }
#define WW(u, v) Wm[(size_t)(u) * N1 + (v)]
#define SS(u, v) Sm[(size_t)(u) * N1 + (v)]
#define RR(u, v) Rm[(size_t)(u) * N1 + (v)]

// ---------------- input ----------------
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

// ---------------- state ----------------
static double Fval() { return log(Qs + G) - (double)C * invB - 0.002 * E; }
static void refreshW() {
    alpha = 1.0 / (Qs + G);
    for (int i = 0; i < N1; i++) for (int j = 0; j < N1; j++) WW(i, j) = (float)(alpha * SS(i, j) - 0.002 * RR(i, j));
}
static void recomputeAll() {
    x[0] = n; x[n + 1] = n;
    PO[0] = PP[0] = 0;
    for (int k = 1; k <= n; k++) { pos[x[k]] = k; PO[k] = PO[k - 1] + o[x[k]]; PP[k] = PP[k - 1] + pin[x[k]]; }
    C = 0; ll T = Lc; G = 0; E = 0;
    for (int k = 1; k <= n; k++) { int a = x[k]; C += pin[a] * T + pout[a] * o[a]; T += o[a]; }
    for (int k = 1; k < n; k++) { G += SS(x[k], x[k + 1]); E += RR(x[k], x[k + 1]); }
}
static bool feasibleAll() {
    for (int k = 1; k <= n; k++) { int a = x[k]; if (k < wl[a] || k > wr[a]) return false; for (int p : pred[a]) if (pos[p] >= k) return false; }
    return C <= Bud;
}

// dirty queue
static vector<int> dq; static vector<char> inq;
static inline void markDirty(int p) { if (p < 1 || p > n) return; if (!inq[p]) { inq[p] = 1; dq.push_back(p); } }

// undo log
struct UndoRec { int lo, hi, off; };
static vector<UndoRec> ulog; static vector<int> ubuf;
static vector<int> oldnext, tmpb;

static void writeRange(int lo, int hi, const int* nb, bool dirty) {
    double oS = 0, oR = 0, nS = 0, nR = 0; ll oc = 0, nc = 0;
    for (int u = lo - 1; u <= hi; u++) { oS += SS(x[u], x[u + 1]); oR += RR(x[u], x[u + 1]); if (dirty) oldnext[x[u]] = x[u + 1]; }
    for (int k = lo; k <= hi; k++) oc += pin[x[k]] * PO[k - 1];
    for (int k = lo; k <= hi; k++) { int a = nb[k - lo]; x[k] = a; pos[a] = k; PO[k] = PO[k - 1] + o[a]; PP[k] = PP[k - 1] + pin[a]; }
    for (int u = lo - 1; u <= hi; u++) { nS += SS(x[u], x[u + 1]); nR += RR(x[u], x[u + 1]); }
    for (int k = lo; k <= hi; k++) nc += pin[x[k]] * PO[k - 1];
    G += nS - oS; E += nR - oR; C += nc - oc;
    if (dirty) for (int u = lo - 1; u <= hi; u++) if (oldnext[x[u]] != x[u + 1]) { markDirty(u); markDirty(u + 1); }
}
static void applyRange(int lo, int hi, const int* nb) {
    ulog.push_back({lo, hi, (int)ubuf.size()});
    for (int k = lo; k <= hi; k++) ubuf.push_back(x[k]);
    writeRange(lo, hi, nb, true);
}
static void undoAll() {
    while (!ulog.empty()) { UndoRec r = ulog.back(); ulog.pop_back(); writeRange(r.lo, r.hi, &ubuf[r.off], false); ubuf.resize(r.off); }
}
static void clearLog() { ulog.clear(); ubuf.clear(); }

// move: type 0 or-right (a,b,c): X=[a..b] after c ; type 1 or-left (a,b,c): X before c ; type 2 exchange X=[a..b] Z=[c..d]
struct Move { int t, a, b, c, d; double g; };
static void applyMove(const Move& m) {
    int k = 0;
    if (m.t == 0) { for (int i = m.b + 1; i <= m.c; i++) tmpb[k++] = x[i]; for (int i = m.a; i <= m.b; i++) tmpb[k++] = x[i]; applyRange(m.a, m.c, tmpb.data()); }
    else if (m.t == 1) { for (int i = m.a; i <= m.b; i++) tmpb[k++] = x[i]; for (int i = m.c; i < m.a; i++) tmpb[k++] = x[i]; applyRange(m.c, m.b, tmpb.data()); }
    else { for (int i = m.c; i <= m.d; i++) tmpb[k++] = x[i]; for (int i = m.b + 1; i < m.c; i++) tmpb[k++] = x[i]; for (int i = m.a; i <= m.b; i++) tmpb[k++] = x[i]; applyRange(m.a, m.d, tmpb.data()); }
}

static Move best;
static inline void consider(int t, int a, int b, int c, int d, double g, ll dC) {
    if (g > best.g && C + dC <= Bud) best = {t, a, b, c, d, g};
}

// or-opt X=[a..b] to the right (after c)
static void scanOrRight(int a, int b) {
    int k = b - a + 1; int capS = INT_MAX;
    for (int i = 0; i < k; i++) capS = min(capS, wr[x[a + i]] - i);
    int cmax = min(n, min(capS + k - 1, b + P_D));
    ll PX = PP[b] - PP[a - 1], OX = PO[b] - PO[a - 1];
    int xa1 = x[a - 1], xa = x[a], xb = x[b], xb1 = x[b + 1];
    double K0 = (double)WW(xa1, xb1) - WW(xa1, xa) - WW(xb, xb1);
    int minSL = INT_MAX;
    for (int c = b + 1; c <= cmax; c++) {
        int m = x[c]; minSL = min(minSL, c - wl[m]); if (minSL < k) break;
        bool bad = false; for (int p : pred[m]) { int pp = pos[p]; if (pp >= a && pp <= b) { bad = true; break; } } if (bad) break;
        double dL = K0 + WW(m, xa) + WW(xb, x[c + 1]) - WW(m, x[c + 1]);
        ll dC = PX * (PO[c] - PO[b]) - (PP[c] - PP[b]) * OX;
        double g = dL - dC * invB;
        if (g > best.g) consider(0, a, b, c, 0, g, dC);
    }
}
// or-opt X=[a..b] to the left (before c)
static void scanOrLeft(int a, int b) {
    int k = b - a + 1; int flo = INT_MIN;
    for (int i = 0; i < k; i++) flo = max(flo, wl[x[a + i]] - i);
    int cmin = max(1, max(flo, a - P_D));
    ll PX = PP[b] - PP[a - 1], OX = PO[b] - PO[a - 1];
    int xa1 = x[a - 1], xa = x[a], xb = x[b], xb1 = x[b + 1];
    double K0 = (double)WW(xa1, xb1) - WW(xa1, xa) - WW(xb, xb1);
    int minSR = INT_MAX;
    for (int c = a - 1; c >= cmin; c--) {
        int m = x[c]; minSR = min(minSR, wr[m] - c); if (minSR < k) break;
        bool bad = false; for (int s : succ[m]) { int pp = pos[s]; if (pp >= a && pp <= b) { bad = true; break; } } if (bad) break;
        double dL = K0 + WW(x[c - 1], xa) + WW(xb, m) - WW(x[c - 1], m);
        ll dC = (PP[a - 1] - PP[c - 1]) * OX - PX * (PO[a - 1] - PO[c - 1]);
        double g = dL - dC * invB;
        if (g > best.g) consider(1, a, b, c, 0, g, dC);
    }
}
// exchange X=[a..b] with Z=[c..d] to the right, M=[b+1..c-1] nonempty
static void scanExchRight(int a, int b) {
    int kx = b - a + 1; int capS = INT_MAX;
    for (int i = 0; i < kx; i++) capS = min(capS, wr[x[a + i]] - i);
    int dmax = min(n, min(capS + kx - 1, b + P_D));
    ll PX = PP[b] - PP[a - 1], OX = PO[b] - PO[a - 1];
    int xa1 = x[a - 1], xa = x[a], xb = x[b], xb1 = x[b + 1];
    double K0 = -(double)WW(xa1, xa) - WW(xb, xb1);
    int minSL = INT_MAX, minSR = INT_MAX;
    for (int c = b + 2; c <= dmax; c++) {
        int m = x[c - 1];
        minSL = min(minSL, (c - 1) - wl[m]); minSR = min(minSR, wr[m] - (c - 1));
        bool bad = false; for (int p : pred[m]) { int pp = pos[p]; if (pp >= a && pp <= b) { bad = true; break; } } if (bad) break;
        ll PM = PP[c - 1] - PP[b], OM = PO[c - 1] - PO[b];
        double K1 = K0 + WW(x[c - 1], xa);
        for (int kz = 1; kz <= P_KX; kz++) {
            int d = c + kz - 1; if (d > dmax) break;
            int z = x[d];
            if (a + kz - 1 < wl[z]) break;
            bool bz = false; for (int p : pred[z]) { int pp = pos[p]; if (pp >= a && pp < c) { bz = true; break; } } if (bz) break;
            int sh = kz - kx;
            if (sh > 0 && minSR < sh) continue;
            if (sh < 0 && minSL < -sh) continue;
            double dL = K1 + WW(xa1, x[c]) + WW(z, xb1) + WW(xb, x[d + 1]) - WW(x[c - 1], x[c]) - WW(z, x[d + 1]);
            ll PZ = PP[d] - PP[c - 1], OZ = PO[d] - PO[c - 1];
            ll dC = (PX * OM - PM * OX) + (PM * OZ - PZ * OM) + (PX * OZ - PZ * OX);
            double g = dL - dC * invB;
            if (g > best.g) consider(2, a, b, c, d, g, dC);
        }
    }
}
// target-centric: insert some segment between positions p and p+1
static void scanTarget(int p) {
    // from left: X=[a..b], b<=p-1, after c=p
    {
        int minSL = INT_MAX; int xp = x[p], xp1 = x[p + 1];
        double base = -(double)WW(xp, xp1);
        for (int b = p - 1; b >= 1 && p - b <= P_D; b--) {
            int m = x[b + 1]; minSL = min(minSL, (b + 1) - wl[m]); if (minSL < 1) break;
            for (int k = 1; k <= P_KS; k++) {
                int a = b - k + 1; if (a < 1) break; if (minSL < k) break;
                bool ok = true;
                for (int i = 0; i < k && ok; i++) { int e = x[a + i]; if (p - k + 1 + i > wr[e]) ok = false; else for (int s : succ[e]) { int pp = pos[s]; if (pp > b && pp <= p) { ok = false; break; } } }
                if (!ok) continue;
                int xa1 = x[a - 1], xa = x[a], xb = x[b], xb1 = x[b + 1];
                double dL = base + WW(xa1, xb1) + WW(xp, xa) + WW(xb, xp1) - WW(xa1, xa) - WW(xb, xb1);
                ll PX = PP[b] - PP[a - 1], OX = PO[b] - PO[a - 1];
                ll dC = PX * (PO[p] - PO[b]) - (PP[p] - PP[b]) * OX;
                double g = dL - dC * invB;
                if (g > best.g) consider(0, a, b, p, 0, g, dC);
            }
        }
    }
    // from right: X=[a..b], a>=p+2, before c=p+1
    {
        int minSR = INT_MAX; int xp = x[p], xp1 = x[p + 1];
        double base = -(double)WW(xp, xp1);
        for (int a = p + 2; a <= n && a - p <= P_D; a++) {
            int m = x[a - 1]; minSR = min(minSR, wr[m] - (a - 1)); if (minSR < 1) break;
            for (int k = 1; k <= P_KS; k++) {
                int b = a + k - 1; if (b > n) break; if (minSR < k) break;
                bool ok = true;
                for (int i = 0; i < k && ok; i++) { int e = x[a + i]; if (p + 1 + i < wl[e]) ok = false; else for (int pr : pred[e]) { int pp = pos[pr]; if (pp > p && pp < a) { ok = false; break; } } }
                if (!ok) continue;
                int xa1 = x[a - 1], xa = x[a], xb = x[b], xb1 = x[b + 1];
                double dL = base + WW(xp, xa) + WW(xb, xp1) + WW(xa1, xb1) - WW(xa1, xa) - WW(xb, xb1);
                ll PX = PP[b] - PP[a - 1], OX = PO[b] - PO[a - 1];
                ll dC = (PP[a - 1] - PP[p]) * OX - PX * (PO[a - 1] - PO[p]);
                double g = dL - dC * invB;
                if (g > best.g) consider(1, a, b, p + 1, 0, g, dC);
            }
        }
    }
}


// ---------------- or-3opt (block swap X=[i+1..j], Y=[j+1..k] -> Y X) driven by candidate links ----------------
static int P_O3 = 1, P_K = 8, P_RB = 150, P_D3 = 150;
static vector<int> candS, candP; // n*P_K
static vector<int> fbd; // forbidden-split difference buffer
static void buildCands() {
    vector<int> sm(n); iota(sm.begin(), sm.end(), 0);
    sort(sm.begin(), sm.end(), [&](int a, int b) { return (double)o[a] * pin[b] < (double)o[b] * pin[a]; });
    vector<int> rk(n); for (int i = 0; i < n; i++) rk[sm[i]] = i;
    candS.assign((size_t)n * P_K, -1); candP.assign((size_t)n * P_K, -1);
    vector<pair<float, int>> v;
    for (int a = 0; a < n; a++) {
        v.clear(); for (int b = 0; b < n; b++) if (b != a && abs(rk[a] - rk[b]) <= P_RB) v.push_back({-WW(a, b), b});
        int k = min((int)v.size(), P_K); partial_sort(v.begin(), v.begin() + k, v.end());
        for (int t = 0; t < k; t++) candS[(size_t)a * P_K + t] = v[t].second;
        v.clear(); for (int b = 0; b < n; b++) if (b != a && abs(rk[a] - rk[b]) <= P_RB) v.push_back({-WW(b, a), b});
        k = min((int)v.size(), P_K); partial_sort(v.begin(), v.begin() + k, v.end());
        for (int t = 0; t < k; t++) candP[(size_t)a * P_K + t] = v[t].second;
    }
    fbd.assign(n + 3, 0);
}
static inline void evalBS(int i, int j, int k) {
    ll PX = PP[j] - PP[i], OX = PO[j] - PO[i], PY = PP[k] - PP[j], OY = PO[k] - PO[j];
    double dL = (double)WW(x[i], x[j + 1]) + WW(x[k], x[i + 1]) + WW(x[j], x[k + 1]) - WW(x[i], x[i + 1]) - WW(x[j], x[j + 1]) - WW(x[k], x[k + 1]);
    ll dC = PX * OY - PY * OX;
    double g = dL - dC * invB;
    if (g > best.g) consider(0, i + 1, j, k, 0, g, dC);
}
// type A: cuts i,j fixed (new link x_i -> x_{j+1}), enumerate k>j
static void bsA(int i, int j) {
    int lx = j - i; int minSRX = INT_MAX;
    for (int t = i + 1; t <= j; t++) minSRX = min(minSRX, wr[x[t]] - t);
    int minSLY = INT_MAX;
    for (int k = j + 1; k <= n && k - i <= P_D3; k++) {
        if (minSRX < k - j) break;
        int y = x[k]; minSLY = min(minSLY, k - wl[y]); if (minSLY < lx) break;
        bool bad = false; for (int p : pred[y]) { int pp = pos[p]; if (pp > i && pp <= j) { bad = true; break; } } if (bad) break;
        evalBS(i, j, k);
    }
}
// type C: cuts j,k fixed (new link x_j -> x_{k+1}), enumerate i<j
static void bsC(int j, int k) {
    int ly = k - j; int minSLY = INT_MAX;
    for (int t = j + 1; t <= k; t++) minSLY = min(minSLY, t - wl[x[t]]);
    int minSRX = INT_MAX;
    for (int i = j - 1; i >= 0 && k - i <= P_D3; i--) {
        if (minSLY < j - i) break;
        int xe = x[i + 1]; minSRX = min(minSRX, wr[xe] - (i + 1)); if (minSRX < ly) break;
        bool bad = false; for (int s : succ[xe]) { int pp = pos[s]; if (pp > j && pp <= k) { bad = true; break; } } if (bad) break;
        evalBS(i, j, k);
    }
}
// type B: cuts i,k fixed (new link x_k -> x_{i+1}), enumerate j in (i, k)
static int sufSL[1024];
static void bsB(int i, int k) {
    if (k - i < 2) return;
    // suffix min of (t - wl) over [j+1..k]
    int len = k - i; if (len > 1000) return;
    sufSL[len] = INT_MAX;
    for (int t = k; t > i; t--) sufSL[t - i - 1] = min(sufSL[t - i], t - wl[x[t]]);
    // forbidden splits: edge s->t within (i,k], s<=j<t
    for (int t = i + 1; t <= k + 1; t++) fbd[t - i] = 0;
    for (int t = i + 2; t <= k; t++) for (int p : pred[x[t]]) { int pp = pos[p]; if (pp > i && pp < t) { fbd[pp - i]++; fbd[t - i]--; } }
    int run = 0, minSRX = INT_MAX;
    for (int j = i + 1; j < k; j++) {
        run += fbd[j - i];
        minSRX = min(minSRX, wr[x[j]] - j);
        if (minSRX < k - j) continue;
        if (sufSL[j - i] < j - i) continue;
        if (run > 0) continue;
        evalBS(i, j, k);
    }
}
static void scanOr3(int p) {
    int u = x[p];
    for (int t = 0; t < P_K; t++) {
        int v = candS[(size_t)u * P_K + t]; if (v < 0) break;
        int pv = pos[v];
        if (pv >= p + 2 && pv - p <= P_D3) { bsA(p, pv - 1); bsC(p, pv - 1); }
        else if (pv < p && p - pv < P_D3) bsB(pv - 1, p);
    }
    int v = u;
    for (int t = 0; t < P_K; t++) {
        int w = candP[(size_t)v * P_K + t]; if (w < 0) break;
        int pw = pos[w];
        if (p >= pw + 2 && p - pw <= P_D3) { bsA(pw, p - 1); bsC(pw, p - 1); }
        else if (p < pw && pw - p < P_D3) bsB(p - 1, pw);
    }
}

static const double EPS = 1e-11;
static long long nEvalPos = 0, nApplied = 0;
static void processPos(int p) {
    best.g = EPS;
    for (int k = 1; k <= P_KS; k++) {
        int b = p + k - 1; if (b > n) break;
        scanOrRight(p, b); scanOrLeft(p, b); if (k <= P_KX) scanExchRight(p, b);
    }
    for (int k = 2; k <= P_KS; k++) { int a = p - k + 1; if (a < 1) break; scanOrRight(a, p); scanOrLeft(a, p); }
    scanTarget(p); if (p >= 1) scanTarget(p - 1);
    if (P_O3) scanOr3(p);
    nEvalPos++;
}
static void descend() {
    while (!dq.empty()) {
        size_t idx = rng() % dq.size(); int p = dq[idx]; dq[idx] = dq.back(); dq.pop_back(); inq[p] = 0;
        processPos(p);
        if (best.g > EPS) { applyMove(best); nApplied++; markDirty(p); }
    }
}



// ---------------- window rebuild by beam search (LNS) ----------------
struct BState { unsigned long long mask; int last, par; float val; ll Opl, Ppl; };
static vector<vector<BState>> blayers; static vector<BState> bcand;
static vector<int> htab; static vector<unsigned long long> hkey;
static long long nRB = 0, nRBimp = 0;
static double P_NOISE = 0.0;
// returns true if applied a (possibly different) arrangement
static bool rebuildWindow(int s, int w, int width) {
    if (w > 64) w = 64; if (s + w - 1 > n) w = n - s + 1; if (w < 3) return false;
    int c[64]; unsigned long long pm[64];
    for (int i = 0; i < w; i++) c[i] = x[s + i];
    for (int i = 0; i < w; i++) { pm[i] = 0; for (int p : pred[c[i]]) { int ip = pos[p] - s; if (ip >= 0 && ip < w) pm[i] |= 1ULL << ip; } }
    ll PINtot = PP[s + w - 1] - PP[s - 1];
    if ((int)blayers.size() < w + 1) blayers.resize(w + 1);
    if (htab.empty()) { htab.assign(1 << 14, -1); hkey.assign(1 << 14, 0); }
    int HM = (1 << 14) - 1;
    blayers[0].clear(); blayers[0].push_back({0ULL, -1, -1, 0.f, 0, 0});
    int incIdx = 0; // incumbent index in current layer
    int left = x[s - 1], right = x[s + w];
    for (int t = 0; t < w; t++) {
        vector<BState>& L0 = blayers[t]; bcand.clear();
        int P = s + t; int incCand = -1;
        vector<int> used; used.reserve(4096);
        for (int si = 0; si < (int)L0.size(); si++) {
            const BState& st = L0[si];
            int la = st.last < 0 ? left : c[st.last];
            for (int i = 0; i < w; i++) {
                if (st.mask >> i & 1) continue;
                int e = c[i]; if (P < wl[e] || P > wr[e]) continue;
                if ((pm[i] & st.mask) != pm[i]) continue;
                ll Prest = PINtot - st.Ppl - pin[e];
                double v = st.val + WW(la, e) - (double)o[e] * Prest * invB;
                if (t == w - 1) v += WW(e, right);
                unsigned long long nm = st.mask | (1ULL << i);
                unsigned long long key = nm * 64 + i;
                bool isInc = (si == incIdx && i == t);
                // hash dedup
                unsigned h = (unsigned)((key * 0x9E3779B97F4A7C15ULL) >> 50) & HM;
                while (htab[h] >= 0 && hkey[h] != key) h = (h + 1) & HM;
                if (htab[h] < 0) { htab[h] = (int)bcand.size(); hkey[h] = key; used.push_back(h); bcand.push_back({nm, i, si, (float)v, st.Opl + o[e], st.Ppl + pin[e]}); if (isInc) incCand = htab[h]; }
                else { BState& b = bcand[htab[h]]; if (v > b.val) { b.val = (float)v; b.par = si; } if (isInc) incCand = htab[h]; }
            }
        }
        for (int h : used) htab[h] = -1;
        // select top width (with optional noise)
        vector<BState>& L1 = blayers[t + 1]; L1.clear();
        int nc = bcand.size(); if (nc == 0) return false;
        static vector<pair<float, int>> ord; ord.clear();
        for (int i = 0; i < nc; i++) ord.push_back({-(bcand[i].val + (float)(P_NOISE * urand())), i});
        int keep = min(nc, width);
        if (keep < nc) nth_element(ord.begin(), ord.begin() + keep, ord.end());
        bool incIn = false;
        for (int i = 0; i < keep; i++) { if (ord[i].second == incCand) { incIn = true; incIdx = i; } L1.push_back(bcand[ord[i].second]); }
        if (!incIn && incCand >= 0) { incIdx = (int)L1.size(); L1.push_back(bcand[incCand]); }
        if (incCand < 0) incIdx = -1;
    }
    // best final
    vector<BState>& LF = blayers[w]; int bi = -1; float bv = -1e30f;
    for (int i = 0; i < (int)LF.size(); i++) if (LF[i].val > bv) { bv = LF[i].val; bi = i; }
    if (bi < 0) return false;
    int seq[64]; int cur = bi;
    for (int t = w; t >= 1; t--) { seq[t - 1] = c[blayers[t][cur].last]; cur = blayers[t][cur].par; }
    bool same = true; for (int i = 0; i < w; i++) if (seq[i] != c[i]) { same = false; break; }
    nRB++;
    if (same) return false;
    applyRange(s, s + w - 1, seq);
    return true;
}

// ---------------- Balas-Simonetti DP neighbourhood on positions [lo..hi] ----------------
// new order must satisfy: for block indices i<j with j>=i+k, c_i before c_j. Exact for the linearised objective.
static vector<float> bsv; static vector<int> bsp; static vector<int> bsList[32];
static long long nBS = 0, nBSimp = 0;
static double bsdp(int lo, int hi, int k) {
    int m = hi - lo + 1; if (m < 2) return 0;
    int K1 = k - 1, NM = 1 << K1, NL = k + K1;
    size_t NS = (size_t)(m + 2) * NM * NL;
    if (bsv.size() < NS) { bsv.resize(NS); bsp.resize(NS); }
    if (bsList[0].empty() || (int)bsList[0].size() + 0 == 0) {}
    static int lastK = -1;
    if (lastK != k) { for (int c = 0; c < 32; c++) bsList[c].clear(); for (int msk = 0; msk < NM; msk++) bsList[__builtin_popcount(msk)].push_back(msk); lastK = k; }
    const float NEG = -1e30f;
    // c[i] = x[lo-1+i], i=0..m ; c[m+1] = x[hi+1]
    auto C_ = [&](int i) { return x[lo - 1 + i]; };
    auto SID = [&](int j, int msk, int lo_) { return ((size_t)j * NM + msk) * NL + lo_; };
    // offset encoding: off in [-k..-1] -> off+k (0..k-1); off in [1..K1] -> k+off-1 (k..k+K1-1)
    auto enc = [&](int off) { return off < 0 ? off + k : k + off - 1; };
    auto dec = [&](int e) { return e < k ? e - k : e - k + 1; };
    // clear only states we touch: j in 1..m+1
    for (size_t i = SID(1, 0, 0); i < SID(m + 2, 0, 0); i++) bsv[i] = NEG;
    bsv[SID(1, 0, enc(-1))] = 0; bsp[SID(1, 0, enc(-1))] = -1;
    double bestVal = -1e300; size_t bestS = 0;
    for (int t = 0; t < m; t++) {
        int newPos = lo + t;
        for (int j = max(1, t + 1 - K1); j <= t + 1 && j <= m; j++) {
            int pc = t - (j - 1); if (pc < 0 || pc > K1) continue;
            for (int msk : bsList[pc]) {
                if (msk && (32 - __builtin_clz((unsigned)msk)) + j > m) continue; // bits beyond m
                // placed o-sum in block
                ll Opl = PO[lo + j - 2] - PO[lo - 1];
                for (int r = 1; r <= K1; r++) if (msk >> (r - 1) & 1) Opl += o[C_(j + r)];
                for (int le = 0; le < NL; le++) {
                    size_t sid = SID(j, msk, le); float v = bsv[sid]; if (v <= NEG) continue;
                    int last = C_(j + dec(le));
                    // option A: place c_j
                    {
                        int e = C_(j);
                        if (newPos >= wl[e] && newPos <= wr[e]) {
                            int mm = msk, jj = j + 1; while (mm & 1) { mm >>= 1; jj++; } mm >>= 1;
                            double nv = v + WW(last, e) - (double)pin[e] * Opl * invB;
                            size_t ns = SID(jj, mm, enc(j - jj));
                            if (nv > bsv[ns]) { bsv[ns] = (float)nv; bsp[ns] = (int)sid; }
                        }
                    }
                    for (int r = 1; r <= K1 && j + r <= m; r++) {
                        if (msk >> (r - 1) & 1) continue;
                        int e = C_(j + r);
                        if (newPos < wl[e] || newPos > wr[e]) continue;
                        bool ok = true;
                        for (int pr : pred[e]) { int ip = pos[pr] - lo + 1; if (ip < j) continue; if (ip == j || !(msk >> (ip - j - 1) & 1)) { ok = false; break; } }
                        if (!ok) continue;
                        double nv = v + WW(last, e) - (double)pin[e] * Opl * invB;
                        size_t ns = SID(j, msk | (1 << (r - 1)), enc(r));
                        if (nv > bsv[ns]) { bsv[ns] = (float)nv; bsp[ns] = (int)sid; }
                    }
                }
            }
        }
    }
    // terminal: j = m+1, mask 0
    int tail = x[hi + 1];
    for (int le = 0; le < NL; le++) {
        size_t sid = SID(m + 1, 0, le); float v = bsv[sid]; if (v <= NEG) continue;
        int off = dec(le); if (m + 1 + off < 1) continue;
        double nv = v + WW(C_(m + 1 + off), tail);
        if (nv > bestVal) { bestVal = nv; bestS = sid; }
    }
    if (bestVal < -1e299) return 0;
    // reconstruct
    vector<int> seq; seq.reserve(m);
    size_t s2 = bestS;
    while (bsp[s2] >= 0) {
        size_t r = s2 % NL; size_t jm = s2 / NL; int j = (int)(jm / NM);
        seq.push_back(C_(j + dec((int)r)));
        s2 = (size_t)bsp[s2];
    }
    reverse(seq.begin(), seq.end());
    if ((int)seq.size() != m) return 0;
    double F0 = Fval(); ll C0 = C;
    applyRange(lo, hi, seq.data());
    nBS++;
    double F1 = Fval();
    if (F1 > F0 + 1e-12 && C <= Bud) { nBSimp++; return F1 - F0; }
    UndoRec r = ulog.back(); ulog.pop_back(); writeRange(r.lo, r.hi, &ubuf[r.off], false); ubuf.resize(r.off);
    (void)C0; return 0;
}

// generic feasibility check of positions [lo..hi]
static bool rangeFeasible(int lo, int hi) {
    for (int k = lo; k <= hi; k++) {
        int a = x[k]; if (k < wl[a] || k > wr[a]) return false;
        for (int p : pred[a]) if (pos[p] >= k) return false;
        for (int s : succ[a]) if (pos[s] <= k) return false;
    }
    return C <= Bud;
}
static bool randomMove(int center) {
    int t = irand(0, 2);
    Move m; m.t = t;
    if (t <= 1) {
        int k = irand(1, 3); int a = center + irand(-2, 2); a = max(1, min(a, n - k + 1)); int b = a + k - 1;
        int off = irand(1, P_PR);
        if (t == 0) { int c = b + off; if (c > n) return false; m.a = a; m.b = b; m.c = c; }
        else { int c = a - off; if (c < 1) return false; m.a = a; m.b = b; m.c = c; }
    } else {
        int kx = irand(1, 3), kz = irand(1, 3); int a = center + irand(-2, 2); a = max(1, a); int b = a + kx - 1;
        int c = b + 1 + irand(1, P_PR); int d = c + kz - 1; if (d > n) return false;
        m.a = a; m.b = b; m.c = c; m.d = d;
    }
    size_t mark = ulog.size();
    applyMove(m);
    int lo = m.t == 1 ? m.c : m.a, hi = m.t == 0 ? m.c : (m.t == 1 ? m.b : m.d);
    if (!rangeFeasible(lo, hi)) {
        // undo just this move
        UndoRec r = ulog.back(); ulog.pop_back(); writeRange(r.lo, r.hi, &ubuf[r.off], false); ubuf.resize(r.off);
        (void)mark; return false;
    }
    return true;
}

// ---------------- construction ----------------
static vector<int> adjDeadline, adjRelease, topo;
static void computeAdjusted() {
    vector<int> indeg(n, 0); for (int i = 0; i < n; i++) indeg[i] = pred[i].size();
    topo.clear(); vector<int> st; for (int i = 0; i < n; i++) if (!indeg[i]) st.push_back(i);
    while (!st.empty()) { int u = st.back(); st.pop_back(); topo.push_back(u); for (int s : succ[u]) if (--indeg[s] == 0) st.push_back(s); }
    adjDeadline = wr; adjRelease = wl;
    for (int i = (int)topo.size() - 1; i >= 0; i--) { int u = topo[i]; for (int s : succ[u]) adjDeadline[u] = min(adjDeadline[u], adjDeadline[s] - 1); }
    for (int u : topo) for (int p : pred[u]) adjRelease[u] = max(adjRelease[u], adjRelease[p] + 1);
}
static bool buildEDF(vector<int>& out) {
    // EDF on adjusted deadlines, tie by Smith ratio
    vector<int> np(n); for (int i = 0; i < n; i++) np[i] = pred[i].size();
    vector<int> byRel(n); iota(byRel.begin(), byRel.end(), 0);
    sort(byRel.begin(), byRel.end(), [&](int a, int b) { return adjRelease[a] < adjRelease[b]; });
    auto key = [&](int a) { return make_pair(adjDeadline[a], (double)o[a] / max<ll>(1, pin[a])); };
    auto cmp = [&](int a, int b) { return key(a) > key(b); };
    priority_queue<int, vector<int>, decltype(cmp)> pq(cmp);
    vector<char> rel(n, 0); size_t ri = 0; out.clear();
    vector<int> waiting; // released but preds pending handled by np count
    vector<char> released(n, 0);
    for (int k = 1; k <= n; k++) {
        while (ri < byRel.size() && adjRelease[byRel[ri]] <= k) { int a = byRel[ri++]; released[a] = 1; if (np[a] == 0) pq.push(a); }
        if (pq.empty()) return false;
        int a = pq.top(); pq.pop(); out.push_back(a);
        for (int s : succ[a]) if (--np[s] == 0 && released[s]) pq.push(s);
    }
    return true;
}
static bool buildGreedy(vector<int>& out, double lam) {
    // greedy: maximise W(prev,a) - lam*inversionRegret(a)/B among candidates keeping deadline feasibility
    vector<int> np(n); for (int i = 0; i < n; i++) np[i] = pred[i].size();
    vector<char> placed(n, 0);
    vector<int> cntD(n + 2, 0); for (int i = 0; i < n; i++) cntD[min(n, max(1, adjDeadline[i]))]++;
    vector<int> sm(n); iota(sm.begin(), sm.end(), 0);
    vector<double> ratio(n); for (int i = 0; i < n; i++) ratio[i] = (double)o[i] / max<ll>(1, pin[i]);
    sort(sm.begin(), sm.end(), [&](int a, int b) { return ratio[a] < ratio[b]; });
    vector<int> rk(n); for (int i = 0; i < n; i++) rk[sm[i]] = i;
    out.clear(); int prev = n;
    for (int k = 1; k <= n; k++) {
        // tight point
        int tstar = n; int cum = 0;
        for (int t = 1; t <= n; t++) { cum += cntD[t]; if (t >= k && cum > t - k) { tstar = t; break; } }
        int bestA = -1; double bestV = -1e300;
        // candidates: unplaced in Smith order scanning, compute regret incrementally
        // regret(a) = sum over unplaced b with ratio_b<ratio_a of (pin_b*o_a - pin_a*o_b)
        double sPin = 0, sO = 0; int seen = 0;
        for (int idx = 0; idx < n; idx++) {
            int a = sm[idx]; if (placed[a]) continue;
            if (np[a] == 0 && adjRelease[a] <= k && adjDeadline[a] <= tstar) {
                double reg = sPin * o[a] - (double)pin[a] * sO;
                double v = WW(prev, a) - lam * reg * invB;
                if (v > bestV) { bestV = v; bestA = a; }
            }
            sPin += pin[a]; sO += o[a]; seen++;
            if (seen > 120 && bestA >= 0) break;
        }
        if (bestA < 0) return false;
        out.push_back(bestA); placed[bestA] = 1; prev = bestA; cntD[min(n, max(1, adjDeadline[bestA]))]--;
        for (int s : succ[bestA]) np[s]--;
    }
    return true;
}

// ======================= EAX-style population search (appended to ILS core) =======================
static void loadOrder(const vector<int>& a) { for (int k = 1; k <= n; k++) x[k] = a[k - 1]; recomputeAll(); clearLog(); }
static vector<int> curOrder() { return vector<int>(x.begin() + 1, x.begin() + n + 1); }
static void fullDescent() { for (int p = 1; p <= n; p++) markDirty(p); descend(); clearLog(); }
// short ILS from current x (SA acceptance, restart to best); leaves best in x
static void runILS(double secs) {
    double tEnd = elapsed() + secs;
    double Fcur = Fval(), Fbest = Fcur; vector<int> bestX(x.begin(), x.end());
    long long it = 0, lastImp = 0; double tS = elapsed();
    while (true) {
        if ((it & 15) == 0) { if (elapsed() > tEnd) break; }
        it++;
        double t = (elapsed() - tS) / max(1e-9, secs);
        double T = P_T0 * pow(P_T1 / P_T0, min(1.0, t));
        int center = irand(1, n);
        int K = irand(P_KMIN, P_KMAX); int done = 0;
        for (int tries = 0; tries < 4 * K && done < K; tries++) if (randomMove(center)) done++;
        descend();
        double Fn = Fval();
        if (Fn > Fbest + 1e-12) { Fbest = Fn; bestX.assign(x.begin(), x.end()); lastImp = it; }
        if (Fn >= Fcur || urand() < exp((Fn - Fcur) / T)) { Fcur = Fn; clearLog(); } else undoAll();
        if (it - lastImp > P_RESTART) { x = bestX; recomputeAll(); Fcur = Fval(); lastImp = it; clearLog(); }
    }
    x = bestX; recomputeAll(); clearLog();
}
static double scoreNow() { return 100.0 * (Qs + G) / (Qs + 100.0 * (n - 1)) * exp(-(double)C * invB) * exp(-0.002 * E); }
// repair: build feasible order following key (child position) with EDF safeguard
static vector<int> dOrdG;
static bool repairOrder(const vector<int>& ch, vector<int>& out) {
    vector<int> key(n); for (int k = 0; k < n; k++) key[ch[k]] = k;
    vector<int> np(n); for (int i = 0; i < n; i++) np[i] = pred[i].size();
    vector<char> placed(n, 0); out.clear();
    // available set as ordered by key
    set<pair<int, int>> avail; vector<char> inAv(n, 0);
    vector<int> byRel(n); iota(byRel.begin(), byRel.end(), 0); sort(byRel.begin(), byRel.end(), [&](int a, int b) { return adjRelease[a] < adjRelease[b]; });
    size_t ri = 0; vector<char> released(n, 0);
    for (int P = 1; P <= n; P++) {
        while (ri < byRel.size() && adjRelease[byRel[ri]] <= P) { int a = byRel[ri++]; released[a] = 1; if (np[a] == 0) { avail.insert({key[a], a}); inAv[a] = 1; } }
        if (avail.empty()) return false;
        int pick = -1;
        // candidate: smallest key; verify Hall deadline condition for the rest
        for (auto it = avail.begin(); it != avail.end(); ++it) {
            int e = it->second; bool ok = true; int cnt = 0;
            for (int i = 0; i < n; i++) { int u = dOrdG[i]; if (placed[u] || u == e) continue; int sl = adjDeadline[u] - P; if (sl > 80) break; cnt++; if (cnt > sl) { ok = false; break; } }
            if (ok) { pick = e; break; }
            break; // only try the min-key element; else fall back to EDF
        }
        if (pick < 0) { int bd = INT_MAX; for (auto& pr : avail) if (adjDeadline[pr.second] < bd) { bd = adjDeadline[pr.second]; pick = pr.second; } }
        avail.erase({key[pick], pick}); inAv[pick] = 0; placed[pick] = 1; out.push_back(pick);
        if (adjDeadline[pick] < P) return false;
        for (int s : succ[pick]) if (--np[s] == 0 && released[s]) { avail.insert({key[s], s}); inAv[s] = 1; }
    }
    return true;
}
// child link structure -> single path via subtour merging (2-exchange on next[])
static vector<int> mergeToPath(vector<int>& nx) {
    int N = n + 1; vector<int> comp(N, -1);
    while (true) {
        int nc = 0; vector<int> sz;
        for (int a = 0; a < N; a++) if (comp[a] < 0 || true) comp[a] = -1;
        for (int a = 0; a < N; a++) if (comp[a] < 0) { int c = nc++; int s = 0; int u = a; do { comp[u] = c; s++; u = nx[u]; } while (u != a); sz.push_back(s); }
        if (nc == 1) break;
        int cs = min_element(sz.begin(), sz.end()) - sz.begin();
        double bg = -1e18; int bu = -1, bv = -1;
        for (int u = 0; u < N; u++) if (comp[u] == cs) for (int v = 0; v < N; v++) if (comp[v] != cs) {
            double g = (double)WW(u, nx[v]) + WW(v, nx[u]) - WW(u, nx[u]) - WW(v, nx[v]);
            if (g > bg) { bg = g; bu = u; bv = v; }
        }
        swap(nx[bu], nx[bv]);
    }
    vector<int> ord; int u = nx[n]; while (u != n) { ord.push_back(u); u = nx[u]; }
    return ord;
}
int main(int argc, char** argv) {
    T0 = chrono::steady_clock::now();
    if (argc > 1) TL = atof(argv[1]);
    if (argc > 2) rng.seed(strtoull(argv[2], 0, 10));
    { size_t cap = 1 << 24; buf = (char*)malloc(cap); size_t r; while ((r = fread(buf + bl, 1, cap - bl, stdin)) > 0) { bl += r; if (bl == cap) { cap *= 2; buf = (char*)realloc(buf, cap); } } }
    n = (int)readInt(); Lc = readInt(); Bud = readInt(); N1 = n + 1; invB = 1.0 / (double)Bud;
    q.resize(n); o.resize(n); pin.resize(n); pout.resize(n); Qs = 0;
    for (int i = 0; i < n; i++) { q[i] = readD(); o[i] = readInt(); pin[i] = readInt(); pout[i] = readInt(); Qs += q[i]; }
    Sm.assign((size_t)N1 * N1, 0); Rm.assign((size_t)N1 * N1, 0); Wm.assign((size_t)N1 * N1, 0);
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) SS(i, j) = (float)readD();
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) RR(i, j) = (float)readD();
    int m = (int)readInt(); pred.assign(n, {}); succ.assign(n, {});
    for (int i = 0; i < m; i++) { int u = (int)readInt() - 1, v = (int)readInt() - 1; succ[u].push_back(v); pred[v].push_back(u); }
    wl.resize(n + 1); wr.resize(n + 1);
    for (int i = 0; i < n; i++) { wl[i] = (int)readInt(); wr[i] = (int)readInt(); }
    wl[n] = 0; wr[n] = n + 1;
    x.assign(n + 2, n); pos.assign(n + 1, 0); PO.assign(n + 2, 0); PP.assign(n + 2, 0);
    inq.assign(n + 2, 0); oldnext.assign(n + 1, 0); tmpb.assign(n + 2, 0);
    computeAdjusted();
    dOrdG.resize(n); iota(dOrdG.begin(), dOrdG.end(), 0); sort(dOrdG.begin(), dOrdG.end(), [&](int a, int b) { return adjDeadline[a] < adjDeadline[b]; });
    // parents
    vector<vector<int>> pop; vector<double> pf;
    double Gsum = 0; int ng = 0;
    for (int i = 3; i < argc; i++) {
        FILE* f = fopen(argv[i], "r"); if (!f) continue; vector<int> a; int v; while (fscanf(f, "%d", &v) == 1) a.push_back(v - 1); fclose(f);
        if ((int)a.size() != n) continue; for (int k = 1; k <= n; k++) x[k] = a[k - 1]; recomputeAll(); if (!feasibleAll()) continue;
        pop.push_back(a); Gsum += G; ng++;
    }
    int NGEN = (int)envd("EAX_NGEN", 0); double GENT = envd("EAX_GENT", 1.0);
    G = ng ? Gsum / ng : 0.6 * 100.0 * (n - 1) * 0.5; refreshW(); buildCands();
    for (int g = 0; g < NGEN; g++) {
        vector<int> e; buildEDF(e); vector<int> g2; if (buildGreedy(g2, P_LAM)) e = g2;
        loadOrder(e); fullDescent(); runILS(GENT); pop.push_back(curOrder());
    }
    int POLISH = (int)envd("EAX_POLISH", 0); double PT = envd("EAX_PT", 0.05);
    int MODE = (int)envd("EAX_MODE", 1); // 1 = single AB-cycle children, 2 = random unions
    int NCH = (int)envd("EAX_NCH", 30);
    for (auto& a : pop) { loadOrder(a); if (POLISH) fullDescent(); a = curOrder(); pf.push_back(Fval()); }
    int P = pop.size(); int bi = max_element(pf.begin(), pf.end()) - pf.begin();
    loadOrder(pop[bi]); double best0 = scoreNow(), bestF = pf[bi]; vector<int> bestO = pop[bi];
    fprintf(stderr, "pop=%d bestParent score=%.4f  t=%.1f\n", P, best0, elapsed());
    long long nChild = 0, nFeas = 0, nRepair = 0, nImpA = 0, nImpBest = 0; long long cycHist[6] = {0};
    int gen = 0; double dSum = 0, dMax = -1e18; long long dN = 0;
    while (elapsed() < TL) {
        gen++;
        vector<int> perm(P); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin(), perm.end(), rng);
        for (int ii = 0; ii < P && elapsed() < TL; ii++) {
            int ia = perm[ii], ib = perm[(ii + 1) % P];
            const vector<int>& A = pop[ia]; const vector<int>& B = pop[ib];
            vector<int> nA(n + 1), nB(n + 1), pB(n + 1);
            nA[n] = A[0]; for (int k = 0; k + 1 < n; k++) nA[A[k]] = A[k + 1]; nA[A[n - 1]] = n;
            nB[n] = B[0]; for (int k = 0; k + 1 < n; k++) nB[B[k]] = B[k + 1]; nB[B[n - 1]] = n;
            for (int u = 0; u <= n; u++) pB[nB[u]] = u;
            // sigma cycles
            vector<int> cid(n + 1, -1); vector<vector<int>> cyc;
            for (int u = 0; u <= n; u++) if (cid[u] < 0) { if (nA[u] == nB[u]) { cid[u] = -2; continue; } vector<int> c; int w = u; while (cid[w] < 0) { cid[w] = cyc.size(); c.push_back(w); w = pB[nA[w]]; } cyc.push_back(c); }
            int NC = cyc.size(); if (NC == 0) continue;
            for (auto& c : cyc) { int s = c.size(); cycHist[s <= 2 ? 0 : s <= 5 ? 1 : s <= 10 ? 2 : s <= 30 ? 3 : s <= 100 ? 4 : 5]++; }
            double FA = pf[ia], bestCF = -1e18; vector<int> bestChild;
            int nch = MODE == 1 ? min(NC, NCH) : NCH;
            vector<int> cperm(NC); iota(cperm.begin(), cperm.end(), 0); shuffle(cperm.begin(), cperm.end(), rng);
            for (int t = 0; t < nch && elapsed() < TL; t++) {
                vector<int> nx = nA;
                if (MODE == 1) { for (int u : cyc[cperm[t]]) nx[u] = nB[u]; }
                else { // random subset of cycles, localised: pick a seed cycle and add cycles whose nodes are near in A-position
                    int sc = irand(0, NC - 1); int k = irand(1, 4);
                    for (int u : cyc[sc]) nx[u] = nB[u];
                    vector<int> posA(n + 1); for (int q2 = 0; q2 < n; q2++) posA[A[q2]] = q2; posA[n] = 0;
                    int ctr = posA[cyc[sc][0]];
                    vector<pair<int, int>> dist; for (int c = 0; c < NC; c++) if (c != sc) { int dmin = INT_MAX; for (int u : cyc[c]) dmin = min(dmin, abs(posA[u] - ctr)); dist.push_back({dmin, c}); }
                    sort(dist.begin(), dist.end()); for (int j = 0; j < k - 1 && j < (int)dist.size(); j++) for (int u : cyc[dist[j].second]) nx[u] = nB[u];
                }
                vector<int> ord = mergeToPath(nx); nChild++;
                // feasibility / repair
                for (int k = 1; k <= n; k++) x[k] = ord[k - 1]; recomputeAll();
                if (!feasibleAll()) { vector<int> rep; if (!repairOrder(ord, rep)) continue; for (int k = 1; k <= n; k++) x[k] = rep[k - 1]; recomputeAll(); nRepair++; if (!feasibleAll()) continue; }
                nFeas++; clearLog();
                fullDescent();
                if (POLISH >= 2) runILS(PT);
                double Fc = Fval();
                if (Fc > bestCF) { bestCF = Fc; bestChild = curOrder(); }
            }
            if (bestCF > -1e17) { dSum += bestCF - FA; dN++; dMax = max(dMax, bestCF - FA); }
            if (bestCF > FA + 1e-12) {
                bool dup = false; for (int j = 0; j < P; j++) if (j != ia && fabs(pf[j] - bestCF) < 1e-13) dup = true;
                if (!dup) { pop[ia] = bestChild; pf[ia] = bestCF; nImpA++; }
                if (bestCF > bestF + 1e-12) { bestF = bestCF; bestO = bestChild; nImpBest++; loadOrder(bestO);
                    fprintf(stderr, "gen %d t=%.1f new best score %.4f (%+.3f%%)\n", gen, elapsed(), scoreNow(), 100 * (scoreNow() / best0 - 1)); }
            }
        }
        double mx = *max_element(pf.begin(), pf.end()), mean = accumulate(pf.begin(), pf.end(), 0.0) / P;
        if (gen % 20 == 0 || elapsed() >= TL) fprintf(stderr, "gen %d t=%.1f bestChild-A dF mean %.5f max %.5f | child=%lld feas=%lld rep=%lld impA=%lld impBest=%lld popF max %.6f mean %.6f\n", gen, elapsed(), dSum / max(1LL, dN), dMax, nChild, nFeas, nRepair, nImpA, nImpBest, mx, mean);
    }
    loadOrder(bestO);
    fprintf(stderr, "cycles by size [<=2,<=5,<=10,<=30,<=100,>100]: %lld %lld %lld %lld %lld %lld\n", cycHist[0], cycHist[1], cycHist[2], cycHist[3], cycHist[4], cycHist[5]);
    fprintf(stderr, "EAX: bestParent %.4f -> %.4f (%+.3f%%) feasible=%d\n", best0, scoreNow(), 100 * (scoreNow() / best0 - 1), (int)feasibleAll());
    string s; for (int k = 1; k <= n; k++) { s += to_string(x[k] + 1); s += (k < n ? ' ' : '\n'); } fputs(s.c_str(), stdout);
}
