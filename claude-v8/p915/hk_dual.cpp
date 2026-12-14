#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <numeric>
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

// Tarjan / Chu-Liu / Edmonds with exact parent edge reconstruction for out-degree counts!
struct Edge { int u, v; double w; int orig_u; };

static double min_arborescence(int N, int root, const vector<Edge>& edges, vector<int>& outdeg) {
    // Iterative contraction Edmonds keeping track of original orig_u per chosen edge!
    // Simple O(V*E) per iteration -> for N<=450, E<=25k? Wait if dense N=450, keep top edges OR O(V*E) over 25k edges takes ~5ms!
    // Even faster: Tarjan with union-find / skew heaps OR dense O(N^2) contraction!
    // Dense N^2 matrix contraction takes O(N^2) TOTAL (450^2 = 200k ops = 0.3ms!!). Let's implement clean O(N^2) dense Edmonds with orig_u tracking!
    int curN = N;
    vector<int> alive(N, 1), rep(N);
    iota(rep.begin(), rep.end(), 0);
    // Track original edge index inside matrix
    vector<vector<double>> M(N, vector<double>(N, 1e18));
    vector<vector<int>> Morig(N, vector<int>(N, -1));
    for (const auto& e : edges) {
        if (e.u != e.v && e.w < M[e.u][e.v]) {
            M[e.u][e.v] = e.w;
            Morig[e.u][e.v] = e.orig_u;
        }
    }
    // Wait: during contraction, picking an edge in a contracted supernode replaces the cycle's outgoing-into-cycle edge!
    // Standard clean expansion stack: record cycles and chosen in-edges!
    struct StepRec {
        int cyc_rep;
        vector<int> cyc;
        vector<int> in_u; // u (current id) that entered cyc[i]
        vector<int> orig_in_u;
        vector<int> kick_u; // for external edge into v in cyc: record actual target v inside cyc?
    };
    // Actually much easier: Chu-Liu with explicit active edge list + node mapping OR O(E + V^2) simple recursive/stack expansion!
    // Let's write standard clean stack-based contraction over Edge list with original edge ID `id`!
    int E = (int)edges.size();
    vector<int> eu(E), ev(E);
    vector<double> ew(E);
    for (int i = 0; i < E; i++) { eu[i] = edges[i].u; ev[i] = edges[i].v; ew[i] = edges[i].w; }

    // Recursive or iterative Chu-Liu storing chosen edge IDs and kicked edge IDs:
    double total_w = 0;
    vector<int> chosen_edge_cnt(E, 0);
    // Max contractions <= N; at each level pick min incoming edge per non-root active node!
    struct Level {
        vector<int> nodes; // active nodes at this level
        vector<int> best_e; // best incoming edge id per node
        vector<int> kicked_by_cyc; // Wait: when cycle C contracts to c0, an edge entering v in C adds weight (w - w(in_edge_of_v)).
        // If later edge `e_ext` is chosen into `c0` (actually targeting v in C), we remove `in_edge_of_v` and KEEP `e_ext`!
    };
    // Exact expansion with edge replacement: map every contracted level edge e' back to (real_edge, replaced_cycle_edge)!
    // Standard Fulkerson / Karp trick: each edge in contracted graph is STILL an original edge index `eid`, just with modified weight `ew_cur[eid]` + `replaced_eid[eid]`? No, nested contractions can kick nested edges!
    // Easiest O(E*depth): explicit `ContractedEdge { int u, v, real_e, prev_in_cycle_e; double w; }`!
    // No! When `real_e` is chosen in a level, we need to know WHICH `level_edge` in the parent graph it kicked, wait: `pair<int,int> kick` tree!
    // Even simpler: in O(N^2) dense matrix, we don't even shrink `E` past `N^2` — just represent each contracted node's incoming edges directly, AND record `(added_edge_list)` via an edge binary tree (`add edge e, subtract edge f`)!!
    struct Op { int add_e, sub_e; }; // Op id -> Wait: every contracted edge `eid` either is a leaf `orig_e`, OR represents (+orig_e, -kicked_op_id)!
    // WAIT A SECOND! CHECK THAT!
    // When cycle C is contracted into `rep`, each incoming edge `(u -> v)` (where `v in C`, `u not in C`) had `best_in[v]` inside C!
    // Its new edge id gets weight `w(u->v) - w(best_in[v])` AND creates an edge-algebra node: `op = { parent_op(u->v), kicked = op_of(best_in[v]) }`!
    // When we select a FINAL set of ops in the contracted graph, we JUST recursively toggle (`+1` on `add`, `-1` on `sub`) down the DAG of ops (`only <= N*2` nodes total -> 10 lines of code!!)!
    struct OpNode { int orig_e; int parent_op; int kicked_op; };
    vector<OpNode> ops(E);
    for (int i = 0; i < E; i++) ops[i] = {i, -1, -1};

    vector<int> cur_u = eu, cur_v = ev, cur_op(E);
    iota(cur_op.begin(), cur_op.end(), 0);
    vector<double> cur_w = ew;
    vector<int> active(N, 1);
    vector<int> final_ops;

    int cur_root = root;
    while (true) {
        vector<int> in_e(N, -1);
        vector<double> in_w(N, 1e18);
        for (int i = 0; i < (int)cur_u.size(); i++) {
            int u = cur_u[i], v = cur_v[i];
            if (!active[u] || !active[v] || u == v || v == cur_root) continue;
            if (cur_w[i] < in_w[v]) { in_w[v] = cur_w[i]; in_e[v] = i; }
        }
        // Check connectivity
        for (int v = 0; v < N; v++) if (active[v] && v != cur_root && in_e[v] < 0) return 1e18;

        // Detect cycles in `in_e`
        vector<int> vis(N, -1), id(N, -1);
        int cyc_cnt = 0;
        vector<int> cyc_rep;
        for (int v = 0; v < N; v++) if (active[v] && v != cur_root) total_w += in_w[v];

        for (int v = 0; v < N; v++) if (active[v] && v != cur_root && vis[v] == -1) {
            int x = v;
            while (x != cur_root && vis[x] == -1) { vis[x] = v; x = cur_u[in_e[x]]; }
            if (x != cur_root && vis[x] == v) {
                // Found cycle starting at x!
                int rep_node = x;
                int y = x;
                do { id[y] = rep_node; y = cur_u[in_e[y]]; } while (y != x);
                cyc_cnt++;
            }
        }
        if (cyc_cnt == 0) {
            for (int v = 0; v < N; v++) if (active[v] && v != cur_root) final_ops.push_back(cur_op[in_e[v]]);
            break;
        }
        for (int v = 0; v < N; v++) if (active[v]) {
            if (id[v] == -1) id[v] = v;
            else if (id[v] != v) active[v] = 0;
        }
        // Push cycle edges to final_ops! (Wait: every cycle edge IS included, and any external edge entering `v` in cycle kicks `in_e[v]`!)
        for (int v = 0; v < N; v++) if (id[v] != -1 && in_e[v] >= 0) {
            // Check if v was part of a cycle! If id[cur_u[in_e[v]]] == id[v], then edge is INSIDE a cycle!
            if (id[cur_u[in_e[v]]] == id[v]) final_ops.push_back(cur_op[in_e[v]]);
        }
        vector<int> nu, nv, nop;
        vector<double> nw;
        nu.reserve(cur_u.size()); nv.reserve(cur_u.size()); nop.reserve(cur_u.size()); nw.reserve(cur_u.size());
        for (int i = 0; i < (int)cur_u.size(); i++) {
            int u = id[cur_u[i]], v = id[cur_v[i]];
            if (u == v || !active[u] || !active[v]) continue;
            // Was cur_v[i] in a cycle? Check if cur_v[i] had id != cur_v[i] OR active became 0 OR wait: rep_node ALSO had in_e[rep_node] in a cycle!
            int orig_v = cur_v[i];
            if (in_e[orig_v] >= 0 && id[cur_u[in_e[orig_v]]] == id[orig_v]) {
                // orig_v WAS in a cycle!
                double w_new = cur_w[i] - in_w[orig_v];
                int new_op = (int)ops.size();
                ops.push_back({-1, cur_op[i], cur_op[in_e[orig_v]]});
                nu.push_back(u); nv.push_back(v); nw.push_back(w_new); nop.push_back(new_op);
            } else {
                nu.push_back(u); nv.push_back(v); nw.push_back(cur_w[i]); nop.push_back(cur_op[i]);
            }
        }
        cur_u.swap(nu); cur_v.swap(nv); cur_w.swap(nw); cur_op.swap(nop);
        cur_root = id[cur_root];
    }

    // Reconstruct exact edge counts via +/- tree
    vector<int> mult(ops.size(), 0);
    for (int op : final_ops) mult[op]++;
    for (int id = (int)ops.size() - 1; id >= E; id--) if (mult[id] != 0) {
        mult[ops[id].parent_op] += mult[id];
        mult[ops[id].kicked_op] -= mult[id];
    }
    outdeg.assign(N, 0);
    int sum_deg = 0;
    double exact_sum = 0;
    for (int i = 0; i < E; i++) if (mult[i] > 0) {
        outdeg[edges[i].orig_u] += mult[i];
        exact_sum += edges[i].w * mult[i];
        sum_deg += mult[i];
    }
    if (sum_deg != N - 1) { fprintf(stderr, "ARB ERR sum_deg=%d N=%d\n", sum_deg, N); }
    return exact_sum;
}

