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
    int W = argc > 3 ? atoi(argv[3]) : 800;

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

    // Solve Hungarian duals on matrix M (n+1 x n+1) parameterized by mu_ap (regret charge inside AP)
    int N = n + 1;
    auto build_duals = [&](double mu_ap, vector<double>& u_d, vector<double>& v_d,
                           vector<vector<pair<uint16_t, float>>>& top_out,
                           vector<vector<pair<uint16_t, float>>>& top_in) {
        const double INF_C = 1e9;
        vector<double> C_ap((size_t)N * N, INF_C);
        vector<double> cr_pref_pin(n + 1, 0), cr_pref_o(n + 1, 0);
        // Compute Smith-rank ordered prefix for O(1) Thm-10 style charge? Keep exact O(n^2) with mu_ap * 0.5*cr + 0.25*between?
        // Actually O(n^3) for n=450 is 90M -> 0.05s! Let's use fast O(n^2) or banded 0.25*between if mu_ap > 0!
        for (int i = 0; i < n; i++) {
            C_ap[(size_t)i * N + n] = 0.0;
            C_ap[(size_t)n * N + i] = 0.0;
            for (int j = 0; j < n; j++) {
                if (i == j || lt[i] + 1 > rt[j] || reaches(j, i)) continue;
                double w = I.S[(size_t)i * n + j] - c_risk * I.R[(size_t)i * n + j];
                double ch = 0.0;
                if (mu_ap > 0.0) {
                    int ia = rk[i], ib = rk[j];
                    if (ib < ia) ch += 0.5 * fabs((double)I.O[i] * I.pin[j] - (double)I.O[j] * I.pin[i]);
                    // mild linear rank gap proxy (exact cr sum is O(n) per pair -> use O(min(|ia-ib|, 40)) fast approx)
                    int lo = min(ia, ib), hi = max(ia, ib);
                    int step = max(1, (hi - lo) / 24);
                    double acc = 0; int cnt = 0;
                    for (int x = lo + 1; x < hi; x += step) {
                        int sx = sm[x];
                        double d1 = fabs((double)I.O[sx] * I.pin[i] - (double)I.O[i] * I.pin[sx]);
                        double d2 = fabs((double)I.O[sx] * I.pin[j] - (double)I.O[j] * I.pin[sx]);
                        acc += min(d1, d2);
                        cnt++;
                    }
                    if (cnt > 0 && hi - lo > 1) ch += 0.25 * acc * ((double)(hi - lo - 1) / cnt);
                }
                C_ap[(size_t)i * N + j] = -(w - mu_ap * ch * b_to_S);
            }
        }
        // Full Hungarian O(N^3) ~ 2ms
        u_d.assign(N, 0.0); v_d.assign(N, 0.0);
        vector<int> p(N, -1), way(N, -1);
        // Standard 1-indexed Jonker-Volgenant/Kuhn O(N^3)
        vector<int> matchR(N + 1, 0);
        vector<double> u0(N + 1, 0), v0(N + 1, 0);
        for (int i = 1; i <= N; i++) {
            matchR[0] = i;
            int j0 = 0;
            vector<double> minv(N + 1, 1e18);
            vector<char> used(N + 1, 0);
            vector<int> way0(N + 1, 0);
            do {
                used[j0] = 1;
                int i0 = matchR[j0], j1 = 0;
                double delta = 1e18;
                const double* row = &C_ap[(size_t)(i0 - 1) * N];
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

        // Also clamp reduced costs using pure W_edge OR dual-adjusted rc >= 0!
        // Note: u_d[i] + v_d[j] <= C_ap[i][j] => rc[i][j] = C_ap[i][j] - u_d[i] - v_d[j] >= -1e-9!
        top_out.assign(N, {});
        top_in.assign(N, {});
        for (int i = 0; i < N; i++) {
            vector<pair<float, uint16_t>> vo;
            for (int j = 0; j < N; j++) {
                double cv = C_ap[(size_t)i * N + j];
                if (cv < 0.5 * INF_C) {
                    float rc = max(0.0f, (float)(cv - u_d[i] - v_d[j]));
                    vo.push_back({rc, (uint16_t)j});
                }
            }
            sort(vo.begin(), vo.end());
            if (vo.size() > 36) vo.resize(36);
            for (auto [rc, j] : vo) top_out[i].push_back({j, rc});
        }
        for (int j = 0; j < N; j++) {
            vector<pair<float, uint16_t>> vi;
            for (int i = 0; i < N; i++) {
                double cv = C_ap[(size_t)i * N + j];
                if (cv < 0.5 * INF_C) {
                    float rc = max(0.0f, (float)(cv - u_d[i] - v_d[j]));
                    vi.push_back({rc, (uint16_t)i});
                }
            }
            sort(vi.begin(), vi.end());
            if (vi.size() > 36) vi.resize(36);
            for (auto [rc, i] : vi) top_in[j].push_back({i, rc});
        }
    };

    auto quick_polish = [&](vector<int>& p) -> double {
        double sc = eval_full(p);
        if (sc < 0) return sc;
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
                int u = p[a];
                for (int b = lt[u]; b <= rt[u]; b++) if (b != a) {
                    ll dC = (a < b) ? (I.pin[u] * (PO[b+1]-PO[a+1]) - (PP[b+1]-PP[a+1]) * I.O[u])
                                    : (-I.pin[u] * (PO[a]-PO[b]) + (PP[a]-PP[b]) * I.O[u]);
                    if (C0 + dC > I.B) continue;
                    double dG = 0, dE = 0;
                    if (a > 0) { dG -= I.S[(size_t)p[a-1]*n + u]; dE -= I.R[(size_t)p[a-1]*n + u]; }
                    if (a + 1 < n) { dG -= I.S[(size_t)u*n + p[a+1]]; dE -= I.R[(size_t)u*n + p[a+1]]; }
                    if (a > 0 && a + 1 < n) { dG += I.S[(size_t)p[a-1]*n + p[a+1]]; dE += I.R[(size_t)p[a-1]*n + p[a+1]]; }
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
                    p.erase(p.begin() + a); p.insert(p.begin() + b, u);
                    sc = eval_full(p); imp = true; break;
                }
                if (imp) break;
            }
            if (!imp) break;
        }
        return sc;
    };

    auto t0 = chrono::steady_clock::now();

    double mus[2] = {0.25, 0.70};
    double orps[2] = {0.6, 1.0};
    double lams[3] = {0.8, 1.0, 1.15};
    double best_fwd = -1, best_bwd = -1;

    for (double mu_ap : mus) {
        vector<double> u_d, v_d;
        vector<vector<pair<uint16_t, float>>> top_out, top_in;
        build_duals(mu_ap, u_d, v_d, top_out, top_in);
        double root_dual = 0;
        for (int i = 0; i < N; i++) root_dual -= (u_d[i] + v_d[i]);

        for (int dir = 0; dir < 2; dir++) {
            bool rev = (dir == 1);
            vector<vector<int>> dead_by(n + 2);
            if (!rev) for (int i = 0; i < n; i++) dead_by[rt[i]].push_back(i);
            else for (int i = 0; i < n; i++) dead_by[lt[i]].push_back(i);

            for (double orp_w : orps) for (double lam : lams) {
                int bw = max(150, W / 6);
                struct St {
                    uint64_t pl[8], unp[8];
                    ull hash;
                    int last;
                    ll reg;
                    double G, E, rem_dual;
                };
                struct Cand {
                    int pi, t;
                    double rough_key, dG, dE, nDual;
                    ll nreg;
                    ull nh;
                };
                vector<int> tree_par, tree_t;
                vector<int> layer_tid(1, -1);
                vector<St> cur(1);
                memset(cur[0].pl, 0, sizeof cur[0].pl);
                memset(cur[0].unp, 0, sizeof cur[0].unp);
                for (int i = 0; i < n; i++) cur[0].unp[i >> 6] |= 1ULL << (i & 63);
                cur[0].hash = 0; cur[0].last = n; cur[0].reg = 0;
                cur[0].G = 0; cur[0].E = 0; cur[0].rem_dual = root_dual;

                for (int step = 0; step < n; step++) {
                    int k = rev ? (n - 1 - step) : step;
                    vector<Cand> cands;
                    cands.reserve(cur.size() * 20);
                    for (int pi = 0; pi < (int)cur.size(); pi++) {
                        const St& s = cur[pi];
                        int must = -1; bool bad = false;
                        for (int u : dead_by[k]) if ((s.unp[u >> 6] >> (u & 63)) & 1ULL) {
                            if (must != -1) { bad = true; break; }
                            must = u;
                        }
                        if (bad) continue;
                        int cnt_next = 0;
                        if (step + 1 < n) {
                            int kn = rev ? k - 1 : k + 1;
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
                                if (cnt_next == 2 && (rev ? (lt[t] != k - 1) : (rt[t] != k + 1))) continue;
                                bool pok = true;
                                for (int x = 0; x < W64; x++) {
                                    uint64_t req = rev ? reach[(size_t)t * W64 + x] : rreach[(size_t)t * W64 + x];
                                    if (req & ~s.pl[x]) { pok = false; break; }
                                }
                                if (!pok) continue;

                                ll dr = 0;
                                for (int x = 0; x < W64; x++) {
                                    uint64_t u2 = s.unp[x];
                                    if (x == w) u2 &= ~(1ULL << (t & 63));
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
                                    dg = I.S[(size_t)a * n + b];
                                    de = I.R[(size_t)a * n + b];
                                }
                                // Residual dual change:
                                // In fwd: old was -(u[last] + v[t] + sum_{U} ...), leaving (t) removes -(u[last] + v[t])?
                                // Check! If last==n: first edge is (n -> t), removing u[n] and v[t]; next frontier has row t!
                                // So rem_dual decreases by (-u[last] - v[t]) in fwd, and (-u[t] - v[last]) in rev!
                                double d_loss = rev ? -(u_d[t] + v_d[s.last]) : -(u_d[s.last] + v_d[t]);
                                double nDual = s.rem_dual - d_loss;
                                double rk_sc = (s.G + dg) - c_risk * (s.E + de) - lam * (double)(s.reg + dr) * b_to_S + nDual;
                                cands.push_back({pi, t, rk_sc, dg, de, nDual, s.reg + dr, s.hash ^ zob[t]});
                            }
                        }
                    }
                    if (cands.empty()) break;
                    // Keep best rough_key per (nh, t) then refine top min(3*bw, size) with O(U) orphan penalty!
                    sort(cands.begin(), cands.end(), [](const Cand& A, const Cand& B) {
                        if (A.nh != B.nh) return A.nh < B.nh;
                        if (A.t != B.t) return A.t < B.t;
                        return A.rough_key > B.rough_key;
                    });
                    vector<pair<double, int>> evals;
                    int pre_cap = min((int)cands.size(), 3 * bw);
                    vector<int> uniq;
                    uniq.reserve(cands.size());
                    for (int i = 0; i < (int)cands.size(); i++) {
                        if (i == 0 || cands[i].nh != cands[i-1].nh || cands[i].t != cands[i-1].t) uniq.push_back(i);
                    }
                    if ((int)uniq.size() > pre_cap) {
                        nth_element(uniq.begin(), uniq.begin() + pre_cap, uniq.end(), [&](int a, int b) {
                            return cands[a].rough_key > cands[b].rough_key;
                        });
                        uniq.resize(pre_cap);
                    }
                    evals.reserve(uniq.size());
                    for (int ci : uniq) {
                        const Cand& c = cands[ci];
                        const St& s = cur[c.pi];
                        // Compute orphan penalty over unplaced U' = s.unp \ {c.t}
                        // For each x in U': find best remaining outgoing rc (in U' u {end}) and best incoming rc (in U' u {start})
                        double orp_sum = 0.0;
                        if (orp_w > 0.0 && step + 1 < n) {
                            uint64_t u_next[8];
                            for (int w = 0; w < W64; w++) u_next[w] = s.unp[w];
                            u_next[c.t >> 6] &= ~(1ULL << (c.t & 63));
                            for (int w = 0; w < W64; w++) {
                                uint64_t um = u_next[w];
                                while (um) {
                                    int x = (w << 6) + __builtin_ctzll(um); um &= um - 1;
                                    // Outgoing min rc from x into U' (or dummy n if !rev; into U' or frontier c.t if rev)
                                    float mo = 30.0f;
                                    for (auto [j, rc] : top_out[x]) {
                                        if (j == n) { if (!rev) { mo = rc; break; } else continue; }
                                        if (rev ? (j == c.t || ((u_next[j>>6]>>(j&63))&1)) : ((u_next[j>>6]>>(j&63))&1)) { mo = rc; break; }
                                    }
                                    float mi = 30.0f;
                                    for (auto [i2, rc] : top_in[x]) {
                                        if (i2 == n) { if (rev) { mi = rc; break; } else continue; }
                                        if (!rev ? (i2 == c.t || ((u_next[i2>>6]>>(i2&63))&1)) : ((u_next[i2>>6]>>(i2&63))&1)) { mi = rc; break; }
                                    }
                                    orp_sum += 0.5 * (mo + mi);
                                }
                            }
                        }
                        evals.push_back({c.rough_key - orp_w * orp_sum, ci});
                    }
                    if ((int)evals.size() > bw) {
                        nth_element(evals.begin(), evals.begin() + bw, evals.end(), [](auto& A, auto& B) { return A.first > B.first; });
                        evals.resize(bw);
                    }
                    vector<St> nxt(evals.size());
                    vector<int> nxt_tid(evals.size());
                    for (size_t i = 0; i < evals.size(); i++) {
                        const Cand& c = cands[evals[i].second];
                        const St& s = cur[c.pi];
                        St& d = nxt[i];
                        d = s;
                        d.pl[c.t >> 6] |= 1ULL << (c.t & 63);
                        d.unp[c.t >> 6] &= ~(1ULL << (c.t & 63));
                        d.hash = c.nh; d.last = c.t;
                        d.reg = c.nreg;
                        d.G += c.dG; d.E += c.dE;
                        d.rem_dual = c.nDual;
                        nxt_tid[i] = (int)tree_par.size();
                        tree_par.push_back(layer_tid[c.pi]);
                        tree_t.push_back(c.t);
                    }
                    cur.swap(nxt);
                    layer_tid.swap(nxt_tid);
                }

                vector<pair<double, int>> fins;
                for (int i = 0; i < (int)cur.size(); i++) {
                    double pts = 100.0 * (I.Q + cur[i].G) / I.U * exp(-(double)(C_sm + cur[i].reg) / I.B) * exp(-0.002 * cur[i].E);
                    fins.push_back({pts, i});
                }
                sort(fins.rbegin(), fins.rend());
                for (int fi = 0; fi < min(2, (int)fins.size()); fi++) {
                    int idx0 = fins[fi].second;
                    vector<int> perm(n);
                    int tid = layer_tid[idx0];
                    for (int step = n - 1; step >= 0; step--) {
                        int idx = rev ? (n - 1 - step) : step;
                        perm[idx] = tree_t[tid];
                        tid = tree_par[tid];
                    }
                    double sc = quick_polish(perm);
                    if (!rev) best_fwd = max(best_fwd, sc);
                    else best_bwd = max(best_bwd, sc);
                }
            }
        }
    }
    double best = max(best_fwd, best_bwd);
    double dt = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("RC_BEAM %s (W=%d) | base=%.4f | fwd=%.4f bwd=%.4f best=%.4f (%+.3f%%) | t=%.2fs\n",
           argv[1], W, base_sc, best_fwd, best_bwd, best, (best / base_sc - 1.0) * 100.0, dt);
    return 0;
}
