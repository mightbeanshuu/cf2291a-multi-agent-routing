#pragma GCC optimize("O3,unroll-loops")
// Multi-Agent Collaboration Routing (Codeforces 2291A).
//
// Score of a permutation pi:
//   Points = 100 * (Q+G)/U * exp(-Cost/B) * exp(-0.002*E)
//   U = Q + 100*(N-1),   G = sum S[pi_k, pi_{k+1}],   E = sum R[pi_k, pi_{k+1}]
//   Cost = sum_k (pin[pi_k] * T_k + pout[pi_k] * O[pi_k]),
//   T_k = L0 + sum of O of agents before k.
//
// pout*O and L0*sum(pin) do not depend on the order. The order-dependent
// input cost equals sum_{i before j} O_i * pin_j, so an unconstrained minimum
// is Smith's rule: sort by increasing O/pin. Collaboration and risk are
// consecutive-edge terms, precedence is a DAG, and each agent has a position
// window. N <= 500 and the limit is 5s, so the search is:
//   feasible multi-start construction (deadlines + Smith + gain),
//   exact DFS for N <= 11,
//   simulated annealing on the true log-score (relocate, swap, reverse),
//   iterated kicks from the incumbent,
//   window / scattered-slot DP on a linearized score, accepted only when the
//   true score improves and the budget still holds.

#include <algorithm>
#include <bitset>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <utility>
#include <vector>

using std::max;
using std::min;

static constexpr int MAXN = 500;
static constexpr int MAXW = 14;
static constexpr int TOPK = 16;

static int n;
static long long L0, B;
static double Qv[MAXN], S[MAXN][MAXN], risk[MAXN][MAXN];
static int Olen[MAXN], pin[MAXN], pout[MAXN];
static int origL[MAXN], origR[MAXN], EL[MAXN], ER[MAXN];
static std::vector<std::pair<int, int>> edges;
static std::vector<int> preds[MAXN], succs[MAXN];
static int base_indeg[MAXN];
static std::bitset<MAXN> anc[MAXN], desc[MAXN];
static double Qsum, maxOut[MAXN];

static int p[MAXN], posOf[MAXN];
static long long cost;
static double G, Esum;
static int prefO[MAXN + 1], prefPin[MAXN + 1];

static int bestp[MAXN];
static double bestLog = -1e300, bestPoints = -1, bestG = 0, bestE = 0;
static long long bestCost = 0;
static bool haveBest = false, proved = false, strict = false;

static int starts[3][MAXN];
static double startLog[3];
static int nstarts = 0;

static int topOut[MAXN][TOPK], topOutN[MAXN];

static uint64_t rng_state = 0x9e3779b97f4a7c15ULL;
static clock_t t0;
static double TL = 4.5;
static bool trace = false;
static long long attempts = 0, accepts = 0, commits = 0, dp_calls = 0, dp_impr = 0;

static inline uint64_t rng() {
    uint64_t x = rng_state;
    x ^= x << 7;
    x ^= x >> 9;
    x ^= x << 8;
    return rng_state = x;
}
static inline int rng_int(int m) {
    if (m <= 1) return 0;
    return (int)(rng() % (uint64_t)m);
}
static inline double rng_double() { return (rng() >> 11) * (1.0 / 9007199254740992.0); }

static inline double elapsed() { return double(clock() - t0) / CLOCKS_PER_SEC; }
static inline bool time_up() { return elapsed() >= TL; }

struct Reader {
    char buf[1 << 20];
    int idx = 0, sz = 0;
    char gc() {
        if (idx >= sz) {
            sz = (int)fread(buf, 1, sizeof(buf), stdin);
            idx = 0;
            if (sz <= 0) return 0;
        }
        return buf[idx++];
    }
    void skip() {
        char c;
        do c = gc();
        while (c && c <= ' ');
        if (c) idx--;
    }
    long long next_ll() {
        skip();
        char c = gc();
        long long x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + (c - '0');
            c = gc();
        }
        if (c) idx--;
        return x;
    }
    double next_real() {
        skip();
        char c = gc();
        double x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + (c - '0');
            c = gc();
        }
        if (c == '.') {
            long long frac = 0, div = 1;
            c = gc();
            while (c >= '0' && c <= '9') {
                frac = frac * 10 + (c - '0');
                div *= 10;
                c = gc();
            }
            x += (double)frac / (double)div;
        }
        if (c) idx--;
        return x;
    }
};

struct Eval {
    long long cost;
    double G, E, points;
};

static double points_of(double Gv, double Ev, long long c) {
    double U = Qsum + 100.0 * (n - 1);
    double qual = (U > 0.0) ? (Qsum + Gv) / U : 1.0;
    return 100.0 * qual * std::exp(-(double)c / (double)B) * std::exp(-0.002 * Ev);
}

static double log_obj(double Gv, double Ev, long long c) {
    double U = Qsum + 100.0 * (n - 1);
    double pen = (double)c / (double)B + 0.002 * Ev;
    if (U == 0.0) return std::log(100.0) - pen;
    double base = Qsum + Gv;
    if (!(base > 0.0)) return -1e300;
    return std::log(100.0) + std::log(base) - std::log(U) - pen;
}

static Eval evaluate(const int* perm) {
    Eval e{0, 0, 0, 0};
    long long T = L0;
    for (int k = 0; k < n; k++) {
        int a = perm[k];
        e.cost += (long long)pin[a] * T + (long long)pout[a] * (long long)Olen[a];
        if (k + 1 < n) {
            int b = perm[k + 1];
            e.G += S[a][b];
            e.E += risk[a][b];
        }
        T += Olen[a];
    }
    e.points = points_of(e.G, e.E, e.cost);
    return e;
}

static void build_pref() {
    prefO[0] = prefPin[0] = 0;
    for (int i = 0; i < n; i++) {
        prefO[i + 1] = prefO[i] + Olen[p[i]];
        prefPin[i + 1] = prefPin[i] + pin[p[i]];
    }
}

static void build_pref_range(int first,int last){
    for(int k=first;k<=last;k++){
        prefO[k+1]=prefO[k]+Olen[p[k]];
        prefPin[k+1]=prefPin[k]+pin[p[k]];
    }
}

static bool feasible_solution(const int* perm, long long* out_cost) {
    unsigned char seen[MAXN] = {};
    int ps[MAXN];
    for (int i = 0; i < n; i++) {
        int a = perm[i];
        if (a < 0 || a >= n || seen[a]) return false;
        seen[a] = 1;
        ps[a] = i;
        int pos1 = i + 1;
        if (pos1 < origL[a] || pos1 > origR[a]) return false;
    }
    for (int u = 0; u < n; u++)
        for (int v : succs[u])
            if (ps[u] >= ps[v]) return false;
    Eval e = evaluate(perm);
    if (out_cost) *out_cost = e.cost;
    return e.cost <= B;
}

static void rebuild_state_from_perm() {
    for (int i = 0; i < n; i++) posOf[p[i]] = i;
    Eval e = evaluate(p);
    cost = e.cost;
    G = e.G;
    Esum = e.E;
    build_pref();
}

static void consider() {
    if (cost > B) return;
    double lg = log_obj(G, Esum, cost);
    double pts = points_of(G, Esum, cost);
    if (!haveBest || lg > bestLog + 1e-15) {
        haveBest = true;
        bestLog = lg;
        bestPoints = pts;
        bestG = G;
        bestE = Esum;
        bestCost = cost;
        std::memcpy(bestp, p, (size_t)n * sizeof(int));
        if (trace)
            std::fprintf(stderr, "new best %.4f G %.1f E %.2f cost %lld\n", pts, G, Esum, cost);
    }
}

static void load_best() {
    if (!haveBest) return;
    std::memcpy(p, bestp, (size_t)n * sizeof(int));
    rebuild_state_from_perm();
}

static void full_sync() {
    Eval e = evaluate(p);
    bool bad = (e.cost != cost) || std::fabs(e.G - G) > 1e-4 || std::fabs(e.E - Esum) > 1e-4;
    if (bad && strict) {
        std::fprintf(stderr, "DELTA MISMATCH stored %lld/%.8f/%.8f eval %lld/%.8f/%.8f\n", cost, G, Esum,
                     e.cost, e.G, e.E);
        std::exit(1);
    }
    cost = e.cost;
    G = e.G;
    Esum = e.E;
    if (strict && !feasible_solution(p, nullptr)) {
        std::fprintf(stderr, "INFEASIBLE AFTER MOVE\n");
        std::exit(1);
    }
    if (strict && cost > B) {
        std::fprintf(stderr, "OVER BUDGET %lld > %lld\n", cost, B);
        std::exit(1);
    }
}

static int right_pred_pos(int a) {
    int mx = -1;
    for (int u : preds[a]) mx = max(mx, posOf[u]);
    return mx;
}
static int left_succ_pos(int a) {
    int mn = n;
    for (int v : succs[a]) mn = min(mn, posOf[v]);
    return mn;
}

