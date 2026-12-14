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
    int TWO = getenv("OX_TWO") ? atoi(getenv("OX_TWO")) : 1;
    vector<vector<int>> P; for (int i = 1; i < argc; i++) { auto a = readOrd(argv[i]); if (feasible(a)) P.push_back(a); }
    int K = P.size(); vector<double> sc(K); int bi = 0; for (int k = 0; k < K; k++) { sc[k] = scoreOf(evalOrd(P[k])); if (sc[k] > sc[bi]) bi = k; }
    double best = sc[bi]; vector<int> bestC = P[bi];
    long long nch = 0, nfe = 0;
    for (int a = 0; a < K; a++) for (int b = 0; b < K; b++) if (a != b) {
        const auto& A = P[a]; const auto& B = P[b];
        vector<int> posB(n); for (int k = 0; k < n; k++) posB[B[k]] = k;
        vector<char> used(n);
        double pairBest = 0; int pi = -1, pj = -1;
        for (int i = 1; i < n; i += 1) {
            // child = A[0..i) + B-order of rest up to B position j (exclusive) + A-order of remaining
            fill(used.begin(), used.end(), 0); vector<int> c; c.reserve(n);
            for (int k = 0; k < i; k++) { c.push_back(A[k]); used[A[k]] = 1; }
            int jmax = TWO ? n : n; int jstep = TWO ? 8 : n;
            vector<int> mid;
            for (int j = 0; j <= n; j++) {
                if (j > 0) { int u = B[j - 1]; if (!used[u]) { mid.push_back(u); } }
                if (j % jstep != 0 && j != n) continue;
                if (!TWO && j != n) continue;
                vector<int> ch = c; vector<char> u2 = used; for (int u : mid) { ch.push_back(u); u2[u] = 1; }
                for (int k = 0; k < n; k++) if (!u2[A[k]]) ch.push_back(A[k]);
                nch++;
                if (!feasible(ch)) continue; nfe++;
                double s2 = scoreOf(evalOrd(ch));
                if (s2 > pairBest) { pairBest = s2; pi = i; pj = j; }
                if (s2 > best) { best = s2; bestC = ch; }
            }
            (void)jmax;
        }
        fprintf(stderr, "A=%s(%.4f) B=%s(%.4f): best child %.4f at i=%d j=%d\n", argv[a + 1], sc[a], argv[b + 1], sc[b], pairBest, pi, pj);
    }
    fprintf(stderr, "OX: bestParent %.4f -> %.4f (%+.3f%%) children=%lld feasible=%lld\n", sc[bi], best, 100 * (best / sc[bi] - 1), nch, nfe);
    for (int k = 0; k < n; k++) printf("%d%c", bestC[k] + 1, k + 1 < n ? ' ' : '\n');
}
