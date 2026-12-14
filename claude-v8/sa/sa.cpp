// sa.cpp : fast single-solution annealer for CF 2291A (clean build, 14 Dec 2026).
// usage: sa < in > out   env: SA_T (seconds, default 4.6), SA_SEED, SA_INIT (file with a start order),
//        SA_T0, SA_T1 (temperatures in S-points), SA_D (max move distance), SA_K (partner list length)
// Objective F = ln(Q+G) - C/B - .002E. Moves = adjacent block exchanges, evaluated in O(1):
// links via W = S - kR*R (kR = .002(Q+G)), cost via prefix sums of o and pin, scaled by kC = (Q+G)/B.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static char *ibuf; static size_t ipos = 0, ilen = 0;
static double rdD() {
    while (ipos < ilen && (ibuf[ipos] == ' ' || ibuf[ipos] == '\n' || ibuf[ipos] == '\r' || ibuf[ipos] == '\t')) ipos++;
    char *e; double v = strtod(ibuf + ipos, &e); ipos = e - ibuf; return v;
}
static ll rdL() { return (ll)llround(rdD()); }
static uint64_t rs = 88172645463325252ULL;
static inline uint64_t xr() { rs ^= rs << 7; rs ^= rs >> 9; return rs; }
static inline double ur() { return (xr() >> 11) * (1.0 / 9007199254740992.0); }
static ll RJ[8]; static bool FORCE=false;
static double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

int n, m; ll L, Bud;
vector<ll> qv, o, pin, pout; vector<int> lw, rw;
vector<float> S, R, W; // n*n
vector<vector<int>> succ, pred, topS, topP;
vector<int> ord, pos; vector<ll> po, pp; // po[k] = sum o over positions < k (size n+1)
double Qsum;

static inline float Wl(int a, int b) { return (a < 0 || b < 0) ? 0.f : W[(size_t)a * n + b]; }