static bool eval_relocate(int i, int j, long long& nc, double& ng, double& ne, bool guard) {
    if (i == j || i < 0 || j < 0 || i >= n || j >= n) return false;
    int a = p[i];
    if (j > i) {
        if (left_succ_pos(a) <= j) return false;
        if (j + 1 < EL[a] || j + 1 > ER[a]) return false;
        for (int t = i + 1; t <= j; t++) {
            int b = p[t];
            if (t < EL[b] || t > ER[b]) return false;
        }
    } else {
        if (right_pred_pos(a) >= j) return false;
        if (j + 1 < EL[a] || j + 1 > ER[a]) return false;
        for (int t = j; t < i; t++) {
            int b = p[t];
            int np = t + 2;
            if (np < EL[b] || np > ER[b]) return false;
        }
    }
    long long dC;
    if (j > i) {
        long long sumP = (long long)prefPin[j + 1] - prefPin[i + 1];
        long long sumO = (long long)prefO[j + 1] - prefO[i + 1];
        dC = -(long long)Olen[a] * sumP + (long long)pin[a] * sumO;
    } else {
        long long sumP = (long long)prefPin[i] - prefPin[j];
        long long sumO = (long long)prefO[i] - prefO[j];
        dC = (long long)Olen[a] * sumP - (long long)pin[a] * sumO;
    }
    nc = cost + dC;
    if (nc < 0) return false;
    if (guard && nc > B) return false;

    int pre = i ? p[i-1] : -1, post = i+1<n ? p[i+1] : -1;
    int left = j>i ? p[j] : (j ? p[j-1] : -1);
    int right = j>i ? (j+1<n ? p[j+1] : -1) : p[j];
    auto sg = [&](int x,int y){return x<0||y<0?0.:S[x][y];};
    auto se = [&](int x,int y){return x<0||y<0?0.:risk[x][y];};
    ng = G-sg(pre,a)-sg(a,post)+sg(pre,post)-sg(left,right)+sg(left,a)+sg(a,right);
    ne = Esum-se(pre,a)-se(a,post)+se(pre,post)-se(left,right)+se(left,a)+se(a,right);
    return true;
}

static bool eval_swap(int i, int j, long long& nc, double& ng, double& ne, bool guard) {
    if (i > j) std::swap(i, j);
    if (i == j || i < 0 || j >= n) return false;
    int A = p[i], agB = p[j];
    if (j + 1 < EL[A] || j + 1 > ER[A] || i + 1 < EL[agB] || i + 1 > ER[agB]) return false;
    if (left_succ_pos(A) <= j) return false;
    if (right_pred_pos(agB) >= i) return false;
    long long sumPmid = (long long)prefPin[j] - prefPin[i + 1];
    long long dC = (long long)pin[agB] * ((long long)prefO[i] - prefO[j]) +
                   (long long)pin[A] * ((long long)prefO[j] - prefO[i] - Olen[A] + Olen[agB]) +
                   ((long long)Olen[agB] - Olen[A]) * sumPmid;
    nc = cost + dC;
    if (nc < 0) return false;
    if (guard && nc > B) return false;
    auto at_old = [&](int k) { return p[k]; };
    auto at_new = [&](int k) {
        if (k == i) return agB;
        if (k == j) return A;
        return p[k];
    };
    double oldG = 0, newG = 0, oldE = 0, newE = 0;
    int affected[4]={i-1,i,j-1,j};std::sort(affected,affected+4);int previous=-2;
    for(int k:affected){
        if(k==previous||k<0||k>=n-1)continue;previous=k;
        oldG += S[at_old(k)][at_old(k + 1)];
        oldE += risk[at_old(k)][at_old(k + 1)];
        newG += S[at_new(k)][at_new(k + 1)];
        newE += risk[at_new(k)][at_new(k + 1)];
    }
    ng = G - oldG + newG;
    ne = Esum - oldE + newE;
    return true;
}

static bool eval_reverse(int L, int R, long long& nc, double& ng, double& ne, bool guard) {
    if (R <= L || L < 0 || R >= n) return false;
    for (int t = L; t <= R; t++) {
        int a = p[t];
        int np = (L + R - t) + 1;
        if (np < EL[a] || np > ER[a]) return false;
        for (int v : succs[a]) {
            int pv = posOf[v];
            if (pv >= L && pv <= R && pv > t) return false;
        }
    }
    long long T0 = L0 + prefO[L];
    long long T = T0, oldC = 0, newC = 0;
    for (int t = L; t <= R; t++) {
        oldC += (long long)pin[p[t]] * T;
        T += Olen[p[t]];
    }
    T = T0;
    for (int t = R; t >= L; t--) {
        newC += (long long)pin[p[t]] * T;
        T += Olen[p[t]];
    }
    nc = cost + (newC - oldC);
    if (nc < 0) return false;
    if (guard && nc > B) return false;
    auto at_new = [&](int k) {
        if (k >= L && k <= R) return p[L + R - k];
        return p[k];
    };
    double oldG = 0, newG = 0, oldE = 0, newE = 0;
    for (int k = max(0, L - 1); k <= min(n - 2, R); k++) {
        oldG += S[p[k]][p[k + 1]];
        oldE += risk[p[k]][p[k + 1]];
        int x = at_new(k), y = at_new(k + 1);
        newG += S[x][y];
        newE += risk[x][y];
    }
    ng = G - oldG + newG;
    ne = Esum - oldE + newE;
    return true;
}

// Swap adjacent blocks [a,b) and [b,c), preserving the order inside each block.
// Cost changes only for pairs that cross the cut: ob*pa - oa*pb.
static bool eval_blocks(int a, int b, int c, long long& nc, double& ng, double& ne, bool guard) {
    if (a < 0 || a >= b || b >= c || c > n) return false;
    int shiftR = c - b;
    int shiftL = b - a;
    for (int k = a; k < b; k++) {
        int u = p[k];
        int np = k + shiftR + 1;
        if (np < EL[u] || np > ER[u]) return false;
        for (int v : succs[u]) {
            int pv = posOf[v];
            if (pv >= b && pv < c) return false;
        }
    }
    for (int k = b; k < c; k++) {
        int u = p[k];
        int np = k - shiftL + 1;
        if (np < EL[u] || np > ER[u]) return false;
    }
    long long oa = (long long)prefO[b] - prefO[a];
    long long pa = (long long)prefPin[b] - prefPin[a];
    long long ob = (long long)prefO[c] - prefO[b];
    long long pb = (long long)prefPin[c] - prefPin[b];
    nc = cost + ob * pa - oa * pb;
    if (nc < 0) return false;
    if (guard && nc > B) return false;
    int pre = a > 0 ? p[a - 1] : -1;
    int af = p[a], al = p[b - 1], bf = p[b], bl = p[c - 1];
    int post = c < n ? p[c] : -1;
    double oldG = 0, newG = 0, oldE = 0, newE = 0;
    auto acc = [&](int x, int y, double& g, double& e) {
        if (x < 0 || y < 0) return;
        g += S[x][y];
        e += risk[x][y];
    };
    acc(pre, af, oldG, oldE);
    acc(al, bf, oldG, oldE);
    acc(bl, post, oldG, oldE);
    acc(pre, bf, newG, newE);
    acc(bl, af, newG, newE);
    acc(al, post, newG, newE);
    ng = G - oldG + newG;
    ne = Esum - oldE + newE;
    return true;
}

static void apply_relocate(int i, int j, long long nc, double ng, double ne) {
    int a = p[i];
    if (j > i) {
        for (int t = i; t < j; t++) {
            p[t] = p[t + 1];
            posOf[p[t]] = t;
        }
    } else {
        for (int t = i; t > j; t--) {
            p[t] = p[t - 1];
            posOf[p[t]] = t;
        }
    }
    p[j] = a;
    posOf[a] = j;
    cost = nc;
    G = ng;
    Esum = ne;
    build_pref_range(min(i,j),max(i,j));
    commits++;
    if (strict || (commits % 2000) == 0) full_sync();
}

static void apply_swap(int i, int j, long long nc, double ng, double ne) {
    if (i > j) std::swap(i, j);
    std::swap(p[i], p[j]);
    posOf[p[i]] = i;
    posOf[p[j]] = j;
    cost = nc;
    G = ng;
    Esum = ne;
    build_pref_range(i,j);
    commits++;
    if (strict || (commits % 2000) == 0) full_sync();
}

static void apply_reverse(int L, int R, long long nc, double ng, double ne) {
    int a = L, b = R;
    while (a < b) {
        std::swap(p[a], p[b]);
        posOf[p[a]] = a;
        posOf[p[b]] = b;
        a++;
        b--;
    }
    cost = nc;
    G = ng;
    Esum = ne;
    build_pref_range(L,R);
    commits++;
    if (strict || (commits % 2000) == 0) full_sync();
}

static void remember_start() {
    if (cost > B) return;
    double lg = log_obj(G, Esum, cost);
    consider();
    if (nstarts < 3) {
        std::memcpy(starts[nstarts], p, (size_t)n * sizeof(int));
        startLog[nstarts++] = lg;
        return;
    }
    int w = 0;
    for (int i = 1; i < 3; i++)
        if (startLog[i] < startLog[w]) w = i;
    if (lg > startLog[w] + 1e-12) {
        std::memcpy(starts[w], p, (size_t)n * sizeof(int));
        startLog[w] = lg;
    }
}

