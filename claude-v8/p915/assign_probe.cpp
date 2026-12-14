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
        p[0] = i;
        int j0 = 0;
        fill(minv.begin(), minv.end(), INF);
        fill(used.begin(), used.end(), 0);
        do {
            used[j0] = 1;
            int i0 = p[j0], j1 = 0;
            double delta = INF;
            for (int j = 1; j <= N; j++) {
                if (!used[j]) {
                    double cur = -W[(size_t)(i0 - 1) * N + (j - 1)] - u[i0] - v[j];
                    if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                    if (minv[j] < delta) { delta = minv[j]; j1 = j; }
                }
            }
            for (int j = 0; j <= N; j++) {
                if (used[j]) { u[p[j]] += delta; v[j] -= delta; }
                else minv[j] -= delta;
            }
            j0 = j1;
        } while (p[j0] != 0);
        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0);
    }
    vector<int> match_row(N);
    for (int j = 1; j <= N; j++) if (p[j] > 0) match_row[p[j] - 1] = j - 1;
    return {v[0], match_row};
}

int main(int argc, char** argv) {
    if (argc < 4) { fprintf(stderr, "usage: %s INST.in ORDER.out OUT.out\n", argv[0]); return 1; }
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

    auto eval = [&](const vector<int>& p, double* outG = nullptr, double* outE = nullptr, ll* outC = nullptr) -> double {
        vector<int> pos(n, -1);
        for (int i = 0; i < n; i++) {
            if (p[i] < 0 || p[i] >= n || pos[p[i]] != -1) return -1e9;
            if (i < I.l[p[i]] || i > I.r[p[i]]) return -1e9;
            pos[p[i]] = i;
        }
        for (auto [u, v] : I.edges) if (pos[u] > pos[v]) return -1e9;
        ll T = I.L0, C = 0;
        for (int x : p) { C += I.pin[x] * T + I.pout[x] * I.O[x]; T += I.O[x]; }
        if (C > I.B) return -1e9;
        double G = 0, E = 0;
        for (int i = 0; i + 1 < n; i++) { G += I.S[(size_t)p[i] * n + p[i + 1]]; E += I.R[(size_t)p[i] * n + p[i + 1]]; }
        if (outG) *outG = G; if (outE) *outE = E; if (outC) *outC = C;
        return 100.0 * (I.Q + G) / I.U * exp(-(double)C / I.B) * exp(-0.002 * E);
    };

    double best_pts = eval(ord);
    double start_pts = best_pts;
    vector<int> best_ord = ord;
    int improvements = 0, n_tried = 0, n_diff = 0, n_better_lin = 0;
    double best_cand_pts = best_pts;

    mt19937_64 rng(42);
    auto t_start = chrono::steady_clock::now();

    auto try_assign = [&](const vector<int>& slots) -> bool {
        int k = (int)slots.size();
        if (k < 2) return false;
        n_tried++;
        vector<int> items(k);
        vector<char> in_P(n, 0);
        for (int g = 0; g < k; g++) {
            items[g] = ord[slots[g]];
            in_P[slots[g]] = 1;
        }
        for (int g = 0; g + 1 < k; g++) if (slots[g + 1] - slots[g] < 2) return false;
        for (int a = 0; a < k; a++) for (int b = a + 1; b < k; b++) {
            if (reaches(items[a], items[b]) || reaches(items[b], items[a])) return false;
        }
        vector<int> pos_of(n);
        for (int i = 0; i < n; i++) pos_of[ord[i]] = i;
        vector<int> fixed_min_pos(k, -1), fixed_max_pos(k, n);
        for (int a = 0; a < k; a++) {
            int x = items[a];
            int fmin = I.l[x], fmax = I.r[x];
            for (int w = 0; w < W64; w++) {
                uint64_t m1 = rreach[(size_t)x * W64 + w];
                while (m1) {
                    int anc = (w << 6) + __builtin_ctzll(m1); m1 &= m1 - 1;
                    if (!in_P[pos_of[anc]]) fmin = max(fmin, pos_of[anc] + 1);
                }
                uint64_t m2 = reach[(size_t)x * W64 + w];
                while (m2) {
                    int dec = (w << 6) + __builtin_ctzll(m2); m2 &= m2 - 1;
                    if (!in_P[pos_of[dec]]) fmax = min(fmax, pos_of[dec] - 1);
                }
            }
            fixed_min_pos[a] = fmin;
            fixed_max_pos[a] = fmax;
        }

        double cG, cE; ll cC;
        eval(ord, &cG, &cE, &cC);
        double QG = I.Q + cG;
        double c_risk = 0.002 * QG;

        // Exact prefix-fixed O and suffix-fixed pin (excluding ALL slots in P),
        // plus average slot-weight estimate across other slots!
        vector<ll> pref_fixO(n + 1, 0), suff_fixPin(n + 1, 0);
        pref_fixO[0] = I.L0;
        for (int i = 0; i < n; i++) pref_fixO[i + 1] = pref_fixO[i] + (in_P[i] ? 0 : I.O[ord[i]]);
        for (int i = n - 1; i >= 0; i--) suff_fixPin[i] = suff_fixPin[i + 1] + (in_P[i] ? 0 : I.pin[ord[i]]);
        ll sumO_I = 0, sumPin_I = 0;
        for (int x : items) { sumO_I += I.O[x]; sumPin_I += I.pin[x]; }

        vector<int> cur_items = items;
        for (int pass = 0; pass < 3; pass++) {
            const double FORB = -1e12;
            vector<double> W((size_t)k * k, FORB);
            double cur_sum = 0.0;
            for (int a = 0; a < k; a++) {
                int x = items[a];
                double avgO = (double)(sumO_I - I.O[x]) / max(1, k - 1);
                double avgP = (double)(sumPin_I - I.pin[x]) / max(1, k - 1);
                for (int g = 0; g < k; g++) {
                    int pos = slots[g];
                    if (pos < fixed_min_pos[a] || pos > fixed_max_pos[a]) continue;
                    double link_val = 0.0;
                    if (pos > 0) {
                        int L = ord[pos - 1];
                        link_val += I.S[(size_t)L * n + x] - c_risk * I.R[(size_t)L * n + x];
                    }
                    if (pos + 1 < n) {
                        int R = ord[pos + 1];
                        link_val += I.S[(size_t)x * n + R] - c_risk * I.R[(size_t)x * n + R];
                    }
                    // For pass 0 use mean-field for other k-1 items; for pass>0 blend with cur_items
                    double est_T = (double)pref_fixO[pos];
                    double est_P = (double)suff_fixPin[pos + 1];
                    if (pass == 0) {
                        est_T += g * avgO;
                        est_P += (k - 1 - g) * avgP;
                    } else {
                        for (int h = 0; h < g; h++) est_T += (cur_items[h] == x ? avgO : (double)I.O[cur_items[h]]);
                        for (int h = g + 1; h < k; h++) est_P += (cur_items[h] == x ? avgP : (double)I.pin[cur_items[h]]);
                    }
                    double est_cost = I.pin[x] * est_T + I.O[x] * est_P + (double)I.pout[x] * I.O[x];
                    W[(size_t)a * k + g] = link_val - est_cost / I.B * QG;
                }
                cur_sum += W[(size_t)a * k + a];
            }
            auto [val, match] = hungarian_max(k, W);
            if (val > cur_sum + 1e-6) n_better_lin++;
            vector<int> nxt_items(k);
            bool same = true;
            for (int a = 0; a < k; a++) {
                int g = match[a];
                if (g < 0 || W[(size_t)a * k + g] <= FORB / 2) return false;
                nxt_items[g] = items[a];
            }
            vector<int> cand = ord;
            for (int g = 0; g < k; g++) {
                if (nxt_items[g] != ord[slots[g]]) same = false;
                cand[slots[g]] = nxt_items[g];
            }
            if (!same) {
                n_diff++;
                double pnew = eval(cand);
                best_cand_pts = max(best_cand_pts, pnew);
                if (pnew > best_pts + 1e-7) {
                    best_pts = pnew; best_ord = cand; ord = cand; improvements++; return true;
                }
            } else break;
            cur_items = nxt_items;
        }
        return false;
    };

    for (int k : {16, 24, 32, 48}) {
        int span = 2 * k;
        if (span >= n) continue;
        for (int start = 0; start + span <= n; start += 4) {
            for (int par = 0; par < 2; par++) {
                vector<int> slots, chosen;
                for (int idx = start + par; idx < start + span; idx += 2) {
                    int u = ord[idx]; bool ok = true;
                    for (int v : chosen) if (reaches(u, v) || reaches(v, u)) { ok = false; break; }
                    if (ok) { slots.push_back(idx); chosen.push_back(u); }
                }
                try_assign(slots);
            }
        }
    }
    for (int it = 0; it < 200; it++) {
        double cG, cE; ll cC;
        eval(ord, &cG, &cE, &cC);
        double c_risk = 0.002 * (I.Q + cG);
        vector<pair<double, int>> pos_w;
        for (int i = 0; i < n; i++) {
            double lw = 0;
            if (i > 0) lw += I.S[(size_t)ord[i - 1] * n + ord[i]] - c_risk * I.R[(size_t)ord[i - 1] * n + ord[i]];
            if (i + 1 < n) lw += I.S[(size_t)ord[i] * n + ord[i + 1]] - c_risk * I.R[(size_t)ord[i] * n + ord[i + 1]];
            double jit = (it == 0) ? 0.0 : (double)((rng() % 10000) - 5000) * 0.012;
            pos_w.push_back({lw + jit, i});
        }
        sort(pos_w.begin(), pos_w.end());
        int target_k = (it % 3 == 0) ? 24 : ((it % 3 == 1) ? 36 : 48);
        vector<char> ban(n, 0);
        vector<int> slots, chosen;
        for (auto [val, p] : pos_w) {
            if (ban[p]) continue;
            int u = ord[p]; bool ok = true;
            for (int v : chosen) if (reaches(u, v) || reaches(v, u)) { ok = false; break; }
            if (!ok) continue;
            slots.push_back(p); chosen.push_back(u);
            if (p > 0) ban[p - 1] = 1; if (p + 1 < n) ban[p + 1] = 1; ban[p] = 1;
            if ((int)slots.size() >= target_k) break;
        }
        sort(slots.begin(), slots.end());
        try_assign(slots);
    }

    double dt = chrono::duration<double>(chrono::steady_clock::now() - t_start).count();
    FILE* fout = fopen(argv[3], "w");
    for (int i = 0; i < n; i++) fprintf(fout, "%d%c", best_ord[i] + 1, i + 1 == n ? '\n' : ' ');
    fclose(fout);
    printf("start=%.4f -> best=%.4f (%+.4f%%) impr=%d tried=%d bet_lin=%d diff=%d time=%.2fs\n",
           start_pts, best_pts, 100.0 * (best_pts / start_pts - 1.0), improvements, n_tried, n_better_lin, n_diff, dt);
    return 0;
}
