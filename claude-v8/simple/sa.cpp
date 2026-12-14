// Plain simulated annealing for CF 2291A (multi-agent routing).
// Independent design: one permutation + prefix sums of O and pin.
// Objective (maximise): F = log(Q+G) - Cost/B - 0.002*E, hard constraints kept valid.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <iterator>
#include <numeric>
#include <queue>
#include <string>
#include <vector>
using namespace std;
typedef long long ll;

static int n, M;
static ll L0, Bud;
static vector<double> q;
static vector<ll> O, Pin, Pout;
static vector<double> S, R;  // n*n
static vector<vector<int>> succ, pred;
static vector<int> lw, rw;  // 0-based allowed positions [lw,rw]
static double Qsum;

// ---------- state ----------
static vector<int> ord_, pos_;
static vector<ll> PO, PP;  // PO[k] = sum O of ord[0..k-1]
static double G, E;
static ll C;
static bool hardBudget = false;
static const double MU = 20.0;  // budget penalty while infeasible

static inline double sv(int a, int b) { return S[(size_t)a * n + b]; }
static inline double rv(int a, int b) { return R[(size_t)a * n + b]; }

static uint64_t rs = 88172645463325252ull;
static inline uint64_t rnd() { rs ^= rs << 7; rs ^= rs >> 9; return rs; }
static inline int rint(int k) { return (int)((rnd() >> 11) % (uint64_t)k); }
static inline double rdbl() { return (rnd() >> 11) * (1.0 / 9007199254740992.0); }

static double objOf(double g, ll c, double e) {
    double pen = (!hardBudget && c > Bud) ? MU * (double)(c - Bud) / (double)Bud : 0.0;
    return log(Qsum + g) - (double)c / (double)Bud - 0.002 * e - pen;
}

static void rebuild() {
    PO.assign(n + 1, 0); PP.assign(n + 1, 0);
    G = E = 0; C = 0; ll ctx = L0;
    for (int k = 0; k < n; k++) {
        int a = ord_[k]; pos_[a] = k;
        PO[k + 1] = PO[k] + O[a]; PP[k + 1] = PP[k] + Pin[a];
        C += Pin[a] * ctx + Pout[a] * O[a]; ctx += O[a];
        if (k + 1 < n) { G += sv(a, ord_[k + 1]); E += rv(a, ord_[k + 1]); }
    }
}

// Primitive move: X=[a,b) M=[b,c) Y=[c,d)  ->  Y M X.  a<b<=c<d.
// M empty = Or-opt (adjacent block exchange); |X|=|Y|=1 = swap.
struct Delta { double dG, dE; ll dC; };
static inline Delta delta(int a, int b, int c, int d) {
    ll OX = PO[b] - PO[a], PX = PP[b] - PP[a];
    ll OM = PO[c] - PO[b], PM = PP[c] - PP[b];
    ll OY = PO[d] - PO[c], PY = PP[d] - PP[c];
    Delta r;
    r.dC = OM * PX - OX * PM + OY * PM - OM * PY + OY * PX - OX * PY;
    int p = a > 0 ? ord_[a - 1] : -1, s = d < n ? ord_[d] : -1;
    int x0 = ord_[a], x1 = ord_[b - 1], y0 = ord_[c], y1 = ord_[d - 1];
    double g = 0, e = 0;
    if (p >= 0) { g += sv(p, y0) - sv(p, x0); e += rv(p, y0) - rv(p, x0); }
    if (s >= 0) { g += sv(x1, s) - sv(y1, s); e += rv(x1, s) - rv(y1, s); }
    if (b == c) { g += sv(y1, x0) - sv(x1, y0); e += rv(y1, x0) - rv(x1, y0); }
    else {
        int m0 = ord_[b], m1 = ord_[c - 1];
        g += sv(y1, m0) + sv(m1, x0) - sv(x1, m0) - sv(m1, y0);
        e += rv(y1, m0) + rv(m1, x0) - rv(x1, m0) - rv(m1, y0);
    }
    r.dG = g; r.dE = e;
    return r;
}

