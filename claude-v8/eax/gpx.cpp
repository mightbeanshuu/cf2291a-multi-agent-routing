// Partition-crossover probe for 2291A: child = A with segments A[i..j] replaced by B's contiguous ordering of the same set.
// Exact delta per segment (prefix set unchanged -> T offset unchanged). Best laminar (non-overlapping) set via interval DP.
// Usage: gpx A.out B1.out B2.out ... < inst   -> stats on stderr, best child on stdout (iterates: A <- child, repeat over all B)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef unsigned long long ull;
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
static vector<ll> o, pin, pout; static vector<float> S, R;
static vector<vector<int>> pred; static vector<int> wl, wr;
struct Ev { ll C; double G, E; };
static Ev evalOrd(const vector<int>& a) { Ev z{0, 0, 0}; ll T = Lc; for (int k = 0; k < n; k++) { int u = a[k]; z.C += pin[u] * T + pout[u] * o[u]; T += o[u]; if (k) { z.G += S[(size_t)a[k - 1] * n + u]; z.E += R[(size_t)a[k - 1] * n + u]; } } return z; }
static double scoreOf(const Ev& z) { if (z.C > Bud) return 0; return 100.0 * (Qs + z.G) / (Qs + 100.0 * (n - 1)) * exp(-(double)z.C / Bud) * exp(-0.002 * z.E); }
static bool feasible(const vector<int>& a) {
    if ((int)a.size() != n) return false; vector<int> ps(n, -1);
    for (int k = 0; k < n; k++) { if (a[k] < 0 || a[k] >= n || ps[a[k]] >= 0) return false; ps[a[k]] = k + 1; }
    for (int u = 0; u < n; u++) { if (ps[u] < wl[u] || ps[u] > wr[u]) return false; for (int p : pred[u]) if (ps[p] >= ps[u]) return false; }
    return evalOrd(a).C <= Bud;
}
static vector<int> readOrd(const char* f) { vector<int> a; FILE* fp = fopen(f, "r"); if (!fp) return a; int v; while (fscanf(fp, "%d", &v) == 1) a.push_back(v - 1); fclose(fp); return a; }
static double Fexact(const vector<int>& a) { Ev z = evalOrd(a); if (z.C > Bud) return -1e18; return log(Qs + z.G) - (double)z.C / Bud - 0.002 * z.E; }

