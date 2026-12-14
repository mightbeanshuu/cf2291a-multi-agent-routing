#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <numeric>
#include <unordered_map>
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
    vector<int> base_p(n);
    FILE* fo = fopen(argv[2], "r");
    for (int i = 0; i < n; i++) { if (fscanf(fo, "%d", &base_p[i]) != 1) exit(1); base_p[i]--; }
    fclose(fo);
    int W = (argc > 3 ? atoi(argv[3]) : 800);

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
    auto reaches = [&](int u, int v) -> bool { return (reach[(size_t)u * W64 + (v >> 6)] >> (v & 63)) & 1ULL; };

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

    ll totO = accumulate(I.O.begin(), I.O.end(), 0LL);
    ll C_sm = 0;
    {
        ll T = I.L0;
        for (int u : sm) { C_sm += I.pin[u] * T + I.pout[u] * I.O[u]; T += I.O[u]; }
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
    double base_sc = eval_full(base_p, &baseG);

    // Zobrist hashes for set dedup
    vector<ull> zob(n);
    for (int i = 0; i < n; i++) {
        ull x = 0x9e3779b97f4a7c15ULL * (ull)(i + 997);
        x ^= x >> 30; x *= 0xbf58476d1ce4e5b9ULL; x ^= x >> 27; x *= 0x94d049bb133111ebULL; x ^= x >> 31;
        zob[i] = x;
    }

    double c_risk = 0.002 * (I.Q + baseG);
    double b_to_S = (I.Q + baseG) / (double)I.B;
    vector<double> ew((size_t)n * n, -1e9);
    vector<double> pot_out(n, 0.0), pot_in(n, 0.0);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) if (i != j && !reaches(j, i) && lt[i] < rt[j]) {
            double w = I.S[(size_t)i * n + j] - c_risk * I.R[(size_t)i * n + j];
            ew[(size_t)i * n + j] = w;
            pot_out[i] = max(pot_out[i], w);
            pot_in[j] = max(pot_in[j], w);
        }
    }
    vector<double> pot_avg(n);
    double pot_tot = 0;
    for (int i = 0; i < n; i++) { pot_avg[i] = 0.5 * (pot_out[i] + pot_in[i]); pot_tot += pot_avg[i]; }

    // Polish routine (1-node relocate + 2-opt/block swaps L<=3) in fast mode to match post-polish potential
    auto quick_polish = [&](vector<int>& p) -> double {
        double sc = eval_full(p);
        if (sc < 0) return sc;
        vector<int> pos(n);
        for (int pass = 0; pass < 4; pass++) {
            bool imp = false;
            vector<ll> PO(n + 1, 0), PP(n + 1, 0);
            for (int i = 0; i < n; i++) { PO[i + 1] = PO[i] + I.O[p[i]]; PP[i + 1] = PP[i] + I.pin[p[i]]; }
            ll C0 = 0; double G0 = 0, E0 = 0;
            for (int i = 0; i < n; i++) {
                int u = p[i]; C0 += I.pin[u] * (I.L0 + PO[i]) + I.pout[u] * I.O[u];
                if (i + 1 < n) { G0 += I.S[(size_t)u * n + p[i + 1]]; E0 += I.R[(size_t)u * n + p[i + 1]]; }
            }
            for (int a = 0; a < n; a++) {
                // try relocate a to pos b in [l[u]..r[u]]
                int u = p[a];
                int lo = lt[u], hi = rt[u];
                for (int b = lo; b <= hi; b++) if (b != a) {
                    // move u from a to b
                    int i0 = min(a, b), i1 = max(a, b);
                    ll dC;
                    if (a < b) {
                        ll oM = PO[b + 1] - PO[a + 1], pM = PP[b + 1] - PP[a + 1];
                        dC = I.pin[u] * oM - pM * I.O[u];
                    } else {
                        ll oM = PO[a] - PO[b], pM = PP[a] - PP[b];
                        dC = -I.pin[u] * oM + pM * I.O[u];
                    }
                    if (C0 + dC > I.B) continue;
                    // quick edge delta: remove a's neighbors, add around b
                    double dG = 0, dE = 0;
                    if (a > 0) { dG -= I.S[(size_t)p[a-1]*n + u]; dE -= I.R[(size_t)p[a-1]*n + u]; }
                    if (a + 1 < n) { dG -= I.S[(size_t)u*n + p[a+1]]; dE -= I.R[(size_t)u*n + p[a+1]]; }
                    if (a > 0 && a + 1 < n) { dG += I.S[(size_t)p[a-1]*n + p[a+1]]; dE += I.R[(size_t)p[a-1]*n + p[a+1]]; }
                    // new neighbors of u when placed at index b (after removing a):
                    int pre_b = (b > 0) ? (a < b ? p[b] : p[b - 1]) : -1;
                    int nxt_b = (b + 1 < n) ? (a < b ? p[b + 1] : p[b]) : -1;
                    if (pre_b >= 0 && nxt_b >= 0) { dG -= I.S[(size_t)pre_b*n + nxt_b]; dE -= I.R[(size_t)pre_b*n + nxt_b]; }
                    if (pre_b >= 0) { dG += I.S[(size_t)pre_b*n + u]; dE += I.R[(size_t)pre_b*n + u]; }
                    if (nxt_b >= 0) { dG += I.S[(size_t)u*n + nxt_b]; dE += I.R[(size_t)u*n + nxt_b]; }
                    double nsc = 100.0 * (I.Q + G0 + dG) / I.U * exp(-(double)(C0 + dC) / I.B) * exp(-0.002 * (E0 + dE));
                    if (nsc <= sc + 1e-9) continue;
                    bool wok = true;
                    if (a < b) { for (int k = a + 1; k <= b; k++) if (k - 1 < I.l[p[k]] || k - 1 > I.r[p[k]]) { wok = false; break; } }
                    else { for (int k = b; k < a; k++) if (k + 1 < I.l[p[k]] || k + 1 > I.r[p[k]]) { wok = false; break; } }
                    if (!wok) continue;
                    if (I.m > 0) {
                        if (a < b) { for (int k = a + 1; k <= b; k++) if (reaches(u, p[k])) { wok = false; break; } }
                        else { for (int k = b; k < a; k++) if (reaches(p[k], u)) { wok = false; break; } }
                        if (!wok) continue;
                    }
                    p.erase(p.begin() + a);
                    p.insert(p.begin() + b, u);
                    sc = eval_full(p);
                    imp = true;
                    break;
                }
                if (imp) break;
            }
            if (!imp) break;
        }
        return sc;
    };

    auto run_beam = [&](bool reverse_dir, double lam, double h_beta, int bw, vector<int>& out_perm) -> double {
        struct St {
            uint64_t pl[8]; // set of ALREADY PLACED nodes (either prefix in fwd or suffix in bwd)
            uint64_t unp[8];
            ull hash;
            int last;       // last placed node at frontier
            ll O_acc;       // sum O of PLACED nodes
            ll reg;         // exact Smith regret accumulated so far
            double G, E, rem_pot;
        };
        struct Cand {
            int pi, t;
            double key;
            ll dreg;
            ull nh;
        };

        vector<vector<int>> dead_by(n + 2);
        if (!reverse_dir) {
            for (int i = 0; i < n; i++) dead_by[rt[i]].push_back(i); // at step k, any unplaced with rt==k MUST be placed
        } else {
            for (int i = 0; i < n; i++) dead_by[lt[i]].push_back(i); // at step k (from n-1 down to 0), any unplaced with lt==k MUST be placed
        }

        vector<int> tree_par, tree_t;
        vector<int> layer_tid(1, -1);
        vector<St> cur(1);
        memset(cur[0].pl, 0, sizeof cur[0].pl);
        memset(cur[0].unp, 0, sizeof cur[0].unp);
        for (int i = 0; i < n; i++) cur[0].unp[i >> 6] |= 1ULL << (i & 63);
        cur[0].hash = 0; cur[0].last = -1; cur[0].O_acc = 0; cur[0].reg = 0;
        cur[0].G = 0; cur[0].E = 0; cur[0].rem_pot = pot_tot;

        for (int step = 0; step < n; step++) {
            int k = reverse_dir ? (n - 1 - step) : step;
            vector<Cand> cands;
            cands.reserve(cur.size() * 24);
            for (int pi = 0; pi < (int)cur.size(); pi++) {
                const St& s = cur[pi];
                // EDF 1-step & 2-step check
                int must = -1; bool bad = false;
                for (int u : dead_by[k]) {
                    if ((s.unp[u >> 6] >> (u & 63)) & 1ULL) {
                        if (must != -1) { bad = true; break; }
                        must = u;
                    }
                }
                if (bad) continue;
                int cnt_next = 0;
                if (step + 1 < n) {
                    int kn = reverse_dir ? k - 1 : k + 1;
                    for (int u : dead_by[kn]) if ((s.unp[u >> 6] >> (u & 63)) & 1ULL) cnt_next++;
                    if (cnt_next > 2) continue;
                }

                for (int w = 0; w < W64; w++) {
                    uint64_t um = s.unp[w];
                    while (um) {
                        int t = (w << 6) + __builtin_ctzll(um);
                        um &= um - 1;
                        if (must != -1 && t != must) continue;
                        if (k < lt[t] || k > rt[t]) continue;
                        if (cnt_next == 2 && (reverse_dir ? (lt[t] != k - 1) : (rt[t] != k + 1))) continue;
                        // DAG feasibility
                        bool pok = true;
                        for (int x = 0; x < W64; x++) {
                            uint64_t req = reverse_dir ? reach[(size_t)t * W64 + x] : rreach[(size_t)t * W64 + x];
                            if (req & ~s.pl[x]) { pok = false; break; }
                        }
                        if (!pok) continue;

                        // Smith regret delta
                        ll dr = 0;
                        for (int x = 0; x < W64; x++) {
                            uint64_t u2 = s.unp[x];
                            if (x == w) u2 &= ~(1ULL << (t & 63));
                            while (u2) {
                                int u = (x << 6) + __builtin_ctzll(u2);
                                u2 &= u2 - 1;
                                if (!reverse_dir) {
                                    if (rk[u] < rk[t]) dr += (ll)I.O[t] * I.pin[u] - (ll)I.O[u] * I.pin[t];
                                } else {
                                    if (rk[u] > rk[t]) dr += (ll)I.O[u] * I.pin[t] - (ll)I.O[t] * I.pin[u];
                                }
                            }
                        }
                        if (C_sm + s.reg + dr > I.B) continue;

                        double dg = 0, de = 0;
                        if (s.last >= 0) {
                            int a = reverse_dir ? t : s.last;
                            int b = reverse_dir ? s.last : t;
                            dg = I.S[(size_t)a * n + b];
                            de = I.R[(size_t)a * n + b];
                        }
                        double nG = s.G + dg, nE = s.E + de;
                        double rem_p = s.rem_pot - pot_avg[t];
                        double frontier = (step + 1 < n) ? 0.5 * (reverse_dir ? pot_in[t] : pot_out[t]) : 0.0;
                        double key = (nG + h_beta * (rem_p + frontier)) - c_risk * nE - lam * (double)(s.reg + dr) * b_to_S;
                        cands.push_back({pi, t, key, dr, s.hash ^ zob[t]});
                    }
                }
            }
            if (cands.empty()) return -1e9;
            // Fast bucketed or sort dedupe by (nh, t)
            sort(cands.begin(), cands.end(), [](const Cand& A, const Cand& B) {
                if (A.nh != B.nh) return A.nh < B.nh;
                if (A.t != B.t) return A.t < B.t;
                return A.key > B.key;
            });
            vector<int> pick;
            pick.reserve(cands.size());
            for (int i = 0; i < (int)cands.size(); i++) {
                if (i == 0 || cands[i].nh != cands[i - 1].nh || cands[i].t != cands[i - 1].t) pick.push_back(i);
            }
            if ((int)pick.size() > bw) {
                nth_element(pick.begin(), pick.begin() + bw, pick.end(), [&](int a, int b) {
                    return cands[a].key > cands[b].key;
                });
                pick.resize(bw);
            }
            vector<St> nxt(pick.size());
            vector<int> nxt_tid(pick.size());
            for (size_t i = 0; i < pick.size(); i++) {
                const Cand& c = cands[pick[i]];
                const St& s = cur[c.pi];
                St& d = nxt[i];
                d = s;
                d.pl[c.t >> 6] |= 1ULL << (c.t & 63);
                d.unp[c.t >> 6] &= ~(1ULL << (c.t & 63));
                d.hash = c.nh; d.last = c.t;
                d.O_acc = s.O_acc + I.O[c.t];
                d.reg = s.reg + c.dreg;
                if (s.last >= 0) {
                    int a = reverse_dir ? c.t : s.last;
                    int b = reverse_dir ? s.last : c.t;
                    d.G += I.S[(size_t)a * n + b];
                    d.E += I.R[(size_t)a * n + b];
                }
                d.rem_pot -= pot_avg[c.t];
                nxt_tid[i] = (int)tree_par.size();
                tree_par.push_back(layer_tid[c.pi]);
                tree_t.push_back(c.t);
            }
            cur.swap(nxt);
            layer_tid.swap(nxt_tid);
        }

        double best = -1e9; int bi = -1;
        for (int i = 0; i < (int)cur.size(); i++) {
            vector<int> perm(n);
            int tid = layer_tid[i];
            for (int step = n - 1; step >= 0; step--) {
                int idx = reverse_dir ? (n - 1 - step) : step;
                perm[idx] = tree_t[tid];
                tid = tree_par[tid];
            }
            double sc = eval_full(perm);
            if (sc > best) { best = sc; out_perm.swap(perm); }
        }
        return best;
    };

    auto t0 = chrono::steady_clock::now();
    double best_fwd = -1, best_bwd = -1;
    double best_fwd_p = -1, best_bwd_p = -1;
    double lams[4] = {0.7, 0.9, 1.0, 1.15};
    double hs[3] = {0.0, 0.5, 0.85};
    for (int dir = 0; dir < 2; dir++) {
        for (double hb : hs) {
            for (double lam : lams) {
                vector<int> perm;
                double raw = run_beam(dir == 1, lam, hb, W / 2, perm);
                double pol = (raw > 0) ? quick_polish(perm) : raw;
                if (dir == 0) { best_fwd = max(best_fwd, raw); best_fwd_p = max(best_fwd_p, pol); }
                else { best_bwd = max(best_bwd, raw); best_bwd_p = max(best_bwd_p, pol); }
            }
        }
    }
    double dt = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("LEAN_BEAM %s (W=%d) | base=%.4f | fwd_raw=%.4f fwd_pol=%.4f (%+.3f%%) | bwd_raw=%.4f bwd_pol=%.4f (%+.3f%%) | t=%.2fs\n",
           argv[1], W, base_sc,
           best_fwd, best_fwd_p, (best_fwd_p / base_sc - 1.0) * 100.0,
           best_bwd, best_bwd_p, (best_bwd_p / base_sc - 1.0) * 100.0, dt);
    return 0;
}