static void load_start(int s) {
    std::memcpy(p, starts[s], (size_t)n * sizeof(int));
    rebuild_state_from_perm();
}

static void build_tops() {
    static std::pair<double, int> tmp[MAXN];
    double wR = 0.002 * max(1.0, Qsum + G);
    for (int a = 0; a < n; a++) {
        int m = 0;
        for (int b = 0; b < n; b++) {
            if (a == b) continue;
            tmp[m++] = {-(S[a][b] - wR * risk[a][b]), b};
        }
        int k = min(TOPK, m);
        std::partial_sort(tmp, tmp + k, tmp + m);
        topOutN[a] = k;
        for (int i = 0; i < k; i++) topOut[a][i] = tmp[i].second;
    }
}

static void preprocess() {
    for (int i = 0; i < n; i++) {
        preds[i].clear();
        succs[i].clear();
    }
    for (auto [u, v] : edges) {
        if (u < 0 || v < 0 || u >= n || v >= n || u == v) continue;
        succs[u].push_back(v);
        preds[v].push_back(u);
    }
    for (int i = 0; i < n; i++) base_indeg[i] = (int)preds[i].size();
    int indeg[MAXN];
    for (int i = 0; i < n; i++) indeg[i] = base_indeg[i];
    int q[MAXN], qh = 0, qt = 0, topo[MAXN], nt = 0;
    for (int i = 0; i < n; i++)
        if (!indeg[i]) q[qt++] = i;
    while (qh < qt) {
        int u = q[qh++];
        topo[nt++] = u;
        for (int v : succs[u])
            if (--indeg[v] == 0) q[qt++] = v;
    }
    for (int ti = 0; ti < nt; ti++) {
        int v = topo[ti];
        anc[v].reset();
        for (int u : preds[v]) {
            anc[v] |= anc[u];
            anc[v].set(u);
        }
    }
    for (int ti = nt - 1; ti >= 0; ti--) {
        int v = topo[ti];
        desc[v].reset();
        for (int w : succs[v]) {
            desc[v] |= desc[w];
            desc[v].set(w);
        }
    }
    for (int i = 0; i < n; i++) {
        EL[i] = origL[i];
        ER[i] = origR[i];
    }
    for (int it = 0; it < n; it++) {
        bool ch = false;
        for (int v = 0; v < n; v++) {
            for (int u : preds[v]) {
                if (EL[v] < EL[u] + 1) {
                    EL[v] = EL[u] + 1;
                    ch = true;
                }
                if (ER[u] > ER[v] - 1) {
                    ER[u] = ER[v] - 1;
                    ch = true;
                }
            }
            int ca = (int)anc[v].count();
            int cd = (int)desc[v].count();
            if (EL[v] < ca + 1) {
                EL[v] = ca + 1;
                ch = true;
            }
            if (ER[v] > n - cd) {
                ER[v] = n - cd;
                ch = true;
            }
        }
        if (!ch) break;
    }
    bool bad = false;
    for (int i = 0; i < n; i++) {
        if (EL[i] < origL[i]) EL[i] = origL[i];
        if (ER[i] > origR[i]) ER[i] = origR[i];
        if (EL[i] > ER[i]) bad = true;
    }
    if (bad) {
        for (int i = 0; i < n; i++) {
            EL[i] = origL[i];
            ER[i] = origR[i];
        }
    }
    Qsum = 0;
    for (int i = 0; i < n; i++) {
        Qsum += Qv[i];
        double mx = 0;
        for (int b = 0; b < n; b++)
            if (b != i) mx = max(mx, S[i][b]);
        maxOut[i] = mx;
    }
    build_tops();
}

static bool read_input() {
    Reader in;
    n = (int)in.next_ll();
    L0 = in.next_ll();
    B = in.next_ll();
    if (n < 1 || n > MAXN) return false;
    edges.clear();
    for (int i = 0; i < n; i++) {
        Qv[i] = in.next_real();
        Olen[i] = (int)in.next_ll();
        pin[i] = (int)in.next_ll();
        pout[i] = (int)in.next_ll();
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) S[i][j] = in.next_real();
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) risk[i][j] = in.next_real();
    int m = (int)in.next_ll();
    for (int i = 0; i < m; i++) {
        int u = (int)in.next_ll() - 1;
        int v = (int)in.next_ll() - 1;
        edges.push_back({u, v});
    }
    for (int i = 0; i < n; i++) {
        origL[i] = (int)in.next_ll();
        origR[i] = (int)in.next_ll();
    }
    return true;
}

struct Item {
    double key;
    int a;
};

static int ord[MAXN];
static unsigned char usedA[MAXN];
static int rem[MAXN];
static long long curcost, curT;
static double curG, curE;
static int dfs_nodes, dfs_limit, dfs_branch, dfs_mode;
static bool dfs_abort;
static bool exact_abort;

static double cand_key(int a, int last, int pos1, int mode) {
    int slack = ER[a] - pos1;
    // Agents that are about to miss their window sort ahead of everyone else.
    // Once the schedule is loose, the key is the marginal log-score of the edge.
    int bucket = slack <= 2 ? 0 : 1;
    double smith = (double)Olen[a] / (double)pin[a];
    double gain = 0, rk = 0;
    if (last >= 0) {
        gain = S[last][a];
        rk = risk[last][a];
    }
    double base = max(1.0, Qsum + curG);
    double dcost = ((double)pin[a] * (double)curT) / (double)B;
    double obj = gain / base - 0.002 * rk - dcost;
    if (last < 0 && topOutN[a] > 0) {
        int b = topOut[a][0];
        obj = (S[a][b] / base - 0.002 * risk[a][b]) * 0.5 - dcost;
    }
    if (mode == 0) return slack * 1000.0 + smith;
    if (mode == 3) return bucket * 1000.0 + smith;
    if (mode == 4) {
        // Follow the middle of each agent's window, then the edge. On the
        // contest-style generators the window centers are the hidden order.
        double center = 0.5 * (EL[a] + ER[a]);
        double dist = std::fabs(center - pos1);
        double raw = gain - 0.002 * base * rk;
        return dist * 40.0 - raw;
    }
    if (mode == 1 || mode == 2) {
        // Pure edge score. A one-step token-cost term is tiny next to S and R
        // but large enough to knock a greedy walk off a long high-value path.
        double raw = gain - 0.002 * base * rk;
        if (last < 0 && topOutN[a] > 0) {
            int b = topOut[a][0];
            raw = S[a][b] - 0.002 * base * risk[a][b];
        }
        if (mode == 2) raw -= dcost * base;  // cost-aware variant, in S units
        return -raw;
    }
    return -obj;
}

static void reset_build() {
    for (int i = 0; i < n; i++) {
        usedA[i] = 0;
        rem[i] = base_indeg[i];
    }
    curcost = 0;
    curG = 0;
    curE = 0;
    curT = L0;
}

static int collect_cands(int idx, int mode, Item* cs) {
    int pos1 = idx + 1;
    for (int a = 0; a < n; a++) {
        if (!usedA[a] && ER[a] < pos1) return -1;
        if (!usedA[a] && ER[a] == pos1 && (rem[a] > 0 || EL[a] > pos1)) return -1;
    }
    int last = idx ? ord[idx - 1] : -1;
    int nc = 0;
    for (int a = 0; a < n; a++) {
        if (usedA[a] || rem[a] || EL[a] > pos1 || ER[a] < pos1) continue;
        cs[nc++] = {cand_key(a, last, pos1, mode), a};
    }
    if (!nc) return 0;
    int forced = 0;
    for (int i = 0; i < nc; i++)
        if (ER[cs[i].a] == pos1) forced++;
    if (forced) {
        int w = 0;
        for (int i = 0; i < nc; i++)
            if (ER[cs[i].a] == pos1) cs[w++] = cs[i];
        nc = w;
    }
    std::sort(cs, cs + nc, [](const Item& x, const Item& y) { return x.key < y.key; });
    return nc;
}

static void place_build(int idx, int a) {
    int last = idx ? ord[idx - 1] : -1;
    usedA[a] = 1;
    ord[idx] = a;
    curcost += (long long)pin[a] * curT + (long long)pout[a] * (long long)Olen[a];
    if (last >= 0) {
        curG += S[last][a];
        curE += risk[last][a];
    }
    curT += Olen[a];
    for (int v : succs[a]) rem[v]--;
}

static void unplace_build(int a) {
    usedA[a] = 0;
    for (int v : succs[a]) rem[v]++;
}

static void load_ord() {
    for (int i = 0; i < n; i++) p[i] = ord[i];
    rebuild_state_from_perm();
}

static bool greedy(int mode, bool grasp) {
    reset_build();
    Item cs[MAXN];
    for (int idx = 0; idx < n; idx++) {
        int nc = collect_cands(idx, mode, cs);
        if (nc <= 0) return false;
        int pick = 0;
        if (grasp) pick = rng_int(min(nc, 4));
        place_build(idx, cs[pick].a);
    }
    load_ord();
    return true;
}

static bool dfs_rec(int idx);