int main(int argc, char** argv) {
    if (argc < 3) return 1;
    Inst I = read_inst(argv[1]);
    int n = I.n;
    vector<int> p(n);
    FILE* fo = fopen(argv[2], "r");
    for (int i = 0; i < n; i++) { if (fscanf(fo, "%d", &p[i]) != 1) exit(1); p[i]--; }
    fclose(fo);

    double G0 = 0, E0 = 0; ll T = I.L0, C0 = 0;
    for (int i = 0; i < n; i++) {
        int u = p[i]; C0 += I.pin[u]*T + I.pout[u]*I.O[u]; T += I.O[u];
        if (i + 1 < n) { G0 += I.S[(size_t)u*n + p[i+1]]; E0 += I.R[(size_t)u*n + p[i+1]]; }
    }
    double pts0 = 100.0 * (I.Q + G0) / I.U * exp(-(double)C0 / I.B) * exp(-0.002 * E0);

    int W64 = (n + 63) >> 6;
    vector<vector<int>> adj(n);
    vector<int> indeg(n, 0), topo;
    for (auto [u, v] : I.edges) { adj[u].push_back(v); indeg[v]++; }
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

    // Smith order & regret
    vector<int> sm(n), rk(n); iota(sm.begin(), sm.end(), 0);
    stable_sort(sm.begin(), sm.end(), [&](int a, int b) {
        __int128 x = (__int128)I.O[a]*I.pin[b], y = (__int128)I.O[b]*I.pin[a];
        return x != y ? x < y : a < b;
    });
    for (int i = 0; i < n; i++) rk[sm[i]] = i;
    ll C_sm = 0; { ll T2 = I.L0; for (int u : sm) { C_sm += I.pin[u]*T2 + I.pout[u]*I.O[u]; T2 += I.O[u]; } }

    vector<int> pos(n); for (int i = 0; i < n; i++) pos[p[i]] = i;
    vector<int> ds; for (int i = 0; i < n; i++) ds.push_back(abs(pos[i] - rk[i]));
    sort(ds.begin(), ds.end());
    int p95 = ds[(int)(0.95 * (n - 1))];

    double c_risk = 0.002 * (I.Q + G0);
    double b_to_S = (I.Q + G0) / (double)I.B;
    int START = n, END = n + 1, N = n + 2;

    auto t0 = chrono::steady_clock::now();
    auto solve_hk2 = [&](double mu, int max_dr) -> double {
        vector<Edge> base_edges;
        for (int i = 0; i < n; i++) {
            if (lt[i] == 0) base_edges.push_back({START, i, 0.0, START});
            if (rt[i] == n - 1) base_edges.push_back({i, END, 0.0, i});
            for (int j = 0; j < n; j++) if (i != j && lt[i] + 1 <= rt[j] && !reaches(j, i)) {
                if (max_dr > 0 && abs(rk[i] - rk[j]) > max_dr) continue;
                double w = I.S[(size_t)i * n + j] - c_risk * I.R[(size_t)i * n + j];
                double ch = 0;
                if (mu > 0) {
                    int ia = rk[i], ib = rk[j];
                    if (ib < ia) ch += 0.5 * fabs((double)I.O[i]*I.pin[j] - (double)I.O[j]*I.pin[i]);
                    int lo = min(ia, ib), hi = max(ia, ib);
                    for (int x = lo + 1; x < hi; x++) {
                        int sx = sm[x];
                        ch += 0.25 * min(fabs((double)I.O[sx]*I.pin[i] - (double)I.O[i]*I.pin[sx]),
                                         fabs((double)I.O[sx]*I.pin[j] - (double)I.O[j]*I.pin[sx]));
                    }
                }
                base_edges.push_back({i, j, -(w - mu * ch * b_to_S), i});
            }
        }
        vector<double> pi(N, 0.0);
        vector<Edge> cur_edges = base_edges;
        double best_lb = -1e18;
        for (int it = 0; it < 80; it++) {
            for (size_t i = 0; i < base_edges.size(); i++) cur_edges[i].w = base_edges[i].w + pi[base_edges[i].u];
            vector<int> outdeg;
            double val = min_arborescence(N, START, cur_edges, outdeg);
            if (val > 1e17) break;
            double sum_pi = 0;
            for (int u = 0; u <= n; u++) sum_pi += pi[u];
            double lb = val - sum_pi;
            best_lb = max(best_lb, lb);
            ll sq = 0;
            for (int u = 0; u <= n; u++) { int g = outdeg[u] - 1; sq += (ll)g * g; }
            if (sq == 0) break;
            double step = 30.0 * pow(0.95, it) / max(1.0, sqrt((double)sq));
            for (int u = 0; u <= n; u++) pi[u] += step * (outdeg[u] - 1);
        }
        double g_eff_ub = -best_lb;
        return 100.0 * (I.Q + g_eff_ub) / I.U * exp(-(double)C_sm / I.B);
    };

    double ub_all = solve_hk2(0.0, 0);
    double ub_thm_all = solve_hk2(1.0, 0);
    double ub_thm_p95 = solve_hk2(1.0, p95);
    double dt = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("HK_ARB %s | pts=%.4f | HK_pure=%.4f (%+.2f%%) | HK_Thm10_inf=%.4f (%+.2f%%) | HK_Thm10_p95(%d)=%.4f (%+.2f%%) | t=%.2fs\n",
           argv[1], pts0, ub_all, (ub_all/pts0-1)*100, ub_thm_all, (ub_thm_all/pts0-1)*100, p95, ub_thm_p95, (ub_thm_p95/pts0-1)*100, dt);
    return 0;
}
