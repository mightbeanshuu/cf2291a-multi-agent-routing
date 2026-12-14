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
    int W = argc > 3 ? atoi(argv[3]) : 2000;
    string save_out = (argc > 4 ? argv[4] : "");

    auto eval_full = [&](const vector<int>& perm, double* oG = nullptr, double* oE = nullptr, ll* oC = nullptr) -> double {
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
        if (oG) *oG = G; if (oE) *oE = E; if (oC) *oC = C;
        return 100.0 * (I.Q + G) / I.U * exp(-(double)C / I.B) * exp(-0.002 * E);
    };
    double baseG = 0;
    double base_sc = eval_full(base_p, &baseG);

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
    { ll T = I.L0; for (int u : sm) { C_sm += I.pin[u] * T + I.pout[u] * I.O[u]; T += I.O[u]; } }

    vector<ull> zob(n);
    for (int i = 0; i < n; i++) {
        ull x = 0x9e3779b97f4a7c15ULL * (ull)(i + 997);
        x ^= x >> 30; x *= 0xbf58476d1ce4e5b9ULL; x ^= x >> 27; x *= 0x94d049bb133111ebULL; x ^= x >> 31;
        zob[i] = x;
    }

    double QG = I.Q + baseG;
    double c_risk = 0.002 * QG;
    double b_to_S = QG / (double)I.B;
    int N = n + 1;
    const double INF_C = 1e9;

    // Build duals & compact top-32 reduced cost lists
    vector<double> u_d, v_d;
    vector<vector<pair<uint16_t, float>>> top_out(N), top_in(N);
    {
        double mu_ap = 0.50;
        vector<double> C_ap((size_t)N * N, INF_C);
        for (int i = 0; i < n; i++) {
            C_ap[(size_t)i * N + n] = 0.0; C_ap[(size_t)n * N + i] = 0.0;
            for (int j = 0; j < n; j++) {
                if (i == j || lt[i] + 1 > rt[j] || reaches(j, i)) continue;
                double w = I.S[(size_t)i * n + j] - c_risk * I.R[(size_t)i * n + j];
                int ia = rk[i], ib = rk[j];
                double ch = (ib < ia) ? 0.5 * fabs((double)I.O[i] * I.pin[j] - (double)I.O[j] * I.pin[i]) : 0.0;
                int lo = min(ia, ib), hi = max(ia, ib), step = max(1, (hi - lo) / 24);
                double acc = 0; int cnt = 0;
                for (int x = lo + 1; x < hi; x += step) {
                    int sx = sm[x];
                    acc += min(fabs((double)I.O[sx]*I.pin[i] - (double)I.O[i]*I.pin[sx]),
                               fabs((double)I.O[sx]*I.pin[j] - (double)I.O[j]*I.pin[sx]));
                    cnt++;
                }
                if (cnt > 0 && hi - lo > 1) ch += 0.25 * acc * ((double)(hi - lo - 1) / cnt);
                C_ap[(size_t)i * N + j] = -(w - mu_ap * ch * b_to_S);
            }
        }
        auto solve_hung = [&](const vector<double>& CM, vector<int>& matchR) {
            u_d.assign(N, 0.0); v_d.assign(N, 0.0); matchR.assign(N + 1, 0);
            vector<double> u0(N + 1, 0), v0(N + 1, 0);
            for (int i = 1; i <= N; i++) {
                matchR[0] = i; int j0 = 0;
                vector<double> minv(N + 1, 1e18); vector<char> used(N + 1, 0); vector<int> way0(N + 1, 0);
                do {
                    used[j0] = 1; int i0 = matchR[j0], j1 = 0; double delta = 1e18;
                    const double* row = &CM[(size_t)(i0 - 1) * N];
                    for (int j = 1; j <= N; j++) if (!used[j]) {
                        double cur = row[j - 1] - u0[i0] - v0[j];
                        if (cur < minv[j]) { minv[j] = cur; way0[j] = j0; }
                        if (minv[j] < delta) { delta = minv[j]; j1 = j; }
                    }
                    for (int j = 0; j <= N; j++) {
                        if (used[j]) { u0[matchR[j]] += delta; v0[j] -= delta; }
                        else minv[j] -= delta;
                    }
                    j0 = j1;
                } while (matchR[j0] != 0);
                do { int j1 = way0[j0]; matchR[j0] = matchR[j1]; j0 = j1; } while (j0);
            }
            for (int i = 0; i < N; i++) u_d[i] = u0[i + 1];
            for (int j = 0; j < N; j++) v_d[j] = v0[j + 1];
        };
        vector<int> matchR;
        solve_hung(C_ap, matchR);
        // 6 rounds mild cycle suppression
        for (int cr = 0; cr < 6; cr++) {
            vector<int> nxt(N, -1), vis(N, 0);
            for (int j = 1; j <= N; j++) nxt[matchR[j] - 1] = j - 1;
            int pen = 0;
            for (int i = 0; i < n; i++) if (!vis[i]) {
                int x = i; vector<int> cyc;
                while (x >= 0 && x < n && !vis[x]) { vis[x] = 1; cyc.push_back(x); x = nxt[x]; }
                if (x == i && cyc.size() >= 2 && cyc.size() <= 4) {
                    for (size_t k = 0; k < cyc.size(); k++)
                        C_ap[(size_t)cyc[k] * N + cyc[(k + 1) % cyc.size()]] += 4.0 / cyc.size();
                    pen++;
                }
            }
            if (!pen) break;
            solve_hung(C_ap, matchR);
        }
        for (int i = 0; i < N; i++) {
            vector<pair<float, uint16_t>> vo, vi;
            for (int j = 0; j < N; j++) {
                if (C_ap[(size_t)i * N + j] < 0.5 * INF_C)
                    vo.push_back({max(0.0f, (float)(C_ap[(size_t)i * N + j] - u_d[i] - v_d[j])), (uint16_t)j});
                if (C_ap[(size_t)j * N + i] < 0.5 * INF_C)
                    vi.push_back({max(0.0f, (float)(C_ap[(size_t)j * N + i] - u_d[j] - v_d[i])), (uint16_t)j});
            }
            sort(vo.begin(), vo.end()); if (vo.size() > 24) vo.resize(24);
            sort(vi.begin(), vi.end()); if (vi.size() > 24) vi.resize(24);
            for (auto [rc, j] : vo) top_out[i].push_back({j, rc});
            for (auto [rc, j] : vi) top_in[i].push_back({j, rc});
        }
    }
    double root_dual = 0;
    for (int i = 0; i < N; i++) root_dual -= (u_d[i] + v_d[i]);

    // Fast Beam with O(n)-per-parent -> O(1)-per-child delta_orp!
    auto run_beam = [&](bool rev, double lam, double orp_w, int bw, vector<int>& best_perm, ll* out_C = nullptr) -> double {
        vector<vector<int>> dead_by(n + 2);
        if (!rev) for (int i = 0; i < n; i++) dead_by[rt[i]].push_back(i);
        else for (int i = 0; i < n; i++) dead_by[lt[i]].push_back(i);

        struct St {
            uint64_t pl[8], unp[8];
            ull hash;
            int last;
            ll reg;
            double G, E, rem_dual;
        };
        struct Cand {
            int pi, t;
            double key, dG, dE, nDual;
            ll nreg;
            ull nh;
        };
        vector<int> tree_par, tree_t, layer_tid(1, -1);
        vector<St> cur(1);
        memset(cur[0].pl, 0, sizeof cur[0].pl); memset(cur[0].unp, 0, sizeof cur[0].unp);
        for (int i = 0; i < n; i++) cur[0].unp[i >> 6] |= 1ULL << (i & 63);
        cur[0].hash = 0; cur[0].last = n; cur[0].reg = 0; cur[0].G = 0; cur[0].E = 0; cur[0].rem_dual = root_dual;

        vector<float> m1o(n), m1i(n), d_out(n + 1), d_in(n + 1);
        for (int step = 0; step < n; step++) {
            int k = rev ? (n - 1 - step) : step;
            vector<Cand> cands;
            cands.reserve(cur.size() * 20);
            for (int pi = 0; pi < (int)cur.size(); pi++) {
                const St& s = cur[pi];
                int must = -1; bool bad = false;
                for (int u : dead_by[k]) if ((s.unp[u >> 6] >> (u & 63)) & 1ULL) {
                    if (must != -1) { bad = true; break; } must = u;
                }
                if (bad) continue;
                int cnt_next = 0;
                if (step + 1 < n) {
                    int kn = rev ? k - 1 : k + 1;
                    for (int u : dead_by[kn]) if ((s.unp[u >> 6] >> (u & 63)) & 1ULL) cnt_next++;
                    if (cnt_next > 2) continue;
                }

                // O(n) precompute 1st & 2nd min orphan penalty deltas ONCE per parent!
                double par_orp = 0.0;
                if (orp_w > 0.0 && step + 1 < n) {
                    fill(d_out.begin(), d_out.end(), 0.0f);
                    fill(d_in.begin(), d_in.end(), 0.0f);
                    for (int w = 0; w < W64; w++) {
                        uint64_t um = s.unp[w];
                        while (um) {
                            int x = (w << 6) + __builtin_ctzll(um); um &= um - 1;
                            float o1 = 30.0f, o2 = 30.0f; int t1 = -1;
                            for (auto [j, rc] : top_out[x]) {
                                bool okj = (j == n) ? !rev : (((s.unp[j >> 6] >> (j & 63)) & 1ULL) || (rev && j == s.last));
                                if (!okj) continue;
                                if (t1 < 0) { o1 = rc; t1 = j; } else { o2 = rc; break; }
                            }
                            m1o[x] = o1; par_orp += 0.5 * o1;
                            if (t1 >= 0 && t1 < n) d_out[t1] += (o2 - o1);

                            float i1 = 30.0f, i2 = 30.0f; int ti1 = -1;
                            for (auto [j, rc] : top_in[x]) {
                                bool okj = (j == n) ? rev : (((s.unp[j >> 6] >> (j & 63)) & 1ULL) || (!rev && j == s.last));
                                if (!okj) continue;
                                if (ti1 < 0) { i1 = rc; ti1 = j; } else { i2 = rc; break; }
                            }
                            m1i[x] = i1; par_orp += 0.5 * i1;
                            if (ti1 >= 0 && ti1 < n) d_in[ti1] += (i2 - i1);
                        }
                    }
                }

                for (int w = 0; w < W64; w++) {
                    uint64_t um = s.unp[w];
                    while (um) {
                        int t = (w << 6) + __builtin_ctzll(um); um &= um - 1;
                        if (must != -1 && t != must) continue;
                        if (k < lt[t] || k > rt[t]) continue;
                        if (cnt_next == 2 && (rev ? (lt[t] != k - 1) : (rt[t] != k + 1))) continue;
                        bool pok = true;
                        for (int x = 0; x < W64; x++) {
                            uint64_t req = rev ? reach[(size_t)t * W64 + x] : rreach[(size_t)t * W64 + x];
                            if (req & ~s.pl[x]) { pok = false; break; }
                        }
                        if (!pok) continue;

                        ll dr = 0;
                        for (int x = 0; x < W64; x++) {
                            uint64_t u2 = s.unp[x]; if (x == w) u2 &= ~(1ULL << (t & 63));
                            while (u2) {
                                int u = (x << 6) + __builtin_ctzll(u2); u2 &= u2 - 1;
                                if (!rev) { if (rk[u] < rk[t]) dr += (ll)I.O[t]*I.pin[u] - (ll)I.O[u]*I.pin[t]; }
                                else { if (rk[u] > rk[t]) dr += (ll)I.O[u]*I.pin[t] - (ll)I.O[t]*I.pin[u]; }
                            }
                        }
                        if (C_sm + s.reg + dr > I.B) continue;

                        double dg = 0, de = 0;
                        if (s.last != n) {
                            int a = rev ? t : s.last, b = rev ? s.last : t;
                            dg = I.S[(size_t)a * n + b]; de = I.R[(size_t)a * n + b];
                        }
                        double d_loss = rev ? -(u_d[t] + v_d[s.last]) : -(u_d[s.last] + v_d[t]);
                        double nDual = s.rem_dual - d_loss;
                        double child_orp = (orp_w > 0.0 && step + 1 < n)
                            ? (par_orp - 0.5 * (m1o[t] + m1i[t]) + 0.5 * (d_out[t] + d_in[t])) : 0.0;
                        double key = (s.G + dg) - c_risk * (s.E + de) - lam * (double)(s.reg + dr) * b_to_S + nDual - orp_w * child_orp;
                        cands.push_back({pi, t, key, dg, de, nDual, s.reg + dr, s.hash ^ zob[t]});
                    }
                }
            }
            if (cands.empty()) return -1e9;
            sort(cands.begin(), cands.end(), [](const Cand& A, const Cand& B) {
                if (A.nh != B.nh) return A.nh < B.nh; if (A.t != B.t) return A.t < B.t; return A.key > B.key;
            });
            vector<int> pick; pick.reserve(cands.size());
            for (int i = 0; i < (int)cands.size(); i++)
                if (i == 0 || cands[i].nh != cands[i-1].nh || cands[i].t != cands[i-1].t) pick.push_back(i);
            if ((int)pick.size() > bw) {
                nth_element(pick.begin(), pick.begin() + bw, pick.end(), [&](int a, int b) { return cands[a].key > cands[b].key; });
                pick.resize(bw);
            }
            vector<St> nxt(pick.size()); vector<int> nxt_tid(pick.size());
            for (size_t i = 0; i < pick.size(); i++) {
                const Cand& c = cands[pick[i]]; const St& s = cur[c.pi];
                St& d = nxt[i]; d = s;
                d.pl[c.t >> 6] |= 1ULL << (c.t & 63); d.unp[c.t >> 6] &= ~(1ULL << (c.t & 63));
                d.hash = c.nh; d.last = c.t; d.reg = c.nreg; d.G += c.dG; d.E += c.dE; d.rem_dual = c.nDual;
                nxt_tid[i] = (int)tree_par.size(); tree_par.push_back(layer_tid[c.pi]); tree_t.push_back(c.t);
            }
            cur.swap(nxt); layer_tid.swap(nxt_tid);
        }
        double best = -1e9;
        for (int i = 0; i < (int)cur.size(); i++) {
            vector<int> p(n); int tid = layer_tid[i];
            for (int step = n - 1; step >= 0; step--) { p[rev ? (n - 1 - step) : step] = tree_t[tid]; tid = tree_par[tid]; }
            ll c_out = 0;
            double sc = eval_full(p, nullptr, nullptr, &c_out);
            if (sc > best) { best = sc; best_perm.swap(p); if (out_C) *out_C = c_out; }
        }
        return best;
    };

    auto t0 = chrono::steady_clock::now();
    // Calibration: find wall lam* cleanly on W=100 for fwd and bwd!
    double best_raw = -1e9;
    vector<int> best_perm;
    for (int dir = 0; dir < 2; dir++) {
        bool rev = (dir == 1);
        double best_lam = 1.0, b_cal = -1e9;
        ll c_cal = I.B;
        vector<int> tmp;
        double s1 = run_beam(rev, 1.0, 0.7, 100, tmp, &c_cal);
        if (s1 > b_cal) { b_cal = s1; best_lam = 1.0; }
        if (s1 > best_raw) { best_raw = s1; best_perm = tmp; }
        if (s1 < 0 || (double)(I.B - c_cal) < 0.45 * (double)(c_cal - C_sm)) {
            double lam = 1.0;
            for (int it = 0; it < 10; it++) {
                lam *= 1.5;
                double sc = run_beam(rev, lam, 0.7, 100, tmp, &c_cal);
                if (sc > b_cal) { b_cal = sc; best_lam = lam; }
                if (sc > best_raw) { best_raw = sc; best_perm = tmp; }
                if (sc > 0 && sc < b_cal * 0.995) break;
            }
            for (double mult : {0.75, 0.88, 1.15, 1.35}) {
                double sc = run_beam(rev, best_lam * mult, 0.7, 100, tmp, &c_cal);
                if (sc > b_cal) { b_cal = sc; best_lam = best_lam * mult; }
                if (sc > best_raw) { best_raw = sc; best_perm = tmp; }
            }
        }
        // Full beam run at W (split 2 rounds or full W):
        vector<int> fp;
        double sc_big = run_beam(rev, best_lam, 0.7, W, fp);
        if (sc_big > best_raw) { best_raw = sc_big; best_perm = fp; }
    }
    double t_beam = chrono::duration<double>(chrono::steady_clock::now() - t0).count();

    // Post-polish: Relocate(1..3) + Pair Swap + Chain Shift (L<=4)
    double best_pol = best_raw;
    if (!best_perm.empty()) {
        vector<int> p = best_perm;
        for (int pass = 0; pass < 8; pass++) {
            bool imp = false;
            vector<ll> PO(n + 1, 0), PP(n + 1, 0);
            for (int i = 0; i < n; i++) { PO[i + 1] = PO[i] + I.O[p[i]]; PP[i + 1] = PP[i] + I.pin[p[i]]; }
            ll C0 = 0; double G0 = 0, E0 = 0;
            for (int i = 0; i < n; i++) {
                int u = p[i]; C0 += I.pin[u] * (I.L0 + PO[i]) + I.pout[u] * I.O[u];
                if (i + 1 < n) { G0 += I.S[(size_t)u * n + p[i + 1]]; E0 += I.R[(size_t)u * n + p[i + 1]]; }
            }
            for (int len = 1; len <= 3 && !imp; len++) {
                for (int a = 0; a + len <= n && !imp; a++) {
                    for (int b = 0; b + len <= n; b++) if (abs(b - a) >= 1) {
                        // Move segment [a..a+len) to index b in remaining sequence (actually to global slot b):
                        int b1 = a + len;
                        int a2, l1, b2, l2;
                        if (b < a) { a2 = a; l1 = 0; b2 = b; /* swap [b..a) and [a..a+len) */ }
                        // Simpler: [A][M][B] -> [B][M][A]
                        // Relocate [a..a+len) to target gap before j (j < a or j > a+len)
                        int j = (b < a) ? b : b + len;
                        if (j >= a && j <= a + len) continue;
                        // Bounds quick check on moved segment
                        int off = (j < a) ? (j - a) : (j - (a + len));
                        bool wok = true;
                        for (int i = a; i < a + len; i++) { int x = p[i]; if (i + off < I.l[x] || i + off > I.r[x]) { wok = false; break; } }
                        if (!wok) continue;
                        ll dC; double dG = 0, dE = 0;
                        if (j < a) {
                            ll oM = PO[a] - PO[j], pM = PP[a] - PP[j];
                            ll oA = PO[a + len] - PO[a], pA = PP[a + len] - PP[a];
                            dC = -pA * oM + pM * oA;
                            if (C0 + dC > I.B) continue;
                            if (j > 0) { dG -= I.S[(size_t)p[j-1]*n + p[j]]; dE -= I.R[(size_t)p[j-1]*n + p[j]];
                                         dG += I.S[(size_t)p[j-1]*n + p[a]]; dE += I.R[(size_t)p[j-1]*n + p[a]]; }
                            dG -= I.S[(size_t)p[a-1]*n + p[a]]; dE -= I.R[(size_t)p[a-1]*n + p[a]];
                            dG += I.S[(size_t)p[a+len-1]*n + p[j]]; dE += I.R[(size_t)p[a+len-1]*n + p[j]];
                            if (a + len < n) {
                                dG -= I.S[(size_t)p[a+len-1]*n + p[a+len]]; dE -= I.R[(size_t)p[a+len-1]*n + p[a+len]];
                                dG += I.S[(size_t)p[a-1]*n + p[a+len]]; dE += I.R[(size_t)p[a-1]*n + p[a+len]];
                            }
                        } else {
                            ll oM = PO[j] - PO[a + len], pM = PP[j] - PP[a + len];
                            ll oA = PO[a + len] - PO[a], pA = PP[a + len] - PP[a];
                            dC = pA * oM - pM * oA;
                            if (C0 + dC > I.B) continue;
                            if (a > 0) {
                                dG -= I.S[(size_t)p[a-1]*n + p[a]]; dE -= I.R[(size_t)p[a-1]*n + p[a]];
                                dG += I.S[(size_t)p[a-1]*n + p[a+len]]; dE += I.R[(size_t)p[a-1]*n + p[a+len]];
                            }
                            dG -= I.S[(size_t)p[a+len-1]*n + p[a+len]]; dE -= I.R[(size_t)p[a+len-1]*n + p[a+len]];
                            dG += I.S[(size_t)p[j-1]*n + p[a]]; dE += I.R[(size_t)p[j-1]*n + p[a]];
                            if (j < n) {
                                dG -= I.S[(size_t)p[j-1]*n + p[j]]; dE -= I.R[(size_t)p[j-1]*n + p[j]];
                                dG += I.S[(size_t)p[a+len-1]*n + p[j]]; dE += I.R[(size_t)p[a+len-1]*n + p[j]];
                            }
                        }
                        double nsc = 100.0 * (I.Q + G0 + dG) / I.U * exp(-(double)(C0 + dC) / I.B) * exp(-0.002 * (E0 + dE));
                        if (nsc <= best_pol + 1e-9) continue;
                        if (j < a) {
                            for (int k = j; k < a && wok; k++) if (k + len < I.l[p[k]] || k + len > I.r[p[k]]) wok = false;
                            if (I.m > 0) for (int i = a; i < a + len && wok; i++) for (int k = j; k < a && wok; k++) if (reaches(p[k], p[i])) wok = false;
                        } else {
                            for (int k = a + len; k < j && wok; k++) if (k - len < I.l[p[k]] || k - len > I.r[p[k]]) wok = false;
                            if (I.m > 0) for (int i = a; i < a + len && wok; i++) for (int k = a + len; k < j && wok; k++) if (reaches(p[i], p[k])) wok = false;
                        }
                        if (!wok) continue;
                        vector<int> seg(p.begin() + a, p.begin() + a + len);
                        if (j < a) {
                            p.erase(p.begin() + a, p.begin() + a + len);
                            p.insert(p.begin() + j, seg.begin(), seg.end());
                        } else {
                            p.insert(p.begin() + j, seg.begin(), seg.end());
                            p.erase(p.begin() + a, p.begin() + a + len);
                        }
                        best_pol = eval_full(p); imp = true; break;
                    }
                }
            }
            if (!imp) break;
        }
        if (!save_out.empty()) {
            FILE* fw = fopen(save_out.c_str(), "w");
            for (int i = 0; i < n; i++) fprintf(fw, "%d%c", p[i] + 1, i + 1 == n ? '\n' : ' ');
            fclose(fw);
        }
    }
    double dt = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("FAST_RC %s (W=%d) | base=%.4f | raw=%.4f pol=%.4f (%+.3f%%) | t=%.2fs (beam=%.2fs)\n",
           argv[1], W, base_sc, best_raw, best_pol, (best_pol / base_sc - 1.0) * 100.0, dt, t_beam);
    return 0;
}