static bool run_dfs(int mode, int branch, int limit) {
    reset_build();
    dfs_mode = mode;
    dfs_branch = branch;
    dfs_limit = limit;
    dfs_nodes = 0;
    dfs_abort = false;
    if (!dfs_rec(0)) return false;
    load_ord();
    return true;
}

static bool dfs_rec(int idx) {
    if (idx == n) return true;
    if (++dfs_nodes > dfs_limit) {
        dfs_abort = true;
        return false;
    }
    if ((dfs_nodes & 255) == 0 && time_up()) {
        dfs_abort = true;
        return false;
    }
    static Item cs[MAXN];
    int nc = collect_cands(idx, dfs_mode, cs);
    if (nc <= 0) return false;
    int lim = min(nc, dfs_branch);
    int tries[32];
    for (int i = 0; i < lim; i++) tries[i] = cs[i].a;
    for (int t = 0; t < lim; t++) {
        int a = tries[t];
        long long oldC = curcost, oldT = curT;
        double oldG = curG, oldE = curE;
        place_build(idx, a);
        bool go = false;
        if (curcost <= B) {
            long long lb = curcost;
            for (int u = 0; u < n; u++)
                if (!usedA[u]) lb += (long long)pin[u] * curT + (long long)pout[u] * (long long)Olen[u];
            if (lb <= B) go = dfs_rec(idx + 1);
        }
        unplace_build(a);
        curcost = oldC;
        curT = oldT;
        curG = oldG;
        curE = oldE;
        if (go) return true;
        if (dfs_abort) return false;
    }
    return false;
}

static bool exact_rec(int idx, double end_time) {
    if (exact_abort) return false;
    if ((++dfs_nodes & 1023) == 0 && (time_up() || elapsed() > end_time)) {
        exact_abort = true;
        return false;
    }
    if (idx == n) {
        for (int i = 0; i < n; i++) p[i] = ord[i];
        cost = curcost;
        G = curG;
        Esum = curE;
        for (int i = 0; i < n; i++) posOf[p[i]] = i;
        consider();
        return false;
    }
    static Item cs[MAXN];
    int nc = collect_cands(idx, 1, cs);
    if (nc <= 0) return false;
    // Re-rank toward high immediate collaboration; collect_cands already sorted by mode 1.
    double g_base = curG;
    double sum = 0, mn = 1e300;
    int cnt = 0;
    auto take = [&](int agent) {
        sum += maxOut[agent];
        mn = min(mn, maxOut[agent]);
        cnt++;
    };
    if (idx > 0) take(ord[idx - 1]);
    for (int a = 0; a < n; a++)
        if (!usedA[a]) take(a);
    if (cnt) sum -= mn;
    if (sum < 0) sum = 0;
    double g_ub = min(100.0 * (n - 1), g_base + sum);
    long long lb = curcost;
    for (int a = 0; a < n; a++)
        if (!usedA[a]) lb += (long long)pin[a] * curT + (long long)pout[a] * (long long)Olen[a];
    if (lb > B) return false;
    if (haveBest) {
        double ub = points_of(g_ub, curE, lb);
        if (ub < bestPoints - 1e-9) return false;
    }
    int saved_n = nc;
    int saved[MAXN];
    for (int i = 0; i < saved_n; i++) saved[i] = cs[i].a;
    for (int i = 0; i < saved_n; i++) {
        int a = saved[i];
        long long oldC = curcost, oldT = curT;
        double oldG = curG, oldE = curE;
        place_build(idx, a);
        if (curcost <= B) exact_rec(idx + 1, end_time);
        unplace_build(a);
        curcost = oldC;
        curT = oldT;
        curG = oldG;
        curE = oldE;
        if (exact_abort) return false;
    }
    return false;
}

static void exact_search(double end_time) {
    reset_build();
    dfs_nodes = 0;
    exact_abort = false;
    exact_rec(0, end_time);
    proved = !exact_abort && haveBest;
    if (haveBest) load_best();
}

static void hill_adjacent(int max_pass) {
    if (n < 2) return;
    for (int pass = 0; pass < max_pass && !time_up(); pass++) {
        bool any = false;
        int begin = rng_int(n - 1);
        for (int k = 0; k + 1 < n; k++) {
            int i = (begin + k) % (n - 1);
            long long nc;
            double ng, ne;
            if (!eval_swap(i, i + 1, nc, ng, ne, true)) continue;
            double d = log_obj(ng, ne, nc) - log_obj(G, Esum, cost);
            if (d > 1e-12) {
                apply_swap(i, i + 1, nc, ng, ne);
                consider();
                any = true;
            }
        }
        if (!any) break;
    }
}

static void hill_relocate(int rounds, int samples) {
    for (int r = 0; r < rounds && !time_up(); r++) {
        bool any = false;
        for (int i = 0; i < n && !time_up(); i++) {
            int bestj = -1;
            double bestD = 1e-12;
            long long bc = 0;
            double bg = 0, be = 0;
            int tries = samples < 0 ? n : samples;
            for (int t = 0; t < tries; t++) {
                int j = samples < 0 ? t : rng_int(n);
                if (j == i) continue;
                long long nc;
                double ng, ne;
                if (!eval_relocate(i, j, nc, ng, ne, true)) continue;
                double d = log_obj(ng, ne, nc) - log_obj(G, Esum, cost);
                if (d > bestD) {
                    bestD = d;
                    bestj = j;
                    bc = nc;
                    bg = ng;
                    be = ne;
                }
            }
            int a = p[i];
            for (int k = 0; k < topOutN[a]; k++) {
                int b = topOut[a][k];
                int pb = posOf[b];
                int j = (i < pb) ? pb - 1 : pb;
                if (j == i || j < 0 || j >= n) continue;
                long long nc;
                double ng, ne;
                if (!eval_relocate(i, j, nc, ng, ne, true)) continue;
                double d = log_obj(ng, ne, nc) - log_obj(G, Esum, cost);
                if (d > bestD) {
                    bestD = d;
                    bestj = j;
                    bc = nc;
                    bg = ng;
                    be = ne;
                }
            }
            if (bestj >= 0) {
                apply_relocate(i, bestj, bc, bg, be);
                consider();
                any = true;
            }
        }
        if (!any) break;
    }
}

static bool repair_budget(double deadline) {
    int stalls = 0;
    while (cost > B && elapsed() < deadline && !time_up()) {
        bool improved = false;
        for (int i = 0; i + 1 < n; i++) {
            long long nc;
            double ng, ne;
            if (!eval_swap(i, i + 1, nc, ng, ne, false)) continue;
            if (nc < cost) {
                apply_swap(i, i + 1, nc, ng, ne);
                improved = true;
                if (cost <= B) return true;
            }
        }
        long long bestC = cost;
        int bi = -1, bj = -1;
        long long bc = 0;
        double bg = 0, be = 0;
        int samples = max(n * 8, 200);
        for (int t = 0; t < samples; t++) {
            int i = rng_int(n), j = rng_int(n);
            if (i == j) continue;
            long long nc;
            double ng, ne;
            if (!eval_relocate(i, j, nc, ng, ne, false)) continue;
            if (nc < bestC) {
                bestC = nc;
                bi = i;
                bj = j;
                bc = nc;
                bg = ng;
                be = ne;
            }
        }
        if (bi >= 0) {
            apply_relocate(bi, bj, bc, bg, be);
            improved = true;
            if (cost <= B) return true;
        }
        if (!improved) {
            if (++stalls > 20) return cost <= B;
            for (int k = 0; k < 3; k++) {
                for (int tries = 0; tries < 30; tries++) {
                    int i = rng_int(n), j = rng_int(n);
                    long long nc;
                    double ng, ne;
                    if (i != j && eval_relocate(i, j, nc, ng, ne, false)) {
                        apply_relocate(i, j, nc, ng, ne);
                        break;
                    }
                }
            }
        } else
            stalls = 0;
    }
    return cost <= B;
}

static bool nn_from_start(int start, int mode) {
    reset_build();
    if (EL[start] > 1 || ER[start] < 1 || rem[start] != 0) return false;
    place_build(0, start);
    for (int idx = 1; idx < n; idx++) {
        int pos1 = idx + 1;
        int best = -1;
        double bk = 1e300;
        int last = ord[idx - 1];
        for (int a = 0; a < n; a++) {
            if (usedA[a]) continue;
            if (ER[a] < pos1) return false;
            if (rem[a] || EL[a] > pos1) continue;
            double k = cand_key(a, last, pos1, mode);
            if (k < bk) {
                bk = k;
                best = a;
            }
        }
        if (best < 0) return false;
        place_build(idx, best);
    }
    load_ord();
    return true;
}

