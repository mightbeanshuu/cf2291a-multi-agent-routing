// Independent solver for CF 2291A: SA over adjacent-block swaps + Balas-Simonetti DP polish.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

#include <time.h>
static double cpuNow() { timespec ts; clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &ts); return ts.tv_sec + ts.tv_nsec * 1e-9; }
static double gLimitForWall = 4.6;
static double now() {   // CPU time, but never let wall exceed 1.4x of the CPU budget (same rule as champion)
    static auto t0 = chrono::steady_clock::now(); static double c0 = cpuNow();
    double wall = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    return max(cpuNow() - c0, wall / 1.4);
}
static double envd(const char* k, double d) { const char* s = getenv(k); return s ? atof(s) : d; }

struct Rd {
    vector<char> buf; size_t p = 0;
    Rd() { size_t cap = 1 << 22, len = 0; buf.resize(cap); size_t r; while ((r = fread(buf.data() + len, 1, cap - len, stdin)) > 0) { len += r; if (len == cap) { cap *= 2; buf.resize(cap); } } buf.resize(len); buf.push_back(0); }
    void sk() { while (buf[p] && !(isdigit((unsigned char)buf[p]) || buf[p] == '.' || buf[p] == '-')) p++; }
    ll li() { sk(); bool neg = false; if (buf[p] == '-') neg = true, p++; ll v = 0; while (isdigit((unsigned char)buf[p])) v = v * 10 + (buf[p++] - '0'); return neg ? -v : v; }
    double db() { sk(); double v = 0; while (isdigit((unsigned char)buf[p])) v = v * 10 + (buf[p++] - '0');
        if (buf[p] == '.') { p++; double f = 0.1; while (isdigit((unsigned char)buf[p])) v += f * (buf[p++] - '0'), f *= 0.1; } return v; }
};

int n; ll L0, Bud; double Q;
vector<ll> O, Pin, Pout;
vector<float> S, R;           // n*n
vector<vector<int>> preds, succs;
vector<int> lo, hi;           // 0-based window after propagation
ll constOut = 0;

struct XR { uint64_t x; uint32_t operator()() { x ^= x << 7; x ^= x >> 9; return (uint32_t)x; }
    int ri(int m) { return (int)(((uint64_t)(*this)() * (uint32_t)m) >> 32); }
    double u() { return ((*this)() + 0.5) / 4294967296.0; } };

struct Eval { ll C; double G, E; };
Eval evalp(const vector<int>& p) {
    Eval z{0, 0, 0}; ll t = L0;
    for (int k = 0; k < n; k++) { int u = p[k]; z.C += Pin[u] * t + Pout[u] * O[u]; t += O[u];
        if (k) { z.G += S[p[k-1]*n+u]; z.E += R[p[k-1]*n+u]; } }
    return z;
}
double fobj(const Eval& z) { return log(max(1e-9, Q + z.G)) - (double)z.C / Bud - 0.002 * z.E; }
double points(const Eval& z) { double U = Q + 100.0 * (n - 1); return 100.0 * (U > 0 ? (Q + z.G) / U : 1) * exp(-(double)z.C / Bud - 0.002 * z.E); }
bool feasible(const vector<int>& p) {
    if ((int)p.size() != n) return false;
    vector<int> ps(n, -1);
    for (int k = 0; k < n; k++) { if (p[k] < 0 || p[k] >= n || ps[p[k]] >= 0) return false; ps[p[k]] = k; }
    for (int u = 0; u < n; u++) { if (ps[u] < lo[u] || ps[u] > hi[u]) return false; for (int v : succs[u]) if (ps[u] >= ps[v]) return false; }
    return evalp(p).C <= Bud;
}

// key-based list scheduling with EDF feasibility lookahead
vector<int> construct(const vector<double>& key) {
    vector<int> p; vector<char> done(n, 0); vector<int> indeg(n);
    for (int u = 0; u < n; u++) indeg[u] = preds[u].size();
    vector<int> byL(n); iota(byL.begin(), byL.end(), 0);
    sort(byL.begin(), byL.end(), [&](int a, int b) { return lo[a] < lo[b]; });
    vector<int> heap;
    auto restOK = [&](int k) {
        heap.clear(); size_t ptr = 0; auto cmp = [&](int a, int b) { return hi[a] > hi[b]; };
        for (int pos = k; pos < n; pos++) {
            while (ptr < byL.size() && lo[byL[ptr]] <= pos) { int u = byL[ptr++]; if (!done[u]) { heap.push_back(u); push_heap(heap.begin(), heap.end(), cmp); } }
            if (heap.empty()) return false; pop_heap(heap.begin(), heap.end(), cmp); int u = heap.back(); heap.pop_back(); if (hi[u] < pos) return false;
        }
        return true;
    };
    for (int k = 0; k < n; k++) {
        vector<int> cand;
        int urgent = -1;
        for (int u = 0; u < n; u++) if (!done[u] && indeg[u] == 0 && lo[u] <= k) { cand.push_back(u); if (hi[u] <= k && (urgent < 0 || hi[u] < hi[urgent])) urgent = u; }
        if (cand.empty()) return {};
        int pick = urgent;
        if (pick < 0) {
            sort(cand.begin(), cand.end(), [&](int a, int b) { return key[a] < key[b]; });
            for (size_t t = 0; t < cand.size() && t < 12; t++) { done[cand[t]] = 1; bool ok = restOK(k + 1); done[cand[t]] = 0; if (ok) { pick = cand[t]; break; } }
            if (pick < 0) { pick = cand[0]; for (int u : cand) if (hi[u] < hi[pick]) pick = u; }
        }
        done[pick] = 1; p.push_back(pick); for (int v : succs[pick]) indeg[v]--;
    }
    return p;
}

