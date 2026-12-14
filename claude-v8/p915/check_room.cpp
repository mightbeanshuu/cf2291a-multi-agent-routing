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
    if (argc < 3) return 1;
    Inst I = read_inst(argv[1]);
    int n = I.n;
    vector<int> ord(n);
    FILE* fo = fopen(argv[2], "r");
    for (int i = 0; i < n; i++) { if (fscanf(fo, "%d", &ord[i]) != 1) exit(1); ord[i]--; }
    fclose(fo);

    vector<ll> PO(n + 1, 0), PP(n + 1, 0);
    auto eval = [&](const vector<int>& p, double* oG = nullptr, double* oE = nullptr, ll* oC = nullptr) {
        ll T = I.L0, C = 0; double G = 0, E = 0;
        for (int i = 0; i < n; i++) {
            int x = p[i];
            if (i < I.l[x] || i > I.r[x]) return -1e9;
            C += I.pin[x] * T + I.pout[x] * I.O[x];
            T += I.O[x];
            if (i + 1 < n) { G += I.S[(size_t)x * n + p[i + 1]]; E += I.R[(size_t)x * n + p[i + 1]]; }
        }
        if (C > I.B) return -1e9;
        if (oG) *oG = G; if (oE) *oE = E; if (oC) *oC = C;
        return 100.0 * (I.Q + G) / I.U * exp(-(double)C / I.B) * exp(-0.002 * E);
    };

    double G0, E0; ll C0;
    double best_pts = eval(ord, &G0, &E0, &C0);
    double QG = I.Q + G0, c_risk = 0.002 * QG;

    // 1) Check how many candidate strong arcs exist (useful for a09/t10)
    int strong_all = 0, strong_compat = 0, used_strong = 0;
    vector<vector<int>> adj(n); vector<int> indeg(n, 0), topo;
    for (auto [u, v] : I.edges) { adj[u].push_back(v); indeg[v]++; }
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
    auto reaches = [&](int u, int v) -> bool { return (reach[(size_t)u * W64 + (v >> 6)] >> (v & 63)) & 1ULL; };
    vector<int> lt = I.l, rt = I.r;
    for (int u : topo) for (int v : adj[u]) lt[v] = max(lt[v], lt[u] + 1);
    for (int idx = (int)topo.size() - 1; idx >= 0; idx--) { int u = topo[idx]; for (int v : adj[u]) rt[u] = min(rt[u], rt[v] - 1); }

    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j && I.S[(size_t)i * n + j] >= 80.0) {
        strong_all++;
        if (!reaches(j, i) && lt[i] + 1 <= rt[j] && rt[i] + 1 >= lt[j]) strong_compat++;
    }
    for (int k = 0; k + 1 < n; k++) if (I.S[(size_t)ord[k] * n + ord[k + 1]] >= 80.0) used_strong++;
    printf("start=%.4f strong_all=%d strong_compat=%d used_strong=%d\n", best_pts, strong_all, strong_compat, used_strong);

    // 2) For unconstrained (m==0 && no windows): test 4-opt double bridge via top-K candidate lists!
    if (I.m == 0) {
        PO[0] = 0; PP[0] = 0;
        for (int i = 0; i < n; i++) { PO[i + 1] = PO[i] + I.O[ord[i]]; PP[i + 1] = PP[i] + I.pin[ord[i]]; }
        // Build top-16 candidate lists by w = S - c_risk*R
        const int K = 16;
        vector<vector<int>> succ_c(n, vector<int>(K)), pred_c(n, vector<int>(K));
        for (int u = 0; u < n; u++) {
            vector<pair<double, int>> vs, vp;
            for (int v = 0; v < n; v++) if (v != u) {
                vs.push_back({-(I.S[(size_t)u * n + v] - c_risk * I.R[(size_t)u * n + v]), v});
                vp.push_back({-(I.S[(size_t)v * n + u] - c_risk * I.R[(size_t)v * n + u]), v});
            }
            partial_sort(vs.begin(), vs.begin() + K, vs.end());
            partial_sort(vp.begin(), vp.begin() + K, vp.end());
            for (int j = 0; j < K; j++) { succ_c[u][j] = vs[j].second; pred_c[u][j] = vp[j].second; }
        }
        vector<int> pos(n);
        for (int i = 0; i < n; i++) pos[ord[i]] = i;
        // 4-opt double bridge: cut 4 edges a < b < c < d: [0..a] [a+1..b] [b+1..c] [c+1..d] [d+1..n-1]
        // Reorder as [0..a] [c+1..d] [b+1..c] [a+1..b] [d+1..n-1]!
        // New edges: ord[a]->ord[c+1], ord[d]->ord[b+1], ord[c]->ord[a+1], ord[b]->ord[d+1]!
        // Enumerate over: ord[a] -> cand ord[c+1] (K), ord[d] -> cand ord[b+1] (K), ord[c] -> cand ord[a+1] (K)!
        //Wait: fix a, pick c+1 from succ_c[ord[a]], c = (c+1)-1! Pick a+1 = a+1, pick c -> checks!
        // EVEN CLEANER: for EVERY cut pair (a, b) with a < b <= a + 80 (or candidate link ord[b]->ord[d+1]):
        // Wait: if we force ord[a]->ord[c+1], ord[c]->ord[a+1], ord[b]->ord[d+1], ALL 3 FIRST EDGES COME FROM succ_c[ord[a]], pred_c[ord[a+1]], succ_c[ord[b]]!!
        // So fixing a (n), picking c+1 from succ_c[ord[a]] (K), gives c! If ord[c]->ord[a+1] is ALSO good (no loop! O(n*K) pairs (a,c) where BOTH edges good OR check all c via succ_c[ord[a]]), wait: just pick a, pick c+1 in succ_c[ord[a]] (16) AND pick b in (a+1 .. c-1) (avg 30) AND d+1 in succ_c[ord[b]] (16)! Total = 275 * 16 * 30 * 16 = 2.1M checks (< 0.1s)!!
        ll checked = 0, impr = 0;
        auto wfn = [&](int u, int v) { return I.S[(size_t)u * n + v] - c_risk * I.R[(size_t)u * n + v]; };
        for (int a = 0; a + 4 < n; a++) {
            int ua = ord[a], va1 = ord[a + 1];
            double w_rem_a = wfn(ua, va1);
            for (int ks = 0; ks < K; ks++) {
                int c1 = pos[succ_c[ua][ks]];
                if (c1 <= a + 2 || c1 >= n) continue;
                int c = c1 - 1;
                int uc = ord[c];
                double d_ac = wfn(ua, ord[c1]) + wfn(uc, va1) - w_rem_a - wfn(uc, ord[c1]);
                if (d_ac < -80.0) continue; // pruning tiny threshold
                for (int b = a + 1; b < c; b++) {
                    if (c - b > 80 && b - a > 80) continue;
                    int ub = ord[b], vb1 = ord[b + 1];
                    double w_rem_b = wfn(ub, vb1);
                    for (int kb = 0; kb < K; kb++) {
                        int d1 = pos[succ_c[ub][kb]];
                        if (d1 <= c1 || d1 >= n) continue;
                        int d = d1 - 1;
                        if (d - c > 80) continue;
                        int ud = ord[d];
                        checked++;
                        double dw = d_ac + wfn(ub, ord[d1]) + wfn(ud, vb1) - w_rem_b - wfn(ud, ord[d1]);
                        if (dw < -30.0) continue;
                        // Segment aggregates: X=[a+1..b], M=[b+1..c], Y=[c+1..d] -> Y M X!
                        ll OX = PO[b + 1] - PO[a + 1], PX = PP[b + 1] - PP[a + 1];
                        ll OM = PO[c + 1] - PO[b + 1], PM = PP[c + 1] - PP[b + 1];
                        ll OY = PO[d + 1] - PO[c + 1], PY = PP[d + 1] - PP[c + 1];
                        ll dC = OM * (PX - PY) - PM * (OX - OY) + OY * PX - OX * PY;
                        double dG = (I.S[(size_t)ua * n + ord[c1]] + I.S[(size_t)ud * n + vb1] + I.S[(size_t)uc * n + va1] + I.S[(size_t)ub * n + ord[d1]])
                                  - (I.S[(size_t)ua * n + va1] + I.S[(size_t)ub * n + vb1] + I.S[(size_t)uc * n + ord[c1]] + I.S[(size_t)ud * n + ord[d1]]);
                        double dE = (I.R[(size_t)ua * n + ord[c1]] + I.R[(size_t)ud * n + vb1] + I.R[(size_t)uc * n + va1] + I.R[(size_t)ub * n + ord[d1]])
                                  - (I.R[(size_t)ua * n + va1] + I.R[(size_t)ub * n + vb1] + I.R[(size_t)uc * n + ord[c1]] + I.R[(size_t)ud * n + ord[d1]]);
                        if (C0 + dC > I.B) continue;
                        double dF = log((I.Q + G0 + dG) / (I.Q + G0)) - (double)dC / I.B - 0.002 * dE;
                        if (dF > 1e-10) {
                            // Verify windows!
                            bool wok = true;
                            for (int i = c + 1; i <= d; i++) { int np = a + 1 + (i - (c + 1)); if (np < I.l[ord[i]] || np > I.r[ord[i]]) { wok = false; break; } }
                            if (wok) for (int i = b + 1; i <= c; i++) { int np = a + 1 + (d - c) + (i - (b + 1)); if (np < I.l[ord[i]] || np > I.r[ord[i]]) { wok = false; break; } }
                            if (wok) for (int i = a + 1; i <= b; i++) { int np = a + 1 + (d - b) + (i - (a + 1)); if (np < I.l[ord[i]] || np > I.r[ord[i]]) { wok = false; break; } }
                            if (wok) {
                                impr++;
                                vector<int> cand; cand.reserve(n);
                                for (int i = 0; i <= a; i++) cand.push_back(ord[i]);
                                for (int i = c + 1; i <= d; i++) cand.push_back(ord[i]);
                                for (int i = b + 1; i <= c; i++) cand.push_back(ord[i]);
                                for (int i = a + 1; i <= b; i++) cand.push_back(ord[i]);
                                for (int i = d + 1; i < n; i++) cand.push_back(ord[i]);
                                double np = eval(cand);
                                if (np > best_pts) best_pts = np;
                            }
                        }
                    }
                }
            }
        }
        printf("4opt_db: checked=%lld impr=%lld best=%.4f\n", checked, impr, best_pts);
    }
    return 0;
}
