// Balas-Simonetti exact neighbourhood probe.
// Given a valid order sigma, find the best order pi in which an agent at
// sigma-index i precedes every agent at sigma-index >= i+K (i.e. bounded
// displacement), maximising the linearised objective
//   sum_edges [S/(Q+G0) - 0.002 R] - Cost/B
// subject to windows and precedence. Repeats with re-linearisation until no gain.
// Usage: bs_probe INSTANCE START_ORDER [K] [maxSweeps]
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

int n; ll L0, B; double Qsum;
vector<ll> o, pin, pout; vector<double> S, R; vector<int> lo, hi;
vector<vector<int>> preds;

struct Ev { ll c; double g, e; };
Ev evalOrder(const vector<int>& a) {
    Ev z{0, 0, 0}; ll tok = L0;
    for (int k = 0; k < n; k++) { int u = a[k]; z.c += pin[u] * tok + pout[u] * o[u]; tok += o[u];
        if (k) { z.g += S[a[k-1]*n+u]; z.e += R[a[k-1]*n+u]; } }
    return z;
}
double score(Ev z) { double U = Qsum + 100.0 * (n - 1); return z.c > B ? 0 : 100.0 * (Qsum + z.g) / U * exp(-double(z.c) / B - 0.002 * z.e); }
bool valid(const vector<int>& a) {
    vector<int> pos(n); for (int k = 0; k < n; k++) pos[a[k]] = k;
    for (int u = 0; u < n; u++) { if (pos[u] < lo[u] || pos[u] > hi[u]) return false; for (int p : preds[u]) if (pos[p] > pos[u]) return false; }
    return evalOrder(a).c <= B;
}

// One BS pass. Returns new order (may equal input).
vector<int> bsPass(const vector<int>& sig, int K, double Gref) {
    const double inv = 1.0 / (Qsum + Gref);
    const int M = 1 << (K - 1);        // X bitmask over sigma indices a+1..a+K-1
    const int LO = 2 * K;              // last offset in [-K, K-1] -> 0..2K-1
    vector<int> sidx(n); for (int i = 0; i < n; i++) sidx[sig[i]] = i;
    vector<ll> prefO(n + 1, 0); for (int i = 0; i < n; i++) prefO[i+1] = prefO[i] + o[sig[i]];
    const double NEG = -1e300;
    // layer p: states (X, lastOff); a = p + 1 - popcount(X)  (1-based a)  -> use 0-based: a0 = p - popcount(X)
    size_t layerSize = (size_t)M * LO;
    vector<double> cur(layerSize, NEG), nxt(layerSize, NEG);
    // back pointers: for each layer p+1 state, store (prevX, prevLast) packed
    vector<vector<uint32_t>> back(n + 1);
    // initial: p=0, X=0, last = none (use offset slot LO-1? we need a "none" marker) -> handle p=0 specially
    // We'll treat p=0 transitions directly.
    auto edgeW = [&](int a, int b) { return S[a*n+b] * inv - 0.002 * R[a*n+b]; };
    // layer 1 from start
    back[1].assign(layerSize, UINT32_MAX);
    for (int d = 0; d < K && d < n; d++) {
        int u = sig[d];
        if (0 < lo[u] || 0 > hi[u]) continue;
        bool ok = true; for (int pr : preds[u]) { ok = false; break; } // any predecessor must be placed first
        if (!ok) continue;
        int X, a0;
        if (d == 0) { X = 0; a0 = 1; } else { X = 1 << (d - 1); a0 = 0; }
        int lastOff = (d - a0) + K; // sigma index of u minus a0, shifted
        double val = -double(pin[u] * L0) / B;
        size_t id = (size_t)X * LO + lastOff;
        if (val > cur[id]) { cur[id] = val; back[1][id] = UINT32_MAX - 1; }
    }
    for (int p = 1; p < n; p++) {
        fill(nxt.begin(), nxt.end(), NEG);
        back[p+1].assign(layerSize, UINT32_MAX);
        for (int X = 0; X < M; X++) {
            int pc = __builtin_popcount(X);
            int a0 = p - pc;               // first unplaced sigma index (0-based)
            if (a0 < 0 || a0 >= n) continue;
            ll tok = L0 + prefO[a0];
            for (int b = 0; b < K - 1; b++) if (X >> b & 1) tok += o[sig[a0 + 1 + b]];
            for (int lf = 0; lf < LO; lf++) {
                double v = cur[(size_t)X * LO + lf]; if (v == NEG) continue;
                int lastIdx = a0 + lf - K; if (lastIdx < 0 || lastIdx >= n) continue;
                int last = sig[lastIdx];
                for (int d = 0; d < K; d++) {
                    int idx = a0 + d; if (idx >= n) break;
                    if (d > 0 && (X >> (d - 1) & 1)) continue;
                    int u = sig[idx];
                    if (p < lo[u] || p > hi[u]) continue;
                    bool ok = true;
                    for (int pr : preds[u]) { int si = sidx[pr]; if (si < a0) continue; if (si > a0 && si < a0 + K && (X >> (si - a0 - 1) & 1)) continue; ok = false; break; }
                    if (!ok) continue;
                    int nX, na0;
                    if (d == 0) { int t = __builtin_ctz(~(unsigned)X); nX = X >> (t + 1); na0 = a0 + 1 + t; }
                    else { nX = X | (1 << (d - 1)); na0 = a0; }
                    // the oldest unplaced element must not be overtaken by more than K-1 positions: guaranteed by d<K
                    int nlf = idx - na0 + K; if (nlf < 0 || nlf >= LO) continue;
                    double nv = v + edgeW(last, u) - double(pin[u] * tok) / B;
                    size_t nid = (size_t)nX * LO + nlf;
                    if (nv > nxt[nid]) { nxt[nid] = nv; back[p+1][nid] = (uint32_t)(X * LO + lf); }
                }
            }
        }
        swap(cur, nxt);
    }
    // final: p = n, all placed -> a0 = n, X must be 0
    double bestV = NEG; int bestLf = -1;
    for (int lf = 0; lf < LO; lf++) if (cur[lf] > bestV) { bestV = cur[lf]; bestLf = lf; }
    if (bestLf < 0) return sig;
    // reconstruct
    vector<int> res(n); size_t id = bestLf; // X=0
    for (int p = n; p >= 1; p--) {
        int X = id / LO, lf = id % LO; int pc = __builtin_popcount(X); int a0 = p - pc;
        int lastIdx = a0 + lf - K; res[p-1] = sig[lastIdx];
        uint32_t b = back[p][id]; if (p == 1) break; id = b;
    }
    return res;
}