// ---------------- Balas-Simonetti DP ----------------
// maximise sum lam*S - 0.002R - C/B over reorders of p where p[i] precedes p[j] whenever j >= i+K.
vector<int> bsdp(const vector<int>& p, int K, double lam, double costW) {
    const int MB = 1 << (K - 1), NL = 2 * K + 1; // last offsets: -K..K-1 -> 0..2K-1, 2K = none
    const int LAY = K + 1;
    vector<double> val((size_t)LAY * MB * NL, -1e30);
    vector<unsigned char> par((size_t)(n + 1) * MB * NL, 255);
    vector<int> ps(n); for (int i = 0; i < n; i++) ps[p[i]] = i;
    vector<ll> prefO(n + 1, 0); for (int i = 0; i < n; i++) prefO[i + 1] = prefO[i] + O[p[i]];
    vector<float> W((size_t)n * n);
    for (size_t i = 0; i < (size_t)n * n; i++) W[i] = (float)(lam * S[i] - 0.002 * R[i]);
    // pred mask: for element at index i, which indices i-d (d=1..K-1) are preds; also flag if pred at distance >=K? (feasible p => fine)
    vector<uint32_t> pm(n, 0);
    for (int i = 0; i < n; i++) for (int u : preds[p[i]]) { int d = i - ps[u]; if (d >= 1 && d < K) pm[i] |= 1u << (d - 1); }
    auto V = [&](int j, int m, int l) -> double& { return val[((size_t)(j % LAY) * MB + m) * NL + l]; };
    auto P = [&](int j, int m, int l) -> unsigned char& { return par[((size_t)j * MB + m) * NL + l]; };
    V(0, 0, 2 * K) = 0;
    vector<ll> sumO(MB);
    for (int j = 0; j < n; j++) {
        // clear layer j+K (will be written by transitions from j..)
        int clr = j + K; if (clr <= n) { double* b = &val[(size_t)(clr % LAY) * MB * NL]; fill(b, b + (size_t)MB * NL, -1e30); }
        int wlen = min(K, n - j); // indices j..j+wlen-1 available
        int mlim = 1 << (wlen - 1);
        sumO[0] = 0;
        for (int m = 1; m < mlim; m++) { int b = __builtin_ctz(m); sumO[m] = sumO[m & (m - 1)] + O[p[j + 1 + b]]; }
        for (int m = 0; m < mlim; m++) {
            int k = j + __builtin_popcount(m);
            ll T = L0 + prefO[j] + sumO[m];
            for (int lo_ = 0; lo_ < NL; lo_++) {
                double cv = V(j, m, lo_);
                if (cv < -1e29) continue;
                int last = (lo_ == 2 * K) ? -1 : p[j + lo_ - K];
                // choose index i in [j, j+wlen)
                for (int d = 0; d < wlen; d++) {
                    if (d > 0 && (m >> (d - 1) & 1)) continue;
                    int i = j + d, x = p[i];
                    if (k < lo[x] || k > hi[x]) continue;
                    // preds: those at index >= j must be placed (in m); index j itself unplaced -> bad if d>0
                    uint32_t need = pm[i]; // bit e-1 => index i-e
                    bool ok = true;
                    for (uint32_t q = need; q; q &= q - 1) { int e = __builtin_ctz(q) + 1; int idx = i - e; if (idx < j) continue; if (idx == j) { ok = false; break; } if (!(m >> (idx - j - 1) & 1)) { ok = false; break; } }
                    if (!ok) continue;
                    double nv = cv - costW * (double)(Pin[x] * T) / (double)Bud + (last >= 0 ? (double)W[(size_t)last * n + x] : 0.0);
                    int nj, nm;
                    if (d == 0) { int sh = __builtin_ctz(~m); nj = j + 1 + sh; nm = (sh >= K - 1) ? 0 : (m >> (sh + 1)); }
                    else { nj = j; nm = m | (1 << (d - 1)); }
                    int nl = i - nj + K;
                    double& tv = V(nj, nm, nl);
                    if (nv > tv) { tv = nv; P(nj, nm, nl) = (unsigned char)lo_; }
                }
            }
        }
    }
    // end
    int bl = -1; double bv = -1e30;
    for (int l = 0; l < NL; l++) if (V(n, 0, l) > bv) { bv = V(n, 0, l); bl = l; }
    if (bl < 0) return {};
    // backtrack
    vector<int> q; int j = n, m = 0, l = bl;
    while (!(j == 0 && m == 0 && l == 2 * K)) {
        int i = j + l - K; q.push_back(p[i]);
        int pl = P(j, m, l);
        // previous state: remove index i from placed set {<j} U m
        int pj, pmk;
        if (i < j) { // i was the min-unplaced before: previous j = i, mask = bits for (i, j) all set (since all < j placed) + m shifted
            pj = i; int sh = j - i - 1; // indices i+1..j-1 placed -> bits 0..sh-1
            pmk = ((1 << sh) - 1) | (sh < K - 1 ? (m << sh) : 0);
            pmk &= (1 << (K - 1)) - 1;
            // indices j+1.. -> bits relative to i: (idx - i - 1); idx=j -> bit sh is unplaced (j unplaced) ok; m bit b -> idx j+1+b -> bit sh+1+b
            pmk = ((1 << sh) - 1) | ((m << (sh + 1)) & ((1 << (K - 1)) - 1));
        } else { pj = j; pmk = m & ~(1 << (i - j - 1)); }
        j = pj; m = pmk; l = pl;
        if ((int)q.size() > n) return {};
    }
    reverse(q.begin(), q.end());
    if ((int)q.size() != n) return {};
    return q;
}

// Exhaustive first/best-improvement over all adjacent-block swaps [a,b)[b,c) -> [b,c)[a,b)
// (or-3opt without reversal, any lengths, any distance). Exact objective check.
int blockLS(vector<int>& p, double tlim, int maxPass = 1000) {
    vector<ll> PO(n + 1), PP(n + 1);
    int moves = 0;
    vector<int> ps(n);
    for (int pass = 0; pass < maxPass; pass++) {
        for (int k = 0; k < n; k++) { PO[k + 1] = PO[k] + O[p[k]]; PP[k + 1] = PP[k] + Pin[p[k]]; ps[p[k]] = k; }
        Eval z = evalp(p); double lam = 1.0 / (Q + z.G), invB = 1.0 / Bud;
        auto wv = [&](int a, int b) { return lam * S[(size_t)a * n + b] - 0.002 * R[(size_t)a * n + b]; };
        double bestD = 1e-12; int ba = -1, bb = -1, bc = -1;
        for (int a = 0; a < n; a++) {
            if (now() > tlim) return moves;
            int x = a ? p[a - 1] : -1, a1 = p[a];
            for (int b = a + 1; b < n; b++) {
                int a2 = p[b - 1], b1 = p[b];
                double base = -wv(a2, b1) + (x >= 0 ? -wv(x, a1) + wv(x, b1) : 0);
                // window feasibility for A shifting right by (c-b): need max over A of (k - hi) ... precompute slackA = min(hi[p[k]]-k) over A
                for (int c = b + 1; c <= n; c++) {
                    int b2 = p[c - 1], y = c < n ? p[c] : -1;
                    double d = base + wv(b2, a1) + (y >= 0 ? wv(a2, y) - wv(b2, y) : 0);
                    ll dc = (PO[c] - PO[b]) * (PP[b] - PP[a]) - (PO[b] - PO[a]) * (PP[c] - PP[b]);
                    d -= dc * invB;
                    if (d > bestD) {
                        if (z.C + dc > Bud) continue;
                        int la = b - a, lb = c - b; bool ok = true;
                        for (int k = a; k < b && ok; k++) if (k + lb > hi[p[k]]) ok = false;
                        for (int k = b; k < c && ok; k++) if (k - la < lo[p[k]]) ok = false;
                        for (int k = b; k < c && ok; k++) for (int u : preds[p[k]]) if (ps[u] >= a && ps[u] < b) { ok = false; break; }
                        if (!ok) continue;
                        bestD = d; ba = a; bb = b; bc = c;
                    }
                }
            }
        }
        if (ba < 0) break;
        vector<int> q = p; rotate(q.begin() + ba, q.begin() + bb, q.begin() + bc);
        if (fobj(evalp(q)) <= fobj(z)) break;
        p = q; moves++;
    }
    return moves;
}