static void construct(double deadline) {
    for (int mode : {0, 4}) {
        if (!greedy(mode, false)) continue;
        if (cost > B) repair_budget(min(deadline, elapsed() + 0.08));
        if (cost <= B && feasible_solution(p, nullptr)) {
            hill_adjacent(2);
            remember_start();
        }
    }
    int ids[MAXN], ns = 0;
    for (int a = 0; a < n; a++)
        if (EL[a] <= 1 && ER[a] >= 1 && base_indeg[a] == 0) ids[ns++] = a;
    std::sort(ids, ids + ns, [](int a, int b) {
        double ka = cand_key(a, -1, 1, 2);
        double kb = cand_key(b, -1, 1, 2);
        if (ka != kb) return ka < kb;
        return a < b;
    });
    int cap = ns < 96 ? ns : 96;
    for (int s = 0; s < cap && elapsed() < deadline && !time_up(); s++) {
        // Mode 1 walks the best collaboration/risk edge. Trying every feasible
        // start is what reconstructs a planted path: the right start then
        // never wants to leave it.
        if (!nn_from_start(ids[s], 1)) continue;
        if (cost > B) {
            if (s < 8) repair_budget(min(deadline, elapsed() + 0.03));
            else
                continue;
        }
        if (cost <= B && feasible_solution(p, nullptr)) remember_start();
    }
    if (haveBest) {
        load_best();
        hill_adjacent(3);
        remember_start();
    }
    int attempt = 0;
    while (attempt < 8 && elapsed() < deadline && !time_up() && !haveBest) {
        int mode = attempt % 4;
        bool grasp = true;
        bool ok = greedy(mode, grasp);
        if (!ok && (attempt % 4) == 3 && elapsed() + 0.04 < deadline) {
            ok = run_dfs(mode, min(6, max(2, 18 / max(1, n / 40))), 80000);
        }
        if (ok) {
            if (cost > B) repair_budget(min(deadline, elapsed() + 0.10));
            if (cost <= B && feasible_solution(p, nullptr)) {
                if (trace)
                    std::fprintf(stderr, "construct %d mode %d before-hill cost %lld G %.2f E %.3f\n", attempt, mode,
                                 cost, G, Esum);
                hill_adjacent(4);
                remember_start();
                if (trace)
                    std::fprintf(stderr, "construct %d mode %d after-hill cost %lld G %.2f E %.3f best %.4f\n", attempt,
                                 mode, cost, G, Esum, bestPoints);
            } else if (trace) {
                std::fprintf(stderr, "construct %d mode %d infeasible cost %lld B %lld\n", attempt, mode, cost, B);
            }
        } else if (trace) {
            std::fprintf(stderr, "construct %d mode %d failed to place\n", attempt, mode);
        }
        attempt++;
        if (haveBest && attempt >= 10 && nstarts >= 2) break;
    }
    if (!haveBest && elapsed() < min(deadline + 0.25, TL * 0.75)) {
        for (int mode = 0; mode < 4 && !haveBest && !time_up(); mode++) {
            if (run_dfs(mode, n <= 40 ? 8 : 4, n <= 80 ? 250000 : 80000)) {
                if (cost > B) repair_budget(elapsed() + 0.15);
                if (cost <= B && feasible_solution(p, nullptr)) {
                    hill_adjacent(6);
                    remember_start();
                }
            }
        }
    }
}

static double dpv[1 << MAXW][MAXW];
static int parDP[1 << MAXW][MAXW];
static int sumOmask[1 << MAXW];

static bool dp_reorder(const int* slots, int W) {
    if (W < 2 || W > MAXW || time_up()) return false;
    dp_calls++;
    int local[MAXW];
    int loc_of[MAXN];
    std::memset(loc_of, -1, sizeof(loc_of));
    unsigned char in_set[MAXN] = {};
    for (int s = 0; s < W; s++) {
        local[s] = p[slots[s]];
        loc_of[local[s]] = s;
        in_set[local[s]] = 1;
    }
    uint32_t allow[MAXW], need[MAXW];
    for (int k = 0; k < W; k++) {
        int a = local[k];
        allow[k] = 0;
        need[k] = 0;
        for (int s = 0; s < W; s++) {
            int position = slots[s];
            int pos1 = position + 1;
            if (pos1 < EL[a] || pos1 > ER[a]) continue;
            bool ok = true;
            for (int u : preds[a])
                if (!in_set[u] && posOf[u] >= position) {
                    ok = false;
                    break;
                }
            if (!ok) continue;
            for (int v : succs[a])
                if (!in_set[v] && posOf[v] <= position) {
                    ok = false;
                    break;
                }
            if (ok) allow[k] |= 1u << s;
        }
        for (int u : preds[a])
            if (loc_of[u] >= 0) need[k] |= 1u << loc_of[u];
    }
    long long origPrefix[MAXW], gapPin[MAXW], fixedBefore[MAXW];
    origPrefix[0] = Olen[local[0]];
    for (int s = 1; s < W; s++) origPrefix[s] = origPrefix[s - 1] + Olen[local[s]];
    for (int s = 0; s + 1 < W; s++) {
        long long ps = 0;
        for (int pos = slots[s] + 1; pos < slots[s + 1]; pos++) ps += pin[p[pos]];
        gapPin[s] = ps;
    }
    gapPin[W - 1] = 0;
    for (int s = 0; s < W; s++) {
        long long removedBefore = s ? origPrefix[s - 1] : 0;
        fixedBefore[s] = (long long)prefO[slots[s]] - removedBefore;
    }
    sumOmask[0] = 0;
    for (uint32_t m = 1; m < (1u << W); m++) {
        int b = __builtin_ctz(m);
        sumOmask[m] = sumOmask[m ^ (1u << b)] + Olen[local[b]];
    }
    int states = 1 << W;
    for (int m = 0; m < states; m++)
        for (int j = 0; j < W; j++) {
            dpv[m][j] = -1e100;
            parDP[m][j] = -2;
        }
    double alpha = 1.0 / max(1e-9, Qsum + G);
    double invB = 1.0 / (double)B;
    const double beta = 0.002;
    auto edge = [&](int src, int dst) -> double {
        if (src < 0) return 0.0;
        return alpha * S[src][dst] - beta * risk[src][dst];
    };
    for (int k = 0; k < W; k++) {
        if ((allow[k] & 1u) == 0 || need[k]) continue;
        int a = local[k];
        int slotPos = slots[0];
        long long T = L0 + fixedBefore[0];
        double val = -(double)((long long)pin[a] * T) * invB;
        val += edge(slotPos > 0 ? p[slotPos - 1] : -1, a);
        bool adj_next = (W > 1 && slots[1] == slotPos + 1);
        if (!adj_next && slotPos + 1 < n) val += edge(a, p[slotPos + 1]);
        long long extra = ((long long)Olen[a] - origPrefix[0]) * gapPin[0];
        val -= (double)extra * invB;
        dpv[1u << k][k] = val;
        parDP[1u << k][k] = -1;
    }
    for (int mask = 1; mask < states; mask++) {
        int s = __builtin_popcount((unsigned)mask);
        if (s >= W) continue;
        int firstLast=0,lastEnd=W;
        // Across a gap, incoming edges depend on the fixed neighbor, so only
        // the best state for this mask can matter, irrespective of last node.
        if(slots[s-1]+1!=slots[s]){
            int best=-1;double value=-1e100;
            for(int last=0;last<W;last++)if(dpv[mask][last]>value){value=dpv[mask][last];best=last;}
            if(best<0)continue;firstLast=best;lastEnd=best+1;
        }
        for (int last = firstLast; last < lastEnd; last++) {
            if ((mask & (1 << last)) == 0) continue;
            double base = dpv[mask][last];
            if (base < -1e90) continue;
            for (int nxt = 0; nxt < W; nxt++) {
                if (mask & (1 << nxt)) continue;
                if ((allow[nxt] & (1u << s)) == 0) continue;
                if ((need[nxt] & (uint32_t)mask) != need[nxt]) continue;
                int a = local[nxt];
                int slotPos = slots[s];
                long long T = L0 + fixedBefore[s] + sumOmask[mask];
                double val = base - (double)((long long)pin[a] * T) * invB;
                bool adj_prev = slots[s - 1] + 1 == slotPos;
                if (adj_prev) val += edge(local[last], a);
                else if (slotPos > 0) val += edge(p[slotPos - 1], a);
                bool adj_next = (s + 1 < W && slots[s + 1] == slotPos + 1);
                if (!adj_next && slotPos + 1 < n) val += edge(a, p[slotPos + 1]);
                long long newSum = (long long)sumOmask[mask] + Olen[a];
                long long extra = (newSum - origPrefix[s]) * gapPin[s];
                val -= (double)extra * invB;
                uint32_t nm = (uint32_t)mask | (1u << nxt);
                if (val > dpv[nm][nxt]) {
                    dpv[nm][nxt] = val;
                    parDP[nm][nxt] = last;
                }
            }
        }
    }
    uint32_t full = (1u << W) - 1;
    int bestLast = -1;
    double bestv = -1e90;
    for (int last = 0; last < W; last++)
        if (dpv[full][last] > bestv) {
            bestv = dpv[full][last];
            bestLast = last;
        }
    if (bestLast < 0) return false;
    int seq[MAXW];
    uint32_t msk = full;
    int last = bestLast;
    for (int s = W - 1; s >= 0; s--) {
        seq[s] = last;
        int pl = parDP[msk][last];
        msk ^= 1u << last;
        last = pl;
    }
    bool same = true;
    for (int s = 0; s < W; s++)
        if (local[seq[s]] != p[slots[s]]) same = false;
    if (same) return false;
    int np[MAXN];
    std::memcpy(np, p, (size_t)n * sizeof(int));
    for (int s = 0; s < W; s++) np[slots[s]] = local[seq[s]];
    Eval e = evaluate(np);
    if (e.cost > B) return false;
    if (!feasible_solution(np, nullptr)) return false;
    if (log_obj(e.G, e.E, e.cost) <= log_obj(G, Esum, cost) + 1e-12) return false;
    std::memcpy(p, np, (size_t)n * sizeof(int));
    rebuild_state_from_perm();
    consider();
    dp_impr++;
    return true;
}

