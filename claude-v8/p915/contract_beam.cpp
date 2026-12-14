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
    int target_M = argc > 4 ? atoi(argv[4]) : 140;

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

    auto t0 = chrono::steady_clock::now();
    mt19937_64 rng(12345);
    int total_impr = 0;

    // Precompute best compatible neighbor score per vertex for link quality rating
    vector<double> max_out(n, 0.0);
    for (int u = 0; u < n; u++)
        for (int v = 0; v < n; v++)
            if (u != v && !reaches(v, u) && lt[u] < rt[v])
                max_out[u] = max(max_out[u], I.S[(size_t)u*n + v] - c_risk * I.R[(size_t)u*n + v]);

    auto solve_contracted = [&](const vector<int>& cut_after, double lam_mult) -> bool {
        // cut_after[i] = 1 means cut edge (p[i], p[i+1])
        vector<pair<int, int>> segs;
        int st = 0;
        for (int i = 0; i < n - 1; i++) {
            if (cut_after[i]) { segs.push_back({st, i + 1}); st = i + 1; }
        }
        segs.push_back({st, n});
        int M = (int)segs.size();
        if (M > 190 || M < 4) return false;

        vector<int> blk_len(M), head(M), tail(M), le(M), re(M);
        vector<ll> O_s(M), pin_s(M), C_int(M);
        double G_int = 0, E_int = 0;
        vector<int> elem_to_blk(n);

        for (int b = 0; b < M; b++) {
            auto [a0, b0] = segs[b];
            blk_len[b] = b0 - a0;
            head[b] = p[a0]; tail[b] = p[b0 - 1];
            int lo = 0, hi = n - 1;
            ll o_acc = 0, p_acc = 0, cint = 0;
            for (int t = 0; t < blk_len[b]; t++) {
                int u = p[a0 + t];
                elem_to_blk[u] = b;
                lo = max(lo, I.l[u] - t);
                hi = min(hi, I.r[u] - t);
                cint += I.pin[u] * o_acc + I.pout[u] * I.O[u];
                o_acc += I.O[u];
                p_acc += I.pin[u];
                if (t + 1 < blk_len[b]) {
                    G_int += I.S[(size_t)u * n + p[a0 + t + 1]];
                    E_int += I.R[(size_t)u * n + p[a0 + t + 1]];
                }
            }
            le[b] = lo; re[b] = hi;
            O_s[b] = o_acc; pin_s[b] = p_acc; C_int[b] = cint;
        }
        ll sum_C_int = accumulate(C_int.begin(), C_int.end(), 0LL);

        // Inter-block DAG bitsets (M <= 190 -> 3 uint64 words!)
        int MW = (M + 63) >> 6;
        vector<uint64_t> req_pre(M * 3, 0);
        for (auto [u, v] : I.edges) {
            int bu = elem_to_blk[u], bv = elem_to_blk[v];
            if (bu != bv) req_pre[bv * 3 + (bu >> 6)] |= 1ULL << (bu & 63);
        }
        // Transitive closure on supernode DAG (already ordered 0..M-1!)
        for (int bv = 0; bv < M; bv++) {
            for (int w = 0; w < MW; w++) {
                uint64_t m = req_pre[bv * 3 + w];
                while (m) {
                    int bu = (w << 6) + __builtin_ctzll(m); m &= m - 1;
                    for (int x = 0; x < MW; x++) req_pre[bv * 3 + x] |= req_pre[bu * 3 + x];
                }
            }
        }
        // Tighten supernode [le, re] by supernode DAG edges
        for (int b = 0; b < M; b++) {
            for (int x = 0; x < MW; x++) {
                uint64_t m = req_pre[b * 3 + x];
                while (m) {
                    int a = (x << 6) + __builtin_ctzll(m); m &= m - 1;
                    le[b] = max(le[b], le[a] + blk_len[a]);
                    re[a] = min(re[a], re[b] - blk_len[b]);
                }
            }
        }

        // Smith order over supernodes
        vector<int> sm(M), rk(M);
        iota(sm.begin(), sm.end(), 0);
        stable_sort(sm.begin(), sm.end(), [&](int a, int b) {
            __int128 lhs = (__int128)O_s[a] * pin_s[b];
            __int128 rhs = (__int128)O_s[b] * pin_s[a];
            if (lhs != rhs) return lhs < rhs;
            return a < b;
        });
        for (int i = 0; i < M; i++) rk[sm[i]] = i;

        ll C_sm_sup = sum_C_int;
        { ll T = I.L0; for (int b : sm) { C_sm_sup += pin_s[b] * T; T += O_s[b]; } }

        // Supernode edge matrix W_sup[a][b] and simple dynamic lookahead
        vector<double> W_sup(M * M, -1e9);
        vector<double> pot_out(M, 0), pot_in(M, 0);
        for (int a = 0; a < M; a++) {
            for (int b = 0; b < M; b++) if (a != b) {
                bool forbid = (req_pre[a * 3 + (b >> 6)] >> (b & 63)) & 1ULL;
                if (forbid || le[a] + blk_len[a] > re[b]) continue;
                double w = I.S[(size_t)tail[a] * n + head[b]] - c_risk * I.R[(size_t)tail[a] * n + head[b]];
                W_sup[a * M + b] = w;
            }
        }
        // EDF deadline order for fast Hall check
        vector<int> edf(M); iota(edf.begin(), edf.end(), 0);
        sort(edf.begin(), edf.end(), [&](int a, int b) { return re[a] < re[b]; });

        vector<ull> zob(M);
        for (int i = 0; i < M; i++) {
            ull x = 0x9e3779b97f4a7c15ULL * (ull)(i + 503);
            x ^= x >> 30; x *= 0xbf58476d1ce4e5b9ULL; x ^= x >> 27; x *= 0x94d049bb133111ebULL; x ^= x >> 31;
            zob[i] = x;
        }

        // Dynamic Hungarian potentials OR per-parent 1st/2nd out/in best lookahead over remaining supernodes!
        // Since M <= 160, per-parent O(M) out/in max_U is tiny AND exact on remaining supernodes!
        struct St {
            uint64_t pl[3], unp[3];
            ull hash;
            int last, pos_k;
            ll reg;
            double G, E;
        };
        struct Cand {
            int pi, t;
            double key, dG, dE;
            ll dreg;
            ull nh;
        };
        vector<int> tree_par, tree_t, layer_tid(1, -1);
        vector<St> cur(1);
        memset(cur[0].pl, 0, sizeof cur[0].pl); memset(cur[0].unp, 0, sizeof cur[0].unp);
        for (int i = 0; i < M; i++) cur[0].unp[i >> 6] |= 1ULL << (i & 63);
        cur[0].hash = 0; cur[0].last = -1; cur[0].pos_k = 0; cur[0].reg = 0; cur[0].G = G_int; cur[0].E = E_int;

        vector<double> m1o(M), d_out(M), m1i(M), d_in(M);
        for (int step = 0; step < M; step++) {
            vector<Cand> cands; cands.reserve(cur.size() * 24);
            for (int pi = 0; pi < (int)cur.size(); pi++) {
                const St& s = cur[pi];
                int k = s.pos_k;
                // Hall-EDF check on unplaced supernodes AND identify forced r_eff == k!
                int must = -1; bool dead = false;
                int sim_k = k;
                for (int b : edf) if ((s.unp[b >> 6] >> (b & 63)) & 1ULL) {
                    if (re[b] < sim_k) { dead = true; break; }
                    if (re[b] == k && sim_k == k) {
                        if (must != -1) { dead = true; break; }
                        must = b;
                    }
                    sim_k += blk_len[b];
                }
                if (dead) continue;

                // Precompute dynamic 1st/2nd best out & in among current U for O(1) child H_rem!
                double par_h = 0;
                if (step + 1 < M) {
                    fill(d_out.begin(), d_out.end(), 0.0);
                    fill(d_in.begin(), d_in.end(), 0.0);
                    // List active elements in U quickly
                    int active_u[192]; int na = 0;
                    for (int w = 0; w < MW; w++) {
                        uint64_t um = s.unp[w];
                        while (um) { int x = (w << 6) + __builtin_ctzll(um); um &= um - 1; active_u[na++] = x; }
                    }
                    for (int ia = 0; ia < na; ia++) {
                        int x = active_u[ia];
                        double o1 = 0, o2 = 0; int t1 = -1;
                        double i1 = 0, i2 = 0; int ti1 = -1;
                        for (int ib = 0; ib < na; ib++) {
                            int y = active_u[ib];
                            if (x == y) continue;
                            double vo = W_sup[x * M + y];
                            if (vo > o1) { o2 = o1; o1 = vo; t1 = y; } else if (vo > o2) o2 = vo;
                            double vi = W_sup[y * M + x];
                            if (vi > i1) { i2 = i1; i1 = vi; ti1 = y; } else if (vi > i2) i2 = vi;
                        }
                        if (s.last >= 0) {
                            double vf = W_sup[s.last * M + x];
                            if (vf > i1) { i2 = i1; i1 = vf; ti1 = -1; } else if (vf > i2) i2 = vf;
                        }
                        m1o[x] = o1; m1i[x] = i1;
                        par_h += 0.5 * (o1 + i1);
                        if (t1 >= 0) d_out[t1] += (o1 - o2); // removing t1 drops x's best out by (o1 - o2)!
                        if (ti1 >= 0) d_in[ti1] += (i1 - i2);
                    }
                }

                for (int w = 0; w < MW; w++) {
                    uint64_t um = s.unp[w];
                    while (um) {
                        int t = (w << 6) + __builtin_ctzll(um); um &= um - 1;
                        if (must != -1 && t != must) continue;
                        if (k < le[t] || k > re[t]) continue;
                        bool pok = true;
                        for (int x = 0; x < MW; x++) if (req_pre[t * 3 + x] & ~s.pl[x]) { pok = false; break; }
                        if (!pok) continue;

                        ll dr = 0;
                        for (int x = 0; x < MW; x++) {
                            uint64_t u2 = s.unp[x]; if (x == w) u2 &= ~(1ULL << (t & 63));
                            while (u2) {
                                int u = (x << 6) + __builtin_ctzll(u2); u2 &= u2 - 1;
                                if (rk[u] < rk[t]) dr += O_s[t] * pin_s[u] - O_s[u] * pin_s[t];
                            }
                        }
                        if (C_sm_sup + s.reg + dr > I.B) continue;

                        double dg = 0, de = 0;
                        if (s.last >= 0) {
                            dg = I.S[(size_t)tail[s.last] * n + head[t]];
                            de = I.R[(size_t)tail[s.last] * n + head[t]];
                        }
                        double h_rem = (step + 1 < M)
                            ? (par_h - 0.5 * (m1o[t] + m1i[t]) - 0.5 * (d_out[t] + d_in[t]))
                            : 0.0;
                        // Adjust frontier out potential for t: add 0.5 * m1o[t] roughly!
                        if (step + 1 < M) h_rem += 0.5 * m1o[t];
                        double key = (s.G + dg) - c_risk * (s.E + de) - lam_mult * (double)(s.reg + dr) * b_to_S + h_rem;
                        cands.push_back({pi, t, key, dg, de, dr, s.hash ^ zob[t]});
                    }
                }
            }
            if (cands.empty()) return false;
            sort(cands.begin(), cands.end(), [](const Cand& A, const Cand& B) {
                if (A.nh != B.nh) return A.nh < B.nh; if (A.t != B.t) return A.t < B.t; return A.key > B.key;
            });
            vector<int> pick; pick.reserve(cands.size());
            for (int i = 0; i < (int)cands.size(); i++)
                if (i == 0 || cands[i].nh != cands[i-1].nh || cands[i].t != cands[i-1].t) pick.push_back(i);
            if ((int)pick.size() > W) {
                nth_element(pick.begin(), pick.begin() + W, pick.end(), [&](int a, int b) { return cands[a].key > cands[b].key; });
                pick.resize(W);
            }
            vector<St> nxt(pick.size()); vector<int> nxt_tid(pick.size());
            for (size_t i = 0; i < pick.size(); i++) {
                const Cand& c = cands[pick[i]]; const St& s = cur[c.pi];
                St& d = nxt[i]; d = s;
                d.pl[c.t >> 6] |= 1ULL << (c.t & 63); d.unp[c.t >> 6] &= ~(1ULL << (c.t & 63));
                d.hash = c.nh; d.last = c.t; d.pos_k = s.pos_k + blk_len[c.t];
                d.reg = s.reg + c.dreg; d.G += c.dG; d.E += c.dE;
                nxt_tid[i] = (int)tree_par.size(); tree_par.push_back(layer_tid[c.pi]); tree_t.push_back(c.t);
            }
            cur.swap(nxt); layer_tid.swap(nxt_tid);
        }

        bool impr = false;
        for (int i = 0; i < (int)cur.size(); i++) {
            vector<int> blk_ord(M); int tid = layer_tid[i];
            for (int step = M - 1; step >= 0; step--) { blk_ord[step] = tree_t[tid]; tid = tree_par[tid]; }
            vector<int> cand; cand.reserve(n);
            for (int b : blk_ord) for (int k = segs[b].first; k < segs[b].second; k++) cand.push_back(p[k]);
            double sc = eval_full(cand);
            if (sc > cur_sc + 1e-9) { p.swap(cand); cur_sc = sc; impr = true; }
        }
        return impr;
    };

    // Run 6 contraction strategies:
    // 1..3: Break weakest `target_M` links + random strong links across ENTIRE [0..n-1]
    // 4..6: Cut ALL edges in a 60-node sliding window (fine 1-by-1) + cut weakest global links elsewhere!
    for (int rnd = 0; rnd < 8; rnd++) {
        if (chrono::duration<double>(chrono::steady_clock::now() - t0).count() > 6.0) break;
        vector<pair<double, int>> edge_weak;
        for (int i = 0; i < n - 1; i++) {
            int u = p[i], v = p[i + 1];
            double w = I.S[(size_t)u * n + v] - c_risk * I.R[(size_t)u * n + v];
            double reg = max_out[u] - w;
            // Also prefer cutting places where unused compat partner exists or noise
            double jitter = ((double)(rng() % 1000) / 1000.0) * 6.0;
            edge_weak.push_back({reg + jitter, i});
        }
        sort(edge_weak.rbegin(), edge_weak.rend());
        vector<int> cut(n - 1, 0);
        int cnt = 0;
        if (rnd >= 4) {
            int ws = ((rnd - 4) * max(1, (n - 70) / 3)) % max(1, n - 70);
            int we = min(n - 1, ws + 65);
            for (int i = ws; i < we; i++) { cut[i] = 1; cnt++; }
        }
        for (auto [_, idx] : edge_weak) {
            if (cnt >= target_M - 1) break;
            if (!cut[idx]) { cut[idx] = 1; cnt++; }
        }
        double lam_m = (rnd % 2 == 0) ? 1.0 : 1.15;
        if (solve_contracted(cut, lam_m)) total_impr++;
    }
    double dt = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("CONTRACT_BEAM %s (W=%d M=%d) | start=%.6f end=%.6f (%+.4f%%) | impr=%d/8 | t=%.2fs\n",
           argv[1], W, target_M, start_sc, cur_sc, (cur_sc / start_sc - 1.0) * 100.0, total_impr, dt);
    return 0;
}