// ---------------- Ruin & recreate LNS ----------------
struct LNSStat { long long iters = 0, acc = 0, imp = 0; };
void lns(vector<int>& p, double tEnd, XR& rng, double T0s, double T1s, int kmin, int kmax, LNSStat& st, vector<int>& bestOut, double& bestF) {
    Eval cur = evalp(p); double fcur = fobj(cur);
    vector<int> q; q.reserve(n); vector<int> rem; vector<char> isRem(n, 0);
    vector<ll> PO(n + 2), PP(n + 2); vector<int> pos(n);
    double tStart = now(), T = 0;
    while (true) {
        if ((st.iters & 15) == 0) { double e = now(); if (e >= tEnd) break; double fr = (e - tStart) / max(1e-9, tEnd - tStart); T = T0s * pow(T1s / T0s, fr) / (Q + cur.G); }
        st.iters++;
        int k = kmin + rng.ri(kmax - kmin + 1); if (k >= n) k = n - 1;
        rem.clear();
        int mode = rng.ri(3);
        if (mode == 0) { // random elements
            while ((int)rem.size() < k) { int u = rng.ri(n); if (!isRem[u]) { isRem[u] = 1; rem.push_back(u); } }
        } else if (mode == 1) { // segment
            int s = rng.ri(n - k + 1); for (int i = s; i < s + k; i++) { isRem[p[i]] = 1; rem.push_back(p[i]); }
        } else { // a few short segments in a window
            int center = rng.ri(n), span = 3 * k + 20;
            while ((int)rem.size() < k) { int i = center - span / 2 + rng.ri(span); if (i < 0 || i >= n) continue; int len = 1 + rng.ri(3);
                for (int t = i; t < min(n, i + len) && (int)rem.size() < k; t++) if (!isRem[p[t]]) { isRem[p[t]] = 1; rem.push_back(p[t]); } }
        }
        q.clear(); for (int u : p) if (!isRem[u]) q.push_back(u);
        // shuffle insertion order
        for (int i = (int)rem.size() - 1; i > 0; i--) swap(rem[i], rem[rng.ri(i + 1)]);
        bool fail = false;
        double lam = 1.0 / (Q + cur.G), invB = 1.0 / Bud;
        for (int x : rem) {
            int m = q.size();
            PO[0] = 0; PP[0] = 0; for (int i = 0; i < m; i++) { PO[i + 1] = PO[i] + O[q[i]]; PP[i + 1] = PP[i] + Pin[q[i]]; pos[q[i]] = i; }
            int jlo = 0, jhi = m;
            for (int u : preds[x]) if (!isRem[u]) jlo = max(jlo, pos[u] + 1);
            for (int v : succs[x]) if (!isRem[v]) jhi = min(jhi, pos[v]);
            jlo = max(jlo, lo[x] - (n - 1 - m)); jhi = min(jhi, hi[x]);
            if (jlo > jhi) { fail = true; break; }
            double bv = -1e300; int bj = -1;
            const float* Sx = &S[(size_t)x * n]; const float* Rx = &R[(size_t)x * n];
            for (int j = jlo; j <= jhi; j++) {
                int a = j ? q[j - 1] : -1, b = j < m ? q[j] : -1;
                double d = 0;
                if (a >= 0) d += lam * S[(size_t)a * n + x] - 0.002 * R[(size_t)a * n + x];
                if (b >= 0) d += lam * Sx[b] - 0.002 * Rx[b];
                if (a >= 0 && b >= 0) d -= lam * S[(size_t)a * n + b] - 0.002 * R[(size_t)a * n + b];
                d -= (double)(Pin[x] * (L0 + PO[j]) + O[x] * (PP[m] - PP[j])) * invB;
                if (d > bv) { bv = d; bj = j; }
            }
            q.insert(q.begin() + bj, x); isRem[x] = 0;
        }
        for (int u : rem) isRem[u] = 0;
        if (fail) continue;
        if (!feasible(q)) continue;
        Eval z = evalp(q); double f = fobj(z);
        if (f >= fcur || f - fcur > T * log(rng.u())) {
            st.acc++; p = q; cur = z; fcur = f;
            if (f > bestF) { bestF = f; bestOut = q; st.imp++; }
        }
    }
}

// ---------------- Beam over Smith-time with exact inversion penalty ----------------
struct BSt { int f; uint64_t m0, m1; int last; double v; ll pen; uint64_t h; int par; };
vector<int> beamBuild(int BW, int KW, double lam, double noise, XR& rng, double tEnd, double alpha = 0) {
    KW = min(KW, 128);
    vector<int> sm(n), rk(n); iota(sm.begin(), sm.end(), 0);
    sort(sm.begin(), sm.end(), [&](int a, int b) { __int128 x = (__int128)O[a] * Pin[b], y = (__int128)O[b] * Pin[a]; return x != y ? x < y : a < b; });
    for (int r = 0; r < n; r++) rk[sm[r]] = r;
    // Smith cost (unconstrained) incl. constants
    ll cs = 0; { ll t = L0; for (int r = 0; r < n; r++) { int u = sm[r]; cs += Pin[u] * t + Pout[u] * O[u]; t += O[u]; } }
    ll penCap = Bud - cs; if (penCap < 0) return {};
    vector<uint64_t> Z(n); { XR z{777}; for (auto& v : Z) v = ((uint64_t)z() << 32) ^ z(); }
    vector<vector<int>> byHi(n); for (int u = 0; u < n; u++) if (hi[u] >= 0 && hi[u] < n) byHi[hi[u]].push_back(u);
    vector<float> W((size_t)n * n); for (size_t i = 0; i < (size_t)n * n; i++) W[i] = (float)(lam * S[i] - 0.002 * R[i]);
    vector<double> bonus(n, 0.0);
    if (alpha > 0) for (int x = 0; x < n; x++) { vector<float> v; for (int y = 0; y < n; y++) if (y != x && abs(rk[y] - rk[x]) <= 100) v.push_back(W[(size_t)x * n + y]);
        int t = min<int>(3, v.size()); partial_sort(v.begin(), v.begin() + t, v.end(), greater<float>()); double sm2 = 0; for (int i = 0; i < t; i++) sm2 += v[i]; bonus[x] = alpha * sm2 / max(1, t); }
    auto placed = [&](const BSt& s, int y) { int r = rk[y]; if (r < s.f) return true; int d = r - s.f; if (d >= 128) return false; return d < 64 ? (bool)(s.m0 >> d & 1) : (bool)(s.m1 >> (d - 64) & 1); };
    vector<vector<BSt>> layers(n + 1);
    layers[0].push_back({0, 0, 0, -1, 0.0, 0, 0, -1});
    struct Ch { double v; int pi; int x; ll pen; uint64_t key; double sc; };
    vector<Ch> ch; unordered_set<uint64_t> seen;
    const double invB = 1.0 / Bud;
    for (int k = 0; k < n; k++) {
        if (now() > tEnd) return {};
        ch.clear();
        auto& L = layers[k];
        for (int pi = 0; pi < (int)L.size(); pi++) {
            const BSt& s = L[pi];
            // forced / dead
            int forced = -1; bool dead = false;
            for (int y : byHi[k]) if (!placed(s, y)) { if (forced >= 0) { dead = true; break; } forced = y; }
            if (dead) continue;
            ll sO = 0, sP = 0; // placed sums in [f, r)
            int rmax = min(n, s.f + KW);
            for (int r = s.f; r < rmax; r++) {
                int d = r - s.f; bool pl = d < 64 ? (s.m0 >> d & 1) : (s.m1 >> (d - 64) & 1);
                int x = sm[r];
                if (pl) { sO += O[x]; sP += Pin[x]; continue; }
                if (forced >= 0 && x != forced) continue;
                if (lo[x] > k || hi[x] < k) continue;
                bool ok = true; for (int u : preds[x]) if (!placed(s, u)) { ok = false; break; }
                if (!ok) continue;
                ll hO = (r > s.f ? 0 : 0); (void)hO;
                // holes below r in window: ranks [f,r) unplaced
                // prefix sums over smith ranks
                ll OH = 0, PH = 0; // computed via running totals
                // running totals of all in [f,r): accumulate lazily
                (void)OH; (void)PH;
                ch.push_back({0, pi, x, 0, 0, 0});
                Ch& c = ch.back();
                c.pen = r; // temp store rank
                (void)sO; (void)sP;
            }
            // second pass to compute penalties efficiently
            {
                ll aO = 0, aP = 0, pO = 0, pP = 0; int r = s.f; size_t first = ch.size();
                // find children of this state at the tail
                while (first > 0 && ch[first - 1].pi == pi) first--;
                for (size_t ci = first; ci < ch.size(); ci++) {
                    int rr = (int)ch[ci].pen;
                    while (r < rr) { int y = sm[r]; int d = r - s.f; bool pl = d < 64 ? (s.m0 >> d & 1) : (s.m1 >> (d - 64) & 1); if (!pl) { aO += O[y]; aP += Pin[y]; } r++; }
                    int x = ch[ci].x;
                    ll pen = O[x] * aP - Pin[x] * aO;
                    ch[ci].pen = s.pen + pen;
                    double v = s.v + (s.last >= 0 ? (double)W[(size_t)s.last * n + x] : 0.0) - (double)pen * invB;
                    if (noise > 0) v += noise * lam * (rng.u() - 0.5);
                    ch[ci].v = v; ch[ci].sc = v + bonus[x]; ch[ci].key = (s.h ^ Z[x]) * 0x9E3779B97F4A7C15ULL + (uint64_t)x;
                    (void)pO; (void)pP;
                }
            }
        }
        // drop over-budget
        size_t w = 0; for (auto& c : ch) if (c.pen <= penCap) ch[w++] = c; ch.resize(w);
        if (ch.empty()) return {};
        size_t keep = min(ch.size(), (size_t)BW * 2);
        nth_element(ch.begin(), ch.begin() + (keep - 1), ch.end(), [](const Ch& a, const Ch& b) { return a.sc > b.sc; });
        ch.resize(keep);
        sort(ch.begin(), ch.end(), [](const Ch& a, const Ch& b) { return a.sc > b.sc; });
        seen.clear();
        auto& NL = layers[k + 1];
        for (auto& c : ch) {
            if ((int)NL.size() >= BW) break;
            if (!seen.insert(c.key).second) continue;
            const BSt& s = L[c.pi];
            BSt t = s; t.last = c.x; t.v = c.v; t.pen = c.pen; t.h = s.h ^ Z[c.x]; t.par = c.pi;
            int d = rk[c.x] - s.f;
            if (d < 64) t.m0 |= 1ULL << d; else t.m1 |= 1ULL << (d - 64);
            // advance frontier
            while (t.m0 & 1) { t.m0 = (t.m0 >> 1) | (t.m1 << 63); t.m1 >>= 1; t.f++; }
            NL.push_back(t);
        }
    }
    auto& L = layers[n]; if (L.empty()) return {};
    int bi = 0; for (int i = 1; i < (int)L.size(); i++) if (L[i].v > L[bi].v) bi = i;
    vector<int> q(n); int idx = bi;
    for (int k = n; k >= 1; k--) { q[k - 1] = layers[k][idx].last; idx = layers[k][idx].par; }
    return q;
}