struct Move {
    int type, i, j, k;
    long long nc;
    double ng, ne;
};

static int sample_span() {
    int lim = max(1, n - 1);
    int roll = rng_int(100);
    if (roll < 48) return 1;
    if (roll < 78) return 1 + rng_int(min(8, lim));
    if (roll < 93) return 1 + rng_int(min(32, lim));
    return 1 + rng_int(lim);
}

static bool propose(Move& mv) {
    int r = rng_int(100);
    if (r < 30) {
        int i = rng_int(n);
        int sp = sample_span();
        int j = i + (rng_int(2) ? sp : -sp);
        if (j < 0 || j >= n) j = rng_int(n);
        if (j == i) return false;
        mv.type = 0;
        mv.i = i;
        mv.j = j;
        return eval_relocate(i, j, mv.nc, mv.ng, mv.ne, true);
    }
    if (r < 52 && n >= 3) {
        // Order-preserving exchange of two adjacent blocks. One side stays short
        // so precedence chains are not reversed, which a segment reversal would do.
        int a, b, c;
        if (rng_int(2) == 0) {
            a = rng_int(n - 2);
            int span = 1 + rng_int(min(10, n - a - 1));
            b = a + span;
            if (b >= n) return false;
            c = b + 1 + rng_int(n - b);
        } else {
            c = 2 + rng_int(n - 1);
            int span = 1 + rng_int(min(10, c - 1));
            b = c - span;
            if (b <= 0) return false;
            a = rng_int(b);
        }
        mv.type = 3;
        mv.i = a;
        mv.j = b;
        mv.k = c;
        return eval_blocks(a, b, c, mv.nc, mv.ng, mv.ne, true);
    }
    if (r < 66) {
        if (n < 2) return false;
        int i = rng_int(n - 1);
        mv.type = 1;
        mv.i = i;
        mv.j = i + 1;
        return eval_swap(i, i + 1, mv.nc, mv.ng, mv.ne, true);
    }
    if (r < 78) {
        int i = rng_int(n), j = rng_int(n);
        if (i > j) std::swap(i, j);
        if (i == j) return false;
        mv.type = 1;
        mv.i = i;
        mv.j = j;
        return eval_swap(i, j, mv.nc, mv.ng, mv.ne, true);
    }
    if (r < 90) {
        if (n < 2) return false;
        int len = 2 + rng_int(min(12, n - 1));
        if (len > n) return false;
        int L = rng_int(n - len + 1);
        mv.type = 2;
        mv.i = L;
        mv.j = L + len - 1;
        return eval_reverse(L, L + len - 1, mv.nc, mv.ng, mv.ne, true);
    }
    int i = rng_int(n);
    int a = p[i];
    if (!topOutN[a]) return false;
    int b = topOut[a][rng_int(topOutN[a])];
    int pb = posOf[b];
    int j = (pb > i) ? i + 1 : i;
    if (j == pb || j < 0 || j >= n) return false;
    mv.type = 0;
    mv.i = pb;
    mv.j = j;
    return eval_relocate(pb, j, mv.nc, mv.ng, mv.ne, true);
}

static void apply_blocks(int a, int b, int c, long long nc, double ng, double ne) {
    std::rotate(p + a, p + b, p + c);
    for (int t = a; t < c; t++) posOf[p[t]] = t;
    cost = nc;
    G = ng;
    Esum = ne;
    build_pref_range(a,c-1);
    commits++;
    if (strict || (commits % 2000) == 0) full_sync();
}

static void apply_move(const Move& mv) {
    if (mv.type == 0) apply_relocate(mv.i, mv.j, mv.nc, mv.ng, mv.ne);
    else if (mv.type == 1) apply_swap(mv.i, mv.j, mv.nc, mv.ng, mv.ne);
    else if (mv.type == 3) apply_blocks(mv.i, mv.j, mv.k, mv.nc, mv.ng, mv.ne);
    else
        apply_reverse(mv.i, mv.j, mv.nc, mv.ng, mv.ne);
}

static void kick(int K) {
    for (int k = 0; k < K; k++) {
        for (int t = 0; t < 40; t++) {
            Move mv;
            if (!propose(mv)) continue;
            apply_move(mv);
            break;
        }
    }
}

static double calibrate_temp() {
    double sum = 0;
    int c = 0;
    for (int t = 0; t < 120 && c < 30; t++) {
        Move mv;
        if (!propose(mv)) continue;
        double d = log_obj(mv.ng, mv.ne, mv.nc) - log_obj(G, Esum, cost);
        if (d < 0) {
            sum += -d;
            c++;
        }
    }
    if (!c) return 0.02;
    return (sum / c) / 0.7;
}

static void random_dp_round() {
    if (n < 2 || time_up()) return;
    int slots[MAXW];
    int W;
    int kind = rng_int(5);
    int cap = n <= 80 ? 12 : 10;
    if (kind == 0 && n >= 4) {
        int worst = 0;
        double wv = 1e300;
        double wR = 0.002 * max(1.0, Qsum + G);
        for (int i = 0; i + 1 < n; i++) {
            double v = S[p[i]][p[i + 1]] - wR * risk[p[i]][p[i + 1]];
            if (v < wv) {
                wv = v;
                worst = i;
            }
        }
        W = min(n, min(cap, 8 + rng_int(4)));
        int L = worst - W / 2;
        if (L < 0) L = 0;
        if (L + W > n) L = n - W;
        for (int s = 0; s < W; s++) slots[s] = L + s;
    } else if (kind <= 2) {
        W = min(n, min(cap, 6 + rng_int(max(1, min(6, n - 1)))));
        if (W < 2) return;
        int L = rng_int(n - W + 1);
        for (int s = 0; s < W; s++) slots[s] = L + s;
    } else {
        W = min(n, min(cap, 6 + rng_int(max(1, min(6, n - 1)))));
        if (W < 2) return;
        int pick[MAXN];
        for (int i = 0; i < n; i++) pick[i] = i;
        for (int i = 0; i < W; i++) {
            int j = i + rng_int(n - i);
            std::swap(pick[i], pick[j]);
        }
        std::sort(pick, pick + W);
        for (int s = 0; s < W; s++) slots[s] = pick[s];
    }
    dp_reorder(slots, W);
}

static void sa_from_current(double slice_end, double T0) {
    long long iter = 0;
    int stagn = 0;
    double boost = 0;
    double t_begin = elapsed();
    double cooled=T0;
    while(true){
        if((iter&255)==0){
            double now=elapsed();if(now>=slice_end||now>=TL)break;
            double prog=(now-t_begin)/max(1e-6,slice_end-t_begin);
            prog=max(0.,min(1.,prog));cooled=T0*std::pow(1e-4,prog);
        }
        double temp=cooled;
        if (boost > temp) temp = boost;
        boost *= 0.9992;
        Move mv;
        attempts++;
        bool improved = false;
        if (propose(mv)) {
            double oldL = log_obj(G, Esum, cost);
            double newL = log_obj(mv.ng, mv.ne, mv.nc);
            double d = newL - oldL;
            bool take = false;
            if (mv.nc <= B) {
                if (d >= 1e-15) take = true;
                else if (temp > 1e-12) {
                    double z = d / temp;
                    if (z > -50.0 && rng_double() < std::exp(z)) take = true;
                }
            }
            if (take) {
                apply_move(mv);
                accepts++;
                double now = log_obj(G, Esum, cost);
                if (now > oldL + 1e-15) improved = true;
                consider();
            }
        }
        stagn = improved ? 0 : stagn + 1;
        iter++;
        if ((iter % 8000) == 0) {
            random_dp_round();
            if ((iter % 24000) == 0) build_tops();
        }
        if (stagn >= 22000) {
            if (haveBest) load_best();
            kick(2 + rng_int(8));
            boost = max(boost, T0 * 0.45);
            stagn = 0;
            consider();
        }
        if (trace && (iter % 250000) == 0) {
            std::fprintf(stderr,
                         "t %.3f iter %lld best %.6f cur %.6f temp %.4g acc %lld/%lld dp %lld/%lld\n", elapsed(),
                         iter, bestPoints, points_of(G, Esum, cost), temp, accepts, attempts, dp_impr, dp_calls);
        }
    }
}

