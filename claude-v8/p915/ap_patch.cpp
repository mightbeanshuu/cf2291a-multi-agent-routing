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

int main(int argc, char** argv) {
    if (argc < 2) return 1;
    Inst I = read_inst(argv[1]);
    int n = I.n;
    double G0 = 0.88 * 100.0 * (n - 1);
    double QG = I.Q + G0;
    double c_risk = 0.002 * QG;
    double b_to_S = QG / (double)I.B;

    vector<vector<int>> adj(n);
    vector<int> indeg(n, 0), topo;
    for (auto [u, v] : I.edges) { adj[u].push_back(v); indeg[v]++; }
    {
        vector<int> id = indeg, q;
        for (int i = 0; i < n; i++) if (id[i] == 0) q.push_back(i);
        for (size_t h = 0; h < q.size(); h++) {
            int u = q[h]; topo.push_back(u);
            for (int v : adj[u]) if (--id[v] == 0) q.push_back(v);
        }
    }
    int W64 = (n + 63) >> 6;
    vector<uint64_t> reach((size_t)n * W64, 0);
    for (int idx = (int)topo.size() - 1; idx >= 0; idx--) {
        int u = topo[idx];
        for (int v : adj[u]) {
            reach[(size_t)u * W64 + (v >> 6)] |= 1ULL << (v & 63);
            for (int w = 0; w < W64; w++) reach[(size_t)u * W64 + w] |= reach[(size_t)v * W64 + w];
        }
    }
    auto reaches = [&](int u, int v) -> bool {
        return (reach[(size_t)u * W64 + (v >> 6)] >> (v & 63)) & 1ULL;
    };
    vector<int> lt = I.l, rt = I.r;
    for (int u : topo) for (int v : adj[u]) lt[v] = max(lt[v], lt[u] + 1);
    for (int idx = (int)topo.size() - 1; idx >= 0; idx--) {
        int u = topo[idx];
        for (int v : adj[u]) rt[u] = min(rt[u], rt[v] - 1);
    }

    vector<int> sm(n), rk(n);
    iota(sm.begin(), sm.end(), 0);
    stable_sort(sm.begin(), sm.end(), [&](int a, int b) {
        __int128 lhs = (__int128)I.O[a] * I.pin[b];
        __int128 rhs = (__int128)I.O[b] * I.pin[a];
        if (lhs != rhs) return lhs < rhs;
        return a < b;
    });
    for (int i = 0; i < n; i++) rk[sm[i]] = i;

    auto cr = [&](int a, int b) -> double {
        return fabs((double)I.O[a] * I.pin[b] - (double)I.O[b] * I.pin[a]);
    };
    vector<double> chg((size_t)n * n, 0.0);
    for (int a = 0; a < n; a++) {
        for (int b = 0; b < n; b++) {
            if (a == b) continue;
            int ia = rk[a], ib = rk[b];
            double ch = (ib < ia) ? 0.5 * cr(a, b) : 0.0;
            int lo = min(ia, ib), hi = max(ia, ib);
            for (int x = lo + 1; x < hi; x++) ch += 0.25 * min(cr(sm[x], a), cr(sm[x], b));
            chg[(size_t)a * n + b] = ch / I.B * QG;
        }
    }

    auto score_ord = [&](const vector<int>& p, bool check_valid = true) -> double {
        if (check_valid) {
            vector<int> pos(n, -1);
            for (int i = 0; i < n; i++) {
                if (p[i] < 0 || p[i] >= n || pos[p[i]] != -1 || i < I.l[p[i]] || i > I.r[p[i]]) return -1e9;
                pos[p[i]] = i;
            }
            for (auto [u, v] : I.edges) if (pos[u] > pos[v]) return -1e9;
        }
        ll T = I.L0, C = 0; double G = 0, E = 0;
        for (int i = 0; i < n; i++) {
            C += I.pin[p[i]] * T + I.pout[p[i]] * I.O[p[i]];
            T += I.O[p[i]];
            if (i + 1 < n) { G += I.S[(size_t)p[i] * n + p[i + 1]]; E += I.R[(size_t)p[i] * n + p[i + 1]]; }
        }
        if (check_valid && C > I.B) return -1e9;
        return 100.0 * (I.Q + G) / I.U * exp(-(double)C / I.B) * exp(-0.002 * E);
    };

    int N = n + 1;
    const double FORB = -1e11;
    for (int band : {30, 50, 80, 120, n}) {
        for (double mu : {0.5, 1.0, 1.5, 2.0}) {
            vector<double> W((size_t)N * N, FORB);
            for (int i = 0; i < n; i++) {
                W[(size_t)i * N + n] = 0.0;
                W[(size_t)n * N + i] = 0.0;
                for (int j = 0; j < n; j++) {
                    if (i == j) continue;
                    if (band < n && abs(rk[i] - rk[j]) > band) continue;
                    if (lt[i] + 1 > rt[j] || rt[i] + 1 < lt[j] || reaches(j, i)) continue;
                    double w = I.S[(size_t)i * n + j] - c_risk * I.R[(size_t)i * n + j] - mu * chg[(size_t)i * n + j];
                    W[(size_t)i * N + j] = w;
                }
            }
            auto [apv, succ] = hungarian_max(N, W);

            // Count cycles & Karp-Steele patch
            auto wlink = [&](int a, int b) -> double {
                if (a == n || b == n) return 0.0;
                if (reaches(b, a) || lt[a] + 1 > rt[b] || rt[a] + 1 < lt[b]) return -1e9;
                return I.S[(size_t)a * n + b] - c_risk * I.R[(size_t)a * n + b] - mu * chg[(size_t)a * n + b];
            };
            int ncyc = 0;
            {
                vector<char> vis(N, 0);
                for (int i = 0; i < N; i++) if (!vis[i]) {
                    ncyc++; int x = i; while (!vis[x]) { vis[x] = 1; x = succ[x]; }
                }
            }
            vector<int> s2 = succ;
            while (true) {
                vector<int> cid(N, -1);
                vector<vector<int>> cycs;
                for (int i = 0; i < N; i++) if (cid[i] < 0) {
                    int id = (int)cycs.size();
                    cycs.emplace_back();
                    int x = i;
                    while (cid[x] < 0) { cid[x] = id; cycs.back().push_back(x); x = s2[x]; }
                }
                if (cycs.size() == 1) break;
                // Patch smallest non-dummy cycle (or smallest cycle) into the main dummy cycle!
                int best_c = -1, min_sz = 1e9;
                for (int c = 0; c < (int)cycs.size(); c++) {
                    bool has_dum = (cid[n] == c);
                    if (!has_dum && (int)cycs[c].size() < min_sz) { min_sz = (int)cycs[c].size(); best_c = c; }
                }
                if (best_c < 0) best_c = 0;
                double best_delta = -1e18;
                int bu = -1, bv = -1;
                // Patch cycle best_c into main dummy cycle (or largest other cycle)
                int other_c = cid[n];
                if (other_c == best_c) other_c = (best_c == 0 ? 1 : 0);
                for (int u : cycs[best_c]) {
                    int su = s2[u];
                    for (int v : cycs[other_c]) {
                        int sv = s2[v];
                        double d = wlink(u, sv) + wlink(v, su) - wlink(u, su) - wlink(v, sv);
                        if (d > best_delta) { best_delta = d; bu = u; bv = v; }
                    }
                }
                if (bu < 0 || best_delta < -1e8) {
                    // Fallback unconstrained
                    for (int u : cycs[best_c]) {
                        int su = s2[u];
                        for (int v : cycs[other_c]) {
                            int sv = s2[v];
                            double wu = (u == n || sv == n) ? 0 : I.S[(size_t)u * n + sv] - c_risk * I.R[(size_t)u * n + sv] - mu * chg[(size_t)u * n + sv];
                            double wv = (v == n || su == n) ? 0 : I.S[(size_t)v * n + su] - c_risk * I.R[(size_t)v * n + su] - mu * chg[(size_t)v * n + su];
                            double d = wu + wv - wlink(u, su) - wlink(v, sv);
                            if (d > best_delta) { best_delta = d; bu = u; bv = v; }
                        }
                    }
                }
                int su = s2[bu], sv = s2[bv];
                s2[bu] = sv;
                s2[bv] = su;
            }
            vector<int> ord;
            int cur = s2[n];
            while (cur != n) { ord.push_back(cur); cur = s2[cur]; }
            double raw_sc = score_ord(ord, false);
            double valid_sc = score_ord(ord, true);
            printf("band=%3d mu=%.1f cyc=%2d raw_pts=%.4f valid_pts=%.4f\n", band, mu, ncyc, raw_sc, valid_sc);
        }
    }
    return 0;
}