int main(int argc, char** argv) {
    int K = argc > 3 ? atoi(argv[3]) : 10, sweeps = argc > 4 ? atoi(argv[4]) : 20;
    ifstream in(argv[1]); in >> n >> L0 >> B;
    o.resize(n); pin.resize(n); pout.resize(n); Qsum = 0;
    for (int i = 0; i < n; i++) { double q; in >> q >> o[i] >> pin[i] >> pout[i]; Qsum += q; }
    S.resize((size_t)n*n); R.resize((size_t)n*n); for (auto& x : S) in >> x; for (auto& x : R) in >> x;
    int m; in >> m; preds.assign(n, {}); for (int k = 0; k < m; k++) { int u, v; in >> u >> v; preds[v-1].push_back(u-1); }
    lo.resize(n); hi.resize(n); for (int i = 0; i < n; i++) { in >> lo[i] >> hi[i]; lo[i]--; hi[i]--; }
    vector<int> p(n); { ifstream st(argv[2]); for (auto& x : p) { st >> x; x--; } }
    auto t0 = chrono::steady_clock::now();
    Ev z = evalOrder(p); double s0 = score(z), best = s0; vector<int> bestP = p;
    for (int it = 0; it < sweeps; it++) {
        vector<int> q = bsPass(bestP, K, evalOrder(bestP).g);
        if (!valid(q)) { fprintf(stderr, "pass %d produced invalid order\n", it); break; }
        double s = score(evalOrder(q));
        if (s <= best + 1e-12) break;
        best = s; bestP = q;
    }
    double el = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    Ev f = evalOrder(bestP);
    fprintf(stderr, "K=%d start %.6f -> %.6f (%+.3f%%) costfrac %.4f G %.1f E %.2f time %.2fs\n", K, s0, best, 100*(best/s0-1), double(f.c)/B, f.g, f.e, el);
    for (int x : bestP) printf("%d ", x + 1); printf("\n");
}
