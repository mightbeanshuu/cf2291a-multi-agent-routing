#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <random>
#include <vector>
using namespace std;
using ll = long long;

struct Inst {
    int n, m;
    ll L0, B;
    vector<double> Qv;
    vector<ll> O, pin, pout;
    double Q = 0, U = 0;
    vector<double> S, R;
    vector<pair<int,int>> edges;
    vector<int> l, r;
};

static Inst read_inst(const char* path) {
    FILE* f = fopen(path, "r");
    if (!f) { fprintf(stderr, "open fail %s\n", path); exit(1); }
    Inst I;
    if (fscanf(f, "%d %lld %lld", &I.n, &I.L0, &I.B) != 3) exit(1);
    int n = I.n;
    I.Qv.resize(n); I.O.resize(n); I.pin.resize(n); I.pout.resize(n);
    for (int i = 0; i < n; i++) {
        if (fscanf(f, "%lf %lld %lld %lld", &I.Qv[i], &I.O[i], &I.pin[i], &I.pout[i]) != 4) exit(1);
        I.Q += I.Qv[i];
    }
    I.U = I.Q + 100.0 * (n - 1);
    I.S.resize((size_t)n * n); I.R.resize((size_t)n * n);
    for (size_t i = 0; i < (size_t)n * n; i++) if (fscanf(f, "%lf", &I.S[i]) != 1) exit(1);
    for (size_t i = 0; i < (size_t)n * n; i++) if (fscanf(f, "%lf", &I.R[i]) != 1) exit(1);
    if (fscanf(f, "%d", &I.m) != 1) exit(1);
    I.edges.resize(I.m);
    for (int i = 0; i < I.m; i++) {
        int u, v;
        if (fscanf(f, "%d %d", &u, &v) != 2) exit(1);
        I.edges[i] = {u - 1, v - 1};
    }
    I.l.resize(n); I.r.resize(n);
    for (int i = 0; i < n; i++) {
        int a, b;
        if (fscanf(f, "%d %d", &a, &b) != 2) exit(1);
        I.l[i] = a - 1; I.r[i] = b - 1;
    }
    fclose(f);
    return I;
}

static pair<double, vector<int>> hungarian_max(int N, const vector<double>& W) {
    const double INF = 1e15;
    vector<double> u(N + 1, 0), v(N + 1, 0), minv(N + 1);
    vector<int> p(N + 1, 0), way(N + 1, 0);
    vector<char> used(N + 1);
    for (int i = 1; i <= N; i++) {
        p[0] = i; int j0 = 0;
        fill(minv.begin(), minv.end(), INF); fill(used.begin(), used.end(), 0);
        do {
            used[j0] = 1; int i0 = p[j0], j1 = 0; double delta = INF;
            for (int j = 1; j <= N; j++) if (!used[j]) {
                double cur = -W[(size_t)(i0 - 1) * N + (j - 1)] - u[i0] - v[j];
                if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                if (minv[j] < delta) { delta = minv[j]; j1 = j; }
            }
            for (int j = 0; j <= N; j++) { if (used[j]) { u[p[j]] += delta; v[j] -= delta; } else minv[j] -= delta; }
            j0 = j1;
        } while (p[j0] != 0);
        do { int j1 = way[j0]; p[j0] = p[j1]; j0 = j1; } while (j0);
    }
    vector<int> match_row(N);
    for (int j = 1; j <= N; j++) if (p[j] > 0) match_row[p[j] - 1] = j - 1;
    return {v[0], match_row};
}

