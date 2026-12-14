// Fast single-schedule SA probe (warm start). Same neighbourhood as probe_sa
// (block swap = or-opt insertion, partner-guided insertion, local swap) but:
//  - O(1) cost deltas from position prefix sums (rebuilt on accept)
//  - one combined float edge-weight matrix w = S/(Q+Gref) - 0.002R
//  - acceptance via precomputed log-uniform table, no exp/log in the hot loop
// Usage: fsa INSTANCE START seconds [W] [T0] [T1]   (T in S-points)
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>
using namespace std;
using ll = long long;

static inline uint64_t xrng() { static uint64_t x = 88172645463325252ULL; x ^= x << 7; x ^= x >> 9; return x; }

int main(int argc, char** argv) {
    double seconds = argc > 3 ? atof(argv[3]) : 4.0;
    int W = argc > 4 ? atoi(argv[4]) : 60;
    double t0m = argc > 5 ? atof(argv[5]) : 20, t1m = argc > 6 ? atof(argv[6]) : 0.1;
    double MU = argc > 7 ? atof(argv[7]) : -1;  // <0: hard budget; else soft penalty MU*(C-B)+/B
    ifstream in(argv[1]); int n; ll L0, B; in >> n >> L0 >> B;
    vector<ll> o(n), pin(n), pout(n); double Q = 0;
    for (int i = 0; i < n; i++) { double q; in >> q >> o[i] >> pin[i] >> pout[i]; Q += q; }
    vector<float> S((size_t)n*n), R((size_t)n*n);
    for (auto& x : S) { double v; in >> v; x = (float)v; }
    for (auto& x : R) { double v; in >> v; x = (float)v; }
    int m; in >> m; vector<char> before((size_t)n*n, 0);
    for (int k = 0; k < m; k++) { int u, v; in >> u >> v; before[(size_t)(u-1)*n + (v-1)] = 1; }
    vector<int> lo(n), hi(n); bool windows = false;
    for (int i = 0; i < n; i++) { in >> lo[i] >> hi[i]; lo[i]--; hi[i]--; if (lo[i] > 0 || hi[i] < n-1) windows = true; }
    bool prec = m > 0;
    vector<int> p(n);
    if (string(argv[2]) == "smith") { for (int k = 0; k < n; k++) p[k] = k; sort(p.begin(), p.end(), [&](int a, int b){ return o[a]*pin[b] < o[b]*pin[a]; }); }
    else { ifstream st(argv[2]); for (auto& x : p) { st >> x; x--; } }

    auto fullEval = [&](const vector<int>& a, ll& c, double& g, double& e) {
        ll tok = L0; c = 0; g = 0; e = 0;
        for (int k = 0; k < n; k++) { int u = a[k]; c += pin[u]*tok + pout[u]*o[u]; tok += o[u]; if (k) { g += S[(size_t)a[k-1]*n+u]; e += R[(size_t)a[k-1]*n+u]; } }
    };
    double U = Q + 100.0*(n-1);
    auto score = [&](ll c, double g, double e) { return c > B ? 0.0 : 100.0*(Q+g)/U*exp(-double(c)/B - 0.002*e); };
    auto trueObj = [&](ll c, double g, double e) { return log(Q+g) - double(c)/B - 0.002*e; };

    ll c; double g, e; fullEval(p, c, g, e);
    double startScore = score(c, g, e);
    vector<int> pos(n); vector<ll> pO(n+1), pP(n+1);
    auto rebuild = [&](int from, int to) { for (int k = from; k < to; k++) { pos[p[k]] = k; pO[k+1] = pO[k] + o[p[k]]; pP[k+1] = pP[k] + pin[p[k]]; } };
    pO[0] = pP[0] = 0; rebuild(0, n);

    // combined weight matrix (log-linearised around current Q+G), refreshed periodically
    vector<float> w((size_t)n*n);
    double Gref = g;
    auto refreshW = [&]() { float inv = (float)(1.0/(Q+g)); for (size_t i = 0; i < w.size(); i++) w[i] = S[i]*inv - 0.002f*R[i]; Gref = g; };
    refreshW();
    // candidate lists by w
    const int K = 10; vector<int> succ((size_t)n*K), predl((size_t)n*K);
    {
        vector<int> idx(n);
        for (int u = 0; u < n; u++) {
            for (int v = 0; v < n; v++) idx[v] = v;
            partial_sort(idx.begin(), idx.begin()+K+1, idx.end(), [&](int a, int b){ float wa = a==u?-1e9f:w[(size_t)u*n+a], wb = b==u?-1e9f:w[(size_t)u*n+b]; return wa > wb; });
            for (int k = 0; k < K; k++) succ[(size_t)u*K+k] = idx[k];
            partial_sort(idx.begin(), idx.begin()+K+1, idx.end(), [&](int a, int b){ float wa = a==u?-1e9f:w[(size_t)a*n+u], wb = b==u?-1e9f:w[(size_t)b*n+u]; return wa > wb; });
            for (int k = 0; k < K; k++) predl[(size_t)u*K+k] = idx[k];
        }
    }
    // log-uniform table for acceptance: accept if delta >= T * logu
    const int TB = 1 << 16; vector<float> logu(TB);
    for (int i = 0; i < TB; i++) logu[i] = (float)log((i + 0.5) / TB);

    double invB = 1.0 / B;
    double curLin = 0;  // linear objective relative to start (only deltas matter)
    double bestObj = trueObj(c, g, e); vector<int> best = p; ll bc = c; double bg = g, be = e;
    double scale = 1.0/(Q+g), T0 = t0m*scale, T1 = t1m*scale, T = T0;
    auto start = chrono::steady_clock::now();
    ll iters = 0, evals = 0, acc = 0;
    auto W_ = [&](int a, int b) -> float { return (a < 0 || b < 0) ? 0.f : w[(size_t)a*n+b]; };
    auto Sg = [&](int a, int b) -> double { return (a < 0 || b < 0) ? 0.0 : S[(size_t)a*n+b]; };
    auto Rg = [&](int a, int b) -> double { return (a < 0 || b < 0) ? 0.0 : R[(size_t)a*n+b]; };
    auto at = [&](int k) { return (k < 0 || k >= n) ? -1 : p[k]; };

    auto tryBlock = [&](int a, int b, int cp) {
        if (a >= b || b >= cp || a < 0 || cp > n) return;
        ll oa = pO[b]-pO[a], pa = pP[b]-pP[a], ob = pO[cp]-pO[b], pb = pP[cp]-pP[b];
        ll nc = c + ob*pa - oa*pb;
        if (MU < 0 && nc > B) return;
        int x0 = at(a-1), af = p[a], al = p[b-1], bf = p[b], bl = p[cp-1], y0 = at(cp);
        float dw = W_(x0,bf) + W_(bl,af) + W_(al,y0) - W_(x0,af) - W_(al,bf) - W_(bl,y0);
        double delta = dw - double(nc - c)*invB - (MU < 0 ? 0 : MU*(double(max(0LL, nc-B)) - double(max(0LL, c-B)))*invB);
        evals++;
        if (delta < T * logu[xrng() & (TB-1)]) return;
        if (windows) {
            int sA = cp - b, sB = b - a;
            for (int k = a; k < b; k++) { int u = p[k], d = k + sA; if (d < lo[u] || d > hi[u]) return; }
            for (int k = b; k < cp; k++) { int u = p[k], d = k - sB; if (d < lo[u] || d > hi[u]) return; }
        }
        if (prec) for (int x = a; x < b; x++) { const char* row = &before[(size_t)p[x]*n]; for (int y = b; y < cp; y++) if (row[p[y]]) return; }
        g += Sg(x0,bf) + Sg(bl,af) + Sg(al,y0) - Sg(x0,af) - Sg(al,bf) - Sg(bl,y0);
        e += Rg(x0,bf) + Rg(bl,af) + Rg(al,y0) - Rg(x0,af) - Rg(al,bf) - Rg(bl,y0);
        c = nc; rotate(p.begin()+a, p.begin()+b, p.begin()+cp); rebuild(a, cp); acc++;
        double ob2 = trueObj(c, g, e);
        if (c <= B && ob2 > bestObj) { bestObj = ob2; best = p; bc = c; bg = g; be = e; }
    };
    auto trySwap = [&](int i, int j) {
        if (i > j) swap(i, j); if (i == j) return;
        int A = p[i], Bb = p[j];
        ll so = pO[j]-pO[i+1], sp = pP[j]-pP[i+1];
        ll nc = c + (o[Bb]-o[A])*sp + (pin[A]-pin[Bb])*so + o[Bb]*pin[A] - o[A]*pin[Bb];
        if (MU < 0 && nc > B) return;
        auto nA = [&](int k) { return k == i ? Bb : k == j ? A : at(k); };
        float dw; double dg = 0, de = 0;
        if (j == i+1) { int x = at(i-1), y = at(j+1); dw = W_(x,Bb)+W_(Bb,A)+W_(A,y) - W_(x,A)-W_(A,Bb)-W_(Bb,y);
            dg = Sg(x,Bb)+Sg(Bb,A)+Sg(A,y)-Sg(x,A)-Sg(A,Bb)-Sg(Bb,y); de = Rg(x,Bb)+Rg(Bb,A)+Rg(A,y)-Rg(x,A)-Rg(A,Bb)-Rg(Bb,y); }
        else { int ks[4] = {i-1, i, j-1, j}; dw = 0;
            for (int t = 0; t < 4; t++) { int k = ks[t]; if (k < 0 || k >= n-1) continue; dw += W_(nA(k), nA(k+1)) - W_(at(k), at(k+1));
                dg += Sg(nA(k), nA(k+1)) - Sg(at(k), at(k+1)); de += Rg(nA(k), nA(k+1)) - Rg(at(k), at(k+1)); } }
        double delta = dw - double(nc - c)*invB - (MU < 0 ? 0 : MU*(double(max(0LL, nc-B)) - double(max(0LL, c-B)))*invB);
        evals++;
        if (delta < T * logu[xrng() & (TB-1)]) return;
        if (windows) { if (i < lo[Bb] || i > hi[Bb] || j < lo[A] || j > hi[A]) return; }
        if (prec) { if (before[(size_t)A*n+Bb]) return; for (int k = i+1; k < j; k++) { int u = p[k]; if (before[(size_t)A*n+u] || before[(size_t)u*n+Bb]) return; } }
        g += dg; e += de; c = nc; swap(p[i], p[j]); rebuild(i, j+1); acc++;
        double ob2 = trueObj(c, g, e);
        if (c <= B && ob2 > bestObj) { bestObj = ob2; best = p; bc = c; bg = g; be = e; }
    };

    double el = 0;
    while (true) {
        if ((iters & 4095) == 0) {
            el = chrono::duration<double>(chrono::steady_clock::now() - start).count();
            if (el > seconds) break;
            T = T0 * pow(T1/T0, el/seconds);
            if (fabs(g - Gref) > 0.002*(Q+Gref)) refreshW();
        }
        iters++;
        uint64_t r = xrng();
        int mv = r & 7; r >>= 3;
        if (mv < 5) {
            int u = r % n; r >>= 9; int i = pos[u]; int len = 1 + (r % 3); r >>= 2;
            if (r & 1) { // put segment starting at u right after a good predecessor v
                int v = predl[(size_t)u*K + (r >> 1) % K]; int j = pos[v];
                if (abs(i-j) > W || i + len > n) continue;
                if (j < i - 1) tryBlock(j+1, i, i+len); else if (j >= i+len) tryBlock(i, i+len, j+1);
            } else {     // put segment ending at u right before a good successor v
                int v = succ[(size_t)u*K + (r >> 1) % K]; int j = pos[v]; int s0 = i - len + 1;
                if (abs(i-j) > W || s0 < 0) continue;
                if (j > i + 1) tryBlock(s0, i+1, j); else if (j < s0) tryBlock(j, s0, i+1);
            }
        } else if (mv < 7) {
            int len = 1 + (r % 3); r >>= 2; int i = r % (n - len + 1); r >>= 9; int d = 1 + r % W; r >>= 7;
            if (r & 1) { if (i + len + d <= n) tryBlock(i, i+len, i+len+d); } else { if (i - d >= 0) tryBlock(i-d, i, i+len); }
        } else {
            int i = r % n; r >>= 9; int d = 1 + r % W; int j = i + d; if (j < n) trySwap(i, j);
        }
    }
    ll vc; double vg, ve; fullEval(best, vc, vg, ve);
    fprintf(stderr, "iters %lld evals %lld acc %lld start %.6f -> best %.6f (recomputed %.6f) costfrac %.4f G %.1f E %.2f\n",
            iters, evals, acc, startScore, score(bc, bg, be), score(vc, vg, ve), double(vc)/B, vg, ve);
    for (int x : best) printf("%d ", x+1); printf("\n");
}