int main(int argc, char** argv) {
    { size_t cap = 1 << 24; buf = (char*)malloc(cap); size_t r; while ((r = fread(buf + bl, 1, cap - bl, stdin)) > 0) { bl += r; if (bl == cap) { cap *= 2; buf = (char*)realloc(buf, cap); } } }
    n = (int)readInt(); Lc = readInt(); Bud = readInt(); o.resize(n); pin.resize(n); pout.resize(n); Qs = 0;
    for (int i = 0; i < n; i++) { Qs += readD(); o[i] = readInt(); pin[i] = readInt(); pout[i] = readInt(); }
    S.resize((size_t)n * n); R.resize((size_t)n * n);
    for (auto& x : S) x = (float)readD(); for (auto& x : R) x = (float)readD();
    int m = (int)readInt(); pred.assign(n, {}); for (int i = 0; i < m; i++) { int u = (int)readInt() - 1, v = (int)readInt() - 1; pred[v].push_back(u); }
    wl.resize(n); wr.resize(n); for (int i = 0; i < n; i++) { wl[i] = (int)readInt(); wr[i] = (int)readInt(); }
    vector<ull> zob(n); { mt19937_64 g(99); for (auto& z : zob) z = g(); }
    vector<int> A = readOrd(argv[1]); if (!feasible(A)) { fprintf(stderr, "A infeasible\n"); return 1; }
    double s0 = scoreOf(evalOrd(A));
    int MAXLEN = getenv("GPX_MAXLEN") ? atoi(getenv("GPX_MAXLEN")) : n;
    for (int pass = 0; pass < 3; pass++) {
        bool any = false;
        for (int bi = 2; bi < argc; bi++) {
            vector<int> B = readOrd(argv[bi]); if (!feasible(B)) continue;
            // map segment-set hash of B -> (start,len)
            unordered_map<ull, pair<int, int>> mp; mp.reserve(n * 64);
            for (int i = 0; i < n; i++) { ull h = 0; for (int j = i; j < n && j - i < MAXLEN; j++) { h ^= zob[B[j]]; if (j > i) mp[h * 1000003ULL + (j - i)] = {i, j - i + 1}; } }
            // candidate segments of A with gain
            struct Seg { int i, j; double g; };
            vector<Seg> segs; int nsame = 0, nmatch = 0, nfeas = 0;
            double F0 = Fexact(A);
            vector<int> C2 = A;
            for (int i = 0; i < n; i++) { ull h = 0; for (int j = i; j < n && j - i < MAXLEN; j++) { h ^= zob[A[j]]; if (j == i) continue;
                auto it = mp.find(h * 1000003ULL + (j - i)); if (it == mp.end()) continue; int bs = it->second.first; int len = j - i + 1;
                bool same = true; for (int t = 0; t < len; t++) if (A[i + t] != B[bs + t]) { same = false; break; } if (same) { nsame++; continue; }
                nmatch++;
                // build child and evaluate exactly (cheap enough offline)
                for (int t = 0; t < len; t++) C2[i + t] = B[bs + t];
                bool ok = true; for (int t = 0; t < len && ok; t++) { int u = C2[i + t]; int P = i + t + 1; if (P < wl[u] || P > wr[u]) ok = false; }
                if (ok) { vector<int> ps(n); for (int k = 0; k < n; k++) ps[C2[k]] = k; for (int t = 0; t < len && ok; t++) for (int p : pred[C2[i + t]]) if (ps[p] >= i + t) { ok = false; break; } }
                if (ok) { nfeas++; double F1 = Fexact(C2); if (F1 > F0 + 1e-12) segs.push_back({i, j, F1 - F0}); }
                for (int t = 0; t < len; t++) C2[i + t] = A[i + t];
            } }
            // weighted interval scheduling (approx: gains additive for disjoint segs in linearised sense)
            sort(segs.begin(), segs.end(), [](const Seg& a, const Seg& b) { return a.j < b.j; });
            int K = segs.size(); vector<double> dp(K + 1, 0); vector<int> take(K + 1, -1), prv(K);
            for (int k = 0; k < K; k++) { int lo = 0, hi = k; while (lo < hi) { int md = (lo + hi) / 2; if (segs[md].j < segs[k].i) lo = md + 1; else hi = md; } prv[k] = lo; }
            for (int k = 0; k < K; k++) { double w = segs[k].g + dp[prv[k]]; if (w > dp[k]) { dp[k + 1] = w; take[k + 1] = k; } else { dp[k + 1] = dp[k]; take[k + 1] = -1; } }
            vector<int> child = A; int k = K, used = 0;
            while (k > 0) { if (take[k] >= 0) { const Seg& s = segs[take[k]]; ull h = 0; for (int t = s.i; t <= s.j; t++) h ^= zob[A[t]]; auto p = mp[h * 1000003ULL + (s.j - s.i)]; for (int t = 0; t <= s.j - s.i; t++) child[s.i + t] = B[p.first + t]; used++; k = prv[take[k]]; } else k--; }
            double sc = feasible(child) ? scoreOf(evalOrd(child)) : 0, sa = scoreOf(evalOrd(A));
            fprintf(stderr, "pass%d B=%s: commonSegs=%d differing=%d feasible=%d improving=%d used=%d  A %.4f -> child %.4f\n", pass, argv[bi], nsame, nmatch, nfeas, (int)segs.size(), used, sa, sc);
            if (sc > sa + 1e-9) { A = child; any = true; }
        }
        if (!any) break;
    }
    double s1 = scoreOf(evalOrd(A));
    fprintf(stderr, "GPX: %.4f -> %.4f (%+.3f%%)\n", s0, s1, 100 * (s1 / s0 - 1));
    for (int k = 0; k < n; k++) printf("%d%c", A[k] + 1, k + 1 < n ? ' ' : '\n');
}