static void search() {
    if (!haveBest && nstarts == 0) return;
    if (nstarts == 0 && haveBest) {
        std::memcpy(starts[0], bestp, (size_t)n * sizeof(int));
        startLog[0] = bestLog;
        nstarts = 1;
    }
    int orderS[3] = {0, 1, 2};
    for (int i = 0; i < nstarts; i++)
        for (int j = i + 1; j < nstarts; j++)
            if (startLog[orderS[j]] > startLog[orderS[i]]) std::swap(orderS[i], orderS[j]);
    double t_end = TL - 0.04;
    double t_begin = elapsed();
    if (t_begin >= t_end) return;
    double share[3];
    if (nstarts <= 1) {
        share[0] = 1;
    } else if (nstarts == 2) {
        share[0] = 0.65;
        share[1] = 0.35;
    } else {
        share[0] = 0.50;
        share[1] = 0.30;
        share[2] = 0.20;
    }
    double acc = t_begin;
    for (int s = 0; s < nstarts && !time_up(); s++) {
        acc += (t_end - t_begin) * share[s];
        load_start(orderS[s]);
        if (cost > B) continue;
        build_tops();
        hill_adjacent(2);
        consider();
        double T0 = calibrate_temp();
        sa_from_current(acc, T0);
    }
}

static void polish() {
    if (!haveBest) return;
    load_best();
    build_tops();
    int guard = 0;
    while (!time_up() && elapsed() < TL - 0.01 && guard < 4) {
        double before = bestLog;
        hill_adjacent(min(n + 2, 40));
        int samples = n <= 140 ? -1 : 36;
        if (elapsed() + 0.35 < TL && n <= 220) samples = -1;
        hill_relocate(1, samples);
        int rounds = n >= 300 ? 4 : 8;
        for (int k = 0; k < rounds && !time_up(); k++) random_dp_round();
        guard++;
        if (bestLog <= before + 1e-15) break;
    }
    if (haveBest) load_best();
}

static void solve_instance() {
    haveBest = false;
    bestLog = -1e300;
    bestPoints = -1;
    proved = false;
    nstarts = 0;
    attempts = accepts = commits = dp_calls = dp_impr = 0;
    uint64_t seed = 0x6a09e667f3bcc909ULL ^ ((uint64_t)n << 32) ^ (uint64_t)B ^ (uint64_t)L0 * 0x9e3779b97f4a7c15ULL;
    if (const char* s = std::getenv("SEED")) seed ^= std::strtoull(s, nullptr, 10);
    else
        seed ^= (uint64_t)clock();
    if (!seed) seed = 1;
    rng_state = seed;

    preprocess();
    if (n == 1) {
        p[0] = 0;
        rebuild_state_from_perm();
        consider();
        return;
    }
    if (n <= 11) {
        double end = elapsed() + min(1.2, max(0.08, TL * 0.50));
        exact_search(end);
        if (proved) return;
    }
    const char* phase = std::getenv("PHASE");
    double cdead = min(TL * 0.42, elapsed() + (n >= 250 ? 1.15 : 0.55));
    construct(cdead);
    if (phase && std::strcmp(phase, "construct") == 0) {
        if (haveBest) load_best();
        return;
    }
    search();
    polish();
    if (haveBest) load_best();
}

static void print_best() {
    if (!haveBest) {
        for (int i = 0; i < n; i++) std::printf("%d%c", i + 1, i + 1 == n ? '\n' : ' ');
        std::fprintf(stderr, "warning: no feasible solution\n");
        return;
    }
    long long c = 0;
    if (!feasible_solution(bestp, &c))
        std::fprintf(stderr, "warning: best failed validation cost %lld budget %lld\n", c, B);
    for (int i = 0; i < n; i++) std::printf("%d%c", bestp[i] + 1, i + 1 == n ? '\n' : ' ');
    if (trace) {
        std::fprintf(stderr,
                     "points %.10f cost %lld G %.6f E %.6f attempts %lld accepts %lld dp %lld/%lld elapsed %.3f proved %d\n",
                     bestPoints, bestCost, bestG, bestE, attempts, accepts, dp_impr, dp_calls, elapsed(), (int)proved);
    }
}

static int failures = 0;
static void expect(bool cond, const char* msg) {
    if (!cond) {
        std::fprintf(stderr, "FAIL %s\n", msg);
        failures++;
    } else
        std::fprintf(stderr, "ok %s\n", msg);
}

static void clear_edges() { edges.clear(); }

static void test_samples() {
    clear_edges();
    n = 4;
    L0 = 10;
    B = 150;
    double Qs[4] = {20, 18, 25, 15};
    int Os[4] = {4, 2, 6, 1};
    int pins[4] = {1, 3, 2, 1};
    int pouts[4] = {2, 1, 1, 1};
    double Ss[4][4] = {{0, 3, 15, 2}, {8, 0, 7, 1}, {4, 5, 0, 12}, {1, 1, 1, 0}};
    double Rs[4][4] = {{0, 0.08, 0.04, 0.10}, {0.03, 0, 0.06, 0.09}, {0.07, 0.05, 0, 0.02}, {0.10, 0.10, 0.10, 0}};
    Qsum = 0;
    for (int i = 0; i < 4; i++) {
        Qv[i] = Qs[i];
        Qsum += Qv[i];
        Olen[i] = Os[i];
        pin[i] = pins[i];
        pout[i] = pouts[i];
        for (int j = 0; j < 4; j++) {
            S[i][j] = Ss[i][j];
            risk[i][j] = Rs[i][j];
        }
    }
    int perm1[4] = {1, 0, 2, 3};
    Eval e1 = evaluate(perm1);
    expect(e1.cost == 113, "sample1 cost 113");
    expect(std::fabs(e1.points - 14.07149) < 5e-4, "sample1 points");
    std::fprintf(stderr, "  sample1 points %.8f\n", e1.points);

    n = 3;
    L0 = 1;
    B = 302;
    Qsum = 0;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) S[i][j] = risk[i][j] = 0;
    Qv[0] = 1;
    Olen[0] = 100;
    pin[0] = 1;
    pout[0] = 1;
    Qv[1] = 0;
    Olen[1] = 0;
    pin[1] = 100;
    pout[1] = 1;
    Qv[2] = 0;
    Olen[2] = 0;
    pin[2] = 100;
    pout[2] = 1;
    Qsum = 1;
    int perm2[3] = {1, 2, 0};
    Eval e2 = evaluate(perm2);
    expect(e2.cost == 301, "sample2 cost 301");
    expect(std::fabs(e2.points - 0.18363) < 5e-4, "sample2 points");
    std::fprintf(stderr, "  sample2 points %.8f\n", e2.points);
}

static void permute_relocate(const int* src, int* dst, int i, int j) {
    if (j > i) {
        for (int t = 0; t < i; t++) dst[t] = src[t];
        for (int t = i; t < j; t++) dst[t] = src[t + 1];
        dst[j] = src[i];
        for (int t = j + 1; t < n; t++) dst[t] = src[t];
    } else {
        for (int t = 0; t < j; t++) dst[t] = src[t];
        dst[j] = src[i];
        for (int t = j + 1; t <= i; t++) dst[t] = src[t - 1];
        for (int t = i + 1; t < n; t++) dst[t] = src[t];
    }
}

static void test_deltas() {
    rng_state = 42;
    n = 10;
    L0 = 7;
    edges.clear();
    Qsum = 0;
    for (int i = 0; i < n; i++) {
        Qv[i] = 1 + (i % 5);
        Qsum += Qv[i];
        Olen[i] = (i * 3) % 17;
        pin[i] = 1 + (i % 7);
        pout[i] = 1 + (i % 4);
        origL[i] = 1;
        origR[i] = n;
        for (int j = 0; j < n; j++) {
            S[i][j] = (i == j) ? 0 : (double)((i * 17 + j * 3) % 50);
            risk[i][j] = (i == j) ? 0 : (double)((i + j) % 10) / 20.0;
        }
    }
    for (int k = 0; k + 1 < n; k += 3) edges.push_back({k, k + 1});
    for (int i = 0; i < n; i++) {
        origL[i] = max(1, (i + 1) - 3);
        origR[i] = min(n, (i + 1) + 3);
    }
    preprocess();
    for (int i = 0; i < n; i++) p[i] = i;
    rebuild_state_from_perm();
    B = cost * 3 + 100;
    strict = true;
    int bad = 0;
    for (int trial = 0; trial < 250; trial++) {
        int i = rng_int(n), j = rng_int(n);
        if (i == j) continue;
        long long nc;
        double ng, ne;
        bool ok = eval_relocate(i, j, nc, ng, ne, false);
        int tmp[MAXN];
        permute_relocate(p, tmp, i, j);
        Eval e = evaluate(tmp);
        if (!ok) continue;
        if (e.cost != nc || std::fabs(e.G - ng) > 1e-6 || std::fabs(e.E - ne) > 1e-6) bad++;
        if (ok && nc <= B && feasible_solution(tmp, nullptr)) {
            apply_relocate(i, j, nc, ng, ne);
        }
    }
    for (int trial = 0; trial < 120; trial++) {
        int i = rng_int(n), j = rng_int(n);
        if (i == j) continue;
        if (i > j) std::swap(i, j);
        long long nc;
        double ng, ne;
        bool ok = eval_swap(i, j, nc, ng, ne, false);
        int tmp[MAXN];
        std::memcpy(tmp, p, (size_t)n * sizeof(int));
        std::swap(tmp[i], tmp[j]);
        Eval e = evaluate(tmp);
        if (!ok) continue;
        if (e.cost != nc || std::fabs(e.G - ng) > 1e-6 || std::fabs(e.E - ne) > 1e-6) bad++;
        if (nc <= B && feasible_solution(tmp, nullptr)) apply_swap(i, j, nc, ng, ne);
    }
    for (int trial = 0; trial < 80; trial++) {
        int len = 2 + rng_int(min(6, n - 1));
        int L = rng_int(n - len + 1);
        int R = L + len - 1;
        long long nc;
        double ng, ne;
        bool ok = eval_reverse(L, R, nc, ng, ne, false);
        int tmp[MAXN];
        std::memcpy(tmp, p, (size_t)n * sizeof(int));
        int a = L, b = R;
        while (a < b) {
            std::swap(tmp[a], tmp[b]);
            a++;
            b--;
        }
        Eval e = evaluate(tmp);
        if (!ok) continue;
        if (e.cost != nc || std::fabs(e.G - ng) > 1e-6 || std::fabs(e.E - ne) > 1e-6) bad++;
    }
    for (int trial = 0; trial < 80; trial++) {
        if (n < 3) break;
        int a = rng_int(n - 2);
        int b = a + 1 + rng_int(min(5, n - a - 1));
        int c = b + 1 + rng_int(n - b);
        long long nc;
        double ng, ne;
        bool ok = eval_blocks(a, b, c, nc, ng, ne, false);
        int tmp[MAXN];
        std::memcpy(tmp, p, (size_t)n * sizeof(int));
        std::rotate(tmp + a, tmp + b, tmp + c);
        Eval e = evaluate(tmp);
        if (!ok) continue;
        if (e.cost != nc || std::fabs(e.G - ng) > 1e-6 || std::fabs(e.E - ne) > 1e-6) bad++;
        else if (nc <= B && !feasible_solution(tmp, nullptr)) bad++;
        if (ok && nc <= B && feasible_solution(tmp, nullptr)) apply_blocks(a, b, c, nc, ng, ne);
    }
    strict = false;
    expect(bad == 0, "move deltas match full evaluation");
    if (bad) std::fprintf(stderr, "  delta mismatches %d\n", bad);
}