// ---------------- Beam v2: full placed-set bitset, candidates = first H holes + top-C successors ----------------
struct B2 { uint64_t b[8]; int f; int last; double v; ll pen; uint64_t h; double pot; };
vector<int> beam2(int BW, int H, int C, double lam, double tEnd, double alpha, XR& rng, double noise, double costW = 1.0, const vector<int>* elite = nullptr, double beta = 0) {
    vector<int> sm(n), rk(n); iota(sm.begin(), sm.end(), 0);
    sort(sm.begin(), sm.end(), [&](int a, int b) { __int128 x = (__int128)O[a] * Pin[b], y = (__int128)O[b] * Pin[a]; return x != y ? x < y : a < b; });
    for (int r = 0; r < n; r++) rk[sm[r]] = r;
    ll cs = 0; { ll t = L0; for (int r = 0; r < n; r++) { int u = sm[r]; cs += Pin[u] * t + Pout[u] * O[u]; t += O[u]; } }
    ll penCap = Bud - cs; if (penCap < 0) return {};
    vector<ll> PSO(n + 1, 0), PSP(n + 1, 0); for (int r = 0; r < n; r++) { PSO[r + 1] = PSO[r] + O[sm[r]]; PSP[r + 1] = PSP[r] + Pin[sm[r]]; }
    vector<uint64_t> Z(n); { XR z{777}; for (auto& v : Z) v = ((uint64_t)z() << 32) ^ z(); }
    vector<vector<int>> byHi(n); for (int u = 0; u < n; u++) if (hi[u] >= 0 && hi[u] < n) byHi[hi[u]].push_back(u);
    vector<float> W((size_t)n * n); for (size_t i = 0; i < (size_t)n * n; i++) W[i] = (float)(lam * S[i] - 0.002 * R[i]);
    if (elite && beta != 0) for (int k = 0; k + 1 < n; k++) W[(size_t)(*elite)[k] * n + (*elite)[k + 1]] += (float)(beta * lam);
    vector<int> top((size_t)n * C);
    { vector<int> id; for (int x = 0; x < n; x++) { id.resize(n); iota(id.begin(), id.end(), 0); id.erase(id.begin() + x);
        partial_sort(id.begin(), id.begin() + C, id.end(), [&](int a, int b) { return W[(size_t)x * n + a] > W[(size_t)x * n + b]; });
        for (int t = 0; t < C; t++) top[(size_t)x * C + t] = id[t]; } }
    vector<double> bonus(n, 0.0);
    if (alpha > 0) for (int x = 0; x < n; x++) { double s2 = 0; for (int t = 0; t < 3; t++) s2 += W[(size_t)x * n + top[(size_t)x * C + t]]; bonus[x] = alpha * s2 / 3; }
    vector<double> pot(n, 0.0);
    const double gam = envd("INDEP_GAM", 0.5);
    if (gam > 0) for (int x = 0; x < n; x++) {
        vector<float> a, b; for (int y = 0; y < n; y++) if (y != x) { a.push_back(W[(size_t)x * n + y]); b.push_back(W[(size_t)y * n + x]); }
        partial_sort(a.begin(), a.begin() + 3, a.end(), greater<float>()); partial_sort(b.begin(), b.begin() + 3, b.end(), greater<float>());
        pot[x] = gam * ((a[0] + a[1] + a[2]) + (b[0] + b[1] + b[2])) / 6.0; }
    auto isPl = [&](const B2& s, int r) { return (s.b[r >> 6] >> (r & 63)) & 1; };
    vector<B2> cur, nxt; cur.reserve(BW); nxt.reserve(BW);
    B2 s0; memset(&s0, 0, sizeof s0); s0.last = -1; cur.push_back(s0);
    vector<vector<pair<int, int>>> trace(n + 1);
    struct Ch { double v, sc; int pi, x; ll pen; uint64_t key; };
    vector<Ch> ch; unordered_set<uint64_t> seen; seen.reserve(BW * 4);
    vector<int> exR; vector<ll> exO, exP; vector<int> cands;
    const double invB = costW / Bud;
    for (int k = 0; k < n; k++) {
        if ((k & 7) == 0 && BW > 8 && now() > tEnd) BW = 8; // out of time: finish narrow instead of failing
        ch.clear();
        for (int pi = 0; pi < (int)cur.size(); pi++) {
            const B2& s = cur[pi];
            int forced = -1; bool dead = false;
            { int cnt = 0, best = -1;
              for (int d = 0; d < 4 && k + d < n && !dead; d++) {
                for (int y : byHi[k + d]) if (!isPl(s, rk[y])) { cnt++; if (best < 0) best = y; }
                if (cnt > d + 1) dead = true; else if (cnt == d + 1) { forced = best; break; } } }
            if (dead) continue;
            // extras: placed ranks >= f, with cumulative sums
            exR.clear(); exO.clear(); exP.clear(); ll co = 0, cp2 = 0;
            for (int wd = s.f >> 6; wd < 8; wd++) { uint64_t m = s.b[wd]; while (m) { int r = (wd << 6) + __builtin_ctzll(m); m &= m - 1; if (r < s.f) continue; exR.push_back(r); co += O[sm[r]]; cp2 += Pin[sm[r]]; exO.push_back(co); exP.push_back(cp2); } }
            cands.clear();
            if (forced >= 0) cands.push_back(forced);
            else {
                int cnt = 0; for (int r = s.f; r < n && cnt < (s.last < 0 ? 2 * H : H); r++) if (!isPl(s, r)) { cands.push_back(sm[r]); cnt++; }
                if (s.last >= 0) for (int t = 0; t < C; t++) { int y = top[(size_t)s.last * C + t]; if (!isPl(s, rk[y]) && rk[y] >= s.f) { bool dup = false; for (int z : cands) if (z == y) { dup = true; break; } if (!dup) cands.push_back(y); } }
            }
            for (int x : cands) {
                if (lo[x] > k || hi[x] < k) continue;
                bool ok = true; for (int u : preds[x]) if (!isPl(s, rk[u])) { ok = false; break; }
                if (!ok) continue;
                int r = rk[x];
                int j = int(lower_bound(exR.begin(), exR.end(), r) - exR.begin());
                ll plO = j ? exO[j - 1] : 0, plP = j ? exP[j - 1] : 0;
                ll hO = PSO[r] - PSO[s.f] - plO, hP = PSP[r] - PSP[s.f] - plP;
                ll pen = O[x] * hP - Pin[x] * hO;
                ll np_ = s.pen + pen; if (np_ > penCap) continue;
                double v = s.v + (s.last >= 0 ? (double)W[(size_t)s.last * n + x] : 0.0) - (double)pen * invB;
                double sc = v + bonus[x] - (s.pot + pot[x]); if (noise > 0) sc += noise * lam * (rng.u() - 0.5);
                ch.push_back({v, sc, pi, x, np_, (s.h ^ Z[x]) * 0x9E3779B97F4A7C15ULL + (uint64_t)x});
            }
        }
        if (ch.empty()) return {};
        size_t keep = min(ch.size(), (size_t)BW * 2);
        nth_element(ch.begin(), ch.begin() + (keep - 1), ch.end(), [](const Ch& a, const Ch& b) { return a.sc > b.sc; });
        ch.resize(keep);
        sort(ch.begin(), ch.end(), [](const Ch& a, const Ch& b) { return a.sc > b.sc; });
        seen.clear(); nxt.clear(); trace[k + 1].clear();
        for (auto& c : ch) {
            if ((int)nxt.size() >= BW) break;
            if (!seen.insert(c.key).second) continue;
            B2 t = cur[c.pi]; int r = rk[c.x];
            t.b[r >> 6] |= 1ULL << (r & 63); t.last = c.x; t.v = c.v; t.pen = c.pen; t.h ^= Z[c.x]; t.pot += pot[c.x];
            while (t.f < n && isPl(t, t.f)) t.f++;
            nxt.push_back(t); trace[k + 1].push_back({c.pi, c.x});
        }
        swap(cur, nxt);
    }
    int bi = 0; for (int i = 1; i < (int)cur.size(); i++) if (cur[i].v > cur[bi].v) bi = i;
    vector<int> q(n); int idx = bi;
    for (int k = n; k >= 1; k--) { q[k - 1] = trace[k][idx].second; idx = trace[k][idx].first; }
    return q;
}

