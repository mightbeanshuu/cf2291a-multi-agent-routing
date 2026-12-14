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

int main(int argc, char** argv) {
    if (argc < 3) { fprintf(stderr, "usage: %s INST.in OUT.out [sec=4.0] [beta=0.08] [alpha=1.0] [level=3]\n", argv[0]); return 1; }
    Inst I = read_inst(argv[1]);
    int n = I.n;
    double limit_sec = argc > 3 ? atof(argv[3]) : 4.0;
    double beta = argc > 4 ? atof(argv[4]) : 0.08; // prior scale in S-units -> logits
    double alpha = argc > 5 ? atof(argv[5]) : 1.0;
    int level = argc > 6 ? atoi(argv[6]) : 3;

    // DAG & tightened windows
    vector<vector<int>> adj(n), radj(n);
    vector<int> indeg0(n, 0), topo;
    for (auto [u, v] : I.edges) { adj[u].push_back(v); radj[v].push_back(u); indeg0[v]++; }
    {
        vector<int> id = indeg0, q;
        for (int i = 0; i < n; i++) if (id[i] == 0) q.push_back(i);
        for (size_t h = 0; h < q.size(); h++) {
            int u = q[h]; topo.push_back(u);
            for (int v : adj[u]) if (--id[v] == 0) q.push_back(v);
        }
    }
    vector<int> lt = I.l, rt = I.r;
    for (int u : topo) for (int v : adj[u]) lt[v] = max(lt[v], lt[u] + 1);
    for (int idx = (int)topo.size() - 1; idx >= 0; idx--) {
        int u = topo[idx];
        for (int v : adj[u]) rt[u] = min(rt[u], rt[v] - 1);
    }

    // Smith order
    vector<int> sm(n), rk(n);
    iota(sm.begin(), sm.end(), 0);
    stable_sort(sm.begin(), sm.end(), [&](int a, int b) {
        __int128 lhs = (__int128)I.O[a] * I.pin[b];
        __int128 rhs = (__int128)I.O[b] * I.pin[a];
        if (lhs != rhs) return lhs < rhs;
        return a < b;
    });
    for (int i = 0; i < n; i++) rk[sm[i]] = i;

    double G0 = 0.88 * 100.0 * (n - 1);
    double QG = I.Q + G0;
    double c_risk = 0.002 * QG;
    double b_to_S = QG / (double)I.B;

    // Precompute pair weight matrix W_prior[i][j] = S_ij - c_risk * R_ij
    // Plus top-32 out-neighbors per node within Smith band (and first Smith nodes)
    vector<float> W((size_t)n * n);
    vector<vector<int>> top_succ(n);
    for (int i = 0; i < n; i++) {
        vector<pair<float, int>> cand;
        for (int j = 0; j < n; j++) {
            float w = (float)(I.S[(size_t)i * n + j] - c_risk * I.R[(size_t)i * n + j]);
            W[(size_t)i * n + j] = w;
            if (i != j && lt[i] + 1 <= rt[j] && rt[i] + 1 >= lt[j]) cand.push_back({-w, j});
        }
        sort(cand.begin(), cand.end());
        for (int idx = 0; idx < min(48, (int)cand.size()); idx++) top_succ[i].push_back(cand[idx].second);
    }

    // Precompute sorted-by-rt list for fast EDF check
    vector<int> by_rt(n);
    iota(by_rt.begin(), by_rt.end(), 0);
    sort(by_rt.begin(), by_rt.end(), [&](int a, int b) { return rt[a] != rt[b] ? rt[a] < rt[b] : rk[a] < rk[b]; });

    // Precompute Smith-prefix-sum lookup or direct BIT/unplaced scan (n<=450 => 8 uint64 words is 8 ops!)
    // Better: sort nodes in Smith order, keep unp_sm bitset! Then regret for placing node r is exact O(r/64) = 4 ops!
    vector<ll> sm_O(n), sm_pin(n), sm_pout(n);
    for (int i = 0; i < n; i++) {
        int u = sm[i];
        sm_O[i] = I.O[u]; sm_pin[i] = I.pin[u]; sm_pout[i] = I.pout[u];
    }

    auto eval_full = [&](const vector<int>& p) -> double {
        ll T = I.L0, C = 0; double G = 0, E = 0;
        for (int k = 0; k < n; k++) {
            int x = p[k];
            if (k < I.l[x] || k > I.r[x]) return -1e9;
            C += I.pin[x] * T + I.pout[x] * I.O[x];
            T += I.O[x];
            if (k + 1 < n) { G += I.S[(size_t)x * n + p[k + 1]]; E += I.R[(size_t)x * n + p[k + 1]]; }
        }
        if (C > I.B) return -1e9;
        for (auto [u, v] : I.edges) {
            int pu = -1, pv = -1;
            for (int k = 0; k < n; k++) { if (p[k] == u) pu = k; if (p[k] == v) pv = k; }
            if (pu > pv) return -1e9;
        }
        return 100.0 * (I.Q + G) / I.U * exp(-(double)C / I.B) * exp(-0.002 * E);
    };

    double best_pts = -1;
    vector<int> best_ord;
    ll rollouts = 0;
    auto t0 = chrono::steady_clock::now();
    mt19937_64 rng(12345);

    // Policy matrix indexed by (last_or_n) * n + next -> weight
    using Pol = vector<float>;

    auto time_exceeded = [&]() {
        return chrono::duration<double>(chrono::steady_clock::now() - t0).count() >= limit_sec;
    };

    // Fast greedy rollout following softmax(pol[last][j] + beta * prior(last, j))
    // Prior(last, j) = W[last][j] - lambda_reg * reg_delta(j)
    auto rollout = [&](const Pol& pol, vector<int>& out_ord) -> double {
        rollouts++;
        out_ord.resize(n);
        vector<int> id = indeg0;
        vector<char> used(n, 0);
        // Track ready list & unplaced by_rt count via dead check
        int ready[505], nr = 0;
        for (int i = 0; i < n; i++) if (id[i] == 0) ready[nr++] = i;
        uint64_t unp_sm[8] = {0};
        for (int i = 0; i < n; i++) unp_sm[i >> 6] |= 1ULL << (i & 63);

        // Quick EDF slack array for remaining items: check if placing x is EDF safe!
        // Specifically, scan by_rt from first unplaced up to rt <= k + 15:
        // count(unplaced with rt <= R) <= R - k + 1. If equality hits at R*, ONLY nodes with rt <= R* can be picked!
        int last = n;
        ll O_so_far = I.L0, C_so_far = 0;
        double G = 0, E = 0;

        for (int k = 0; k < n; k++) {
            // Find tightest Hall/EDF deadline R* among unplaced items:
            int cap_R = n - 1;
            int cnt = 0;
            for (int idx = 0; idx < n; idx++) {
                int u = by_rt[idx];
                if (used[u]) continue;
                cnt++;
                int sl = (rt[u] - k + 1) - cnt;
                if (sl < 0) return -1e9; // impossible!
                if (sl == 0) { cap_R = rt[u]; break; }
            }

            // Collect legal candidates among ready with lt[u] <= k <= rt[u] and rt[u] <= cap_R
            int cands[505], nc = 0;
            for (int ri = 0; ri < nr; ri++) {
                int u = ready[ri];
                if (lt[u] <= k && k <= rt[u] && rt[u] <= cap_R) {
                    ll nc_add = I.pin[u] * O_so_far + I.pout[u] * I.O[u];
                    if (C_so_far + nc_add <= I.B) cands[nc++] = u;
                }
            }
            if (nc == 0) return -1e9;

            // Compute logits using exact regret + edge weight + policy
            double logits[505], mx = -1e18;
            for (int ci = 0; ci < nc; ci++) {
                int u = cands[ci];
                int rku = rk[u];
                ll reg_add = 0;
                int full_w = rku >> 6;
                for (int w = 0; w < full_w; w++) {
                    uint64_t m = unp_sm[w];
                    while (m) { int x = (w << 6) + __builtin_ctzll(m); m &= m - 1; reg_add += I.O[u] * sm_pin[x] - sm_O[x] * I.pin[u]; }
                }
                uint64_t top_m = unp_sm[full_w] & ((1ULL << (rku & 63)) - 1);
                while (top_m) { int x = (full_w << 6) + __builtin_ctzll(top_m); top_m &= top_m - 1; reg_add += I.O[u] * sm_pin[x] - sm_O[x] * I.pin[u]; }

                double w_edge = (last < n) ? W[(size_t)last * n + u] : 0.0;
                double urgency = (rt[u] < n - 1) ? 4.0 / (double)(rt[u] - k + 1) : 0.0;
                double prior = w_edge - 1.3 * (double)reg_add * b_to_S + urgency;
                double lg = pol[(size_t)last * n + u] + beta * prior;
                logits[ci] = lg;
                if (lg > mx) mx = lg;
            }
            // Softmax sample
            double sum_w = 0.0, probs[505];
            for (int ci = 0; ci < nc; ci++) {
                double z = logits[ci] - mx;
                probs[ci] = (z > -30.0) ? exp(z) : 0.0;
                sum_w += probs[ci];
            }
            double r = ((rng() >> 11) * (1.0 / 9007199254740992.0)) * sum_w;
            int chosen_ci = nc - 1;
            double acc = 0.0;
            for (int ci = 0; ci < nc; ci++) { acc += probs[ci]; if (acc >= r) { chosen_ci = ci; break; } }
            int u = cands[chosen_ci];

            out_ord[k] = u;
            used[u] = 1;
            unp_sm[rk[u] >> 6] &= ~(1ULL << (rk[u] & 63));
            C_so_far += I.pin[u] * O_so_far + I.pout[u] * I.O[u];
            O_so_far += I.O[u];
            if (last < n) { G += I.S[(size_t)last * n + u]; E += I.R[(size_t)last * n + u]; }
            last = u;

            // Remove u from ready and add newly ready children
            for (int ri = 0; ri < nr; ri++) if (ready[ri] == u) { ready[ri] = ready[--nr]; break; }
            for (int v : adj[u]) if (--id[v] == 0) ready[nr++] = v;
        }
        double pts = 100.0 * (I.Q + G) / I.U * exp(-(double)C_so_far / I.B) * exp(-0.002 * E);
        if (pts > best_pts) { best_pts = pts; best_ord = out_ord; }
        return pts;
    };

    auto adapt = [&](Pol& pol, const vector<int>& seq) {
        vector<int> id = indeg0;
        vector<char> used(n, 0);
        int ready[505], nr = 0;
        for (int i = 0; i < n; i++) if (id[i] == 0) ready[nr++] = i;
        uint64_t unp_sm[8] = {0};
        for (int i = 0; i < n; i++) unp_sm[i >> 6] |= 1ULL << (i & 63);
        int last = n;
        ll O_so_far = I.L0, C_so_far = 0;
        for (int k = 0; k < n; k++) {
            int chosen_u = seq[k];
            int cap_R = n - 1, cnt = 0;
            for (int idx = 0; idx < n; idx++) {
                int u = by_rt[idx]; if (used[u]) continue; cnt++;
                int sl = (rt[u] - k + 1) - cnt;
                if (sl == 0) { cap_R = rt[u]; break; }
            }
            int cands[505], nc = 0;
            double logits[505], mx = -1e18;
            for (int ri = 0; ri < nr; ri++) {
                int u = ready[ri];
                if (lt[u] <= k && k <= rt[u] && rt[u] <= cap_R) {
                    ll nc_add = I.pin[u] * O_so_far + I.pout[u] * I.O[u];
                    if (C_so_far + nc_add <= I.B) cands[nc++] = u;
                }
            }
            for (int ci = 0; ci < nc; ci++) {
                int u = cands[ci];
                int rku = rk[u]; ll reg_add = 0; int full_w = rku >> 6;
                for (int w = 0; w < full_w; w++) { uint64_t m = unp_sm[w]; while (m) { int x = (w << 6) + __builtin_ctzll(m); m &= m - 1; reg_add += I.O[u] * sm_pin[x] - sm_O[x] * I.pin[u]; } }
                uint64_t top_m = unp_sm[full_w] & ((1ULL << (rku & 63)) - 1);
                while (top_m) { int x = (full_w << 6) + __builtin_ctzll(top_m); top_m &= top_m - 1; reg_add += I.O[u] * sm_pin[x] - sm_O[x] * I.pin[u]; }
                double w_edge = (last < n) ? W[(size_t)last * n + u] : 0.0;
                double urgency = (rt[u] < n - 1) ? 4.0 / (double)(rt[u] - k + 1) : 0.0;
                double prior = w_edge - 1.3 * (double)reg_add * b_to_S + urgency;
                logits[ci] = pol[(size_t)last * n + u] + beta * prior;
                if (logits[ci] > mx) mx = logits[ci];
            }
            double sum_w = 0, probs[505];
            for (int ci = 0; ci < nc; ci++) { double z = logits[ci] - mx; probs[ci] = (z > -30.0) ? exp(z) : 0.0; sum_w += probs[ci]; }
            pol[(size_t)last * n + chosen_u] += (float)alpha;
            for (int ci = 0; ci < nc; ci++) pol[(size_t)last * n + cands[ci]] -= (float)(alpha * probs[ci] / max(1e-12, sum_w));
            used[chosen_u] = 1;
            unp_sm[rk[chosen_u] >> 6] &= ~(1ULL << (rk[chosen_u] & 63));
            C_so_far += I.pin[chosen_u] * O_so_far + I.pout[chosen_u] * I.O[chosen_u];
            O_so_far += I.O[chosen_u];
            last = chosen_u;
            for (int ri = 0; ri < nr; ri++) if (ready[ri] == chosen_u) { ready[ri] = ready[--nr]; break; }
            for (int v : adj[chosen_u]) if (--id[v] == 0) ready[nr++] = v;
        }
    };

    const int N_ITERS = 30;
    auto nrpa = [&](auto& self, int lv, Pol pol, vector<int>& seq_out) -> double {
        if (lv == 0) return rollout(pol, seq_out);
        double lbest = -1e9;
        vector<int> lseq, tseq;
        for (int it = 0; it < N_ITERS; it++) {
            if (time_exceeded()) break;
            double sc = self(self, lv - 1, pol, tseq);
            if (sc > lbest) { lbest = sc; lseq = tseq; }
            if (lbest > 0 && !lseq.empty()) adapt(pol, lseq);
        }
        seq_out = lseq;
        return lbest;
    };

    Pol pol0((size_t)(n + 1) * n, 0.0f);
    vector<int> final_seq;
    while (!time_exceeded()) {
        nrpa(nrpa, level, pol0, final_seq);
        if (level == 0) break;
    }

    double dt = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    if (!best_ord.empty()) {
        FILE* fout = fopen(argv[2], "w");
        for (int i = 0; i < n; i++) fprintf(fout, "%d%c", best_ord[i] + 1, i + 1 == n ? '\n' : ' ');
        fclose(fout);
    }
    printf("pts=%.4f rollouts=%lld time=%.2fs\n", best_pts, rollouts, dt);
    return 0;
}
