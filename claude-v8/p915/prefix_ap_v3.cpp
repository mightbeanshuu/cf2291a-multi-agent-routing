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

static const int MAXN = 502;
struct APState {
    double u[MAXN], v[MAXN];
    int16_t rM[MAXN], cM[MAXN];
    double ap_cost;
};

int main(int argc, char** argv) {
    if (argc < 3) return 1;
    Inst I = read_inst(argv[1]);
    int n = I.n;
    vector<int> base_p(n);
    FILE* fo = fopen(argv[2], "r");
    for (int i = 0; i < n; i++) { if (fscanf(fo, "%d", &base_p[i]) != 1) exit(1); base_p[i]--; }
    fclose(fo);

    int W = argc > 3 ? atoi(argv[3]) : 250;
    double mu = argc > 4 ? atof(argv[4]) : 0.6;
    double lam = argc > 5 ? atof(argv[5]) : 1.05;
    double cscale = argc > 6 ? atof(argv[6]) : 0.85;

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

    // Exact Hall computeD setup (sorted by rt[a])
    vector<int> rord(n), posR(n), rrv(n + 1, -1);
    iota(rord.begin(), rord.end(), 0);
    stable_sort(rord.begin(), rord.end(), [&](int a, int b) { return rt[a] < rt[b]; });
    for (int j = 0; j < n; j++) { posR[rord[j]] = j; rrv[j] = rt[rord[j]]; }
    vector<int> startJ(n + 2, n);
    { int j = 0; for (int k = 0; k <= n; k++) { while (j < n && rt[rord[j]] < k) j++; startJ[k] = j; } }
    vector<int> cntR(n, 0);
    for (int i = 0; i < n; i++) cntR[rt[i]]++;
    for (int d = 1; d < n; d++) cntR[d] += cntR[d - 1];
    vector<int> slack(n), sufMin(n + 1, 1 << 29);
    for (int d = 0; d < n; d++) slack[d] = d + 1 - cntR[d];
    for (int d = n - 2; d >= 0; d--) sufMin[d] = min(sufMin[d + 1], slack[d]);
    int maxW = 0; for (int i = 0; i < n; i++) if (rt[i] < n - 1) maxW = max(maxW, rt[i] - lt[i] + 1);

    struct CG { int e, rv, sg, ms; };
    vector<CG> cg; int cgK = -1, cgD = -1;
    auto computeD = [&](const uint64_t* pq, int kN, int placed_cnt) -> int {
        int nearEnd = min(n - 1, kN + maxW);
        if (cgK != kN) {
            cgK = kN; cg.clear();
            int tau = kN - startJ[kN];
            for (int j = startJ[kN]; j < n; j++) {
                int rv = rrv[j]; if (rv >= nearEnd) break;
                if (rrv[j + 1] != rv && rv - j <= tau) cg.push_back({j, rv, rv - j - tau, 0});
            }
            for (int i = (int)cg.size() - 1, m = 1 << 29; i >= 0; i--) cg[i].ms = m = min(m, cg[i].sg);
            cgD = -1;
            if (nearEnd <= n - 2) for (int d = nearEnd; d <= n - 2; d++) if (slack[d] == sufMin[nearEnd]) { cgD = d; break; }
        }
        int p = startJ[kN], pc = 0;
        for (const CG& g : cg) {
            if (g.ms + pc > 0) break;
            for (int e = g.e + 1; p < e;) {
                int b = p & 63, m = min(64 - b, e - p);
                uint64_t x = pq[p >> 6] >> b;
                if (m < 64) x &= (1ULL << m) - 1;
                pc += __builtin_popcountll(x);
                p += m;
            }
            int f = g.sg + pc;
            if (f <= 0) return f < 0 ? -1 : g.rv;
        }
        if (nearEnd <= n - 2) {
            int mn = sufMin[nearEnd];
            if (mn < placed_cnt) return -1;
            if (mn == placed_cnt) return cgD;
        }
        return n - 1;
    };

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

    double QG = I.Q + baseG;
    double c_risk = 0.002 * QG;
    double b_to_S = QG / (double)I.B;
    const double INF_C = 1e9;
    int N = n + 1;
    vector<double> C_ap((size_t)N * N, INF_C);
    for (int i = 0; i < n; i++) {
        C_ap[(size_t)i * N + n] = 0.0; C_ap[(size_t)n * N + i] = 0.0;
        for (int j = 0; j < n; j++) {
            if (i == j || lt[i] + 1 > rt[j] || reaches(j, i)) continue;
            double w = I.S[(size_t)i * n + j] - c_risk * I.R[(size_t)i * n + j];
            double ch = 0.0;
            if (mu > 0.0) {
                int ia = rk[i], ib = rk[j];
                if (ib < ia) ch += 0.5 * fabs((double)I.O[i]*I.pin[j] - (double)I.O[j]*I.pin[i]);
                int lo = min(ia, ib), hi = max(ia, ib), step = max(1, (hi - lo) / 24);
                double acc = 0; int cnt = 0;
                for (int x = lo + 1; x < hi; x += step) {
                    int sx = sm[x];
                    acc += min(fabs((double)I.O[sx]*I.pin[i] - (double)I.O[i]*I.pin[sx]),
                               fabs((double)I.O[sx]*I.pin[j] - (double)I.O[j]*I.pin[sx]));
                    cnt++;
                }
                if (cnt > 0 && hi - lo > 1) ch += 0.15 * acc * ((double)(hi - lo - 1) / cnt);
            }
            C_ap[(size_t)i * N + j] = -(w - mu * ch * b_to_S);
        }
    }

    int cols_buf[MAXN], vis_cols[MAXN], vis_rows[MAXN], parent_col[MAXN];
    double dist_buf[MAXN]; uint8_t vis_buf[MAXN];

    auto solve_full_ap = [&]() -> APState {
        APState st; fill(st.u, st.u + N, 0.0); fill(st.v, st.v + N, 0.0);
        fill(st.rM, st.rM + N, -1); fill(st.cM, st.cM + N, -1);
        for (int i = 0; i < N; i++) {
            double mn = 1e18; for (int j = 0; j < N; j++) mn = min(mn, C_ap[(size_t)i * N + j]);
            st.u[i] = mn;
        }
        for (int i = 0; i < N; i++) {
            for (int c = 0; c < N; c++) { parent_col[c] = -1; vis_buf[c] = 0; dist_buf[c] = C_ap[(size_t)i * N + c] - st.u[i] - st.v[c]; }
            int nvr = 0, nvc = 0; vis_rows[nvr++] = i;
            int sink = -1; double d_sink = 0;
            while (true) {
                int bc = -1; double bv = 1e15;
                for (int c = 0; c < N; c++) if (!vis_buf[c] && dist_buf[c] < bv) { bv = dist_buf[c]; bc = c; }
                vis_buf[bc] = 1; vis_cols[nvc++] = bc;
                if (st.cM[bc] < 0) { sink = bc; d_sink = bv; break; }
                int nr = st.cM[bc]; vis_rows[nvr++] = nr;
                const double* row = &C_ap[(size_t)nr * N]; double u_nr = st.u[nr];
                for (int c = 0; c < N; c++) if (!vis_buf[c]) {
                    double rc = bv + (row[c] - u_nr - st.v[c]);
                    if (rc < dist_buf[c]) { dist_buf[c] = rc; parent_col[c] = bc; }
                }
            }
            st.u[i] += d_sink;
            for (int idx = 1; idx < nvr; idx++) { int r = vis_rows[idx]; st.u[r] += d_sink - dist_buf[st.rM[r]]; }
            for (int idx = 0; idx < nvc; idx++) { int c = vis_cols[idx]; if (c != sink) st.v[c] -= d_sink - dist_buf[c]; }
            int c = sink;
            while (c != -1) { int pc = parent_col[c]; int r = (pc == -1) ? i : st.cM[pc]; st.rM[r] = (int16_t)c; st.cM[c] = (int16_t)r; c = pc; }
        }
        double cost = 0; for (int i = 0; i < N; i++) cost += C_ap[(size_t)i * N + st.rM[i]];
        st.ap_cost = cost; return st;
    };

    auto augment_one = [&](APState& st, int r_start, int k_cur, const uint64_t* unp, int cur_last) -> bool {
        int nc = 0;
        for (int w = 0; w < W64; w++) {
            uint64_t m = unp[w]; while (m) { cols_buf[nc++] = (w << 6) + __builtin_ctzll(m); m &= m - 1; }
        }
        cols_buf[nc++] = n;
        for (int idx = 0; idx < nc; idx++) {
            int c = cols_buf[idx]; vis_buf[c] = 0; parent_col[c] = -1;
            double cost = C_ap[(size_t)r_start * N + c];
            if (c < n && r_start == cur_last && (k_cur < lt[c] || k_cur > rt[c])) cost = INF_C;
            dist_buf[c] = cost - st.u[r_start] - st.v[c];
        }
        int nvr = 0, nvc = 0; vis_rows[nvr++] = r_start;
        int sink = -1; double d_sink = 0;
        while (true) {
            int bc = -1; double bv = 1e15;
            for (int idx = 0; idx < nc; idx++) {
                int c = cols_buf[idx]; if (!vis_buf[c] && dist_buf[c] < bv) { bv = dist_buf[c]; bc = c; }
            }
            if (bc < 0 || bv > 0.5 * INF_C) return false;
            vis_buf[bc] = 1; vis_cols[nvc++] = bc;
            if (st.cM[bc] < 0) { sink = bc; d_sink = bv; break; }
            int nr = st.cM[bc]; vis_rows[nvr++] = nr;
            const double* row = &C_ap[(size_t)nr * N]; double u_nr = st.u[nr];
            for (int idx = 0; idx < nc; idx++) {
                int c = cols_buf[idx]; if (vis_buf[c]) continue;
                double cost = row[c];
                if (c < n && nr == cur_last && (k_cur < lt[c] || k_cur > rt[c])) cost = INF_C;
                double rc = bv + (cost - u_nr - st.v[c]);
                if (rc < dist_buf[c]) { dist_buf[c] = rc; parent_col[c] = bc; }
            }
        }
        st.u[r_start] += d_sink;
        for (int idx = 1; idx < nvr; idx++) { int r = vis_rows[idx]; st.u[r] += d_sink - dist_buf[st.rM[r]]; }
        for (int idx = 0; idx < nvc; idx++) { int c = vis_cols[idx]; if (c != sink) st.v[c] -= d_sink - dist_buf[c]; }
        int c = sink;
        while (c != -1) { int pc = parent_col[c]; int r = (pc == -1) ? r_start : st.cM[pc]; st.rM[r] = (int16_t)c; st.cM[c] = (int16_t)r; c = pc; }
        st.ap_cost += st.u[r_start] + st.v[sink];
        return true;
    };

    vector<ull> zob(n);
    for (int i = 0; i < n; i++) {
        ull x = 0x9e3779b97f4a7c15ULL * (ull)(i + 131);
        x ^= x >> 30; x *= 0xbf58476d1ce4e5b9ULL; x ^= x >> 27; x *= 0x94d049bb133111ebULL; x ^= x >> 31;
        zob[i] = x;
    }

    struct Node {
        uint64_t pl[8], pq[8], unp[8];
        ull hash; int last, dcrit, u_cnt;
        double G_pre, E_pre; ll reg; APState ap;
    };
    struct Cand { int pi, t; double ub, g_next, e_next; ll reg_next; ull h_next; };

    auto t0 = chrono::steady_clock::now();
    vector<int> tree_par, tree_t, layer_tid(1, -1);
    vector<Node> cur(1);
    memset(cur[0].pl, 0, sizeof cur[0].pl); memset(cur[0].pq, 0, sizeof cur[0].pq); memset(cur[0].unp, 0, sizeof cur[0].unp);
    for (int i = 0; i < n; i++) cur[0].unp[i >> 6] |= 1ULL << (i & 63);
    cur[0].hash = 0; cur[0].last = n; cur[0].G_pre = 0; cur[0].E_pre = 0; cur[0].reg = 0; cur[0].u_cnt = 0;
    cur[0].dcrit = computeD(cur[0].pq, 0, 0);
    cur[0].ap = solve_full_ap();

    ll augs = 0;
    int depth_done = 0;
    for (int k = 0; k < n; k++) {
        vector<Cand> cands; cands.reserve(cur.size() * 24);
        for (int pi = 0; pi < (int)cur.size(); pi++) {
            const Node& s = cur[pi];
            int dc = s.dcrit;
            if (dc < 0) continue;
            for (int w = 0; w < W64; w++) {
                uint64_t m = s.unp[w];
                while (m) {
                    int t = (w << 6) + __builtin_ctzll(m); m &= m - 1;
                    if (k < lt[t] || k > min(rt[t], dc)) continue;
                    bool pok = true;
                    for (int x = 0; x < W64; x++) if (rreach[(size_t)t * W64 + x] & ~s.pl[x]) { pok = false; break; }
                    if (!pok) continue;
                    ll dr = 0;
                    for (int x = 0; x < W64; x++) {
                        uint64_t um = s.unp[x]; if (x == w) um &= ~(1ULL << (t & 63));
                        while (um) { int u = (x << 6) + __builtin_ctzll(um); um &= um - 1; if (rk[u] < rk[t]) dr += (ll)I.O[t]*I.pin[u] - (ll)I.O[u]*I.pin[t]; }
                    }
                    if (C_sm + s.reg + dr > I.B) continue;
                    double g_nxt = s.G_pre + ((s.last < n) ? I.S[(size_t)s.last * n + t] : 0.0);
                    double e_nxt = s.E_pre + ((s.last < n) ? I.R[(size_t)s.last * n + t] : 0.0);
                    double ub_ap = -s.ap.ap_cost + s.ap.u[s.last] + s.ap.v[t];
                    double ub = g_nxt - c_risk * e_nxt - lam * (double)(s.reg + dr) * b_to_S + cscale * ub_ap;
                    cands.push_back({pi, t, ub, g_nxt, e_nxt, s.reg + dr, s.hash ^ zob[t]});
                }
            }
        }
        if (cands.empty()) { fprintf(stderr, "EMPTY BEAM k=%d\n", k); break; }
        sort(cands.begin(), cands.end(), [](const Cand& A, const Cand& B) { return A.ub > B.ub; });

        vector<Node> nxt; nxt.reserve(W); vector<int> nxt_tid; nxt_tid.reserve(W);
        unordered_map<ull, int> seen; seen.reserve(W * 2);
        struct Kept { double sc; int idx; bool operator>(const Kept& o) const { return sc > o.sc; } };
        vector<Kept> kept_heap; vector<double> slot_sc(W, -1e18); int active = 0;
        auto heap_top = [&]() -> Kept {
            while (kept_heap.front().sc < slot_sc[kept_heap.front().idx] - 1e-12) {
                int i = kept_heap.front().idx;
                pop_heap(kept_heap.begin(), kept_heap.end(), greater<Kept>()); kept_heap.pop_back();
                kept_heap.push_back({slot_sc[i], i}); push_heap(kept_heap.begin(), kept_heap.end(), greater<Kept>());
            }
            return kept_heap.front();
        };

        for (const Cand& c : cands) {
            if (active >= W && c.ub <= heap_top().sc + 1e-9) break;
            ull dh = c.h_next ^ ((ull)c.t * 0x9e3779b97f4a7c15ULL);
            auto it = seen.find(dh);
            if (it != seen.end()) {
                int sl = it->second;
                if (!(nxt[sl].hash == c.h_next && nxt[sl].last == c.t)) it = seen.end();
                else if (c.ub <= slot_sc[sl] + 1e-9) continue;
            }
            const Node& par = cur[c.pi];
            uint64_t next_pq[8]; for (int w = 0; w < W64; w++) next_pq[w] = par.pq[w];
            next_pq[posR[c.t] >> 6] |= 1ULL << (posR[c.t] & 63);
            int nu = par.u_cnt + (rt[c.t] == n - 1 ? 1 : 0);
            int ndc = (k + 1 < n) ? computeD(next_pq, k + 1, nu) : n - 1;
            if (ndc < 0) continue;

            APState ap_ch = par.ap;
            int r_del = par.last, c_del = c.t;
            int c_freed = ap_ch.rM[r_del], r_freed = ap_ch.cM[c_del];
            if (r_del == r_freed) ap_ch.ap_cost -= (ap_ch.u[r_del] + ap_ch.v[c_del]);
            else {
                ap_ch.ap_cost -= (ap_ch.u[r_del] + ap_ch.v[c_freed]);
                if (r_freed >= 0) ap_ch.ap_cost -= (ap_ch.u[r_freed] + ap_ch.v[c_del]);
            }
            ap_ch.rM[r_del] = -1; ap_ch.cM[c_del] = -1;
            if (r_freed >= 0 && r_freed != r_del) ap_ch.rM[r_freed] = -1;
            if (c_freed >= 0 && c_freed != c_del) ap_ch.cM[c_freed] = -1;

            uint64_t next_unp[8]; for (int w = 0; w < W64; w++) next_unp[w] = par.unp[w];
            next_unp[c.t >> 6] &= ~(1ULL << (c.t & 63));
            bool ok = true;
            if (k + 1 < n) {
                if (r_freed != r_del && r_freed >= 0) { augs++; if (!augment_one(ap_ch, r_freed, k + 1, next_unp, c.t)) ok = false; }
                if (ok) {
                    int t_mate = ap_ch.rM[c.t];
                    if (t_mate >= 0 && t_mate < n && (k + 1 < lt[t_mate] || k + 1 > rt[t_mate])) {
                        ap_ch.ap_cost -= (ap_ch.u[c.t] + ap_ch.v[t_mate]);
                        ap_ch.rM[c.t] = -1; ap_ch.cM[t_mate] = -1; augs++;
                        if (!augment_one(ap_ch, c.t, k + 1, next_unp, c.t)) ok = false;
                    }
                }
            }
            if (!ok) continue;

            double exact_sc = c.g_next - c_risk * c.e_next - lam * (double)c.reg_next * b_to_S + cscale * (-ap_ch.ap_cost);
            if (it != seen.end()) {
                int sl = it->second;
                if (exact_sc <= slot_sc[sl] + 1e-12) continue;
                nxt[sl].last = c.t; nxt[sl].hash = c.h_next; nxt[sl].dcrit = ndc; nxt[sl].u_cnt = nu;
                memcpy(nxt[sl].pl, par.pl, sizeof par.pl); nxt[sl].pl[c.t >> 6] |= 1ULL << (c.t & 63);
                memcpy(nxt[sl].pq, next_pq, sizeof next_pq); memcpy(nxt[sl].unp, next_unp, sizeof next_unp);
                nxt[sl].G_pre = c.g_next; nxt[sl].E_pre = c.e_next; nxt[sl].reg = c.reg_next; nxt[sl].ap = ap_ch;
                nxt_tid[sl] = (int)tree_par.size(); tree_par.push_back(layer_tid[c.pi]); tree_t.push_back(c.t);
                slot_sc[sl] = exact_sc; kept_heap.push_back({exact_sc, sl}); push_heap(kept_heap.begin(), kept_heap.end(), greater<Kept>());
                continue;
            }
            if (active >= W && exact_sc <= heap_top().sc + 1e-12) continue;
            int sl;
            if ((int)nxt.size() < W) { sl = (int)nxt.size(); nxt.emplace_back(); nxt_tid.push_back(-1); active++; }
            else {
                Kept w0 = heap_top(); pop_heap(kept_heap.begin(), kept_heap.end(), greater<Kept>()); kept_heap.pop_back();
                sl = w0.idx; seen.erase(nxt[sl].hash ^ ((ull)nxt[sl].last * 0x9e3779b97f4a7c15ULL));
            }
            Node& dst = nxt[sl];
            memcpy(dst.pl, par.pl, sizeof par.pl); dst.pl[c.t >> 6] |= 1ULL << (c.t & 63);
            memcpy(dst.pq, next_pq, sizeof next_pq); memcpy(dst.unp, next_unp, sizeof next_unp);
            dst.hash = c.h_next; dst.last = c.t; dst.dcrit = ndc; dst.u_cnt = nu;
            dst.G_pre = c.g_next; dst.E_pre = c.e_next; dst.reg = c.reg_next; dst.ap = ap_ch;
            nxt_tid[sl] = (int)tree_par.size(); tree_par.push_back(layer_tid[c.pi]); tree_t.push_back(c.t);
            seen[dh] = sl; slot_sc[sl] = exact_sc;
            kept_heap.push_back({exact_sc, sl}); push_heap(kept_heap.begin(), kept_heap.end(), greater<Kept>());
        }
        cur.swap(nxt); layer_tid.swap(nxt_tid);
        depth_done = k + 1;
    }

    double best_raw = -1e9; vector<int> best_perm;
    if (depth_done == n) for (int i = 0; i < (int)cur.size(); i++) {
        vector<int> p(n); int tid = layer_tid[i];
        for (int k = n - 1; k >= 0; k--) { p[k] = tree_t[tid]; tid = tree_par[tid]; }
        double sc = eval_full(p);
        if (sc > best_raw) { best_raw = sc; best_perm = p; }
    }
    double dt = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("PAP_V3 %s (W=%d mu=%.2f lam=%.2f csc=%.2f) | base=%.4f raw=%.4f (%+.3f%%) | augs=%lld t=%.2fs\n",
           argv[1], W, mu, lam, cscale, base_sc, best_raw, (best_raw / base_sc - 1.0) * 100.0, augs, dt);
    return 0;
}