int main() {
    now(); double limit = envd("INDEP_SECONDS", 4.6); gLimitForWall = limit;
    uint64_t seed = (uint64_t)envd("INDEP_SEED", 1);
    ios::sync_with_stdio(false);
    Rd rd;
    n = rd.li(); L0 = rd.li(); Bud = rd.li();
    O.resize(n); Pin.resize(n); Pout.resize(n); Q = 0;
    for (int i = 0; i < n; i++) { Q += rd.db(); O[i] = rd.li(); Pin[i] = rd.li(); Pout[i] = rd.li(); }
    S.resize((size_t)n * n); R.resize((size_t)n * n);
    for (auto& x : S) x = (float)rd.db();
    for (auto& x : R) x = (float)rd.db();
    int m = rd.li(); preds.assign(n, {}); succs.assign(n, {});
    for (int k = 0; k < m; k++) { int u = rd.li() - 1, v = rd.li() - 1; succs[u].push_back(v); preds[v].push_back(u); }
    lo.resize(n); hi.resize(n);
    for (int i = 0; i < n; i++) { lo[i] = rd.li() - 1; hi[i] = rd.li() - 1; }
    {   // propagate windows along precedence
        vector<int> deg(n), top; for (int i = 0; i < n; i++) { deg[i] = preds[i].size(); if (!deg[i]) top.push_back(i); }
        for (size_t t = 0; t < top.size(); t++) for (int v : succs[top[t]]) if (!--deg[v]) top.push_back(v);
        for (int u : top) for (int v : succs[u]) lo[v] = max(lo[v], lo[u] + 1);
        for (int t = n - 1; t >= 0; t--) for (int v : succs[top[t]]) hi[top[t]] = min(hi[top[t]], hi[v] - 1);
    }
    if (n == 1) { printf("1\n"); return 0; }
    vector<double> key(n); for (int i = 0; i < n; i++) key[i] = (double)O[i] / (double)Pin[i];
    vector<int> p = construct(key);
    if (p.empty() || !feasible(p)) {
        // fallback: EDF by hi
        vector<int> id(n); iota(id.begin(), id.end(), 0);
        vector<double> k2(n); for (int i = 0; i < n; i++) k2[i] = hi[i] * 1e6 + key[i];
        p = construct(k2);
    }
    XR rng{0x9E3779B97F4A7C15ULL ^ (seed * 0xD1B54A32D192ED03ULL)}; for (int i = 0; i < 10; i++) rng();

    vector<int> best = p; Eval bestE = evalp(p); bool bestOK = feasible(p);
    double bestF = bestOK ? fobj(bestE) : -1e300;
    auto consider = [&](const vector<int>& q) {
        if (!feasible(q)) return false; Eval z = evalp(q); double f = fobj(z);
        if (!bestOK || f > bestF) { best = q; bestE = z; bestF = f; bestOK = true; return true; } return false; };

    const int KDP = (int)envd("INDEP_K", 9);
    const double dpFrac = envd("INDEP_DPFRAC", 0.0);
    if (const char* fn = getenv("INDEP_POLISH")) { // polish-only mode: read permutation, run DP rounds
        FILE* f = fopen(fn, "r"); vector<int> q(n); for (int i = 0; i < n; i++) { if (fscanf(f, "%d", &q[i]) != 1) return 3; q[i]--; } fclose(f);
        if (!feasible(q)) { fprintf(stderr, "init infeasible\n"); return 3; }
        best = q; bestE = evalp(q); bestF = fobj(bestE); double f0 = bestF, pt0 = points(bestE);
        if (getenv("INDEP_BLS")) { double t0 = now(); int mv = blockLS(q, 30.0); consider(q); fprintf(stderr, "blockLS moves=%d %.2fs pts=%.6f\n", mv, now() - t0, points(bestE)); }
        for (int round = 0; round < 20; round++) {
            double t0 = now(); vector<int> r = bsdp(best, KDP, 1.0 / (Q + bestE.G), 1.0);
            bool imp = !r.empty() && consider(r);
            fprintf(stderr, "round %d K=%d %.3fs imp=%d pts=%.6f\n", round, KDP, now() - t0, (int)imp, points(bestE));
            if (!imp) break;
        }
        fprintf(stderr, "polish: %.6f -> %.6f (%+.4f%%)\n", pt0, points(bestE), 100 * (points(bestE) / pt0 - 1));
        (void)f0;
        string out; for (int k = 0; k < n; k++) { out += to_string(best[k] + 1); out += (k + 1 == n ? '\n' : ' '); }
        fputs(out.c_str(), stdout); return 0;
    }
    if (getenv("INDEP_DEBUG")) fprintf(stderr, "preDP t=%.3f\n", now());
    // Initial DP improve from Smith start (several lambda iterations)
    {
        Eval z = evalp(p);
        for (int it = 0; it < 2; it++) {
            double lam = 1.0 / (Q + max(z.G, 50.0 * (n - 1)));
            vector<int> q = bsdp(p, KDP, lam, 1.0);
            if (q.empty() || !feasible(q)) break;
            p = q; z = evalp(p); consider(p);
        }
    }
    if (int BW = (int)envd("INDEP_BEAM", 800)) {
        double Gest = envd("INDEP_GEST", 88.0) * (n - 1);
        int KW = (int)envd("INDEP_KW", 128);
        double bfrac = envd("INDEP_BFRAC", 0.45);
        double tb0 = now(); if (getenv("INDEP_DEBUG")) fprintf(stderr, "prebeam t=%.3f\n", tb0);
        int rounds = 0; double costW = 1.0;
        for (int it = 0; it < (int)envd("INDEP_BIT", 1); it++) {
            vector<int> q;
            if (envd("INDEP_B2", 1) > 0) { for (int tr = 0; tr < 6 && q.empty() && now() < limit * bfrac; tr++) { q = beam2(BW, (int)envd("INDEP_H", 8), (int)envd("INDEP_C", 24), 1.0 / (Q + Gest), limit * bfrac, envd("INDEP_BALPHA", 0.0), rng, 0.0, costW); if (q.empty()) costW *= 1.25; } }
            else q = envd("INDEP_B2", 1) > 0 ? q
                                                  : beamBuild(BW, KW, 1.0 / (Q + Gest), 0.0, rng, limit * bfrac, envd("INDEP_BALPHA", 0.0));
            if (q.empty()) break;
            rounds++;
            bool fe = feasible(q); Eval z = evalp(q);
            if (getenv("INDEP_DEBUG")) fprintf(stderr, "beam it%d feas=%d pts=%.4f G=%.0f cw=%.2f t=%.2f\n", it, (int)fe, points(z), z.G, costW, now() - tb0);
            if (fe) { consider(q); }
            Gest = z.G;
        }
        p = best;
    }

    // ---------------- SA ----------------
    vector<int> ps(n); vector<ll> PO(n + 1), PP(n + 1); vector<double> PG(n + 1), PE(n + 1);
    auto rebuild = [&](int a, int c) { for (int k = a; k < c; k++) { ps[p[k]] = k; PO[k + 1] = PO[k] + O[p[k]]; PP[k + 1] = PP[k] + Pin[p[k]]; } };
    rebuild(0, n);
    Eval cur = evalp(p);
    // weights
    vector<float> W((size_t)n * n);
    double lam = 1.0 / (Q + cur.G);
    vector<float> WT((size_t)n * n);
    auto buildW = [&]() { for (size_t i = 0; i < (size_t)n * n; i++) W[i] = (float)(lam * S[i] - 0.002 * R[i]);
        for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) WT[(size_t)b * n + a] = W[(size_t)a * n + b]; };
    buildW();
    const int CK = (int)envd("INDEP_CK", 10);
    // candidate successors by W, among those whose Smith key rank is near
    vector<int> rk(n); { vector<int> so(n); iota(so.begin(), so.end(), 0); sort(so.begin(), so.end(), [&](int a, int b) { return key[a] < key[b]; }); for (int i = 0; i < n; i++) rk[so[i]] = i; }
    const int RBAND = (int)envd("INDEP_RBAND", 150);
    vector<int> cs((size_t)n * CK), cp((size_t)n * CK);
    {
        vector<int> id;
        for (int u = 0; u < n; u++) {
            id.clear(); for (int v = 0; v < n; v++) if (v != u && abs(rk[u] - rk[v]) <= RBAND) id.push_back(v);
            int k = min<int>(CK, id.size());
            partial_sort(id.begin(), id.begin() + k, id.end(), [&](int a, int b) { return W[(size_t)u * n + a] > W[(size_t)u * n + b]; });
            for (int t = 0; t < CK; t++) cs[(size_t)u * CK + t] = id[min(t, k - 1)];
            id.clear(); for (int v = 0; v < n; v++) if (v != u && abs(rk[u] - rk[v]) <= RBAND) id.push_back(v);
            partial_sort(id.begin(), id.begin() + k, id.end(), [&](int a, int b) { return W[(size_t)a * n + u] > W[(size_t)b * n + u]; });
            for (int t = 0; t < CK; t++) cp[(size_t)u * CK + t] = id[min(t, k - 1)];
        }
    }
    bool hasP = m > 0;
    vector<int> stamp(n, 0); int stp = 0;
    auto w = [&](int a, int b) -> double { return (a < 0 || b < 0) ? 0.0 : (double)W[(size_t)a * n + b]; };
    // delta of swapping blocks A=[a,b), B=[b,c) -> B A
    auto dEdge = [&](const vector<float>& M, int a, int b, int c) -> double {
        int x = a ? p[a - 1] : -1, a1 = p[a], a2 = p[b - 1], b1 = p[b], b2 = p[c - 1], y = c < n ? p[c] : -1;
        double d = (double)M[(size_t)b2 * n + a1] - M[(size_t)a2 * n + b1];
        if (x >= 0) d += (double)M[(size_t)x * n + b1] - M[(size_t)x * n + a1];
        if (y >= 0) d += (double)M[(size_t)a2 * n + y] - M[(size_t)b2 * n + y];
        return d;
    };
    auto dCost = [&](int a, int b, int c) -> ll { return (PO[c] - PO[b]) * (PP[b] - PP[a]) - (PO[b] - PO[a]) * (PP[c] - PP[b]); };
    auto okMove = [&](int a, int b, int c) -> bool {
        int la = b - a, lb = c - b;
        for (int k = a; k < b; k++) if (k + lb > hi[p[k]]) return false;
        for (int k = b; k < c; k++) if (k - la < lo[p[k]]) return false;
        if (!hasP) return true;
        ++stp;
        if (la <= lb) { for (int k = a; k < b; k++) stamp[p[k]] = stp; for (int k = b; k < c; k++) for (int u : preds[p[k]]) if (stamp[u] == stp) return false; }
        else { for (int k = b; k < c; k++) stamp[p[k]] = stp; for (int k = a; k < b; k++) for (int v : succs[p[k]]) if (stamp[v] == stp) return false; }
        return true;
    };
    auto apply = [&](int a, int b, int c, ll dc) {
        cur.G += dEdge(S, a, b, c); cur.E += dEdge(R, a, b, c); cur.C += dc;
        rotate(p.begin() + a, p.begin() + b, p.begin() + c); rebuild(a, c);
    };

    const double T0 = envd("INDEP_T0", 15.0), T1 = envd("INDEP_T1", 1.5); // in S units
    const int DMAX = (int)envd("INDEP_D", 150), LMAX = (int)envd("INDEP_L", 8);
    const bool hbMode = envd("INDEP_HB", 1) > 0;
    const double pRev = envd("INDEP_PREV", 0.0); const int LREV = (int)envd("INDEP_LREV", 30);
    const double pEx = envd("INDEP_PEX", 0.0); const int LX = (int)envd("INDEP_LX", 3), DX = (int)envd("INDEP_DX", 60);
    vector<int> exBuf;
    vector<float> gtab(4096); { XR g2{12345}; for (auto& v : gtab) v = (float)(-log(-log(g2.u()))); }
    auto gumb = [&](XR& r) { return (double)gtab[r() & 4095]; };
    const double pGuided = envd("INDEP_PG", 0.5), pLong = envd("INDEP_PLONG", 0.2);
    const int LB = max(2, (int)(envd("INDEP_LB", 0.15) * n));
    const double lnsFrac = envd("INDEP_LNS", 0.0), polishRes = 0.05;
    const int cycles = (int)envd("INDEP_RECOMB", 0);
    const double gStart = now(), gEnd = getenv("INDEP_NOSA") ? 0.0 : gStart + (limit - polishRes - gStart) * (1.0 - lnsFrac);
    double T0c = T0, T1c = T1;
    double tStart = now(), saEnd = 0;
    double T = T0, invB = 1.0 / Bud;
    long long it = 0, acc = 0;
    vector<int> bestSA = p; double bestSAf = fobj(cur);
    int recombWins = 0;
    for (int cyc = 0; cyc <= cycles; cyc++) {
    double firstFrac = envd("INDEP_FIRST", 0.4);
    saEnd = cycles == 0 ? gEnd : gStart + (gEnd - gStart) * (cyc == 0 ? firstFrac : firstFrac + (1 - firstFrac) * cyc / cycles);
    if (cyc > 0) {
        double bf = fobj(evalp(best));
        vector<int> q = beam2((int)envd("INDEP_RBW", 500), (int)envd("INDEP_H", 8), (int)envd("INDEP_C", 24), 1.0 / (Q + evalp(best).G), saEnd, 0.0, rng, envd("INDEP_RNOISE", 0.0), 1.0, &best, envd("INDEP_BETA", 8.0));
        if (getenv("INDEP_DEBUG")) fprintf(stderr, "cyc%d beam=%.4f best=%.4f\n", cyc, q.empty() ? -1.0 : points(evalp(q)), points(evalp(best)));
        if (!q.empty() && feasible(q)) { p = q; consider(q); } else p = best;
        rebuild(0, n); cur = evalp(p); lam = 1.0 / (Q + cur.G); buildW();
        T0c = envd("INDEP_RT0", 6.0); T1c = T1;
        if (fobj(evalp(best)) > bf + 1e-12) recombWins++;
    }
    tStart = now(); it = 0; bestSA = p; bestSAf = fobj(cur);
    while (true) {
        if ((it & 1023) == 0) {
            double e = now(); if (e >= saEnd) break;
            double fr = (e - tStart) / max(1e-9, saEnd - tStart);
            T = T0c * pow(T1c / T0c, fr) * lam; // f-units
            if ((it & ((1 << 18) - 1)) == 0 && it) { cur = evalp(p); double nl = 1.0 / (Q + cur.G); if (fabs(nl - lam) > 1e-3 * lam) { lam = nl; buildW(); } }
        }
        it++;
        int a, b, c;
        int len = 1 + rng.ri(LMAX); // short block length
        if (pRev > 0 && rng.u() < pRev) {
            int len = 2 + rng.ri(LREV - 1); if (len > n) continue;
            int i = rng.ri(n - len + 1), j = i + len;
            int x = i ? p[i - 1] : -1, y = j < n ? p[j] : -1;
            auto rv = [&](const float* M) -> double {
                auto g = [&](int u, int v) -> double { return (u < 0 || v < 0) ? 0.0 : (double)M[(size_t)u * n + v]; };
                double d = g(x, p[j - 1]) + g(p[i], y) - g(x, p[i]) - g(p[j - 1], y);
                for (int k = i; k + 1 < j; k++) d += (double)M[(size_t)p[k + 1] * n + p[k]] - M[(size_t)p[k] * n + p[k + 1]];
                return d; };
            ll so = 0, sp = 0, dc = 0;
            for (int k = i; k < j; k++) { int u = p[k]; dc += O[u] * sp - Pin[u] * so; so += O[u]; sp += Pin[u]; }
            if (cur.C + dc > Bud) continue;
            double dd = rv(W.data()) - (double)dc * invB;
            if (dd < 0 && dd < T * log(rng.u())) continue;
            bool ok = true;
            for (int k = i; k < j && ok; k++) { int np_ = i + j - 1 - k; if (np_ < lo[p[k]] || np_ > hi[p[k]]) ok = false; }
            if (ok && hasP) { ++stp; for (int k = i; k < j; k++) stamp[p[k]] = stp; for (int k = i; k < j && ok; k++) for (int v2 : succs[p[k]]) if (stamp[v2] == stp) { ok = false; break; } }
            if (!ok) continue;
            cur.G += rv(S.data()); cur.E += rv(R.data()); cur.C += dc;
            reverse(p.begin() + i, p.begin() + j); rebuild(i, j); acc++;
            if (dd > 0) { double f = log(Q + cur.G) - (double)cur.C * invB - 0.002 * cur.E; if (f > bestSAf) { bestSAf = f; bestSA = p; } }
            continue;
        }
        if (rng.u() < pEx) {
            // block exchange A M B -> B M A
            int la = 1 + rng.ri(LX), lb = 1 + rng.ri(LX), lm = rng.ri(DX + 1);
            if (la + lb + lm > n) continue;
            int a0 = rng.ri(n - la - lb - lm + 1), b0 = a0 + la, c0 = b0 + lm, d0 = c0 + lb;
            ll OA = PO[b0] - PO[a0], PA = PP[b0] - PP[a0], OM = PO[c0] - PO[b0], PM = PP[c0] - PP[b0], OB = PO[d0] - PO[c0], PB = PP[d0] - PP[c0];
            ll dc = (OB * PM + OB * PA + OM * PA) - (OA * PM + OA * PB + OM * PB);
            if (cur.C + dc > Bud) continue;
            int x = a0 ? p[a0 - 1] : -1, a1 = p[a0], a2 = p[b0 - 1], b1 = p[c0], b2 = p[d0 - 1], y = d0 < n ? p[d0] : -1;
            auto ex = [&](const float* M) -> double {
                auto g = [&](int u, int v) -> double { return (u < 0 || v < 0) ? 0.0 : (double)M[(size_t)u * n + v]; };
                double d;
                if (lm == 0) d = g(x, b1) + g(b2, a1) + g(a2, y) - g(x, a1) - g(a2, b1) - g(b2, y);
                else { int m1 = p[b0], m2 = p[c0 - 1]; d = g(x, b1) + g(b2, m1) + g(m2, a1) + g(a2, y) - g(x, a1) - g(a2, m1) - g(m2, b1) - g(b2, y); }
                return d; };
            double dd = ex(W.data()) - (double)dc * invB;
            if (dd < 0 && dd < T * log(rng.u())) continue;
            // feasibility: new layout B M A
            bool ok = true;
            for (int k = a0; k < b0 && ok; k++) { int np_ = k + lb + lm; if (np_ > hi[p[k]]) ok = false; }
            for (int k = b0; k < c0 && ok; k++) { int np_ = k + lb - la; if (np_ < lo[p[k]] || np_ > hi[p[k]]) ok = false; }
            for (int k = c0; k < d0 && ok; k++) { int np_ = k - la - lm; if (np_ < lo[p[k]]) ok = false; }
            if (!ok) continue;
            vector<int>& tmp = exBuf; tmp.assign(p.begin() + c0, p.begin() + d0); tmp.insert(tmp.end(), p.begin() + b0, p.begin() + c0); tmp.insert(tmp.end(), p.begin() + a0, p.begin() + b0);
            if (hasP) { ++stp; for (int k = 0; k < (int)tmp.size() && ok; k++) { int u = tmp[k]; for (int pr : preds[u]) { int pp = ps[pr]; if (pp >= a0 && pp < d0 && stamp[pr] != stp) { ok = false; break; } } stamp[u] = stp; } }
            if (!ok) continue;
            cur.G += ex(S.data()); cur.E += ex(R.data()); cur.C += dc;
            copy(tmp.begin(), tmp.end(), p.begin() + a0); rebuild(a0, d0); acc++;
            if (dd > 0) { double f = log(Q + cur.G) - (double)cur.C * invB - 0.002 * cur.E; if (f > bestSAf) { bestSAf = f; bestSA = p; } }
            continue;
        }
        if (hbMode) {
            // heat-bath: block [i,i+len), scan all destinations within D, Gumbel-max sample
            int i;
            if (rng.u() < pGuided) { int v = rng.ri(n); int u = cp[(size_t)v * CK + rng.ri(CK)]; i = ps[v]; (void)u; }
            else i = rng.ri(n);
            if (i + len > n) len = n - i;
            int x1 = p[i], xl = p[i + len - 1], pa = i ? p[i - 1] : -1, nb = i + len < n ? p[i + len] : -1;
            double rmv = 0; if (pa >= 0) rmv -= w(pa, x1); if (nb >= 0) rmv -= w(xl, nb); if (pa >= 0 && nb >= 0) rmv += w(pa, nb);
            ll OX = PO[i + len] - PO[i], PX = PP[i + len] - PP[i];
            int slR = INT_MAX, slL = INT_MAX; // how far block may move right/left by windows
            ++stp; for (int k = i; k < i + len; k++) { slR = min(slR, hi[p[k]] - k); slL = min(slL, k - lo[p[k]]); stamp[p[k]] = stp; }
            double bestV = T * gumb(rng), dBest = 0; int bj = -1; ll bdc = 0;
            const float* rowX1 = &WT[(size_t)x1 * n]; const float* rowXl = &W[(size_t)xl * n];
            { ll dc = 0; int jm = min(n - 1, i + len - 1 + DMAX);
              for (int j = i + len; j <= jm; j++) {
                int y = p[j]; if (j - len < lo[y]) break;
                if (hasP) { bool bad = false; for (int u2 : preds[y]) if (stamp[u2] == stp) { bad = true; break; } if (bad) break; }
                int s = j - i - len + 1; if (s > slR) break;
                dc += O[y] * PX - OX * Pin[y];
                if (cur.C + dc > Bud) continue;
                double in = rowX1[y]; if (j + 1 < n) in += (double)rowXl[p[j + 1]] - W[(size_t)y * n + p[j + 1]];
                double d = rmv + in - dc * invB;
                double v = d + T * gumb(rng);
                if (v > bestV) { bestV = v; bj = j; bdc = dc; dBest = d; } } }
            { ll dc = 0; int jm = max(0, i - DMAX);
              for (int j = i - 1; j >= jm; j--) {
                int y = p[j]; if (j + len > hi[y]) break;
                if (hasP) { bool bad = false; for (int v2 : succs[y]) if (stamp[v2] == stp) { bad = true; break; } if (bad) break; }
                int s = i - j; if (s > slL) break;
                dc += OX * Pin[y] - O[y] * PX;
                if (cur.C + dc > Bud) continue;
                double in = rowXl[y]; if (j) in += (double)rowX1[p[j - 1]] - W[(size_t)p[j - 1] * n + y];
                double d = rmv + in - dc * invB;
                double v = d + T * gumb(rng);
                if (v > bestV) { bestV = v; bj = j; bdc = dc; dBest = d; } } }
            if (bj < 0) continue;
            if (bj >= i + len) apply(i, i + len, bj + 1, bdc); else apply(bj, i, i + len, bdc);
            acc++;
            if (dBest > 0) { double f = log(Q + cur.G) - (double)cur.C * invB - 0.002 * cur.E; if (f > bestSAf) { bestSAf = f; bestSA = p; } }
            continue;
        }
        if (rng.u() < pGuided) {
            // pick u, candidate v; make v follow u (or u precede v)
            int u = rng.ri(n), v;
            bool succMode = rng() & 1;
            v = succMode ? cs[(size_t)u * CK + rng.ri(CK)] : cp[(size_t)u * CK + rng.ri(CK)];
            int iu = ps[u], iv = ps[v];
            if (!succMode) { swap(u, v); swap(iu, iv); } // now want v right after u ; iu=pos(u), iv=pos(v)
            if (iv == iu + 1) continue;
            if (rng() & 1) {
                // move block starting at v (len) to right after u
                if (iv > iu) { a = iu + 1; b = iv; c = min(n, iv + len); }
                else { int e = min(iv + len, iu); a = iv; b = e; c = iu + 1; } // block [iv,e) moves after u
            } else {
                // move block ending at u to right before v
                if (iu < iv) { int s = max(0, iu - len + 1); a = s; b = iu + 1; c = iv; }
                else { int s = max(iv + 1, iu - len + 1); a = iv; b = s; c = iu + 1; }
            }
            if (!(a < b && b < c)) continue;
            if (c - a > DMAX + LMAX) continue;
        } else if (rng.u() < pLong) {
            int la = 1 + rng.ri(LB), lb = 1 + rng.ri(LB);
            if (la + lb >= n) continue;
            a = rng.ri(n - la - lb + 1); b = a + la; c = b + lb;
        } else {
            int i = rng.ri(n - len + 1);
            int d = 1 + rng.ri(DMAX);
            if (rng() & 1) { a = i; b = i + len; c = min(n, b + d); }
            else { a = max(0, i - d); b = i; c = i + len; }
            if (!(a < b && b < c)) continue;
        }
        ll dc = dCost(a, b, c);
        double dd = dEdge(W, a, b, c) - (double)dc * invB;
        if (dd < 0 && dd < T * log(rng.u())) continue;
        if (cur.C + dc > Bud) continue;
        if (!okMove(a, b, c)) continue;
        apply(a, b, c, dc); acc++;
        if (dd > 0) {
            double f = log(Q + cur.G) - (double)cur.C * invB - 0.002 * cur.E;
            if (f > bestSAf) { bestSAf = f; bestSA = p; }
        }
    }
    { bool w2 = consider(bestSA); if (cyc > 0 && w2) recombWins += 100; }
    }
    if (getenv("INDEP_DEBUG")) fprintf(stderr, "recombWins=%d ", recombWins);
    if (lnsFrac > 0) {
        LNSStat st; vector<int> lb = best; double lf = bestF; vector<int> pp = best;
        lns(pp, limit - polishRes, rng, envd("INDEP_LT0", 3.0), envd("INDEP_LT1", 0.2), (int)envd("INDEP_KMIN", 3), (int)envd("INDEP_KMAX", 12), st, lb, lf);
        consider(lb);
        if (getenv("INDEP_DEBUG")) fprintf(stderr, "lns it=%lld acc=%lld imp=%lld ", st.iters, st.acc, st.imp);
    }
    // polish: alternate exhaustive block-swap LS and BS-DP until neither improves
    p = best; int polishMoves = 0;
    for (int round = 0; round < 20 && now() < limit - 0.02; round++) {
        int mv = blockLS(p, limit - 0.01, 50); polishMoves += mv; consider(p); p = best;
        Eval z = evalp(p);
        vector<int> q = bsdp(p, KDP, 1.0 / (Q + z.G), 1.0);
        bool imp = !q.empty() && consider(q);
        p = best; if (imp) polishMoves += 1000;
        if (!imp && mv == 0) break;
    }
    if (getenv("INDEP_DEBUG")) fprintf(stderr, "saF=%.6f polishMoves=%d ", bestSAf, polishMoves);
    if (getenv("INDEP_DEBUG")) fprintf(stderr, "it=%lld acc=%lld bestF=%.6f pts=%.6f t=%.2f\n", it, acc, bestF, points(bestE), now());
    string out; for (int k = 0; k < n; k++) { out += to_string(best[k] + 1); out += (k + 1 == n ? '\n' : ' '); }
    fputs(out.c_str(), stdout);
}