static void test_smith() {
    n = 18;
    L0 = 4;
    edges.clear();
    Qsum = 0;
    for (int i = 0; i < n; i++) {
        Qv[i] = 3;
        Qsum += Qv[i];
        Olen[i] = i + 1;
        pin[i] = 10;
        pout[i] = 1;
        origL[i] = 1;
        origR[i] = n;
        for (int j = 0; j < n; j++) S[i][j] = risk[i][j] = 0;
    }
    preprocess();
    for (int i = 0; i < n; i++) p[i] = n - 1 - i;
    rebuild_state_from_perm();
    int id[MAXN];
    for (int i = 0; i < n; i++) id[i] = i;
    long long smith = evaluate(id).cost;
    B = cost;
    strict = true;
    hill_adjacent(n + 5);
    strict = false;
    expect(cost == smith, "adjacent hill reaches Smith order");
    if (cost != smith) std::fprintf(stderr, "  cost %lld smith %lld\n", cost, smith);
}

static void test_dp_path() {
    n = 6;
    L0 = 1;
    B = 1000000000LL;
    edges.clear();
    Qsum = 0;
    for (int i = 0; i < n; i++) {
        Qv[i] = 1;
        Qsum += 1;
        Olen[i] = 0;
        pin[i] = 1;
        pout[i] = 1;
        origL[i] = 1;
        origR[i] = n;
        for (int j = 0; j < n; j++) S[i][j] = risk[i][j] = 0;
    }
    for (int i = 0; i + 1 < n; i++) S[i][i + 1] = 100;
    preprocess();
    for (int i = 0; i < n; i++) p[i] = n - 1 - i;
    rebuild_state_from_perm();
    int slots[6] = {0, 1, 2, 3, 4, 5};
    dp_reorder(slots, 6);
    expect(G >= 399.0, "window DP recovers the planted path");
    std::fprintf(stderr, "  dp G %.3f\n", G);
}

static void test_unique_and_exact() {
    // Unique position windows: the backbone is the only feasible order.
    rng_state = 7;
    n = 15;
    L0 = 3;
    edges.clear();
    Qsum = 0;
    int backbone[MAXN];
    for (int i = 0; i < n; i++) backbone[i] = i;
    for (int i = 0; i < n; i++) {
        int j = i + (int)(rng() % (uint64_t)(n - i));
        std::swap(backbone[i], backbone[j]);
    }
    for (int i = 0; i < n; i++) {
        Qv[i] = 2;
        Qsum += Qv[i];
        Olen[i] = 1 + (i % 5);
        pin[i] = 1 + (i % 4);
        pout[i] = 1;
        for (int j = 0; j < n; j++) {
            S[i][j] = (i == j) ? 0 : 10;
            risk[i][j] = 0;
        }
    }
    for (int k = 0; k < n; k++) {
        int a = backbone[k];
        origL[a] = k + 1;
        origR[a] = k + 1;
    }
    for (int k = 0; k + 1 < n; k++)
        if ((k % 2) == 0) edges.push_back({backbone[k], backbone[k + 1]});
    t0 = clock();
    TL = 0.45;
    solve_instance();
    bool match = haveBest;
    for (int i = 0; i < n && match; i++)
        if (bestp[i] != backbone[i]) match = false;
    expect(match, "width-0 instance recovers the only feasible order");

    // Exact DFS versus brute force on a small open instance.
    n = 7;
    L0 = 5;
    edges.clear();
    Qsum = 0;
    for (int i = 0; i < n; i++) {
        Qv[i] = 1 + i;
        Qsum += Qv[i];
        Olen[i] = (i * 3) % 9;
        pin[i] = 1 + (i % 5);
        pout[i] = 1;
        origL[i] = 1;
        origR[i] = n;
        for (int j = 0; j < n; j++) {
            S[i][j] = (i == j) ? 0 : (double)((i * 5 + j * 2) % 40);
            risk[i][j] = (i == j) ? 0 : (double)((i + 2 * j) % 7) / 30.0;
        }
    }
    edges.push_back({0, 3});
    edges.push_back({1, 4});
    origL[2] = 2;
    origR[2] = 5;
    t0 = clock();
    TL = 1.5;
    solve_instance();
    expect(proved, "n=7 search finishes the exact enumeration");
    int perm[7];
    for (int i = 0; i < 7; i++) perm[i] = i;
    double brute = -1;
    do {
        bool ok = true;
        int ps[7];
        for (int i = 0; i < 7; i++) {
            ps[perm[i]] = i;
            if (i + 1 < origL[perm[i]] || i + 1 > origR[perm[i]]) ok = false;
        }
        if (ps[0] >= ps[3] || ps[1] >= ps[4]) ok = false;
        if (!ok) continue;
        Eval e = evaluate(perm);
        if (e.cost <= B && e.points > brute) brute = e.points;
    } while (std::next_permutation(perm, perm + 7));
    expect(haveBest && std::fabs(bestPoints - brute) < 1e-6, "n=7 matches brute-force optimum");
}

static void test_scattered_exact(){
    n=12;L0=1;B=1000000000LL;edges.clear();Qsum=120;
    for(int a=0;a<n;a++){Qv[a]=10;Olen[a]=0;pin[a]=pout[a]=1;origL[a]=1;origR[a]=n;
        for(int b=0;b<n;b++){S[a][b]=a==b?0:(a*13+b*37+a*b*7)%101;risk[a][b]=0;}}
    preprocess();haveBest=false;t0=clock();TL=5;
    for(int kind=0;kind<2;kind++){
        for(int a=0;a<n;a++)p[a]=a;rebuild_state_from_perm();
        int slots[6]={0,2,4,6,8,10};if(kind){slots[1]=1;slots[2]=3;slots[3]=4;}
        int ids[6];for(int k=0;k<6;k++)ids[k]=p[slots[k]];
        int candidate[MAXN];for(int a=0;a<n;a++)candidate[a]=p[a];double optimum=-1;
        do{for(int k=0;k<6;k++)candidate[slots[k]]=ids[k];optimum=max(optimum,evaluate(candidate).G);}while(std::next_permutation(ids,ids+6));
        dp_reorder(slots,6);expect(std::fabs(G-optimum)<1e-8,kind?"mixed-slot DP matches exhaustive optimum":"scattered-slot DP matches exhaustive optimum");
    }
}

static int self_test() {
    failures = 0;
    strict = false;
    test_samples();
    test_deltas();
    test_smith();
    test_dp_path();
    test_unique_and_exact();
    test_scattered_exact();
    if (failures) {
        std::fprintf(stderr, "SELFTEST FAIL %d\n", failures);
        return 1;
    }
    std::fprintf(stderr, "SELFTEST PASS\n");
    return 0;
}

int main(int argc, char** argv) {
    t0 = clock();
    if (const char* e = std::getenv("TL")) TL = std::atof(e);
    if (const char* e = std::getenv("TRACE")) trace = e[0] == '1';
    if (argc > 1 && std::strcmp(argv[1], "--self-test") == 0) return self_test();
    if (!read_input()) return 0;
    solve_instance();
    print_best();
    return 0;
}
