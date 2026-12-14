#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <numeric>
#include <cstdint>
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
    if (!f) { fprintf(stderr, "cannot open %s\n", path); exit(1); }
    Inst I;
    if (fscanf(f, "%d %lld %lld", &I.n, &I.L0, &I.B) != 3) exit(1);
    int n = I.n;
    I.Qv.resize(n); I.O.resize(n); I.pin.resize(n); I.pout.resize(n);
    for (int i = 0; i < n; i++) {
        if (fscanf(f, "%lf %lld %lld %lld", &I.Qv[i], &I.O[i], &I.pin[i], &I.pout[i]) != 4) exit(1);
        I.Q += I.Qv[i];
    }
    I.U = I.Q + 100.0 * (n - 1);
    I.S.resize((size_t)n * n);
    I.R.resize((size_t)n * n);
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

// Max-weight N x N Hungarian (minimize negative weights)
static double hungarian_max(int N, const vector<double>& W) {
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
    // u + v <= -W, so min cost = -v[0], max weight = +v[0]? Wait:
    // Actually optimal matching cost = -v[0], and since c = -W, min(-W) = -v[0] => max(W) = v[0]!
    return v[0];
}

int main(int argc, char** argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: %s INST.in ORDER.out\n", argv[0]);
        return 1;
    }
    Inst I = read_inst(argv[1]);
    int n = I.n;
    vector<int> ord(n);
    FILE* fo = fopen(argv[2], "r");
    for (int i = 0; i < n; i++) {
        if (fscanf(fo, "%d", &ord[i]) != 1) exit(1);
        ord[i]--;
    }
    fclose(fo);

    // Transitive closure & window tightening
    vector<vector<int>> adj(n);
    vector<int> indeg(n, 0);
    for (auto [u, v] : I.edges) { adj[u].push_back(v); indeg[v]++; }
    vector<int> topo;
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

    // Smith order
    vector<int> sm(n);
    iota(sm.begin(), sm.end(), 0);
    stable_sort(sm.begin(), sm.end(), [&](int a, int b) {
        __int128 lhs = (__int128)I.O[a] * I.pin[b];
        __int128 rhs = (__int128)I.O[b] * I.pin[a];
        if (lhs != rhs) return lhs < rhs;
        return a < b;
    });
    vector<int> rk(n);
    for (int i = 0; i < n; i++) rk[sm[i]] = i;

    auto eval_cost = [&](const vector<int>& p) -> ll {
        ll T = I.L0, C = 0;
        for (int x : p) {
            C += I.pin[x] * T + I.pout[x] * I.O[x];
            T += I.O[x];
        }
        return C;
    };
    ll C_sm = eval_cost(sm);
    ll C_ord = eval_cost(ord);
    double G = 0, E = 0;
    vector<int> disp(n), weak_cnt(4, 0);
    for (int i = 0; i < n; i++) disp[i] = abs(i - rk[ord[i]]);
    for (int i = 0; i + 1 < n; i++) {
        double s = I.S[(size_t)ord[i] * n + ord[i + 1]];
        double r = I.R[(size_t)ord[i] * n + ord[i + 1]];
        G += s; E += r;
        if (s < 20) weak_cnt[0]++;
        else if (s < 50) weak_cnt[1]++;
        else if (s < 80) weak_cnt[2]++;
        else weak_cnt[3]++;
    }
    double pts = 100.0 * (I.Q + G) / I.U * exp(-(double)C_ord / I.B) * exp(-0.002 * E);
    double log_obj = log(I.Q + G) - (double)C_ord / I.B - 0.002 * E;
    double c_risk = 0.002 * (I.Q + G); // risk price in S-units
    double c_cost = (I.Q + G) / (double)I.B; // 1 B-unit in S-units? Wait:
    // d(log(Q+G) - C/B - 0.002 E) = dG/(Q+G) - dC/B - 0.002 dE
    // Multiply by (Q+G): S-units = dG - ((Q+G)/B)*dC - 0.002*(Q+G)*dE
    vector<int> ds = disp;
    sort(ds.begin(), ds.end());
    double mean_disp = accumulate(ds.begin(), ds.end(), 0.0) / n;
    int p95_disp = ds[(int)(0.95 * (n - 1))];
    int max_disp = ds.back();
    double regret_S = (double)(C_ord - C_sm) * c_cost / I.B; // Wait: c_cost already divided by B! Let's fix:
    double b_to_S = (I.Q + G); // S-units per unit of C/B: since d(F) = (dG - (Q+G)*(dC/B) - 0.002*(Q+G)*dE)/(Q+G)
    regret_S = (double)(C_ord - C_sm) / I.B * b_to_S;

    printf("n=%d m=%d C_sm/B=%.4f C_ord/B=%.4f regret/B=%.4f (%.1f S) G=%.1f (%.2f/link) E=%.2f pts=%.4f\n",
           n, I.m, (double)C_sm / I.B, (double)C_ord / I.B, (double)(C_ord - C_sm) / I.B, regret_S,
           G, G / (n - 1), E, pts);
    printf("  disp mean=%.1f p95=%d max=%d | link S: <20:%d 20-50:%d 50-80:%d >=80:%d | w_real=%.2f/link\n",
           mean_disp, p95_disp, max_disp, weak_cnt[0], weak_cnt[1], weak_cnt[2], weak_cnt[3],
           (G - c_risk * E) / (n - 1));

    // Decoupled & Coupled Upper bounds at tangent G0 = G:
    // For objective F(pi) <= log(Q+G0) - G0/(Q+G0) - C_sm/B + AP*(w') / (Q+G0)
    // Wait: let's work in S-units normalized by (Q+G0):
    // obj = log(Q+G0) - G0/(Q+G0) - C_sm/B + [ sum w'(i,j) ] / (Q+G0)
    // Where w'(i,j) = S_ij - c_risk*R_ij - inv_charge_ij * b_to_S
    // Wait: inv_charge: 0.5*cr(i,j)/B + 0.25*sum_between min(cr(k,i),cr(k,j))/B
    // Let's also check pure AP (band = INF, no charge), band-AP (b = p95_disp, 2*p95_disp, max_disp, INF with charge!)
    auto cr = [&](int a, int b) -> double {
        return abs((double)I.O[a] * I.pin[b] - (double)I.O[b] * I.pin[a]);
    };
    vector<double> chg((size_t)n * n, 0.0);
    for (int a = 0; a < n; a++) {
        for (int b = 0; b < n; b++) {
            if (a == b) continue;
            int ia = rk[a], ib = rk[b];
            double ch = 0.0;
            if (ib < ia) ch += 0.5 * cr(a, b);
            int lo = min(ia, ib), hi = max(ia, ib);
            for (int k = lo + 1; k < hi; k++) {
                int x = sm[k];
                ch += 0.25 * min(cr(x, a), cr(x, b));
            }
            chg[(size_t)a * n + b] = ch / I.B * b_to_S;
        }
    }

    int N = n + 1;
    auto run_ap = [&](int band, bool use_chg, const char* label) {
        const double FORB = -1e11;
        vector<double> W((size_t)N * N, FORB);
        for (int i = 0; i < n; i++) {
            W[(size_t)i * N + n] = 0.0; // i -> dummy
            W[(size_t)n * N + i] = 0.0; // dummy -> i
            for (int j = 0; j < n; j++) {
                if (i == j) continue;
                if (band < n && abs(rk[i] - rk[j]) > band) continue;
                if (lt[i] + 1 > rt[j] || rt[i] + 1 < lt[j]) continue;
                if (reaches(j, i)) continue;
                double val = I.S[(size_t)i * n + j] - c_risk * I.R[(size_t)i * n + j];
                if (use_chg) val -= chg[(size_t)i * n + j];
                W[(size_t)i * N + j] = val;
            }
        }
        W[(size_t)n * N + n] = FORB; // forbid dummy->dummy self-loop
        double ap_val = hungarian_max(N, W);
        double log_ub = log(I.Q + G) - G / (I.Q + G) - (double)C_sm / I.B + ap_val / b_to_S;
        double pts_ub = 100.0 * (I.Q + G) / I.U * exp(log_ub - log(I.Q + G)); // wait exact: exp(F) * 100 / U!
        pts_ub = 100.0 / I.U * exp(log_ub);
        printf("  %-14s AP_S=%.1f (%.2f/link) => pts_UB=%.4f (%+.2f%% vs ord)\n",
               label, ap_val, ap_val / (n - 1), pts_ub, 100.0 * (pts_ub / pts - 1.0));
    };

    run_ap(n, false, "AP_pure");
    run_ap(n, true,  "AP_Thm10_inf");
    run_ap(max(10, max_disp), true, "AP_Thm10_maxd");
    run_ap(max(10, 2 * p95_disp), true, "AP_Thm10_2p95");
    run_ap(max(10, p95_disp), true, "AP_Thm10_p95");
    run_ap(max(5, p95_disp / 2), true, "AP_Thm10_p95/2");
    return 0;
}