struct Stat { double G, E; ll V; };
Stat full() {
    Stat s{0, 0, 0}; ll ctx = 0;
    for (int k = 0; k < n; k++) { int a = ord[k]; s.V += pin[a] * ctx; ctx += o[a]; if (k + 1 < n) { s.G += S[(size_t)a * n + ord[k + 1]]; s.E += R[(size_t)a * n + ord[k + 1]]; } }
    return s;
}
ll Cconst;
double scoreOf(const Stat &s) {
    double C = (double)(Cconst + s.V); if (C > Bud) return -1;
    double U = Qsum + 100.0 * (n - 1);
    return 100.0 * (Qsum + s.G) / U * exp(-C / Bud) * exp(-0.002 * s.E);
}
bool feasibleOrder(const vector<int> &od) {
    vector<int> p(n); for (int k = 0; k < n; k++) p[od[k]] = k;
    for (int a = 0; a < n; a++) if (p[a] + 1 < lw[a] || p[a] + 1 > rw[a]) return false;
    for (int a = 0; a < n; a++) for (int b : succ[a]) if (p[a] >= p[b]) return false;
    return true;
}
void rebuildPrefix(int lo, int hi) { // positions lo..hi changed; recompute po/pp from lo
    for (int k = lo; k <= hi && k < n; k++) { po[k + 1] = po[k] + o[ord[k]]; pp[k + 1] = pp[k] + pin[ord[k]]; }
}
int main() {
    // read all stdin
    { string s((istreambuf_iterator<char>(cin)), istreambuf_iterator<char>()); ilen = s.size(); ibuf = (char *)malloc(ilen + 1); memcpy(ibuf, s.data(), ilen); ibuf[ilen] = 0; }
    double T0w = now();
    n = (int)rdL(); L = rdL(); Bud = rdL();
    qv.resize(n); o.resize(n); pin.resize(n); pout.resize(n);
    for (int i = 0; i < n; i++) { qv[i] = rdL(); o[i] = rdL(); pin[i] = rdL(); pout[i] = rdL(); }
    S.resize((size_t)n * n); R.resize((size_t)n * n); W.resize((size_t)n * n);
    for (size_t i = 0; i < (size_t)n * n; i++) S[i] = (float)rdD();
    for (size_t i = 0; i < (size_t)n * n; i++) R[i] = (float)rdD();
    m = (int)rdL(); succ.assign(n, {}); pred.assign(n, {});
    for (int k = 0; k < m; k++) { int a = (int)rdL() - 1, b = (int)rdL() - 1; succ[a].push_back(b); pred[b].push_back(a); }
    lw.resize(n); rw.resize(n); for (int i = 0; i < n; i++) { lw[i] = (int)rdL(); rw[i] = (int)rdL(); }
    Qsum = 0; for (int i = 0; i < n; i++) Qsum += qv[i];
    Cconst = 0; ll so = 0; for (int i = 0; i < n; i++) { Cconst += pout[i] * o[i] + pin[i] * L; so += o[i]; }
    double TL = getenv("SA_T") ? atof(getenv("SA_T")) : 4.6;
    if (getenv("SA_SEED")) rs ^= (uint64_t)atoll(getenv("SA_SEED")) * 0x9E3779B97F4A7C15ULL, xr(), xr();
    double T0 = getenv("SA_T0") ? atof(getenv("SA_T0")) : 3.0, T1 = getenv("SA_T1") ? atof(getenv("SA_T1")) : 0.05;
    int D = getenv("SA_D") ? atoi(getenv("SA_D")) : 120, K = getenv("SA_K") ? atoi(getenv("SA_K")) : 8;
    // start order
    ord.resize(n);
    bool haveInit = false;
    if (const char *f = getenv("SA_INIT")) { ifstream in(f); for (int k = 0; k < n; k++) { int a; in >> a; ord[k] = a - 1; } haveInit = feasibleOrder(ord); if (!haveInit) cerr << "init infeasible\n"; }
    if (!haveInit) { // EDF with release/precedence, ties by Smith ratio
        vector<int> indeg(n), done(n, 0); for (int a = 0; a < n; a++) indeg[a] = pred[a].size();
        for (int k = 0; k < n; k++) {
            int best = -1; double bk = 1e18;
            for (int a = 0; a < n; a++) if (!done[a] && indeg[a] == 0 && lw[a] <= k + 1) {
                double key = rw[a] * 1e6 + (double)o[a] / max<ll>(1, pin[a]);
                if (rw[a] > k + 1 + 0) key = 1e12 + (double)o[a] / max<ll>(1, pin[a]); // not urgent: Smith
                if (rw[a] <= k + 1 + 2) key = rw[a];                                     // urgent deadline
                if (key < bk) bk = key, best = a;
            }
            if (best < 0) { for (int a = 0; a < n; a++) if (!done[a] && indeg[a] == 0) { best = a; break; } }
            ord[k] = best; done[best] = 1; for (int b : succ[best]) indeg[b]--;
        }
        if (!feasibleOrder(ord)) cerr << "EDF start infeasible\n";
    }
    pos.resize(n); for (int k = 0; k < n; k++) pos[ord[k]] = k;
    po.assign(n + 1, 0); pp.assign(n + 1, 0); rebuildPrefix(0, n - 1);
    Stat st = full();
    // partner lists by S (refined later by W)
    auto setW = [&](double G) { double kR = 0.002 * (Qsum + G); for (size_t i = 0; i < (size_t)n * n; i++) W[i] = S[i] - (float)kR * R[i]; };
    setW(st.G);
    topS.assign(n, {}); topP.assign(n, {});
    vector<int> srk(n); { vector<int> id(n); iota(id.begin(), id.end(), 0); sort(id.begin(), id.end(), [&](int x, int y) { return (double)o[x] * pin[y] < (double)o[y] * pin[x]; }); for (int k = 0; k < n; k++) srk[id[k]] = k; }
    int DR = getenv("SA_DR") ? atoi(getenv("SA_DR")) : D;
    for (int a = 0; a < n; a++) {
        vector<int> c; for (int b = 0; b < n; b++) if (b != a && lw[b] <= rw[a] + 1 && lw[a] <= rw[b] + 1 && abs(srk[a] - srk[b]) <= DR) c.push_back(b);
        if ((int)c.size() < K) { c.clear(); for (int b = 0; b < n; b++) if (b != a && lw[b] <= rw[a] + 1 && lw[a] <= rw[b] + 1) c.push_back(b); }
        while ((int)c.size() < K) c.push_back(a == 0 ? 1 : 0);
        partial_sort(c.begin(), c.begin() + K, c.end(), [&](int x, int y) { return W[(size_t)a * n + x] > W[(size_t)a * n + y]; }); topS[a].assign(c.begin(), c.begin() + K);
        partial_sort(c.begin(), c.begin() + K, c.end(), [&](int x, int y) { return W[(size_t)x * n + a] > W[(size_t)y * n + a]; }); topP[a].assign(c.begin(), c.begin() + K);
    }
    double kC = (Qsum + st.G) / Bud;
    ll Vmax = Bud - Cconst;
    vector<int> bestOrd = ord; double bestSc = scoreOf(st);
    // log table for acceptance
    const int LT = 1 << 16; vector<float> lgt(LT); for (int i = 0; i < LT; i++) lgt[i] = (float)log((i + 0.5) / LT);
    ll it = 0, acc = 0; double T = T0, tStart = now(), tEnd = T0w + TL;
    double span = tEnd - tStart; if (span < 0.05) span = 0.05;
    double curDW = 0; // accumulated linear delta since last exact
    // block exchange: block [s,e], insert before position t (t<s or t>e+1)
    auto tryMove = [&](int s, int e, int t) -> bool {
        if (s < 0 || e >= n || s > e || t < 0 || t > n || (t >= s && t <= e + 1)) {RJ[0]++;return false;}
        int bl = e - s + 1;
        int a0 = ord[s], a1 = ord[e], pv = s > 0 ? ord[s - 1] : -1, nx = e + 1 < n ? ord[e + 1] : -1;
        double dl; ll dV; int ms, me; // M range
        if (t > e + 1) { // later
            ms = e + 1; me = t - 1; if (me - ms + 1 > D) {RJ[1]++;return false;}
            int tl = ord[t - 1], tn = t < n ? ord[t] : -1;
            dl = Wl(pv, nx) + Wl(tl, a0) + Wl(a1, tn) - Wl(pv, a0) - Wl(a1, nx) - Wl(tl, tn);
            ll OX = po[e + 1] - po[s], PX = pp[e + 1] - pp[s], OM = po[me + 1] - po[ms], PM = pp[me + 1] - pp[ms];
            dV = OM * PX - OX * PM;
        } else { // earlier
            ms = t; me = s - 1; if (me - ms + 1 > D) {RJ[1]++;return false;}
            int tp = t > 0 ? ord[t - 1] : -1, tm = ord[t];
            dl = Wl(tp, a0) + Wl(a1, tm) + Wl(pv, nx) - Wl(tp, tm) - Wl(pv, a0) - Wl(a1, nx);
            ll OX = po[e + 1] - po[s], PX = pp[e + 1] - pp[s], OM = po[me + 1] - po[ms], PM = pp[me + 1] - pp[ms];
            dV = OX * PM - OM * PX;
        }
        double d = dl - kC * (double)dV;
        if (!FORCE && d < 0 && d < T * lgt[xr() & (LT - 1)]) {RJ[2]++;return false;}
        if (st.V + dV > Vmax) {RJ[3]++;return false;}
        // windows + precedence
        bool later = t > e + 1; int Ms = me - ms + 1;
        for (int k = s; k <= e; k++) { int a = ord[k]; int np = later ? k + Ms : k - Ms; if (np + 1 < lw[a] || np + 1 > rw[a]) {RJ[4]++;return false;}
            if (later) { for (int b : succ[a]) if (pos[b] >= ms && pos[b] <= me) {RJ[5]++;return false;} }
            else { for (int b : pred[a]) if (pos[b] >= ms && pos[b] <= me) return false; } }
        for (int k = ms; k <= me; k++) { int a = ord[k]; int np = later ? k - bl : k + bl; if (np + 1 < lw[a] || np + 1 > rw[a]) {RJ[6]++;return false;} }
        // apply
        int lo = min(s, ms), hi = max(e, me);
        static vector<int> tmp; tmp.clear();
        if (later) { for (int k = ms; k <= me; k++) tmp.push_back(ord[k]); for (int k = s; k <= e; k++) tmp.push_back(ord[k]); }
        else { for (int k = s; k <= e; k++) tmp.push_back(ord[k]); for (int k = ms; k <= me; k++) tmp.push_back(ord[k]); }
        for (int k = lo; k <= hi; k++) { ord[k] = tmp[k - lo]; pos[ord[k]] = k; }
        rebuildPrefix(lo, hi);
        st.V += dV; curDW += dl; acc++;
        return true;
    };

    auto trySwap = [&](int p, int q) -> bool { // swap items at positions p<q
        if (p > q) swap(p, q); if (p == q || p < 0 || q >= n) return false;
        if (q - p > D) return false;
        int x = ord[p], y = ord[q];
        if (q + 1 < lw[x] || q + 1 > rw[x] || p + 1 < lw[y] || p + 1 > rw[y]) return false;
        int a = p > 0 ? ord[p - 1] : -1, b = q + 1 < n ? ord[q + 1] : -1;
        double dl;
        if (q == p + 1) dl = Wl(a, y) + Wl(y, x) + Wl(x, b) - Wl(a, x) - Wl(x, y) - Wl(y, b);
        else { int c = ord[p + 1], d = ord[q - 1]; dl = Wl(a, y) + Wl(y, c) + Wl(d, x) + Wl(x, b) - Wl(a, x) - Wl(x, c) - Wl(d, y) - Wl(y, b); }
        ll dO = o[y] - o[x];
        ll dV = pin[y] * (po[p] - po[q]) + pin[x] * (po[q] - po[p] + dO) + dO * (pp[q] - pp[p + 1]);
        double dd = dl - kC * (double)dV;
        if (dd < 0 && dd < T * lgt[xr() & (LT - 1)]) return false;
        if (st.V + dV > Vmax) return false;
        for (int z : succ[x]) if (pos[z] <= q) return false;
        for (int z : pred[y]) if (pos[z] >= p) return false;
        for (int k = p + 1; k < q; k++) { int m2 = ord[k]; for (int z : pred[m2]) if (z == x) return false; for (int z : succ[m2]) if (z == y) return false; }
        ord[p] = y; ord[q] = x; pos[y] = p; pos[x] = q; rebuildPrefix(p, q);
        st.V += dV; acc++; return true;
    };
    int chk = 0;
    while (true) {
        if ((++chk & 1023) == 0) {
            double tn = now(); if (tn >= tEnd) break;
            double fr = (tn - tStart) / span; T = T0 * pow(T1 / T0, fr);
            if ((chk & ((1 << 18) - 1)) == 0) { // exact refresh
                Stat s2 = full(); if (getenv("SA_CHK")) cerr << "Vinc " << st.V << " Vfull " << s2.V << "\n"; st = s2; kC = (Qsum + st.G) / Bud; setW(st.G);
            }
            // track best occasionally
            if ((chk & ((1 << 14) - 1)) == 0) { Stat s2 = full(); if (getenv("SA_CHK") && s2.V != st.V) cerr << "MISMATCH " << st.V << " " << s2.V << "\n"; double sc = scoreOf(s2); if (sc > bestSc) bestSc = sc, bestOrd = ord; st = s2; }
        }
        it++;
        static const bool ILS = getenv("SA_ILS") != nullptr;
        static int KW = getenv("SA_KW") ? atoi(getenv("SA_KW")) : 40, KM = getenv("SA_KM") ? atoi(getenv("SA_KM")) : 2, DI = getenv("SA_DI") ? atoi(getenv("SA_DI")) : 20000, LR = getenv("SA_LR") ? atoi(getenv("SA_LR")) : 60;
        static long ilsLeft = 0, kicks = 0, impr = 0; static int cen = 0; static vector<int> saved; static double savedSc = -1;
        if (ILS) {
            T = 0;
            if (--ilsLeft <= 0) {
                Stat s2 = full(); double sc = scoreOf(s2);
                if (savedSc < 0 || sc > savedSc + 1e-12) { if (savedSc >= 0 && sc > savedSc) impr++; savedSc = sc; saved = ord; if (sc > bestSc) bestSc = sc, bestOrd = ord; }
                else { ord = saved; for (int k2 = 0; k2 < n; k2++) pos[ord[k2]] = k2; rebuildPrefix(0, n - 1); s2 = full(); }
                st = s2; kC = (Qsum + st.G) / Bud;
                kicks++; cen = xr() % n; FORCE = true;
                for (int j = 0; j < KM; j++) { int s0 = cen + (int)(xr() % KW) - KW / 2; if (s0 < 0) s0 = 0; if (s0 >= n) s0 = n - 1; int e0 = min(n - 1, s0 + (int)(xr() % 6)); int t0 = s0 + (int)(xr() % KW) - KW / 2; tryMove(s0, e0, t0); }
                FORCE = false; ilsLeft = DI;
                if (getenv("SA_V") && (kicks % 2000) == 0) cerr << "kicks " << kicks << " impr " << impr << " sc " << savedSc << "\n";
            }
        }
        int x = ILS ? ord[min(n - 1, max(0, cen + (int)(xr() % (2 * LR + 1)) - LR))] : (int)(xr() % n), p = pos[x];
        unsigned r = xr();
        static int LP = getenv("SA_LP") ? atoi(getenv("SA_LP")) : 30, LM = getenv("SA_LM") ? atoi(getenv("SA_LM")) : 64;
        int k = 1 + (r & 3) % 3; // block length 1..3
        if ((int)((xr() >> 7) % 100) < LP) k = 4 + (int)(xr() % (LM - 3));
        static int PS = getenv("SA_PS") ? atoi(getenv("SA_PS")) : 30;
        if ((int)((r >> 24) % 100) < PS) { // guided swap: bring a strong successor (or predecessor) next to x
            if ((r >> 3) & 1) { int u = topS[x][(r >> 4) % K]; if (p + 1 < n && u != ord[p + 1]) trySwap(p + 1, pos[u]); }
            else { int u = topP[x][(r >> 4) % K]; if (p > 0 && u != ord[p - 1]) trySwap(p - 1, pos[u]); }
            continue; }
        static int PR = getenv("SA_PR") ? atoi(getenv("SA_PR")) : 30; static int DD = getenv("SA_DD") ? atoi(getenv("SA_DD")) : 30;
        if ((int)((r >> 20) % 100) < PR) { // random block move within +-DD
            int s = p, e = min(n - 1, p + k - 1); int off = 1 + (int)((r >> 9) % DD); int t = ((r >> 19) & 1) ? e + 1 + off : s - off; tryMove(s, e, t); continue; }
        if ((r >> 3) & 1) { // succ: want x -> u
            int u = topS[x][(r >> 4) % K], q = pos[u];
            if ((r >> 8) & 1) { // move block ending at x to just before u
                int s = p - k + 1; if (s < 0) s = 0; if (q >= s && q <= p) continue; tryMove(s, p, q);
            } else { // move block starting at u to just after x
                int e = q + k - 1; if (e >= n) e = n - 1; if (p >= q && p <= e) continue; tryMove(q, e, p + 1);
            }
        } else { // pred: want u -> x
            int u = topP[x][(r >> 4) % K], q = pos[u];
            if ((r >> 8) & 1) { // move block starting at x to just after u
                int e = p + k - 1; if (e >= n) e = n - 1; if (q >= p && q <= e) continue; tryMove(p, e, q + 1);
            } else { // move block ending at u to just before x
                int s = q - k + 1; if (s < 0) s = 0; if (p >= s && p <= q) continue; tryMove(s, q, p);
            }
        }
    }
    Stat s2 = full(); double sc = scoreOf(s2); if (sc > bestSc) bestSc = sc, bestOrd = ord;
    if (getenv("SA_V")) cerr<<"rj";for(int i=0;i<7;i++)cerr<<" "<<RJ[i];cerr << " iters " << it << " acc " << acc << " best " << bestSc << " feas " << feasibleOrder(bestOrd) << "\n";
    string out; for (int k = 0; k < n; k++) { out += to_string(bestOrd[k] + 1); out += k + 1 < n ? ' ' : '\n'; }
    fwrite(out.data(), 1, out.size(), stdout);
}
