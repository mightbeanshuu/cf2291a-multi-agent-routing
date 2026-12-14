#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <numeric>
#include <random>
#include <vector>
using namespace std;
using ll = long long;
using ull = unsigned long long;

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
    for (int i = 0; i < n; i++) { if (fscanf(fo, "%d", &p[i]) != 1) exit(1); p[i]--; }
    fclose(fo);
    int W = argc > 3 ? atoi(argv[3]) : 2500;
    int K_ruin = argc > 4 ? atoi(argv[4]) : 80;
    if (K_ruin > 120) K_ruin = 120;
    if (K_ruin >= n - 4) K_ruin = max(4, n / 2);

    int W64 = (n + 63) >> 6;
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
    vector<uint64_t> reach((size_t)n * W64, 0);
    for (int idx = (int)topo.size() - 1; idx >= 0; idx--) {
        int u = topo[idx];
        for (int v : adj[u]) {
            reach[(size_t)u * W64 + (v >> 6)] |= 1ULL << (v & 63);
            for (int w = 0; w < W64; w++) reach[(size_t)u * W64 + w] |= reach[(size_t)v * W64 + w];
        }
    }
    auto reaches = [&](int u, int v) -> bool { return (reach[(size_t)u * W64 + (v >> 6)] >> (v & 63)) & 1ULL; };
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
    ll C_sm = 0;
    { ll T = I.L0; for (int u : sm) { C_sm += I.pin[u]*T + I.pout[u]*I.O[u]; T += I.O[u]; } }

    auto eval_full = [&](const vector<int>& perm, double* oG = nullptr) -> double {
        ll T = I.L0, C = 0; double G = 0, E = 0;
        for (int i = 0; i < n; i++) {
            int x = perm[i];
            if (i < I.l[x] || i > I.r[x]) return -1e9;
            C += I.pin[x] * T + I.pout[x] * I.O[x];
            T += I.O[x];
            if (i + 1 < n) { G += I.S[(size_t)x * n + perm[i + 1]]; E += I.R[(size_t)x * n + perm[i + 1]]; }
        }
        if (C > I.B) return -1e9;
        if (I.m > 0) {
            vector<int> pos(n);
            for (int i = 0; i < n; i++) pos[perm[i]] = i;
            for (auto [u, v] : I.edges) if (pos[u] >= pos[v]) return -1e9;
        }
        if (oG) *oG = G;
        return 100.0 * (I.Q + G) / I.U * exp(-(double)C / I.B) * exp(-0.002 * E);
    };

    double baseG = 0;
    double start_sc = eval_full(p, &baseG);
    double cur_sc = start_sc;
    double QG = I.Q + baseG;
    double c_risk = 0.002 * QG;
    double b_to_S = QG / (double)I.B;

    // Root best compatible out/in per node for lookahead & weak edge identification
    vector<double> pot_out(n, 0.0), pot_in(n, 0.0);
    for (int u = 0; u < n; u++) {
        for (int v = 0; v < n; v++) if (u != v && !reaches(v, u) && lt[u] < rt[v]) {
            double w = I.S[(size_t)u * n + v] - c_risk * I.R[(size_t)u * n + v];
            pot_out[u] = max(pot_out[u], w);
            pot_in[v] = max(pot_in[v], w);
        }
    }
    vector<double> pot_avg(n);
    for (int u = 0; u < n; u++) pot_avg[u] = 0.5 * (pot_out[u] + pot_in[u]);

    // Top unused strong partner per node
    vector<int> best_compat(n, -1);
    for (int u = 0; u < n; u++) {
        double bw = -1e9;
        for (int v = 0; v < n; v++) if (u != v && !reaches(v, u) && lt[u] < rt[v]) {
            double w = I.S[(size_t)u * n + v] - c_risk * I.R[(size_t)u * n + v];
            if (w > bw) { bw = w; best_compat[u] = v; }
        }
    }

    auto t0 = chrono::steady_clock::now();
    mt19937_64 rng(7777);
    int total_impr = 0;

    // Merge skeleton Q[0..M-1] with K free nodes R[0..K-1] (K <= 120 -> 2 uint64_t words!)
    auto solve_skel_merge = [&](const vector<int>& is_ruin, double lam_m) -> bool {
        vector<int> Q, R;
        for (int i = 0; i < n; i++) {
            if (is_ruin[p[i]]) R.push_back(p[i]);
            else Q.push_back(p[i]);
        }
        int M = (int)Q.size(), K = (int)R.size();
        if (K < 2 || K > 120 || M < 2) return false;

        // Precompute exact Q internal DAG tightening: rt_Q_tight[idx] = min deadline across Q[idx..M-1] wait:
        // Actually Q[idx] must sit at pos <= rt[Q[idx]], AND Q[j] for j >= idx forces Q[idx] <= rt[Q[j]] - (j - idx)!
        vector<int> rQ_tight(M);
        for (int j = M - 1; j >= 0; j--) {
            rQ_tight[j] = rt[Q[j]];
            if (j + 1 < M) rQ_tight[j] = min(rQ_tight[j], rQ_tight[j + 1] - 1);
        }

        // Precompute DAG constraints between Q and R, and inside R:
        vector<int> min_q(K, 0), max_q(K, M); // R[t] can be placed iff idx >= min_q[t] && idx <= max_q[t]
        uint64_t precR[120][2]; memset(precR, 0, sizeof precR);
        uint64_t reqR_for_Q[500][2]; memset(reqR_for_Q, 0, sizeof reqR_for_Q);
        for (int t = 0; t < K; t++) {
            int rt_u = R[t];
            for (int j = 0; j < M; j++) {
                if (reaches(Q[j], rt_u)) min_q[t] = max(min_q[t], j + 1);
                if (reaches(rt_u, Q[j])) {
                    max_q[t] = min(max_q[t], j);
                    reqR_for_Q[j][t >> 6] |= 1ULL << (t & 63);
                }
            }
            for (int s = 0; s < K; s++) if (s != t && reaches(R[s], rt_u)) {
                precR[t][s >> 6] |= 1ULL << (s & 63);
            }
        }
        // Prefix OR of reqR_for_Q? Wait: if Q[idx] is placed, all `R` reaching `Q[idx]` MUST be placed (`reqR_for_Q[idx]`).
        // Precompute q_reg_after[idx][u]: regret of placing u BEFORE Q[idx..M-1]
        vector<vector<ll>> q_reg_after(M + 1, vector<ll>(n, 0));
        for (int u = 0; u < n; u++) {
            ll acc = 0;
            for (int idx = M - 1; idx >= 0; idx--) {
                int qv = Q[idx];
                if (rk[qv] < rk[u]) acc += I.O[u] * I.pin[qv] - I.O[qv] * I.pin[u];
                q_reg_after[idx][u] = acc;
            }
        }
        // Precompute Q suffix edge lookahead potential & pot_avg suffix sum
        vector<double> pot_suf_Q(M + 1, 0.0);
        for (int idx = M - 1; idx >= 0; idx--) pot_suf_Q[idx] = pot_suf_Q[idx + 1] + pot_avg[Q[idx]];

        vector<ull> zobR(K);
        for (int t = 0; t < K; t++) {
            ull x = 0x9e3779b97f4a7c15ULL * (ull)(t + 773);
            x ^= x >> 30; x *= 0xbf58476d1ce4e5b9ULL; x ^= x >> 27; x *= 0x94d049bb133111ebULL; x ^= x >> 31;
            zobR[t] = x;
        }

        // Note: at step pos (0..n-1): idx = pos - popcount(placed_R)!
        struct St {
            uint64_t plR[2], unpR[2];
            ull hash;
            int idx, last;
            ll reg;
            double G, E, rem_pot_R;
        };
        struct Cand {
            int pi, act; // act == -1 => place Q[idx], act == t (0..K-1) => place R[t]
            double key, dG, dE;
            ll dr;
            ull nh;
        };
        double pot_R_tot = 0;
        for (int t = 0; t < K; t++) pot_R_tot += pot_avg[R[t]];

        vector<int> tree_par;
        vector<int16_t> tree_act;
        vector<int> layer_tid(1, -1);
        vector<St> cur(1);
        memset(cur[0].plR, 0, sizeof cur[0].plR);
        memset(cur[0].unpR, 0, sizeof cur[0].unpR);
        for (int t = 0; t < K; t++) cur[0].unpR[t >> 6] |= 1ULL << (t & 63);
        cur[0].hash = 0; cur[0].idx = 0; cur[0].last = -1; cur[0].reg = 0;
        cur[0].G = 0; cur[0].E = 0; cur[0].rem_pot_R = pot_R_tot;

        int KW = (K + 63) >> 6;
        for (int pos = 0; pos < n; pos++) {
            vector<Cand> cands;
            cands.reserve(cur.size() * 24);
            for (int pi = 0; pi < (int)cur.size(); pi++) {
                const St& s = cur[pi];
                int idx = s.idx;
                // Check deadline feasibility for remaining Q[idx] and all unplaced R:
                if (idx < M && rQ_tight[idx] < pos) continue;
                int must_act = -2; // -2 none, -1 Q[idx], >=0 R[t]
                bool dead = false;
                if (idx < M && rQ_tight[idx] == pos) must_act = -1;
                for (int w = 0; w < KW && !dead; w++) {
                    uint64_t m = s.unpR[w];
                    while (m) {
                        int t = (w << 6) + __builtin_ctzll(m); m &= m - 1;
                        int ru = R[t];
                        if (rt[ru] < pos || max_q[t] < idx) { dead = true; break; }
                        if (rt[ru] == pos) {
                            if (must_act != -2) { dead = true; break; }
                            must_act = t;
                        }
                    }
                }
                if (dead) continue;

                // Option 0: place Q[idx]
                if (idx < M && (must_act == -2 || must_act == -1)) {
                    int qv = Q[idx];
                    if (pos >= lt[qv] && pos <= rt[qv]) {
                        bool ok = true;
                        for (int w = 0; w < KW; w++) if (reqR_for_Q[idx][w] & ~s.plR[w]) { ok = false; break; }
                        // Also check no unplaced R has max_q[t] == idx (must have been placed before Q[idx]!)
                        if (ok) {
                            for (int w = 0; w < KW && ok; w++) {
                                uint64_t m = s.unpR[w];
                                while (m) {
                                    int t = (w << 6) + __builtin_ctzll(m); m &= m - 1;
                                    if (max_q[t] <= idx) { ok = false; break; }
                                }
                            }
                        }
                        if (ok) {
                            ll dr = q_reg_after[idx + 1][qv];
                            for (int w = 0; w < KW; w++) {
                                uint64_t m = s.unpR[w];
                                while (m) {
                                    int t = (w << 6) + __builtin_ctzll(m); m &= m - 1;
                                    int ru = R[t];
                                    if (rk[ru] < rk[qv]) dr += I.O[qv]*I.pin[ru] - I.O[ru]*I.pin[qv];
                                }
                            }
                            if (C_sm + s.reg + dr <= I.B) {
                                double dg = (s.last >= 0) ? I.S[(size_t)s.last * n + qv] : 0.0;
                                double de = (s.last >= 0) ? I.R[(size_t)s.last * n + qv] : 0.0;
                                double h = pot_suf_Q[idx + 1] + s.rem_pot_R + (pos + 1 < n ? 0.5 * pot_out[qv] : 0.0);
                                double key = (s.G + dg) - c_risk * (s.E + de) - lam_m * (double)(s.reg + dr) * b_to_S + 0.85 * h;
                                cands.push_back({pi, -1, key, dg, de, dr, s.hash});
                            }
                        }
                    }
                }

                // Option 1: place R[t]
                for (int w = 0; w < KW; w++) {
                    uint64_t m = s.unpR[w];
                    while (m) {
                        int t = (w << 6) + __builtin_ctzll(m); m &= m - 1;
                        if (must_act != -2 && must_act != t) continue;
                        int ru = R[t];
                        if (pos < lt[ru] || pos > rt[ru]) continue;
                        if (idx < min_q[t] || idx > max_q[t]) continue;
                        bool pok = true;
                        for (int x = 0; x < KW; x++) if (precR[t][x] & ~s.plR[x]) { pok = false; break; }
                        if (!pok) continue;

                        ll dr = q_reg_after[idx][ru];
                        for (int x = 0; x < KW; x++) {
                            uint64_t u2 = s.unpR[x]; if (x == w) u2 &= ~(1ULL << (t & 63));
                            while (u2) {
                                int s2 = (x << 6) + __builtin_ctzll(u2); u2 &= u2 - 1;
                                int su = R[s2];
                                if (rk[su] < rk[ru]) dr += I.O[ru]*I.pin[su] - I.O[su]*I.pin[ru];
                            }
                        }
                        if (C_sm + s.reg + dr > I.B) continue;
                        double dg = (s.last >= 0) ? I.S[(size_t)s.last * n + ru] : 0.0;
                        double de = (s.last >= 0) ? I.R[(size_t)s.last * n + ru] : 0.0;
                        double h = pot_suf_Q[idx] + (s.rem_pot_R - pot_avg[ru]) + (pos + 1 < n ? 0.5 * pot_out[ru] : 0.0);
                        double key = (s.G + dg) - c_risk * (s.E + de) - lam_m * (double)(s.reg + dr) * b_to_S + 0.85 * h;
                        cands.push_back({pi, t, key, dg, de, dr, s.hash ^ zobR[t]});
                    }
                }
            }
            if (cands.empty()) return false;
            sort(cands.begin(), cands.end(), [&](const Cand& A, const Cand& B) {
                if (A.nh != B.nh) return A.nh < B.nh;
                int la = (A.act < 0 ? Q[cur[A.pi].idx] : R[A.act]);
                int lb = (B.act < 0 ? Q[cur[B.pi].idx] : R[B.act]);
                if (la != lb) return la < lb;
                return A.key > B.key;
            });
            vector<int> pick; pick.reserve(cands.size());
            for (int i = 0; i < (int)cands.size(); i++) {
                if (i == 0) { pick.push_back(i); continue; }
                const Cand& A = cands[i-1], &B = cands[i];
                int la = (A.act < 0 ? Q[cur[A.pi].idx] : R[A.act]);
                int lb = (B.act < 0 ? Q[cur[B.pi].idx] : R[B.act]);
                if (A.nh != B.nh || la != lb) pick.push_back(i);
            }
            if ((int)pick.size() > W) {
                nth_element(pick.begin(), pick.begin() + W, pick.end(), [&](int a, int b) { return cands[a].key > cands[b].key; });
                pick.resize(W);
            }
            vector<St> nxt(pick.size()); vector<int> nxt_tid(pick.size());
            for (size_t i = 0; i < pick.size(); i++) {
                const Cand& c = cands[pick[i]]; const St& s = cur[c.pi];
                St& d = nxt[i]; d = s;
                d.hash = c.nh; d.reg = s.reg + c.dr; d.G += c.dG; d.E += c.dE;
                if (c.act < 0) {
                    d.last = Q[s.idx]; d.idx = s.idx + 1;
                } else {
                    d.plR[c.act >> 6] |= 1ULL << (c.act & 63);
                    d.unpR[c.act >> 6] &= ~(1ULL << (c.act & 63));
                    d.last = R[c.act]; d.rem_pot_R -= pot_avg[R[c.act]];
                }
                nxt_tid[i] = (int)tree_par.size();
                tree_par.push_back(layer_tid[c.pi]);
                tree_act.push_back(c.act < 0 ? (int16_t)Q[s.idx] : (int16_t)R[c.act]);
            }
            cur.swap(nxt); layer_tid.swap(nxt_tid);
        }

        bool impr = false;
        for (int i = 0; i < (int)cur.size(); i++) {
            vector<int> cand(n); int tid = layer_tid[i];
            for (int pos = n - 1; pos >= 0; pos--) { cand[pos] = tree_act[tid]; tid = tree_par[tid]; }
            double sc = eval_full(cand);
            if (sc > cur_sc + 1e-9) { p.swap(cand); cur_sc = sc; impr = true; }
        }
        return impr;
    };

    // Ruin rounds: 1..4 pull weakest edges + strong partners + small neighborhoods; 5..8 pull random multi-clusters!
    for (int rnd = 0; rnd < 8; rnd++) {
        if (chrono::duration<double>(chrono::steady_clock::now() - t0).count() > 6.0) break;
        vector<int> is_ruin(n, 0);
        int cnt = 0;
        if (rnd < 4) {
            vector<pair<double, int>> weak;
            for (int i = 0; i + 1 < n; i++) {
                int u = p[i], v = p[i + 1];
                double w = I.S[(size_t)u * n + v] - c_risk * I.R[(size_t)u * n + v];
                double reg = (pot_out[u] - w) + ((double)(rng() % 1000) / 1000.0) * 5.0;
                weak.push_back({reg, i});
            }
            sort(weak.rbegin(), weak.rend());
            for (auto [_, i] : weak) {
                if (cnt >= K_ruin) break;
                auto mark = [&](int x) { if (!is_ruin[x] && cnt < K_ruin) { is_ruin[x] = 1; cnt++; } };
                mark(p[i]); mark(p[i + 1]);
                if (best_compat[p[i]] >= 0) mark(best_compat[p[i]]);
            }
        } else {
            // 3 disjoint clusters of ~25 across [0..n-1] + weak nodes
            for (int c = 0; c < 3; c++) {
                int st = rng() % max(1, n - 25);
                for (int i = st; i < min(n, st + 26) && cnt < K_ruin; i++) {
                    if (!is_ruin[p[i]]) { is_ruin[p[i]] = 1; cnt++; }
                }
            }
        }
        double lam_m = (rnd % 2 == 0) ? 1.0 : 1.25;
        if (solve_skel_merge(is_ruin, lam_m)) total_impr++;
    }
    double dt = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("SKEL_MERGE %s (W=%d K=%d) | start=%.6f end=%.6f (%+.4f%%) | impr=%d/8 | t=%.2fs\n",
           argv[1], W, K_ruin, start_sc, cur_sc, (cur_sc / start_sc - 1.0) * 100.0, total_impr, dt);
    return 0;
}
