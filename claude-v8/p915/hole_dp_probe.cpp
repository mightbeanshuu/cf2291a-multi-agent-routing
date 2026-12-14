#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <random>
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
    vector<int> p(n);
    FILE* fo = fopen(argv[2], "r");
    if (!fo) exit(1);
    for (int i = 0; i < n; i++) { if (fscanf(fo, "%d", &p[i]) != 1) exit(1); p[i]--; }
    fclose(fo);

    // Transitive reachability bitsets (n <= 500 -> 8 uint64_t words)
    int W = (n + 63) / 64;
    vector<vector<uint64_t>> reach(n, vector<uint64_t>(W, 0));
    vector<vector<uint64_t>> rreach(n, vector<uint64_t>(W, 0));
    for (auto [u, v] : I.edges) {
        reach[u][v >> 6] |= 1ULL << (v & 63);
        rreach[v][u >> 6] |= 1ULL << (u & 63);
    }
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if ((reach[i][k >> 6] >> (k & 63)) & 1) {
                for (int w = 0; w < W; w++) reach[i][w] |= reach[k][w];
            }
        }
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if ((reach[i][j >> 6] >> (j & 63)) & 1) rreach[j][i >> 6] |= 1ULL << (i & 63);

    auto is_reach = [&](int u, int v) -> bool {
        return (reach[u][v >> 6] >> (v & 63)) & 1;
    };

    auto eval_full = [&](const vector<int>& perm, double* oG = nullptr, double* oE = nullptr, ll* oC = nullptr) -> double {
        ll T = I.L0, C = 0; double G = 0, E = 0;
        for (int i = 0; i < n; i++) {
            int x = perm[i];
            if (i < I.l[x] || i > I.r[x]) return -1e9;
            C += I.pin[x] * T + I.pout[x] * I.O[x];
            T += I.O[x];
            if (i + 1 < n) {
                G += I.S[(size_t)x * n + perm[i + 1]];
                E += I.R[(size_t)x * n + perm[i + 1]];
            }
        }
        if (C > I.B) return -1e9;
        if (oG) *oG = G;
        if (oE) *oE = E;
        if (oC) *oC = C;
        return 100.0 * (I.Q + G) / I.U * exp(-(double)C / I.B) * exp(-0.002 * E);
    };

    double baseG, baseE, cur_sc;
    ll baseC;
    cur_sc = eval_full(p, &baseG, &baseE, &baseC);
    double start_sc = cur_sc;

    auto t0 = chrono::steady_clock::now();
    mt19937_64 rng(42);

    // Track attempts/improvements
    int dp_tried = 0, dp_impr = 0;
    int beam_tried = 0, beam_impr = 0;

    // Helper: run exact Held-Karp DP on sorted hole positions h[0..k-1] (k <= 16)
    auto solve_holes_dp = [&](const vector<int>& holes_in) -> bool {
        vector<int> h = holes_in;
        sort(h.begin(), h.end());
        h.erase(unique(h.begin(), h.end()), h.end());
        int k = (int)h.size();
        if (k < 2 || k > 15) return false;

        vector<bool> is_hole(n, false);
        vector<int> X(k);
        for (int m = 0; m < k; m++) { is_hole[h[m]] = true; X[m] = p[h[m]]; }

        // Compute fixed prefix O and fixed suffix pin
        vector<ll> prefO_fixed(n + 1, 0), suffPin_fixed(n + 1, 0);
        ll C_fixed = 0;
        {
            ll T_fixed = I.L0;
            for (int i = 0; i < n; i++) {
                prefO_fixed[i + 1] = prefO_fixed[i] + (is_hole[i] ? 0 : I.O[p[i]]);
                if (!is_hole[i]) {
                    C_fixed += I.pin[p[i]] * T_fixed + I.pout[p[i]] * I.O[p[i]];
                    T_fixed += I.O[p[i]];
                }
            }
            for (int i = n - 1; i >= 0; i--) {
                suffPin_fixed[i] = suffPin_fixed[i + 1] + (is_hole[i] ? 0 : I.pin[p[i]]);
            }
        }
        // Fixed G and E (edges where NEITHER endpoint is a hole)
        double G_fixed = 0, E_fixed = 0;
        for (int i = 0; i + 1 < n; i++) {
            if (!is_hole[i] && !is_hole[i + 1]) {
                G_fixed += I.S[(size_t)p[i] * n + p[i + 1]];
                E_fixed += I.R[(size_t)p[i] * n + p[i + 1]];
            }
        }

        // For each x in X: valid hole mask + internal precedence mask
        vector<int> valid_m(k, 0);
        vector<uint32_t> precX(k, 0);
        // Quick fixed precedence bounds [lo_x, hi_x]
        for (int a = 0; a < k; a++) {
            int u = X[a];
            int lo = I.l[u], hi = I.r[u];
            if (I.m > 0) {
                for (int i = 0; i < n; i++) if (!is_hole[i]) {
                    int f = p[i];
                    if (is_reach(f, u)) lo = max(lo, i + 1);
                    if (is_reach(u, f)) hi = min(hi, i - 1);
                }
            }
            for (int m = 0; m < k; m++) {
                if (h[m] >= lo && h[m] <= hi) valid_m[a] |= (1 << m);
            }
            if (valid_m[a] == 0) return false;
            for (int b = 0; b < k; b++) if (a != b && is_reach(X[b], X[a])) precX[a] |= (1U << b);
        }

        // Fixed neighbor edge contributions for placing X[a] at h[m]
        vector<vector<double>> fixG(k, vector<double>(k, 0.0)), fixE(k, vector<double>(k, 0.0));
        vector<vector<ll>> selfFixC(k, vector<ll>(k, 0));
        for (int m = 0; m < k; m++) {
            int pos = h[m];
            bool adjL = (m > 0 && h[m - 1] == pos - 1);
            bool adjR = (m + 1 < k && h[m + 1] == pos + 1);
            for (int a = 0; a < k; a++) {
                int u = X[a];
                double gf = 0, ef = 0;
                if (pos > 0 && !adjL) {
                    int L = p[pos - 1];
                    gf += I.S[(size_t)L * n + u];
                    ef += I.R[(size_t)L * n + u];
                }
                if (pos + 1 < n && !adjR) {
                    int Rn = p[pos + 1];
                    gf += I.S[(size_t)u * n + Rn];
                    ef += I.R[(size_t)u * n + Rn];
                }
                fixG[m][a] = gf;
                fixE[m][a] = ef;
                // Cost contribution independent of mask except sumO(mask)*pin[u]
                selfFixC[m][a] = I.pin[u] * (I.L0 + prefO_fixed[pos]) + I.pout[u] * I.O[u] + I.O[u] * suffPin_fixed[pos + 1];
            }
        }

        // Precompute sumO(mask)
        int ALL = (1 << k);
        vector<ll> sumO(ALL, 0);
        for (int mask = 1; mask < ALL; mask++) {
            int b = __builtin_ctz(mask);
            sumO[mask] = sumO[mask ^ (1 << b)] + I.O[X[b]];
        }

        // Group masks by popcount m = 0..k
        vector<vector<int>> by_pop(k + 1);
        for (int mask = 0; mask < ALL; mask++) by_pop[__builtin_popcount(mask)].push_back(mask);

        double g_cur, e_cur; ll c_cur;
        cur_sc = eval_full(p, &g_cur, &e_cur, &c_cur);
        double wG = 1.0 / (I.Q + g_cur);
        double wC = 1.0 / (double)I.B;
        double wE = 0.002;

        bool improved = false;
        // Try a couple C weights in case budget is near B or slope slightly shifts
        double c_mults[2] = {1.0, (double)c_cur > 0.94 * I.B ? 1.08 : 0.95};
        for (int cm = 0; cm < 2; cm++) {
            double WC = wC * c_mults[cm];
            // Wait: if h[m+1] == h[m]+1, next step needs last element; otherwise collapse!
            // Store flat DP by layer m: states are mask (if !adjPrev[m]) or (mask * k + last)
            // Simpler: always detect if any adjacency exists; even with k=15, sparse transitions per popcount!
            struct State {
                double val;
                int8_t par_last;
            };
            // To avoid huge memory, store full parent info in flat vectors per layer
            vector<bool> adjPrev(k, false);
            for (int m = 1; m < k; m++) adjPrev[m] = (h[m] == h[m - 1] + 1);

            // Best values per layer:
            // At layer m (after filling 0..m-1): if adjNext (= m<k && adjPrev[m]), store [mask * k + last]
            // Wait: we only need previous layer's DP table and parent backpointers per layer!
            vector<vector<int8_t>> back_a(k);
            vector<vector<int8_t>> back_pl(k);
            int width_prev = 1;
            vector<double> dp_prev(ALL, -1e18);
            dp_prev[0] = 0.0;

            for (int m = 0; m < k; m++) {
                bool need_last_cur = (m + 1 < k && adjPrev[m + 1]);
                int width_cur = need_last_cur ? k : 1;
                vector<double> dp_cur((size_t)ALL * width_cur, -1e18);
                back_a[m].assign((size_t)ALL * width_cur, -1);
                back_pl[m].assign((size_t)ALL * width_cur, -1);

                bool is_adj = adjPrev[m];
                for (int mask : by_pop[m]) {
                    ll o_prev = sumO[mask];
                    for (int pl = 0; pl < width_prev; pl++) {
                        double base_v = dp_prev[(size_t)mask * width_prev + pl];
                        if (base_v < -1e17) continue;
                        for (int a = 0; a < k; a++) {
                            if ((mask >> a) & 1) continue;
                            if (!((valid_m[a] >> m) & 1)) continue;
                            if ((precX[a] & ~mask) != 0) continue;
                            int u = X[a];
                            double dg = fixG[m][a];
                            double de = fixE[m][a];
                            if (is_adj) {
                                int prev_u = X[pl];
                                dg += I.S[(size_t)prev_u * n + u];
                                de += I.R[(size_t)prev_u * n + u];
                            }
                            ll dc = selfFixC[m][a] + I.pin[u] * o_prev;
                            double step_v = wG * dg - WC * (double)dc - wE * de;
                            double nv = base_v + step_v;
                            int nmask = mask | (1 << a);
                            int nl = need_last_cur ? a : 0;
                            size_t idx = (size_t)nmask * width_cur + nl;
                            if (nv > dp_cur[idx]) {
                                dp_cur[idx] = nv;
                                back_a[m][idx] = (int8_t)a;
                                back_pl[m][idx] = (int8_t)pl;
                            }
                        }
                    }
                }
                dp_prev.swap(dp_cur);
                width_prev = width_cur;
            }
            if (dp_prev[ALL - 1] > -1e17) {
                vector<int> cand = p;
                int mask = ALL - 1, nl = 0;
                for (int m = k - 1; m >= 0; m--) {
                    bool need_last_cur = (m + 1 < k && adjPrev[m + 1]);
                    int width_cur = need_last_cur ? k : 1;
                    size_t idx = (size_t)mask * width_cur + nl;
                    int a = back_a[m][idx];
                    int pl = back_pl[m][idx];
                    cand[h[m]] = X[a];
                    mask ^= (1 << a);
                    nl = pl;
                }
                double nsc = eval_full(cand);
                if (nsc > cur_sc + 1e-9) {
                    p.swap(cand);
                    cur_sc = nsc;
                    improved = true;
                    break;
                }
            }
        }
        return improved;
    };

    // Helper: run Beam-DP on up to 64 holes with exact bitmask uint64_t!
    auto solve_holes_beam = [&](const vector<int>& holes_in, int bw) -> bool {
        vector<int> h = holes_in;
        sort(h.begin(), h.end());
        h.erase(unique(h.begin(), h.end()), h.end());
        int k = (int)h.size();
        if (k < 4 || k > 64) return false;

        vector<bool> is_hole(n, false);
        vector<int> X(k);
        for (int m = 0; m < k; m++) { is_hole[h[m]] = true; X[m] = p[h[m]]; }

        vector<ll> prefO_fixed(n + 1, 0), suffPin_fixed(n + 1, 0);
        ll C_fixed = 0;
        {
            ll T_fixed = I.L0;
            for (int i = 0; i < n; i++) {
                prefO_fixed[i + 1] = prefO_fixed[i] + (is_hole[i] ? 0 : I.O[p[i]]);
                if (!is_hole[i]) {
                    C_fixed += I.pin[p[i]] * T_fixed + I.pout[p[i]] * I.O[p[i]];
                    T_fixed += I.O[p[i]];
                }
            }
            for (int i = n - 1; i >= 0; i--) {
                suffPin_fixed[i] = suffPin_fixed[i + 1] + (is_hole[i] ? 0 : I.pin[p[i]]);
            }
        }
        double G_fixed = 0, E_fixed = 0;
        for (int i = 0; i + 1 < n; i++) {
            if (!is_hole[i] && !is_hole[i + 1]) {
                G_fixed += I.S[(size_t)p[i] * n + p[i + 1]];
                E_fixed += I.R[(size_t)p[i] * n + p[i + 1]];
            }
        }

        vector<uint64_t> valid_m(k, 0);
        vector<uint64_t> precX(k, 0);
        for (int a = 0; a < k; a++) {
            int u = X[a];
            int lo = I.l[u], hi = I.r[u];
            if (I.m > 0) {
                for (int i = 0; i < n; i++) if (!is_hole[i]) {
                    int f = p[i];
                    if (is_reach(f, u)) lo = max(lo, i + 1);
                    if (is_reach(u, f)) hi = min(hi, i - 1);
                }
            }
            for (int m = 0; m < k; m++) {
                if (h[m] >= lo && h[m] <= hi) valid_m[a] |= (1ULL << m);
            }
            if (valid_m[a] == 0) return false;
            for (int b = 0; b < k; b++) if (a != b && is_reach(X[b], X[a])) precX[a] |= (1ULL << b);
        }

        // Feasibility suffix mask: Hall/window upper bound quick filter via latest hole per remaining node!
        vector<int> max_m(k, 0);
        for (int a = 0; a < k; a++) max_m[a] = 63 - __builtin_clzll(valid_m[a]);

        vector<vector<double>> fixG(k, vector<double>(k, 0.0)), fixE(k, vector<double>(k, 0.0));
        vector<vector<ll>> selfFixC(k, vector<ll>(k, 0));
        for (int m = 0; m < k; m++) {
            int pos = h[m];
            bool adjL = (m > 0 && h[m - 1] == pos - 1);
            bool adjR = (m + 1 < k && h[m + 1] == pos + 1);
            for (int a = 0; a < k; a++) {
                int u = X[a];
                double gf = 0, ef = 0;
                if (pos > 0 && !adjL) {
                    int L = p[pos - 1];
                    gf += I.S[(size_t)L * n + u];
                    ef += I.R[(size_t)L * n + u];
                }
                if (pos + 1 < n && !adjR) {
                    int Rn = p[pos + 1];
                    gf += I.S[(size_t)u * n + Rn];
                    ef += I.R[(size_t)u * n + Rn];
                }
                fixG[m][a] = gf;
                fixE[m][a] = ef;
                selfFixC[m][a] = I.pin[u] * (I.L0 + prefO_fixed[pos]) + I.pout[u] * I.O[u] + I.O[u] * suffPin_fixed[pos + 1];
            }
        }

        double g_cur, e_cur; ll c_cur;
        cur_sc = eval_full(p, &g_cur, &e_cur, &c_cur);
        double wG = 1.0 / (I.Q + g_cur), wC = 1.0 / (double)I.B, wE = 0.002;

        // Precompute future expected regret heuristic per item/remaining
        // Mean future S margin + deadline slack
        struct BNode {
            uint64_t mask;
            ll O_sum;
            ll C_acc;
            double G_acc, E_acc;
            double score;
            int last;
            int par_idx;
        };
        vector<vector<BNode>> layers(k + 1);
        layers[0].push_back({0ULL, 0, C_fixed, G_fixed, E_fixed, 0.0, -1, -1});

        for (int m = 0; m < k; m++) {
            bool is_adj = (m > 0 && h[m] == h[m - 1] + 1);
            bool need_last_next = (m + 1 < k && h[m + 1] == h[m] + 1);
            vector<BNode> cands;
            const auto& cur = layers[m];
            cands.reserve(cur.size() * 8);
            // Future remaining hole indices sorted by m > current m
            for (int si = 0; si < (int)cur.size(); si++) {
                const auto& st = cur[si];
                for (int a = 0; a < k; a++) {
                    if ((st.mask >> a) & 1) continue;
                    if (!((valid_m[a] >> m) & 1)) continue;
                    if ((precX[a] & ~st.mask) != 0) continue;
                    uint64_t nmask = st.mask | (1ULL << a);
                    // Tight check: any remaining item b with max_m[b] <= m -> impossible!
                    bool ok = true;
                    for (int b = 0; b < k; b++) {
                        if (!((nmask >> b) & 1) && max_m[b] <= m) { ok = false; break; }
                    }
                    if (!ok) continue;

                    int u = X[a];
                    double dg = fixG[m][a], de = fixE[m][a];
                    if (is_adj && st.last >= 0) {
                        int pu = X[st.last];
                        dg += I.S[(size_t)pu * n + u];
                        de += I.R[(size_t)pu * n + u];
                    }
                    ll dc = selfFixC[m][a] + I.pin[u] * st.O_sum;
                    ll nC = st.C_acc + dc;
                    if (nC > I.B) continue;
                    double nG = st.G_acc + dg;
                    double nE = st.E_acc + de;
                    double sc = wG * nG - wC * (double)nC - wE * nE;
                    // Add upper-bound optimistic remaining fixG & C lookahead?
                    // Cheap optimistic lookahead: sum over remaining items of max feasible (wG*fixG - wC*selfFixC)
                    cands.push_back({nmask, st.O_sum + I.O[u], nC, nG, nE, sc, a, si});
                }
            }
            if (cands.empty()) return false;
            sort(cands.begin(), cands.end(), [](const BNode& A, const BNode& B) {
                if (A.mask != B.mask) return A.mask < B.mask;
                if (A.score != B.score) return A.score > B.score;
                return A.C_acc < B.C_acc;
            });
            vector<BNode> dedup;
            dedup.reserve(cands.size());
            for (int i = 0; i < (int)cands.size(); i++) {
                if (i == 0 || cands[i].mask != cands[i - 1].mask || (need_last_next && cands[i].last != cands[i - 1].last)) {
                    dedup.push_back(cands[i]);
                }
            }
            sort(dedup.begin(), dedup.end(), [](const BNode& A, const BNode& B) { return A.score > B.score; });
            if ((int)dedup.size() > bw) dedup.resize(bw);
            layers[m + 1].swap(dedup);
        }
        bool impr = false;
        for (int si = 0; si < (int)layers[k].size(); si++) {
            vector<int> cand = p;
            int idx = si;
            for (int m = k - 1; m >= 0; m--) {
                cand[h[m]] = X[layers[m + 1][idx].last];
                idx = layers[m + 1][idx].par_idx;
            }
            double nsc = eval_full(cand);
            if (nsc > cur_sc + 1e-9) {
                p.swap(cand);
                cur_sc = nsc;
                impr = true;
            }
        }
        return impr;
    };

    // Identify weak links & strong unused edges
    vector<int> pos(n);
    auto rebuild_pos = [&]() { for (int i = 0; i < n; i++) pos[p[i]] = i; };
    rebuild_pos();

    // Precompute top-8 best outgoing compatible partners per node
    vector<vector<int>> top_compat(n);
    for (int u = 0; u < n; u++) {
        vector<pair<double, int>> cands;
        for (int v = 0; v < n; v++) if (u != v && !is_reach(v, u) && I.l[u] < I.r[v]) {
            cands.push_back({I.S[(size_t)u * n + v] - 10.0 * I.R[(size_t)u * n + v], v});
        }
        sort(cands.rbegin(), cands.rend());
        for (int j = 0; j < min(8, (int)cands.size()); j++) top_compat[u].push_back(cands[j].second);
    }

    // Mode 1: Focused weak-link + partner neighborhood k=14..15 exact DP (try ~120 diverse subsets)
    vector<pair<double, int>> weak_pos;
    for (int i = 0; i + 1 < n; i++) {
        int u = p[i], v = p[i + 1];
        double bo = 0;
        if (!top_compat[u].empty()) bo = I.S[(size_t)u * n + top_compat[u][0]];
        weak_pos.push_back({bo - I.S[(size_t)u * n + v] + 5.0 * I.R[(size_t)u * n + v], i});
    }
    sort(weak_pos.rbegin(), weak_pos.rend());

    for (int it = 0; it < 120; it++) {
        double elapsed = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
        if (elapsed > 5.0) break;
        rebuild_pos();
        vector<int> h;
        if (it < 40) {
            // Pick weak transitions + strong unused partner locations (non-local adjacent-pair + partner DP!)
            int wi = it % min(40, (int)weak_pos.size());
            int p0 = weak_pos[wi].second;
            h.push_back(p0); h.push_back(p0 + 1);
            int u = p[p0];
            for (int v : top_compat[u]) {
                if ((int)h.size() >= 14) break;
                int pv = pos[v];
                if (pv > 0) h.push_back(pv - 1);
                h.push_back(pv);
            }
            while ((int)h.size() < 15) {
                int w2 = rng() % min(60, (int)weak_pos.size());
                int q = weak_pos[w2].second;
                h.push_back(q); h.push_back(q + 1);
                sort(h.begin(), h.end());
                h.erase(unique(h.begin(), h.end()), h.end());
                if ((int)h.size() > 15) h.resize(15);
            }
        } else if (it < 80) {
            // Sliding adjacent window + a couple weak/partner anchors across global sequence
            int base = (it - 40) * max(1, (n - 12) / 40);
            for (int d = 0; d < 11 && base + d < n; d++) h.push_back(base + d);
            for (int z = 0; z < 4; z++) h.push_back(rng() % n);
        } else {
            // Strided scattered holes across weak segments
            while ((int)h.size() < 15) h.push_back(rng() % n);
        }
        dp_tried++;
        if (solve_holes_dp(h)) dp_impr++;
    }

    // Mode 2: Larger k=48 Beam-DP over weakest 24 edges/endpoints + partners!
    for (int it = 0; it < 20; it++) {
        double elapsed = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
        if (elapsed > 8.0) break;
        rebuild_pos();
        vector<int> h;
        if (it < 8) {
            // Top weak links and partners
            for (int i = it * 3; i < (int)weak_pos.size() && (int)h.size() < 48; i++) {
                int q = weak_pos[i].second;
                h.push_back(q); h.push_back(q + 1);
                int u = p[q];
                if (!top_compat[u].empty()) {
                    int pv = pos[top_compat[u][0]];
                    h.push_back(pv);
                    if (pv > 0) h.push_back(pv - 1);
                }
            }
        } else {
            // Window slice + scattered weak holes (every 8th pos or random 48)
            while ((int)h.size() < 48) {
                if (it % 2 == 0) h.push_back(weak_pos[rng() % min(80, (int)weak_pos.size())].second);
                else h.push_back(rng() % n);
                sort(h.begin(), h.end());
                h.erase(unique(h.begin(), h.end()), h.end());
            }
        }
        if ((int)h.size() > 56) h.resize(56);
        beam_tried++;
        if (solve_holes_beam(h, 256)) beam_impr++;
    }

    double elapsed = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("HOLE_DP %s | start=%.6f end=%.6f (%+.4f%%) | dp=%d/%d beam50=%d/%d | t=%.2fs\n",
           argv[1], start_sc, cur_sc, (cur_sc / start_sc - 1.0) * 100.0,
           dp_impr, dp_tried, beam_impr, beam_tried, elapsed);
    return 0;
}
