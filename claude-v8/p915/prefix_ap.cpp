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
    if (argc < 3) { fprintf(stderr, "usage: %s INST.in OUT.out [W=300] [mu=1.0] [lam=1.0] [g0_frac=0.9]\n", argv[0]); return 1; }
    Inst I = read_inst(argv[1]);
    int n = I.n;
    int W = argc > 3 ? atoi(argv[3]) : 300;
    double mu = argc > 4 ? atof(argv[4]) : 1.0;       // weight on Thm-10 inversion charge inside residual AP
    double lam_cost = argc > 5 ? atof(argv[5]) : 1.0; // weight on prefix regret vs AP links
    double g0_frac = argc > 6 ? atof(argv[6]) : 0.90;
    double cscale = argc > 7 ? atof(argv[7]) : 1.0;   // remaining inversion scale factor (<=1)

    double G0 = g0_frac * 100.0 * (n - 1);
    double QG = I.Q + G0;
    double c_risk = 0.002 * QG;
    double b_to_S = QG / (double)I.B;

    // Topological order & closure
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

    vector<int> lt = I.l, rt = I.r;
    for (int u : topo) for (int v : adj[u]) lt[v] = max(lt[v], lt[u] + 1);
    for (int idx = (int)topo.size() - 1; idx >= 0; idx--) {
        int u = topo[idx];
        for (int v : adj[u]) rt[u] = min(rt[u], rt[v] - 1);
    }
    vector<vector<int>> dead_by(n + 1);
    for (int i = 0; i < n; i++) dead_by[min(n, rt[i] + 1)].push_back(i);

    // Smith order & pairwise cr
    vector<int> sm(n), rk(n);
    iota(sm.begin(), sm.end(), 0);
    stable_sort(sm.begin(), sm.end(), [&](int a, int b) {
        __int128 lhs = (__int128)I.O[a] * I.pin[b];
        __int128 rhs = (__int128)I.O[b] * I.pin[a];
        if (lhs != rhs) return lhs < rhs;
        return a < b;
    });
    for (int i = 0; i < n; i++) rk[sm[i]] = i;

    auto cr = [&](int a, int b) -> double {
        return fabs((double)I.O[a] * I.pin[b] - (double)I.O[b] * I.pin[a]);
    };

    // Edge weight & AP minimization cost matrix C_min (size (n+1)x(n+1), indices 0..n, n=dummy)
    const double INF_C = 1e9;
    vector<double> edge_w((size_t)n * n, 0.0);
    vector<double> C_ap((size_t)(n + 1) * (n + 1), INF_C);
    for (int i = 0; i < n; i++) {
        C_ap[(size_t)i * (n + 1) + n] = 0.0;
        C_ap[(size_t)n * (n + 1) + i] = 0.0;
        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            double w = I.S[(size_t)i * n + j] - c_risk * I.R[(size_t)i * n + j];
            edge_w[(size_t)i * n + j] = w;
            if (lt[i] + 1 > rt[j] || rt[i] + 1 < lt[j] || reaches(j, i)) continue;
            int ia = rk[i], ib = rk[j];
            double ch = (ib < ia) ? 0.5 * cr(i, j) : 0.0;
            int lo = min(ia, ib), hi = max(ia, ib);
            for (int x = lo + 1; x < hi; x++) ch += 0.25 * min(cr(sm[x], i), cr(sm[x], j));
            C_ap[(size_t)i * (n + 1) + j] = -(w - mu * ch * b_to_S);
        }
    }
    // Wait: C_ap[n][n] must be INF_C or 0? If n=dummy can match n, wait: rows at layer >= 0 are U U {last} (size m+1), cols are U U {n} (size m+1).
    // At root (before layer 0): rows = U U {n}, cols = U U {n}, so dummy -> n? Wait: dummy row n can have 0 to n? No, start->first and last->end: so dummy->dummy forbidden, dummy->j=0, i->dummy=0!
    C_ap[(size_t)n * (n + 1) + n] = INF_C;

    // Zobrist for dedupe
    vector<ull> zob(n);
    for (int i = 0; i < n; i++) {
        ull x = 0x9e3779b97f4a7c15ULL * (ull)(i + 131);
        x ^= x >> 30; x *= 0xbf58476d1ce4e5b9ULL; x ^= x >> 27; x *= 0x94d049bb133111ebULL; x ^= x >> 31;
        zob[i] = x;
    }

    struct APState {
        vector<double> u, v;
        vector<int> rM, cM;
        double ap_cost; // min cost (= -max reward)
    };

    // Full initial AP on rows {0..n} (where row n is START dummy), cols {0..n} (col n is END dummy)
    auto solve_full_ap = [&]() -> APState {
        int N = n + 1;
        APState st;
        st.u.assign(N, 0.0);
        st.v.assign(N, 0.0);
        st.rM.assign(N, -1);
        st.cM.assign(N, -1);
        vector<int> p(N + 1, 0), way(N + 1, 0);
        vector<double> minv(N + 1);
        vector<char> used(N + 1);
        vector<double> uu(N + 1, 0), vv(N + 1, 0);
        for (int i = 1; i <= N; i++) {
            p[0] = i; int j0 = 0;
            fill(minv.begin(), minv.end(), 1e15);
            fill(used.begin(), used.end(), 0);
            do {
                used[j0] = 1; int i0 = p[j0], j1 = 0; double delta = 1e15;
                for (int j = 1; j <= N; j++) if (!used[j]) {
                    double cur = C_ap[(size_t)(i0 - 1) * N + (j - 1)] - uu[i0] - vv[j];
                    if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                    if (minv[j] < delta) { delta = minv[j]; j1 = j; }
                }
                for (int j = 0; j <= N; j++) {
                    if (used[j]) { uu[p[j]] += delta; vv[j] -= delta; }
                    else minv[j] -= delta;
                }
                j0 = j1;
            } while (p[j0] != 0);
            do { int j1 = way[j0]; p[j0] = p[j1]; j0 = j1; } while (j0);
        }
        for (int j = 1; j <= N; j++) {
            if (p[j] > 0) { st.rM[p[j] - 1] = j - 1; st.cM[j - 1] = p[j] - 1; }
        }
        for (int i = 0; i < N; i++) { st.u[i] = uu[i + 1]; st.v[i] = vv[i + 1]; }
        st.ap_cost = -vv[0];
        return st;
    };

    // Run 1 shortest augmenting path on active rows (active_row_mask) & active cols (active_col_mask), repairing row r_start -> unmatched active col
    auto augment_one = [&](APState& st, int r_start, int k_cur, const uint64_t* unp, int cur_last) -> bool {
        // Active cols = all t in unp plus col n!
        // Note: active rows = {cur_last} U unp.
        // We compute exact row cost for active row i to active col j:
        // If i == cur_last (position k_cur - 1 -> next position is k_cur), disallow col j != n if k_cur < lt[j] || k_cur > rt[j]?
        // Actually lt[j] <= k_cur <= rt[j] is already enforced by candidate validity, wait: next agent after cur_last could be ANY j in unp that is at SOME pos, Wait: only the NEXT agent is at k_cur, others are > k_cur!
        // Yes! So row cur_last CAN ONLY connect to col j whose position can be k_cur, i.e., lt[j] <= k_cur <= rt[j]!
        int N = n + 1;
        static double dist[505];
        static int parent_col[505];
        static char vis[505];
        // Active list
        int cols[505], nc = 0;
        for (int w = 0; w < W64; w++) {
            uint64_t m = unp[w];
            while (m) { int c = (w << 6) + __builtin_ctzll(m); m &= m - 1; cols[nc++] = c; }
        }
        cols[nc++] = n;

        for (int idx = 0; idx < nc; idx++) { dist[cols[idx]] = 1e15; vis[cols[idx]] = 0; parent_col[cols[idx]] = -1; }
        int sink = -1;
        // Dijkstra with potential u, v starting from row r_start (col dummy slot = -1)
        // Standard JV: maintain min reduced cost to each column c in cols[]
        int cur_r = r_start;
        double cur_d = 0.0;
        vector<int> vis_rows;
        vector<int> vis_cols;
        double min_row_delta[505];
        int prev_c_of_row[505];
        char r_used = 0; (void)r_used;

        // O(m^2) Dijkstra from r_start over active cols
        // Note: row u = u_old + max(0, sink_dist - row_dist), col v = v_old - max(0, sink_dist - dist[c])
        // In classic Hungarian, let's track dist[c] and track rows visited when expanding col c -> r = st.cM[c].
        // Keep d_col[c] = min_{(r', c)} (d_row[r'] + C(r', c) - u[r'] - v[c])
        // Initialize from r_start: d_row[r_start] = 0!
        vis_rows.push_back(r_start);
        for (int idx = 0; idx < nc; idx++) {
            int c = cols[idx];
            double cost = C_ap[(size_t)r_start * N + c];
            if (r_start == cur_last && c < n && (k_cur < lt[c] || k_cur > rt[c])) cost = INF_C;
            double rc = cost - st.u[r_start] - st.v[c];
            dist[c] = rc;
            parent_col[c] = -1; // from r_start
        }
        double d_sink = 0.0;
        while (true) {
            int best_c = -1;
            double best_v = 1e15;
            for (int idx = 0; idx < nc; idx++) {
                int c = cols[idx];
                if (!vis[c] && dist[c] < best_v) { best_v = dist[c]; best_c = c; }
            }
            if (best_c < 0 || best_v > 0.5 * INF_C) return false;
            vis[best_c] = 1;
            vis_cols.push_back(best_c);
            if (st.cM[best_c] < 0) { sink = best_c; d_sink = best_v; break; }
            int nxt_r = st.cM[best_c];
            vis_rows.push_back(nxt_r);
            for (int idx = 0; idx < nc; idx++) {
                int c = cols[idx];
                if (vis[c]) continue;
                double cost = C_ap[(size_t)nxt_r * N + c];
                if (nxt_r == cur_last && c < n && (k_cur < lt[c] || k_cur > rt[c])) cost = INF_C;
                double rc = best_v + (cost - st.u[nxt_r] - st.v[c]);
                if (rc < dist[c]) { dist[c] = rc; parent_col[c] = best_c; }
            }
        }
        // Update duals:
        // For every visited row r: if r == r_start, d_r = 0; else r = cM[c] with vis[c]=1 and d_r = dist[c].
        st.u[r_start] += d_sink;
        for (int idx = 1; idx < (int)vis_rows.size(); idx++) {
            int r = vis_rows[idx];
            int mc = st.rM[r];
            st.u[r] += d_sink - dist[mc];
        }
        for (int c : vis_cols) {
            if (c != sink) st.v[c] -= d_sink - dist[c]; // wait: when c == sink, d_sink - dist[sink] == 0 anyway!
        }
        // Augment path back from sink
        int c = sink;
        while (c != -1) {
            int pc = parent_col[c];
            int r = (pc == -1) ? r_start : st.cM[pc];
            st.rM[r] = c;
            st.cM[c] = r;
            c = pc;
        }
        st.ap_cost += d_sink;
        return true;
    };

    struct Node {
        int parent;
        int t;
        int last;
        uint64_t pl[8];
        uint64_t unp[8];
        ull hash;
        double G_pre, E_pre;
        double ap_reward; // = -st.ap_cost
        ll cost;
        ll reg;
        APState ap;
    };

    auto t0 = chrono::steady_clock::now();
    APState root_ap = solve_full_ap();

    // Wait: at root (before pos 0):
    // rows = {dummy n} U {0..n-1}, cols = {0..n-1} U {dummy n}.
    // Wait: C_ap[i][j] scale checks:
    double root_maxw = -root_ap.ap_cost;

    struct Cand {
        int par_idx;
        int t;
        double ub;
        double g_next, e_next;
        ll c_next, reg_next;
        ull h_next;
        double exact_score;
    };

    // Parent tree storage for backtracking solution
    vector<int> tree_par, tree_t;
    vector<int> layer_tree_idx;

    vector<Node> cur;
    {
        Node r0;
        r0.parent = -1; r0.t = -1; r0.last = n;
        memset(r0.pl, 0, sizeof r0.pl);
        memset(r0.unp, 0, sizeof r0.unp);
        for (int i = 0; i < n; i++) r0.unp[i >> 6] |= 1ULL << (i & 63);
        r0.hash = 0; r0.G_pre = 0; r0.E_pre = 0; r0.cost = 0; r0.reg = 0;
        r0.ap = std::move(root_ap);
        r0.ap_reward = -r0.ap.ap_cost;
        cur.push_back(std::move(r0));
        layer_tree_idx.push_back(-1);
    }

    vector<int> suff_pin_base(n, 0); // unused, use Smith prefix arrays directly!
    // Precompute Smith-sorted O and pin sums for regret lookup or direct loop over 8 uint64 words
    // Note: in prefix beam, placing t at pos k increments regret by:
    // For every u in unp with rk[u] < rk[t]: (O[t]*pin[u] - O[u]*pin[t])!
    // Even cleaner: compute exact prefix cost C_pre(P) + sum_{u in unp} pin[u]*(L0 + O_pre) + regret delta?
    // Check Theorem 2(c): Cost(P + Smith(U)) - C_sm = reg(P), and reg(P U {t}) - reg(P) = sum_{u in U\{t}, rk[u]<rk[t]} cr(t, u).
    // AND wait: we also compute exact C_pre directly for feasibility check C_pre <= B and true final score!
    vector<int> base_O_sum_rem(1, 0);
    ll totO = accumulate(I.O.begin(), I.O.end(), 0LL);

    ll aug_calls = 0;
    for (int k = 0; k < n; k++) {
        vector<Cand> cands;
        cands.reserve(cur.size() * 32);

        // Identify all nodes that MUST be placed at depth <= k or already dead if unplaced:
        // A node u still in unp CANNOT be left unplaced past rt[u], so if rt[u] == k it MUST be placed NOW!
        // Any state with >=2 unplaced nodes having rt[u] <= k is dead, or >=1 with rt[u] < k!
        for (int pi = 0; pi < (int)cur.size(); pi++) {
            const Node& s = cur[pi];
            int forced = -1;
            bool dead = false;
            // Check forced due to rt[u] == k
            for (int u : dead_by[k + 1]) { // dead_by[k+1] = nodes with rt[u] == k!
                if ((s.unp[u >> 6] >> (u & 63)) & 1ULL) {
                    if (forced != -1) { dead = true; break; }
                    forced = u;
                }
            }
            if (dead) continue;

            // Prefix cost so far: C_pre = s.cost; need remaining unplaced nodes at >= k+1 feasible wrt lt[t] <= k <= rt[t] & preds!
            ll O_so_far = I.L0;
            for (int w = 0; w < W64; w++) {
                uint64_t m = s.pl[w];
                while (m) { int q = (w << 6) + __builtin_ctzll(m); m &= m - 1; O_so_far += I.O[q]; }
            }

            // Iterate feasible unplaced t
            int lo_w = 0, hi_w = W64;
            for (int w = lo_w; w < hi_w; w++) {
                uint64_t m = s.unp[w];
                while (m) {
                    int t = (w << 6) + __builtin_ctzll(m);
                    m &= m - 1;
                    if (forced != -1 && t != forced) continue;
                    if (k < lt[t] || k > rt[t]) continue;
                    // Check all predecessors of t are placed: (rreach[t] & ~pl) == 0
                    bool pok = true;
                    for (int x = 0; x < W64; x++) {
                        if (rreach[(size_t)t * W64 + x] & ~s.pl[x]) { pok = false; break; }
                    }
                    if (!pok) continue;

                    ll c_add = I.pin[t] * O_so_far + I.pout[t] * I.O[t];
                    if (s.cost + c_add > I.B) continue;

                    // Regret increment: sum_{u in U\{t}, rk[u] < rk[t]} (O[t]*pin[u] - O[u]*pin[t])
                    ll r_add = 0;
                    for (int x = 0; x < W64; x++) {
                        uint64_t um = s.unp[x];
                        while (um) {
                            int u = (x << 6) + __builtin_ctzll(um); um &= um - 1;
                            if (rk[u] < rk[t]) r_add += (ll)I.O[t] * I.pin[u] - (ll)I.O[u] * I.pin[t];
                        }
                    }

                    double w_edge = (s.last < n) ? edge_w[(size_t)s.last * n + t] : 0.0;
                    // AP dual upper bound for residual AP reward:
                    // Parent AP reward = -s.ap.ap_cost; removing row s.last and col t
                    // increases min_cost by >= -(u[last] + v[t]) => reduces max_reward by >= +(u[last] + v[t])?
                    // Wait: min C_new >= min C_old - C_old(last, matched) ... wait exact:
                    // Duals restricted to (R\{last}, C\{t}) remain feasible! Their dual sum is:
                    // DualSum(child) = DualSum(parent) - u[last] - v[t]
                    // = (-s.ap.ap_cost ... wait: ap_cost = sum(u_i + v_j)! So child min_cost >= ap_cost - u[last] - v[t]!)
                    // Therefore child MAX_REWARD = -child min_cost <= -(ap_cost - u[last] - v[t]) = (-ap_cost) + u[last] + v[t]!!
                    double ub_ap = -s.ap.ap_cost + s.ap.u[s.last] + s.ap.v[t];
                    double g_nxt = s.G_pre + ((s.last < n) ? I.S[(size_t)s.last * n + t] : 0.0);
                    double e_nxt = s.E_pre + ((s.last < n) ? I.R[(size_t)s.last * n + t] : 0.0);
                    double pref_s = g_nxt - c_risk * e_nxt - lam_cost * (double)(s.reg + r_add) * b_to_S;
                    double ub = pref_s + ub_ap * cscale;

                    cands.push_back({pi, t, ub, g_nxt, e_nxt, s.cost + c_add, s.reg + r_add, s.hash ^ zob[t], -1e18});
                }
            }
        }

        if (cands.empty()) { fprintf(stderr, "EMPTY BEAM at depth %d\n", k); break; }

        // Dedupe (hash, t) keeping max UB first (approximate, or compute exact before dedupe for top)
        sort(cands.begin(), cands.end(), [](const Cand& a, const Cand& b) { return a.ub > b.ub; });

        vector<Node> nxt;
        nxt.reserve(W);
        vector<int> nxt_tree;
        nxt_tree.reserve(W);
        // Hash set of (hash, last) already kept in nxt
        unordered_map<ull, int> seen;
        seen.reserve(W * 2);

        double kth_exact = -1e18;
        // Maintain min-heap or sorted exact scores of accepted survivors? Wait:
        // Because we process candidates in DECREASING order of UB, if `c.ub <= kth_exact` and `nxt.size() == W`, WE CAN STOP IMMEDIATELY!!
        // Maintain min-heap of `(exact_score, nxt_idx)` of size W? Wait: we only materialize Node for kept survivors, OR when nxt reaches W we drop the worst in nxt!
        // Simple & exact: store active survivors in nxt with a vector of scores, when nxt.size() == W find kth best, replace worst if new > kth! Even faster: priority queue!
        struct Kept { double sc; int idx; bool operator>(const Kept& o) const { return sc > o.sc; } };
        vector<Kept> kept_heap; // min-heap by sc (top is worst of the W kept!)
        vector<double> slot_sc(W, -1e18);
        int active_kept = 0;
        auto heap_push = [&](Kept kp) {
            kept_heap.push_back(kp);
            push_heap(kept_heap.begin(), kept_heap.end(), greater<Kept>());
        };
        auto heap_pop = [&]() {
            pop_heap(kept_heap.begin(), kept_heap.end(), greater<Kept>());
            kept_heap.pop_back();
        };
        auto heap_top_clean = [&]() -> Kept {
            while (!kept_heap.empty() && kept_heap.front().sc < slot_sc[kept_heap.front().idx] - 1e-12) {
                int i = kept_heap.front().idx;
                heap_pop();
                heap_push({slot_sc[i], i});
            }
            return kept_heap.front();
        };

        for (size_t ci = 0; ci < cands.size(); ci++) {
            const Cand& c = cands[ci];
            if (active_kept >= W && c.ub <= heap_top_clean().sc + 1e-9) break;

            ull dh = c.h_next ^ ((ull)c.t * 0x9e3779b97f4a7c15ULL);
            auto it_seen = seen.find(dh);
            if (it_seen != seen.end()) {
                int sl = it_seen->second;
                if (!(nxt[sl].hash == c.h_next && nxt[sl].last == c.t)) it_seen = seen.end();
                else if (c.ub <= slot_sc[sl] + 1e-9) continue;
            }
            const Node& par = cur[c.par_idx];
            APState ap_child = par.ap;

            int r_del = par.last;
            int c_del = c.t;
            int c_freed = ap_child.rM[r_del];
            int r_freed = ap_child.cM[c_del];
            ap_child.ap_cost -= (ap_child.u[r_del] + ap_child.v[c_del]);
            ap_child.rM[r_del] = -1;
            ap_child.cM[c_del] = -1;

            uint64_t next_unp[8];
            for (int w = 0; w < W64; w++) next_unp[w] = par.unp[w];
            next_unp[c.t >> 6] &= ~(1ULL << (c.t & 63));

            bool ok_ap = true;
            if (k + 1 < n) {
                if (r_freed != r_del) {
                    if (r_freed >= 0) ap_child.rM[r_freed] = -1;
                    if (c_freed >= 0) ap_child.cM[c_freed] = -1;
                    aug_calls++;
                    if (r_freed >= 0 && !augment_one(ap_child, r_freed, k + 1, next_unp, c.t)) ok_ap = false;
                }
                if (ok_ap) {
                    int t_mate = ap_child.rM[c.t];
                    if (t_mate >= 0 && t_mate < n && (k + 1 < lt[t_mate] || k + 1 > rt[t_mate])) {
                        ap_child.rM[c.t] = -1;
                        ap_child.cM[t_mate] = -1;
                        aug_calls++;
                        if (!augment_one(ap_child, c.t, k + 1, next_unp, c.t)) ok_ap = false;
                    }
                }
            }
            if (!ok_ap) continue;

            double exact_sc = c.g_next - c_risk * c.e_next - lam_cost * (double)c.reg_next * b_to_S + (-ap_child.ap_cost) * cscale;

            if (it_seen != seen.end()) {
                int slot = it_seen->second;
                if (exact_sc <= slot_sc[slot] + 1e-12) continue;
                nxt[slot].parent = c.par_idx; nxt[slot].t = c.t; nxt[slot].last = c.t;
                memcpy(nxt[slot].pl, par.pl, sizeof par.pl); nxt[slot].pl[c.t >> 6] |= 1ULL << (c.t & 63);
                memcpy(nxt[slot].unp, next_unp, sizeof next_unp);
                nxt[slot].G_pre = c.g_next; nxt[slot].E_pre = c.e_next; nxt[slot].cost = c.c_next; nxt[slot].reg = c.reg_next;
                nxt[slot].ap = std::move(ap_child); nxt[slot].ap_reward = -nxt[slot].ap.ap_cost;
                nxt_tree[slot] = (int)tree_par.size();
                tree_par.push_back(layer_tree_idx[c.par_idx]); tree_t.push_back(c.t);
                slot_sc[slot] = exact_sc;
                heap_push({exact_sc, slot});
                continue;
            }

            if (active_kept >= W && exact_sc <= heap_top_clean().sc) continue;

            int slot;
            if ((int)nxt.size() < W) {
                slot = (int)nxt.size();
                nxt.emplace_back();
                nxt_tree.push_back(-1);
                active_kept++;
            } else {
                Kept worst = heap_top_clean();
                heap_pop();
                slot = worst.idx;
                ull old_dh = nxt[slot].hash ^ ((ull)nxt[slot].t * 0x9e3779b97f4a7c15ULL);
                seen.erase(old_dh);
            }
            Node& dst = nxt[slot];
            dst.parent = c.par_idx; dst.t = c.t; dst.last = c.t;
            memcpy(dst.pl, par.pl, sizeof par.pl); dst.pl[c.t >> 6] |= 1ULL << (c.t & 63);
            memcpy(dst.unp, next_unp, sizeof next_unp);
            dst.hash = c.h_next;
            dst.G_pre = c.g_next; dst.E_pre = c.e_next; dst.cost = c.c_next; dst.reg = c.reg_next;
            dst.ap = std::move(ap_child);
            dst.ap_reward = -dst.ap.ap_cost;

            int tid = (int)tree_par.size();
            tree_par.push_back(layer_tree_idx[c.par_idx]);
            tree_t.push_back(c.t);
            nxt_tree[slot] = tid;
            seen[dh] = slot;
            slot_sc[slot] = exact_sc;
            heap_push({exact_sc, slot});
        }

        cur = std::move(nxt);
        layer_tree_idx = std::move(nxt_tree);
    }

    // Extract best exact score across surviving final states
    double best_pts = -1; int best_idx = -1;
    for (int i = 0; i < (int)cur.size(); i++) {
        double pts = 100.0 * (I.Q + cur[i].G_pre) / I.U * exp(-(double)cur[i].cost / I.B) * exp(-0.002 * cur[i].E_pre);
        if (pts > best_pts) { best_pts = pts; best_idx = i; }
    }
    double dt = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    if (best_idx >= 0) {
        vector<int> ord(n);
        int tid = layer_tree_idx[best_idx];
        for (int k = n - 1; k >= 0; k--) {
            ord[k] = tree_t[tid];
            tid = tree_par[tid];
        }
        FILE* fout = fopen(argv[2], "w");
        for (int i = 0; i < n; i++) fprintf(fout, "%d%c", ord[i] + 1, i + 1 == n ? '\n' : ' ');
        fclose(fout);
    }
    printf("W=%d mu=%.2f lam=%.2f cscale=%.2f pts=%.4f augs=%lld time=%.2fs\n",
           W, mu, lam_cost, cscale, best_pts, aug_calls, dt);
    return 0;
}