// Contract strong contiguous segments (same-length swaps via Hungarian OR general Or-opt/insertion? Wait:
// In Subpath-ASSIGN, slots can have DIFFERENT segment lengths ONLY if the remaining order shifts!
// Wait: shifting intervening fixed segments breaks windows! So to keep ALL fixed windows intact,
// either (1) remove k non-adjacent segments of EQUAL length L (e.g. L=2,3,4 pairs/triples!) OR
// (2) remove k adjacent segments inside a single window [lo, hi] (reordered via AP/subpath)!)
// Notice: equal-length subpaths keep EVERY fixed skeleton node's exact index invariant!
int main(int argc, char** argv) {
    if (argc < 4) return 1;
    Inst I = read_inst(argv[1]);
    int n = I.n;
    vector<int> ord(n);
    FILE* fo = fopen(argv[2], "r");
    for (int i = 0; i < n; i++) { if (fscanf(fo, "%d", &ord[i]) != 1) exit(1); ord[i]--; }
    fclose(fo);

    vector<vector<int>> adj(n), radj(n);
    vector<int> indeg(n, 0), topo;
    for (auto [u, v] : I.edges) { adj[u].push_back(v); radj[v].push_back(u); indeg[v]++; }
    {
        vector<int> id = indeg, q;
        for (int i = 0; i < n; i++) if (id[i] == 0) q.push_back(i);
        for (size_t h = 0; h < q.size(); h++) {
            int u = q[h]; topo.push_back(u);
            for (int v : adj[u]) if (--id[v] == 0) q.push_back(v);
        }
    }
    int W64 = (n + 63) >> 6;
    vector<uint64_t> reach((size_t)n * W64, 0), rreach((size_t)n * W64, 0);
    for (int idx = (int)topo.size() - 1; idx >= 0; idx--) {
        int u = topo[idx];
        for (int v : adj[u]) {
            reach[(size_t)u * W64 + (v >> 6)] |= 1ULL << (v & 63);
            for (int w = 0; w < W64; w++) reach[(size_t)u * W64 + w] |= reach[(size_t)v * W64 + w];
        }
    }
    for (int u : topo) {
        for (int p : radj[u]) {
            rreach[(size_t)u * W64 + (p >> 6)] |= 1ULL << (p & 63);
            for (int w = 0; w < W64; w++) rreach[(size_t)u * W64 + w] |= rreach[(size_t)p * W64 + w];
        }
    }
    auto reaches = [&](int u, int v) -> bool {
        return (reach[(size_t)u * W64 + (v >> 6)] >> (v & 63)) & 1ULL;
    };

    auto eval = [&](const vector<int>& p, double* outG = nullptr) -> double {
        vector<int> pos(n, -1);
        for (int i = 0; i < n; i++) {
            if (p[i] < 0 || p[i] >= n || pos[p[i]] != -1 || i < I.l[p[i]] || i > I.r[p[i]]) return -1e9;
            pos[p[i]] = i;
        }
        for (auto [u, v] : I.edges) if (pos[u] > pos[v]) return -1e9;
        ll T = I.L0, C = 0;
        for (int x : p) { C += I.pin[x] * T + I.pout[x] * I.O[x]; T += I.O[x]; }
        if (C > I.B) return -1e9;
        double G = 0, E = 0;
        for (int i = 0; i + 1 < n; i++) { G += I.S[(size_t)p[i] * n + p[i + 1]]; E += I.R[(size_t)p[i] * n + p[i + 1]]; }
        if (outG) *outG = G;
        return 100.0 * (I.Q + G) / I.U * exp(-(double)C / I.B) * exp(-0.002 * E);
    };

    double best_pts = eval(ord), start_pts = best_pts;
    vector<int> best_ord = ord;
    int improvements = 0, n_bet_lin = 0;
    mt19937_64 rng(7);

    // Try fixed-length L in {2,3,4,5} non-adjacent subpath ASSIGN
    auto try_subpaths = [&](int L, const vector<int>& starts) -> bool {
        int k = (int)starts.size();
        if (k < 2) return false;
        vector<char> in_P(n, 0);
        for (int s : starts) for (int d = 0; d < L; d++) in_P[s + d] = 1;
        // Check antichain across all nodes between distinct blocks
        vector<int> block_of_pos(n, -1);
        for (int g = 0; g < k; g++) for (int d = 0; d < L; d++) block_of_pos[starts[g] + d] = g;
        vector<int> pos_of(n);
        for (int i = 0; i < n; i++) pos_of[ord[i]] = i;
        for (int g = 0; g < k; g++) {
            for (int d = 0; d < L; d++) {
                int u = ord[starts[g] + d];
                for (int h = g + 1; h < k; h++) for (int e = 0; e < L; e++) {
                    int v = ord[starts[h] + e];
                    if (reaches(u, v) || reaches(v, u)) return false;
                }
            }
        }
        double cG; eval(ord, &cG);
        double QG = I.Q + cG, c_risk = 0.002 * QG;
        // Aggregate O, pin, internal cost, fixed boundaries
        vector<ll> bO(k, 0), bPin(k, 0), bInt(k, 0);
        vector<int> lo_pos(k, 0), hi_pos(k, n - L);
        for (int a = 0; a < k; a++) {
            int fmin = 0, fmax = n - L;
            ll t_cur = 0;
            for (int d = 0; d < L; d++) {
                int u = ord[starts[a] + d];
                bInt[a] += I.pin[u] * t_cur + I.pout[u] * I.O[u];
                t_cur += I.O[u];
                bO[a] += I.O[u]; bPin[a] += I.pin[u];
                fmin = max(fmin, I.l[u] - d);
                fmax = min(fmax, I.r[u] - d);
                for (int w = 0; w < W64; w++) {
                    uint64_t m1 = rreach[(size_t)u * W64 + w];
                    while (m1) {
                        int anc = (w << 6) + __builtin_ctzll(m1); m1 &= m1 - 1;
                        if (!in_P[pos_of[anc]]) fmin = max(fmin, pos_of[anc] + 1 - d);
                    }
                    uint64_t m2 = reach[(size_t)u * W64 + w];
                    while (m2) {
                        int dec = (w << 6) + __builtin_ctzll(m2); m2 &= m2 - 1;
                        if (!in_P[pos_of[dec]]) fmax = min(fmax, pos_of[dec] - 1 - d);
                    }
                }
            }
            lo_pos[a] = fmin; hi_pos[a] = fmax;
        }
        vector<ll> pref_fixO(n + 1, 0), suff_fixPin(n + 1, 0);
        pref_fixO[0] = I.L0;
        for (int i = 0; i < n; i++) pref_fixO[i + 1] = pref_fixO[i] + (in_P[i] ? 0 : I.O[ord[i]]);
        for (int i = n - 1; i >= 0; i--) suff_fixPin[i] = suff_fixPin[i + 1] + (in_P[i] ? 0 : I.pin[ord[i]]);
        ll sumO = accumulate(bO.begin(), bO.end(), 0LL), sumP = accumulate(bPin.begin(), bPin.end(), 0LL);

        const double FORB = -1e12;
        vector<double> W((size_t)k * k, FORB);
        double cur_sum = 0.0;
        for (int a = 0; a < k; a++) {
            int head = ord[starts[a]], tail = ord[starts[a] + L - 1];
            double avgO = (double)(sumO - bO[a]) / max(1, k - 1);
            double avgP = (double)(sumP - bPin[a]) / max(1, k - 1);
            for (int g = 0; g < k; g++) {
                int p = starts[g];
                if (p < lo_pos[a] || p > hi_pos[a]) continue;
                double lv = 0.0;
                if (p > 0) { int Lf = ord[p - 1]; lv += I.S[(size_t)Lf * n + head] - c_risk * I.R[(size_t)Lf * n + head]; }
                if (p + L < n) { int Rf = ord[p + L]; lv += I.S[(size_t)tail * n + Rf] - c_risk * I.R[(size_t)tail * n + Rf]; }
                double estT = (double)pref_fixO[p] + g * avgO;
                double estP = (double)suff_fixPin[p + L] + (k - 1 - g) * avgP;
                double est_c = bPin[a] * estT + bO[a] * estP + bInt[a];
                W[(size_t)a * k + g] = lv - est_c / I.B * QG;
            }
            cur_sum += W[(size_t)a * k + a];
        }
        auto [val, match] = hungarian_max(k, W);
        if (val > cur_sum + 1e-6) n_bet_lin++;
        vector<int> cand = ord;
        bool same = true;
        for (int a = 0; a < k; a++) {
            int g = match[a];
            if (g < 0 || W[(size_t)a * k + g] <= FORB / 2) return false;
            if (g != a) same = false;
            for (int d = 0; d < L; d++) cand[starts[g] + d] = ord[starts[a] + d];
        }
        if (same) return false;
        double pn = eval(cand);
        if (pn > best_pts + 1e-7) { best_pts = pn; best_ord = cand; ord = cand; improvements++; return true; }
        return false;
    };

    for (int L : {2, 3, 4, 5}) {
        // Weakest-junction bounded segments + periodic non-adjacent sweeps
        for (int step_off = 0; step_off < L + 1; step_off++) {
            for (int span_start = 0; span_start + 30 * (L + 1) < n; span_start += 20) {
                vector<int> starts;
                for (int p = span_start + step_off; p + L <= min(n, span_start + 30 * (L + 1)); p += L + 1) {
                    starts.push_back(p);
                }
                try_subpaths(L, starts);
            }
        }
        // Global weakest boundary L-segments
        for (int it = 0; it < 150; it++) {
            double cG; eval(ord, &cG);
            double c_risk = 0.002 * (I.Q + cG);
            vector<pair<double, int>> segs;
            for (int p = 0; p + L <= n; p++) {
                double lw = 0;
                if (p > 0) lw += I.S[(size_t)ord[p - 1] * n + ord[p]] - c_risk * I.R[(size_t)ord[p - 1] * n + ord[p]];
                if (p + L < n) lw += I.S[(size_t)ord[p + L - 1] * n + ord[p + L]] - c_risk * I.R[(size_t)ord[p + L - 1] * n + ord[p + L]];
                double jit = (it == 0) ? 0.0 : (double)((rng() % 10000) - 5000) * 0.01;
                segs.push_back({lw + jit, p});
            }
            sort(segs.begin(), segs.end());
            vector<char> ban(n, 0);
            vector<int> starts;
            for (auto [w, p] : segs) {
                bool ok = true;
                for (int q = max(0, p - 1); q <= min(n - 1, p + L); q++) if (ban[q]) { ok = false; break; }
                if (!ok) continue;
                starts.push_back(p);
                for (int q = max(0, p - 1); q <= min(n - 1, p + L); q++) ban[q] = 1;
                if ((int)starts.size() >= 28) break;
            }
            sort(starts.begin(), starts.end());
            try_subpaths(L, starts);
        }
    }

    FILE* fout = fopen(argv[3], "w");
    for (int i = 0; i < n; i++) fprintf(fout, "%d%c", best_ord[i] + 1, i + 1 == n ? '\n' : ' ');
    fclose(fout);
    printf("start=%.4f -> best=%.4f (%+.4f%%) impr=%d bet_lin=%d\n",
           start_pts, best_pts, 100.0 * (best_pts / start_pts - 1.0), improvements, n_bet_lin);
    return 0;
}