static bool feasible(int a, int b, int c, int d) {
    int lx = b - a, lm = c - b, ly = d - c;
    // windows
    for (int i = c; i < d; i++) { int np = a + (i - c); int v = ord_[i]; if (np < lw[v] || np > rw[v]) return false; }
    for (int i = a; i < b; i++) { int np = a + ly + lm + (i - a); int v = ord_[i]; if (np < lw[v] || np > rw[v]) return false; }
    if (lm && ly != lx) for (int i = b; i < c; i++) { int np = i + ly - lx; int v = ord_[i]; if (np < lw[v] || np > rw[v]) return false; }
    // precedence: pairs whose relative order flips: (X,M),(X,Y),(M,Y)
    if (lx <= ly) {
        for (int i = a; i < b; i++) for (int w : succ[ord_[i]]) { int pw = pos_[w]; if (pw >= b && pw < d) return false; }
        if (lm) for (int i = c; i < d; i++) for (int w : pred[ord_[i]]) { int pw = pos_[w]; if (pw >= b && pw < c) return false; }
    } else {
        for (int i = c; i < d; i++) for (int w : pred[ord_[i]]) { int pw = pos_[w]; if (pw >= a && pw < c) return false; }
        if (lm) for (int i = a; i < b; i++) for (int w : succ[ord_[i]]) { int pw = pos_[w]; if (pw >= b && pw < c) return false; }
    }
    return true;
}

static vector<int> tmpbuf;
static void apply(int a, int b, int c, int d) {
    tmpbuf.clear();
    for (int i = c; i < d; i++) tmpbuf.push_back(ord_[i]);
    for (int i = b; i < c; i++) tmpbuf.push_back(ord_[i]);
    for (int i = a; i < b; i++) tmpbuf.push_back(ord_[i]);
    for (int i = a; i < d; i++) {
        int v = tmpbuf[i - a]; ord_[i] = v; pos_[v] = i;
        PO[i + 1] = PO[i] + O[v]; PP[i + 1] = PP[i] + Pin[v];
    }
}

