// Headroom probe: warm-start from a given valid order and run a long,
// single-schedule simulated annealing restricted to LOCAL moves
// (segment insertion and swap within a +-W position window).
// Usage: probe_sa INSTANCE START_ORDER [seconds] [W] [T0] [T1]
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <random>
#include <vector>
#include <string>
using namespace std;
using ll = long long;
using Clock = chrono::steady_clock;

int n; ll L0, B;
vector<ll> o, pin, pout; double Qsum;
vector<double> S, R;            // flat n*n
vector<int> lo, hi;             // 0-based windows
vector<vector<char>> before;    // before[u][v]: u must precede v (direct edges)

int main(int argc, char** argv) {
    if (argc < 3) { fprintf(stderr, "usage\n"); return 1; }
    double seconds = argc > 3 ? atof(argv[3]) : 4.0;
    int W = argc > 4 ? atoi(argv[4]) : 30;
    double t0m = argc > 5 ? atof(argv[5]) : 3.0, t1m = argc > 6 ? atof(argv[6]) : 0.05;
    double gw = argc > 7 ? atof(argv[7]) : 1.0;
    ifstream in(argv[1]);
    in >> n >> L0 >> B;
    o.resize(n); pin.resize(n); pout.resize(n); Qsum = 0;
    for (int i = 0; i < n; i++) { double q; in >> q >> o[i] >> pin[i] >> pout[i]; Qsum += q; }
    S.resize((size_t)n * n); R.resize((size_t)n * n);
    for (auto& x : S) in >> x;
    for (auto& x : R) in >> x;
    int m; in >> m; before.assign(n, vector<char>(n, 0));
    for (int k = 0; k < m; k++) { int u, v; in >> u >> v; before[u - 1][v - 1] = 1; }
    lo.resize(n); hi.resize(n);
    for (int i = 0; i < n; i++) { in >> lo[i] >> hi[i]; lo[i]--; hi[i]--; }
    bool hasPrec = m > 0;
    vector<int> p(n);
    if (string(argv[2]) == "smith") { for (int k = 0; k < n; k++) p[k] = k; sort(p.begin(), p.end(), [&](int a, int b) { return o[a] * pin[b] < o[b] * pin[a]; }); }
    else { ifstream st(argv[2]); for (auto& x : p) { st >> x; x--; } }

    auto evalAll = [&](const vector<int>& a, ll& c, double& g, double& e) {
        ll tok = L0; c = 0; g = 0; e = 0;
        for (int k = 0; k < n; k++) { int u = a[k]; c += pin[u] * tok + pout[u] * o[u]; tok += o[u];
            if (k) { g += S[a[k-1]*n+u]; e += R[a[k-1]*n+u]; } }
    };
    auto score = [&](ll c, double g, double e) {
        double U = Qsum + 100.0 * (n - 1);
        return c > B ? 0.0 : 100.0 * (Qsum + g) / U * exp(-double(c) / B - 0.002 * e);
    };
    ll c; double g, e; evalAll(p, c, g, e);
    double startScore = score(c, g, e);
    auto obj = [&](ll cc, double gg, double ee) { return gw * (log(Qsum + gg) - 0.002 * ee) - double(cc) / B; };
    double curObj = obj(c, g, e);
    vector<int> best = p; double bestObj = curObj; ll bestC = c; double bestG = g, bestE = e;
    auto s = [&](int a, int b) { return (a < 0 || b < 0) ? 0.0 : S[a*n+b]; };
    auto r = [&](int a, int b) { return (a < 0 || b < 0) ? 0.0 : R[a*n+b]; };
    auto at = [&](int k) { return (k < 0 || k >= n) ? -1 : p[k]; };

    vector<int> pos(n); for (int k = 0; k < n; k++) pos[p[k]] = k;
    const int K = 10;
    vector<vector<int>> nb(n), nb2(n);  // nb[u]: best successors of u ; nb2[u]: best predecessors of u
    for (int u = 0; u < n; u++) {
        vector<int> idx; for (int v = 0; v < n; v++) if (v != u) idx.push_back(v);
        auto w1 = [&](int v) { return S[u*n+v] - 0.002 * 70000 * R[u*n+v]; };
        auto w2 = [&](int v) { return S[v*n+u] - 0.002 * 70000 * R[v*n+u]; };
        partial_sort(idx.begin(), idx.begin() + K, idx.end(), [&](int a, int b) { return w1(a) > w1(b); });
        nb[u].assign(idx.begin(), idx.begin() + K);
        partial_sort(idx.begin(), idx.begin() + K, idx.end(), [&](int a, int b) { return w2(a) > w2(b); });
        nb2[u].assign(idx.begin(), idx.begin() + K);
    }
    mt19937_64 rng(12345);
    auto start = Clock::now();
    double scale = 1.0 / (Qsum + g);  // log-units per S point
    double T0 = t0m * scale, T1 = t1m * scale, T = T0;
    ll iters = 0, acc = 0, evals = 0;
    double el = 0;
    auto tryBlock = [&](int a, int b, int cpos) {
        // swap adjacent blocks [a,b) and [b,cpos)
        if (a >= b || b >= cpos || a < 0 || cpos > n) return;
        ll oa = 0, pa = 0, ob = 0, pb = 0;
        int shiftA = cpos - b, shiftB = b - a;
        for (int k = a; k < b; k++) { int u = p[k]; int dst = k + shiftA; if (dst < lo[u] || dst > hi[u]) return; oa += o[u]; pa += pin[u]; }
        for (int k = b; k < cpos; k++) { int u = p[k]; int dst = k - shiftB; if (dst < lo[u] || dst > hi[u]) return; ob += o[u]; pb += pin[u]; }
        if (hasPrec) for (int x = a; x < b; x++) for (int y = b; y < cpos; y++) if (before[p[x]][p[y]]) return;
        ll nc = c + ob * pa - oa * pb;
        if (nc > B) return;
        int x0 = at(a - 1), af = at(a), al = at(b - 1), bf = at(b), bl = at(cpos - 1), y0 = at(cpos);
        double ng = g + s(x0, bf) + s(bl, af) + s(al, y0) - s(x0, af) - s(al, bf) - s(bl, y0);
        double ne = e + r(x0, bf) + r(bl, af) + r(al, y0) - r(x0, af) - r(al, bf) - r(bl, y0);
        double no = obj(nc, ng, ne), delta = no - curObj;
        evals++; if (evals % 1000003 == 0) fprintf(stderr, "dbg delta=%.2f Spts (cost %.2f, gain %.2f) T=%.2f\n", delta/scale, -(double)(nc-c)/B/scale, (ng-g), T/scale);
        if (delta >= 0 || exp(delta / T) * 4294967296.0 > (rng() & 0xffffffffULL)) {
            rotate(p.begin() + a, p.begin() + b, p.begin() + cpos);
            for (int k = a; k < cpos; k++) pos[p[k]] = k;
            c = nc; g = ng; e = ne; curObj = no; acc++;
            if (curObj > bestObj) { bestObj = curObj; best = p; bestC = c; bestG = g; bestE = e; }
        }
    };
    while (true) {
        if ((iters & 1023) == 0) {
            el = chrono::duration<double>(Clock::now() - start).count();
            if (el > seconds) break;
            T = T0 * pow(T1 / T0, el / seconds);
        }
        iters++;
        int mv = rng() % 8;
        if (mv < 5) {
            // guided insertion: put a short segment containing u next to a strong partner v
            int u = rng() % n, i = pos[u];
            int v = nb[u][rng() % K];
            int j = pos[v];
            int len = 1 + rng() % 3;
            bool after = rng() & 1;  // after: v,u-seg  ; before: seg-ending-at-u,v  (uses S[v][u] or S[u][v])
            if (after) { v = nb2[u][rng() % K]; j = pos[v]; }
            if (abs(i - j) > W) continue;
            if (after) {
                if (i + len > n) continue;
                if (j < i - 1) tryBlock(j + 1, i, i + len);
                else if (j >= i + len) tryBlock(i, i + len, j + 1);
            } else {
                int s0 = i - len + 1; if (s0 < 0) continue;
                if (j > i + 1) tryBlock(s0, i + 1, j);
                else if (j < s0) tryBlock(j, s0, i + 1);
            }
        } else if (mv < 7) {
            int len = 1 + rng() % 3;
            if (n < len + 2) continue;
            int i = rng() % (n - len + 1);
            int d = 1 + rng() % W;
            if (rng() & 1) { if (i + len + d <= n) tryBlock(i, i + len, i + len + d); }
            else { if (i - d >= 0) tryBlock(i - d, i, i + len); }
        } else {
            // swap two agents within window
            int i = rng() % n; int d = 1 + rng() % W; int j = i + d; if (j >= n) continue;
            int A = p[i], Bb = p[j];
            if (i < lo[Bb] || i > hi[Bb] || j < lo[A] || j > hi[A]) continue;
            bool ok = !before[A][Bb]; ll so = 0, sp = 0;
            for (int k = i + 1; k < j && ok; k++) { int u = p[k]; if (before[A][u] || before[u][Bb]) ok = false; so += o[u]; sp += pin[u]; }
            if (!ok) continue;
            ll nc = c + (o[Bb] - o[A]) * sp + (pin[A] - pin[Bb]) * so + o[Bb] * pin[A] - o[A] * pin[Bb];
            if (nc > B) continue;
            double ng = g, ne = e;
            auto newAt = [&](int k) { return k == i ? Bb : k == j ? A : at(k); };
            int ks[4] = {i - 1, i, j - 1, j}; sort(ks, ks + 4); int last = -2;
            for (int t = 0; t < 4; t++) { int k = ks[t]; if (k == last || k < 0 || k >= n - 1) continue; last = k;
                ng += s(newAt(k), newAt(k+1)) - s(at(k), at(k+1)); ne += r(newAt(k), newAt(k+1)) - r(at(k), at(k+1)); }
            double no = obj(nc, ng, ne), delta = no - curObj;
            if (delta >= 0 || exp(delta / T) * 4294967296.0 > (rng() & 0xffffffffULL)) {
                swap(p[i], p[j]); pos[p[i]] = i; pos[p[j]] = j; c = nc; g = ng; e = ne; curObj = no; acc++;
                if (curObj > bestObj) { bestObj = curObj; best = p; bestC = c; bestG = g; bestE = e; }
            }
        }
    }
    ll vc; double vg, ve; evalAll(best, vc, vg, ve);
    fprintf(stderr, "evals %lld start %.6f -> best %.6f (recomputed %.6f) iters %lld acc %lld costfrac %.4f G %.1f E %.2f\n", evals,
            startScore, score(bestC, bestG, bestE), score(vc, vg, ve), iters, acc, double(vc) / B, vg, ve);
    for (int k = 0; k < n; k++) printf("%d ", best[k] + 1);
    printf("\n");
}
