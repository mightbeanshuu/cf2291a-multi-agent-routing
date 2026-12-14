#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <unordered_map>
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

int main(int argc, char** argv) {
    if (argc < 3) return 1;
    Inst I = read_inst(argv[1]);
    int n = I.n;
    vector<int> base_p(n);
    FILE* fo = fopen(argv[2], "r");
    for (int i = 0; i < n; i++) { if (fscanf(fo, "%d", &base_p[i]) != 1) exit(1); base_p[i]--; }
    fclose(fo);
    int bw = (argc >= 4 ? atoi(argv[3]) : 30000);

    auto eval_full = [&](const vector<int>& p, double* oG=nullptr, double* oE=nullptr, ll* oC=nullptr) -> double {
        ll T = I.L0, C = 0; double G = 0, E = 0;
        for (int i = 0; i < n; i++) {
            int x = p[i];
            if (i < I.l[x] || i > I.r[x]) return -1e9;
            C += I.pin[x] * T + I.pout[x] * I.O[x];
            T += I.O[x];
            if (i + 1 < n) { G += I.S[(size_t)x * n + p[i + 1]]; E += I.R[(size_t)x * n + p[i + 1]]; }
        }
        if (C > I.B) return -1e9;
        if (oG) *oG = G;
        if (oE) *oE = E;
        if (oC) *oC = C;
        return 100.0 * (I.Q + G) / I.U * exp(-(double)C / I.B) * exp(-0.002 * E);
    };
    double bG, bE; ll bC;
    double base_sc = eval_full(base_p, &bG, &bE, &bC);

    // Precompute bitsets of r <= k per position k for instant deadline pruning
    vector<int> by_r[512];
    for (int i = 0; i < n; i++) by_r[I.r[i]].push_back(i);

    if (n <= 25) {
        // Exact DP with multiple lambdas + B&B state pruning
        // Notice: keep (mask, last) -> best score across multiple lams, or exact Pareto (C, G, E)?
        // Better: exact DP with fixed tangent lambda = wC/wG AND check exact best over 5 lams, PLUS exact B&B DFS if states tiny!
        ll dfs_leaves = 0;
        double best_sc = base_sc;
        vector<int> cur(n), used(n, 0);
        // Check branch-and-bound first with 2s cap
        // Simple admissible suffix UB: for remaining nodes, optimistic G = sum_{u unplaced} max_{j != u, compat} S[u][j] - max single out? Actually max_{pos k..n-2} best_out
        vector<double> max_out(n, 0), min_out_R(n, 1e9);
        for (int u = 0; u < n; u++) {
            for (int v = 0; v < n; v++) if (u != v && I.l[u] < I.r[v]) {
                max_out[u] = max(max_out[u], I.S[(size_t)u * n + v]);
                min_out_R[u] = min(min_out_R[u], I.R[(size_t)u * n + v]);
            }
        }
        // Admissible minimum future Smith cost via unplaced sorted by pin/O
        auto t0 = chrono::steady_clock::now();
        bool timed_out = false;
        vector<int> rem_list;
        auto dfs = [&](auto& self, int k, ll T, ll C, double G, double E, int last) -> void {
            if (timed_out) return;
            if ((++dfs_leaves & 4095) == 0) {
                if (chrono::duration<double>(chrono::steady_clock::now() - t0).count() > 2.5) { timed_out = true; return; }
            }
            // Deadline check: any unplaced item with r < k?
            for (int u : by_r[k - 1 > 0 ? k - 1 : 0]) {} // handled when placing
            if (k == n) {
                double sc = 100.0 * (I.Q + G) / I.U * exp(-(double)C / I.B) * exp(-0.002 * E);
                if (sc > best_sc) best_sc = sc;
                return;
            }
            // Must place any unplaced with r == k? If >1 unplaced with r == k, impossible!
            int must = -1;
            for (int u = 0; u < n; u++) if (!used[u]) {
                if (I.r[u] < k) return;
                if (I.r[u] == k) { if (must != -1) return; must = u; }
            }
            // Hall check on next few deadlines + UB
            double rem_max_g = 0;
            rem_list.clear();
            for (int u = 0; u < n; u++) if (!used[u]) { rem_max_g += max_out[u]; rem_list.push_back(u); }
            // Wait: one of remaining nodes is LAST node (0 outgoing edge), subtract min(max_out)
            double min_mo = 1e9;
            for (int u : rem_list) min_mo = min(min_mo, max_out[u]);
            rem_max_g -= min_mo;
            // Smith LB on remaining C
            sort(rem_list.begin(), rem_list.end(), [&](int a, int b) {
                return I.pin[a] * I.O[b] > I.pin[b] * I.O[a];
            });
            ll Tr = T, Clb = C;
            for (int u : rem_list) { Clb += I.pin[u] * Tr + I.pout[u] * I.O[u]; Tr += I.O[u]; }
            if (Clb > I.B) return;
            double ub = 100.0 * (I.Q + G + rem_max_g) / I.U * exp(-(double)Clb / I.B) * exp(-0.002 * E);
            if (ub <= best_sc + 1e-9) return;

            if (must != -1) {
                if (I.l[must] > k) return;
                ll nC = C + I.pin[must] * T + I.pout[must] * I.O[must];
                if (nC <= I.B) {
                    used[must] = 1;
                    double dg = (last >= 0 ? I.S[(size_t)last * n + must] : 0.0);
                    double de = (last >= 0 ? I.R[(size_t)last * n + must] : 0.0);
                    self(self, k + 1, T + I.O[must], nC, G + dg, E + de, must);
                    used[must] = 0;
                }
                return;
            }
            vector<pair<double, int>> ord;
            for (int u = 0; u < n; u++) if (!used[u] && I.l[u] <= k && k <= I.r[u]) {
                double dg = (last >= 0 ? I.S[(size_t)last * n + u] : 0.0);
                double de = (last >= 0 ? I.R[(size_t)last * n + u] : 0.0);
                ord.push_back({dg - 10.0 * de, u});
            }
            sort(ord.rbegin(), ord.rend());
            for (auto [_, u] : ord) {
                ll nC = C + I.pin[u] * T + I.pout[u] * I.O[u];
                if (nC > I.B) continue;
                used[u] = 1;
                double dg = (last >= 0 ? I.S[(size_t)last * n + u] : 0.0);
                double de = (last >= 0 ? I.R[(size_t)last * n + u] : 0.0);
                self(self, k + 1, T + I.O[u], nC, G + dg, E + de, u);
                used[u] = 0;
            }
        };
        dfs(dfs, 0, I.L0, 0, 0.0, 0.0, -1);
        printf("EXACT_DFS %s | n=%d base=%.6f best=%.6f (%+.4f%%) | nodes=%lld timeout=%d\n",
               argv[1], n, base_sc, best_sc, (best_sc / base_sc - 1.0) * 100.0, dfs_leaves, (int)timed_out);
        return 0;
    }

    // For n <= 150 (e.g. n=70): Unconstrained wide multi-lambda beam with exact Hall(2) + exact Smith UB guidance!
    // No heuristic H biases! Exact prefix + admissible UB!
    double best_sc = base_sc;
    double lams[5] = {0.75, 0.90, 1.00, 1.12, 1.30};
    auto t0 = chrono::steady_clock::now();
    // Precompute Smith rank descending pin/O for remaining UB
    vector<int> smith_ord(n);
    iota(smith_ord.begin(), smith_ord.end(), 0);
    sort(smith_ord.begin(), smith_ord.end(), [&](int a, int b) {
        return (__int128)I.pin[a] * I.O[b] > (__int128)I.pin[b] * I.O[a];
    });
    // Precompute max_out per node and top max_in per node (average of both = tight local edge potential!)
    vector<double> pot_out(n, 0), pot_in(n, 0);
    for (int u = 0; u < n; u++) {
        for (int v = 0; v < n; v++) if (u != v && I.l[u] < I.r[v]) {
            double w = I.S[(size_t)u * n + v] - 0.002 * (I.Q + bG) * I.R[(size_t)u * n + v];
            pot_out[u] = max(pot_out[u], w);
            pot_in[v] = max(pot_in[v], w);
        }
    }

    struct BeamSt {
        uint64_t m0, m1; // up to 128 items
        ll T, C;
        double G, E;
        double key;
        int last;
        bool has(int u) const { return u < 64 ? ((m0 >> u) & 1) : ((m1 >> (u - 64)) & 1); }
        void set(int u) { if (u < 64) m0 |= 1ULL << u; else m1 |= 1ULL << (u - 64); }
    };

    for (double mult : lams) {
        vector<BeamSt> beam;
        beam.push_back({0, 0, I.L0, 0, 0.0, 0.0, 0.0, -1});
        double wG = 1.0 / (I.Q + bG), wC = mult / (double)I.B, wE = 0.002;
        int per_w = bw / 5;
        for (int k = 0; k < n; k++) {
            vector<BeamSt> nxt;
            nxt.reserve(beam.size() * 6);
            for (const auto& st : beam) {
                // Deadline feasibility check for current k:
                int must = -1; bool bad = false;
                for (int u : by_r[k]) if (!st.has(u)) {
                    if (must != -1) { bad = true; break; }
                    must = u;
                }
                if (bad) continue;
                int lo_u = (must != -1 ? must : 0), hi_u = (must != -1 ? must + 1 : n);
                for (int u = lo_u; u < hi_u; u++) {
                    if (st.has(u) || I.l[u] > k || k > I.r[u]) continue;
                    // Check if placing u leaves any OTHER node with r == k unplaced (handled if must != -1, wait check r == k+1 <= 1!)
                    int cnt_next = 0;
                    if (k + 1 < n) {
                        for (int w : by_r[k + 1]) if (w != u && !st.has(w)) cnt_next++;
                        if (cnt_next > 1) continue;
                    }
                    ll nC = st.C + I.pin[u] * st.T + I.pout[u] * I.O[u];
                    if (nC > I.B) continue;
                    ll nT = st.T + I.O[u];
                    double nG = st.G + (st.last >= 0 ? I.S[(size_t)st.last * n + u] : 0.0);
                    double nE = st.E + (st.last >= 0 ? I.R[(size_t)st.last * n + u] : 0.0);
                    BeamSt ns = st;
                    ns.set(u); ns.T = nT; ns.C = nC; ns.G = nG; ns.E = nE; ns.last = u;

                    // Compute exact future Smith LB + remaining edge potential
                    ll Tr = nT, Clb = nC;
                    double rem_pot = 0;
                    for (int s : smith_ord) if (!ns.has(s)) {
                        Clb += I.pin[s] * Tr + I.pout[s] * I.O[s];
                        Tr += I.O[s];
                        rem_pot += 0.5 * (pot_out[s] + pot_in[s]);
                    }
                    if (Clb > I.B) continue;
                    if (k + 1 < n) rem_pot += 0.5 * pot_out[u];
                    ns.key = wG * (nG + rem_pot) - wC * (double)Clb - wE * nE;
                    nxt.push_back(ns);
                }
            }
            if (nxt.empty()) { beam.clear(); break; }
            sort(nxt.begin(), nxt.end(), [](const BeamSt& A, const BeamSt& B) {
                if (A.m0 != B.m0) return A.m0 < B.m0;
                if (A.m1 != B.m1) return A.m1 < B.m1;
                if (A.last != B.last) return A.last < B.last;
                return A.key > B.key;
            });
            vector<BeamSt> dedup;
            dedup.reserve(nxt.size());
            for (int i = 0; i < (int)nxt.size(); i++) {
                if (i == 0 || nxt[i].m0 != nxt[i-1].m0 || nxt[i].m1 != nxt[i-1].m1 || nxt[i].last != nxt[i-1].last) {
                    dedup.push_back(nxt[i]);
                }
            }
            if ((int)dedup.size() > per_w) {
                nth_element(dedup.begin(), dedup.begin() + per_w, dedup.end(), [](const BeamSt& A, const BeamSt& B) { return A.key > B.key; });
                dedup.resize(per_w);
            }
            beam.swap(dedup);
        }
        for (const auto& st : beam) {
            double sc = 100.0 * (I.Q + st.G) / I.U * exp(-(double)st.C / I.B) * exp(-0.002 * st.E);
            if (sc > best_sc) best_sc = sc;
        }
    }
    double t = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("WIDE_BEAM %s | n=%d bw=%d base=%.6f best=%.6f (%+.4f%%) | t=%.2fs\n",
           argv[1], n, bw, base_sc, best_sc, (best_sc / base_sc - 1.0) * 100.0, t);
    return 0;
}