// ---------- initial order: Smith ratio greedy with EDF feasibility check ----------
static vector<int> L2, R2;  // precedence-tightened windows
static bool edfFeasible(int k0, const vector<char>& placed) {
    // can remaining jobs fill positions k0..n-1 ? (EDF on tightened windows)
    vector<int> rem;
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
static vector<int> initialOrder() {
    // topo order
    vector<int> indeg(n, 0), topo;
    for (int i = 0; i < n; i++) indeg[i] = pred[i].size();
    for (int i = 0; i < n; i++) if (!indeg[i]) topo.push_back(i);
    for (size_t h = 0; h < topo.size(); h++) for (int w : succ[topo[h]]) if (--indeg[w] == 0) topo.push_back(w);
    L2 = lw; R2 = rw;
    for (int u : topo) for (int w : succ[u]) L2[w] = max(L2[w], L2[u] + 1);
    for (int h = n - 1; h >= 0; h--) { int u = topo[h]; for (int w : succ[u]) R2[u] = min(R2[u], R2[w] - 1); }
    vector<int> byRatio(n);
    iota(byRatio.begin(), byRatio.end(), 0);
    // Smith: a before b if O[a]*pin[b] < O[b]*pin[a]
    sort(byRatio.begin(), byRatio.end(), [](int x, int y) { return (__int128)O[x] * Pin[y] < (__int128)O[y] * Pin[x]; });
    vector<char> placed(n, 0);
    vector<int> npred(n);
    for (int i = 0; i < n; i++) npred[i] = pred[i].size();
    vector<int> res;
    for (int k = 0; k < n; k++) {
        int pick = -1;
        // urgent job (deadline k) must go now
        for (int v : byRatio) if (!placed[v] && npred[v] == 0 && R2[v] <= k) { pick = v; break; }
        if (pick < 0) for (int v : byRatio) {
            if (placed[v] || npred[v] || L2[v] > k) continue;
            placed[v] = 1;
            bool ok = edfFeasible(k + 1, placed);
            placed[v] = 0;
            if (ok) { pick = v; break; }
        }
        if (pick < 0) {  // fallback: EDF choice
            int best = -1;
            for (int v = 0; v < n; v++) if (!placed[v] && npred[v] == 0 && L2[v] <= k && (best < 0 || R2[v] < R2[best])) best = v;
            pick = best;
        }
        placed[pick] = 1; res.push_back(pick);
        for (int w : succ[pick]) npred[w]--;
    }
    return res;
}

// Greedy link-aware construction: append the agent maximising
// link value(prev,v) - (extra inversion cost of taking v before cheaper-ratio unplaced agents)/B,
// subject to precedence and an EDF window-feasibility check.
static vector<int> greedyOrder(double gScale) {
    vector<char> placed(n, 0);
    vector<int> npred(n), res;
    for (int i = 0; i < n; i++) npred[i] = pred[i].size();
    // agents sorted by Smith ratio; inversion cost of v = sum_{u unplaced, ratio u < ratio v} O_v pin_u - O_u pin_v
    vector<int> srt(n); iota(srt.begin(), srt.end(), 0);
    sort(srt.begin(), srt.end(), [](int x, int y) { return (__int128)O[x] * Pin[y] < (__int128)O[y] * Pin[x]; });
    int prev = -1;
    vector<pair<double, int>> sc;
    for (int k = 0; k < n; k++) {
        sc.clear();
        ll sumPin = 0, sumO = 0;  // over unplaced agents with smaller ratio (prefix in srt)
        for (int idx = 0; idx < n; idx++) {
            int v = srt[idx];
            if (placed[v]) continue;
            if (!npred[v] && L2[v] <= k) {
                double inv = (double)(O[v] * sumPin - sumO * Pin[v]) / (double)Bud;
                double link = prev >= 0 ? gScale * sv(prev, v) - 0.002 * rv(prev, v) : 0.0;
                sc.push_back({link - inv, v});
            }
            sumPin += Pin[v]; sumO += O[v];
        }
        sort(sc.begin(), sc.end(), [](const pair<double, int>& x, const pair<double, int>& y) { return x.first > y.first; });
        int pick = -1;
        for (int v0 = 0; v0 < n; v0++) if (!placed[v0] && !npred[v0] && R2[v0] <= k) { pick = v0; break; }  // urgent
        if (pick < 0) for (auto& pr : sc) {
            int v = pr.second;
            placed[v] = 1; bool ok = edfFeasible(k + 1, placed); placed[v] = 0;
            if (ok) { pick = v; break; }
        }
        if (pick < 0) pick = sc[0].second;
        placed[pick] = 1; res.push_back(pick); prev = pick;
        for (int w : succ[pick]) npred[w]--;
    }
    return res;
}

int main(int argc, char** argv) {
    auto T0 = chrono::steady_clock::now();
    double TL = 4.5;
    bool useCpu = getenv("SA_CPU") != nullptr;  // benchmark fairness on a loaded machine
    if (getenv("SA_SEC")) TL = atof(getenv("SA_SEC"));
    if (getenv("SA_SEED")) rs ^= (uint64_t)atoll(getenv("SA_SEED")) * 0x9E3779B97F4A7C15ull;
    double pT0 = getenv("SA_T0") ? atof(getenv("SA_T0")) : 0.5;   // T0 = pT0 * calib
    double pT1 = getenv("SA_T1") ? atof(getenv("SA_T1")) : 0.005;
    int LMAX = getenv("SA_L") ? atoi(getenv("SA_L")) : 8;
    int KC = getenv("SA_K") ? atoi(getenv("SA_K")) : 8;
    double pCand = getenv("SA_PC") ? atof(getenv("SA_PC")) : 0.6;
    int DIST = getenv("SA_D") ? atoi(getenv("SA_D")) : 30;  // random-move reach; 0 = any destination

    // fast input
    std::ios::sync_with_stdio(false); cin.tie(nullptr);
    string all((istreambuf_iterator<char>(cin)), istreambuf_iterator<char>());
    const char* p = all.c_str();
    auto skip = [&]() { while (*p && (*p == ' ' || *p == '\n' || *p == '\r' || *p == '\t')) p++; };
    auto rdll = [&]() { skip(); ll v = 0; while (*p >= '0' && *p <= '9') v = v * 10 + (*p++ - '0'); return v; };
    auto rdd = [&]() { skip(); double v = 0; while (*p >= '0' && *p <= '9') v = v * 10 + (*p++ - '0');
        if (*p == '.') { p++; double f = 0.1; while (*p >= '0' && *p <= '9') { v += f * (*p++ - '0'); f *= 0.1; } } return v; };
    n = rdll(); L0 = rdll(); Bud = rdll();
    q.resize(n); O.resize(n); Pin.resize(n); Pout.resize(n);
    Qsum = 0;
    for (int i = 0; i < n; i++) { q[i] = rdd(); O[i] = rdll(); Pin[i] = rdll(); Pout[i] = rdll(); Qsum += q[i]; }
    S.resize((size_t)n * n); R.resize((size_t)n * n);
    for (size_t i = 0; i < (size_t)n * n; i++) S[i] = rdd();
    for (size_t i = 0; i < (size_t)n * n; i++) R[i] = rdd();
    M = rdll();
    succ.assign(n, {}); pred.assign(n, {});
    for (int i = 0; i < M; i++) { int u = rdll() - 1, v = rdll() - 1; succ[u].push_back(v); pred[v].push_back(u); }
    lw.resize(n); rw.resize(n);
    for (int i = 0; i < n; i++) { lw[i] = rdll() - 1; rw[i] = rdll() - 1; }
    if (n == 1) { printf("1\n"); fprintf(stderr, "{\"score\":0,\"iters\":0}\n"); return 0; }
    if (Qsum <= 0) Qsum = 1e-9;  // avoid log(0) when Q+G=0 at start

    ord_ = initialOrder(); pos_.assign(n, 0);
    int initMode = getenv("SA_GREEDY") ? atoi(getenv("SA_GREEDY")) : 0;
    if (initMode) {
        vector<int> g = greedyOrder(1.0 / (Qsum + 85.0 * (n - 1)));
        vector<int> keep = ord_;
        ord_ = g; rebuild();
        if (C > Bud) { ord_ = keep; }
    }
    if (getenv("SA_INIT")) {  // experiment hook: start from a given order (1-based ids)
        FILE* fi = fopen(getenv("SA_INIT"), "r");
        if (fi) { for (int k = 0; k < n; k++) { int x; if (fscanf(fi, "%d", &x) == 1) ord_[k] = x - 1; } fclose(fi); }
    }
    rebuild();
    hardBudget = (C <= Bud);

    // candidate successor lists by link value S - lambda*R
    double lam = 0.002 * (Qsum + 70.0 * (n - 1));
    vector<vector<int>> cand(n);
    // restrict candidates to agents close in Smith-ratio rank (cost structure is ~1D)
    int WIN = getenv("SA_W") ? atoi(getenv("SA_W")) : n;
    vector<int> srt(n), rk(n);
    iota(srt.begin(), srt.end(), 0);
    sort(srt.begin(), srt.end(), [](int x, int y) { return (__int128)O[x] * Pin[y] < (__int128)O[y] * Pin[x]; });
    for (int i = 0; i < n; i++) rk[srt[i]] = i;
    WIN = max(WIN, KC + 1);
    KC = min(KC, n - 1);
    for (int u = 0; u < n; u++) {
        vector<pair<double, int>> v;
        for (int w = 0; w < n; w++) if (w != u && abs(rk[w] - rk[u]) <= WIN) v.push_back({-(sv(u, w) - lam * rv(u, w)), w});
        if ((int)v.size() < KC) { v.clear(); for (int w = 0; w < n; w++) if (w != u) v.push_back({-(sv(u, w) - lam * rv(u, w)), w}); }
        partial_sort(v.begin(), v.begin() + KC, v.end());
        for (int k = 0; k < KC; k++) cand[u].push_back(v[k].second);
    }
    // candidate predecessor lists
    vector<vector<int>> candp(n);
    for (int w = 0; w < n; w++) {
        vector<pair<double, int>> v;
        for (int u = 0; u < n; u++) if (w != u && abs(rk[w] - rk[u]) <= WIN) v.push_back({-(sv(u, w) - lam * rv(u, w)), u});
        if ((int)v.size() < KC) { v.clear(); for (int u = 0; u < n; u++) if (w != u) v.push_back({-(sv(u, w) - lam * rv(u, w)), u}); }
        partial_sort(v.begin(), v.begin() + KC, v.end());
        for (int k = 0; k < KC; k++) candp[w].push_back(v[k].second);
    }

    LMAX = max(1, min(LMAX, n / 2));
    double curF = objOf(G, C, E);
    vector<int> bestOrd = ord_;
    double bestF = hardBudget ? curF : -1e18;

    // move generator: fills (a,b,c,d); returns false if invalid
    double pUni = getenv("SA_PU") ? atof(getenv("SA_PU")) : 0.0;  // prob. of uniform length in 1..LMAX
    auto randLen = [&]() { if (rdbl() < pUni) return 1 + rint(LMAX); int l = 1; while (l < LMAX && rint(2)) l++; return l; };
    int mtype = 0;
    long long stP[8] = {0}, stA[8] = {0}, stI[8] = {0};
    double pBI = getenv("SA_BI") ? atof(getenv("SA_BI")) : 0.1;  // prob. of best-insertion move
    int DBI = getenv("SA_DBI") ? atoi(getenv("SA_DBI")) : 30;
    auto gen = [&](int& a, int& b, int& c, int& d) -> bool {
        if (pBI > 0 && rdbl() < pBI) {  // best insertion of a random segment within +-DBI (by delta), then Metropolis
            mtype = 5;
            int len = randLen();
            int i = rint(n - len + 1);
            double bestv = -1e18; int ba = -1, bb = 0, bc = 0, bd = 0;
            int jlo = max(0, i - DBI), jhi = min(n - 1, i + len - 1 + DBI);
            for (int j = jlo; j <= jhi; j++) {
                int A, Bq, Cq, Dq;
                if (j >= i + len) { A = i; Bq = i + len; Cq = Bq; Dq = j + 1; }
                else if (j < i) { A = j; Bq = i; Cq = i; Dq = i + len; }
                else continue;
                Delta dl = delta(A, Bq, Cq, Dq);
                if (hardBudget && C + dl.dC > Bud) continue;
                double v = log1p(dl.dG / (Qsum + G)) - (double)dl.dC / Bud - 0.002 * dl.dE + 1e-12 * rint(1024);
                if (v > bestv) { bestv = v; ba = A; bb = Bq; bc = Cq; bd = Dq; }
            }
            if (ba < 0) return false;
            a = ba; b = bb; c = bc; d = bd;
            return true;
        }
        if (rdbl() < pCand) {
            int u = rint(n), t = rint(6);
            mtype = t;
            int len = randLen();
            if (t < 2) {  // bring a good successor v right after u
                int v = cand[u][rint(KC)], pu = pos_[u], pv = pos_[v];
                if (pv == pu + 1) return false;
                if (t == 0) {  // move segment starting at v to after u
                    if (pv > pu) { a = pu + 1; b = pv; c = pv; d = pv + len; if (d > n) return false; }
                    else { if (pv + len > pu) return false; a = pv; b = pv + len; c = b; d = pu + 1; }
                } else {  // move segment ending at u to before v
                    if (pu < pv) { a = pu - len + 1; if (a < 0) return false; b = pu + 1; c = b; d = pv; }
                    else { if (pu - len + 1 <= pv) return false; a = pv; b = pu - len + 1; c = b; d = pu + 1; }
                }
            } else if (t < 4) {  // bring a good predecessor w right before u
                int w = candp[u][rint(KC)], pu = pos_[u], pw = pos_[w];
                if (pw == pu - 1) return false;
                if (t == 2) {  // move segment ending at w to before u
                    if (pw < pu) { a = pw - len + 1; if (a < 0) return false; b = pw + 1; c = b; d = pu; }
                    else { if (pw - len + 1 <= pu) return false; a = pu; b = pw - len + 1; c = b; d = pw + 1; }
                } else {  // move segment starting at u to after w
                    if (pu > pw) { a = pw + 1; b = pu; c = pu; d = pu + len; if (d > n) return false; }
                    else { if (pu + len > pw) return false; a = pu; b = pu + len; c = b; d = pw + 1; }
                }
            } else {  // swap: put v-segment into slot right after u (exchange with segment there)
                int v = cand[u][rint(KC)], pu = pos_[u], pv = pos_[v];
                if (pv == pu + 1) return false;
                int l2 = (t == 4) ? 1 : randLen();
                if (pv > pu) { a = pu + 1; b = a + l2; c = pv; d = pv + len; if (b > c || d > n) return false; }
                else { a = pv; b = pv + len; c = pu + 1; d = c + l2; if (b > pu || d > n) return false; }
            }
            return a < b && b <= c && c < d;
        } else {
            int len = randLen();
            if (rint(4) == 0) {  // random segment swap
                mtype = 6;
                int l2 = randLen();
                int i = rint(n), j = rint(n);
                if (i > j) swap(i, j);
                a = i; b = i + len; c = j; d = j + l2;
                return b <= c && d <= n && a < b && c < d;
            }
            mtype = 7;
            int i = rint(n - len + 1);
            int j;
            if (DIST > 0) { j = i + (rint(2 * DIST + 1) - DIST); if (j < 0 || j >= n) return false; }
            else j = rint(n);
            if (j >= i + len) { a = i; b = i + len; c = b; d = j + 1; }
            else if (j < i) { a = j; b = i; c = i; d = i + len; }
            else return false;
            return true;
        }
    };

    // temperature calibration: mean |dF| of random proposals from the start state
    double sumd = 0; int cnt = 0;
    for (int it = 0; it < 20000 && cnt < 3000; it++) {
        int a, b, c, d;
        if (!gen(a, b, c, d)) continue;
        Delta dl = delta(a, b, c, d);
        double nf = objOf(G + dl.dG, C + dl.dC, E + dl.dE);
        if (!isfinite(nf)) continue;
        sumd += fabs(nf - curF); cnt++;
    }
    double calib = cnt ? sumd / cnt : 1e-4;
    if (getenv("SA_CAL")) calib = atof(getenv("SA_CAL"));
    double Tst = pT0 * calib, Ten = pT1 * calib;
    if (!getenv("SA_REL")) {  // default: temperature in S-points, T = tau / (Q + 80(n-1)) (= d log(Q+G) per S point)
        double unit = 1.0 / (Qsum + 80.0 * (n - 1));
        Tst = (getenv("SA_TAU0") ? atof(getenv("SA_TAU0")) : 30.0) * unit;
        Ten = (getenv("SA_TAU1") ? atof(getenv("SA_TAU1")) : 3.0) * unit;
    }

    ll iters = 0, acc = 0;
    bool dbgCheck = getenv("SA_CHECK") != nullptr;
    bool trace = getenv("SA_TRACE") != nullptr; double nextTrace = 0;
    double T = Tst, el = 0;
    const double tstart = useCpu ? (double)clock() / CLOCKS_PER_SEC : chrono::duration<double>(chrono::steady_clock::now() - T0).count();
    double span = max(1e-3, TL - tstart);
    while (true) {
        if ((iters & 255) == 0) {
            el = useCpu ? (double)clock() / CLOCKS_PER_SEC : chrono::duration<double>(chrono::steady_clock::now() - T0).count();
            if (el > TL) break;
            double fr = (el - tstart) / span;
            T = Tst * pow(Ten / Tst, fr);
            if (trace && fr >= nextTrace) { fprintf(stderr, "trace fr=%.2f T=%.3g curF=%.5f bestF=%.5f acc=%lld C/B=%.4f G=%.0f\n", fr, T, curF, bestF, acc, (double)C / Bud, G); nextTrace += 0.05; }
        }
        iters++;
        int a, b, c, d;
        if (!gen(a, b, c, d)) { stI[mtype]++; continue; }
        stP[mtype]++;
        Delta dl = delta(a, b, c, d);
        ll nC = C + dl.dC;
        if (hardBudget && nC > Bud) continue;
        double nf = objOf(G + dl.dG, nC, E + dl.dE);
        double df = nf - curF;
        if (df < 0 && rdbl() >= exp(df / T)) continue;
        if (!feasible(a, b, c, d)) continue;
        apply(a, b, c, d);
        stA[mtype]++;
        G += dl.dG; E += dl.dE; C = nC; acc++;
        if (!hardBudget && C <= Bud) hardBudget = true;
        curF = objOf(G, C, E);
        if (hardBudget && curF > bestF) { bestF = curF; bestOrd = ord_; }
        if (dbgCheck) {
            double g = G, e = E; ll cc = C; rebuild();
            bool okp = true;
            for (int k = 0; k < n; k++) { int v = ord_[k]; if (k < lw[v] || k > rw[v]) okp = false; for (int w : succ[v]) if (pos_[w] < k) okp = false; }
            if (fabs(g - G) > 1e-6 || fabs(e - E) > 1e-6 || cc != C || !okp) { fprintf(stderr, "MISMATCH g %f %f e %f %f c %lld %lld ok %d\n", g, G, e, E, cc, C, (int)okp); return 1; }
        }
        if ((acc & 1023) == 0) {  // resync floating sums
            double g = G, e = E; ll cc = C; rebuild(); (void)g; (void)e; (void)cc; curF = objOf(G, C, E);
        }
    }
    if (trace) for (int t = 0; t < 8; t++) fprintf(stderr, "move %d: invalid %lld proposed %lld accepted %lld (%.4f%%)\n", t, stI[t], stP[t], stA[t], 100.0 * stA[t] / max(1LL, stP[t]));
    if (bestF < -1e17) bestOrd = ord_;  // never feasible (should not happen)
    ord_ = bestOrd; rebuild();
    string out;
    for (int k = 0; k < n; k++) { out += to_string(ord_[k] + 1); out += (k + 1 < n ? ' ' : '\n'); }
    fputs(out.c_str(), stdout);
    double U = Qsum + 100.0 * (n - 1);
    double pts = 100.0 * (Qsum + G) / U * exp(-(double)C / Bud) * exp(-0.002 * E);
    fprintf(stderr, "{\"score\":%.6f,\"F\":%.8f,\"iters\":%lld,\"acc\":%lld,\"calib\":%.3g,\"cost_ratio\":%.4f,\"time\":%.2f}\n",
            pts, objOf(G, C, E), iters, acc, calib, (double)C / Bud, el);
}
