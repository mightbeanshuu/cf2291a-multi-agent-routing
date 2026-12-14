// ro.cpp : rollout (Bertsekas) for CF 2291A. Base heuristic = greedy over the next K feasible agents in Smith order,
// value W(last,j) - kC*regret(j); candidates at each step are scored by the EXACT objective of their greedy completion.
// env: RO_K (greedy list, default 12), RO_C (candidates evaluated per step, default 8), RO_T (seconds), RO_V
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }
int n, m; ll L, Bud; vector<ll> o, pin, pout; vector<double> q; vector<int> lw, rw;
vector<float> S, R, W; vector<vector<int>> succ, pred; vector<int> sm, rk; double Qs, kC, kR;
struct St { vector<char> used; vector<int> npred, ord; ll ctx; double G, E; __int128 C; };
// feasibility helpers: agent j available at position p if !used, npred==0, lw<=p+1
static inline bool avail(const St &s, int j, int p) { return !s.used[j] && s.npred[j] == 0 && lw[j] <= p + 1; }
void place(St &s, int j) {
    int last = s.ord.empty() ? -1 : s.ord.back();
    if (last >= 0) { s.G += S[(size_t)last * n + j]; s.E += R[(size_t)last * n + j]; }
    s.C += (__int128)pin[j] * s.ctx + (__int128)pout[j] * o[j]; s.ctx += o[j];
    s.used[j] = 1; s.ord.push_back(j); for (int b : succ[j]) s.npred[b]--;
}
double objective(const St &s) {
    if (s.C > Bud) return -1e18;
    return log(Qs + s.G) - (double)s.C / Bud - 0.002 * s.E;
}
int K = 12;
// candidates for next position, ranked by base value; returns up to cap
void cands(const St &s, vector<pair<double, int>> &out, int cap) {
    out.clear(); int p = s.ord.size(), last = p ? s.ord.back() : -1;
    // forced: any unplaced agent with deadline rw == p+1 must go now
    for (int j = 0; j < n; j++) if (!s.used[j] && rw[j] == p + 1) { if (avail(s, j, p)) out.push_back({1e9, j}); return; }
    // walk Smith order: first K available; regret accumulates over skipped unplaced agents
    double pinSk = 0, oSk = 0; int cnt = 0;
    for (int t = 0; t < n && cnt < K; t++) {
        int j = sm[t]; if (s.used[j]) continue;
        if (avail(s, j, p)) {
            double reg = (double)o[j] * pinSk - (double)pin[j] * oSk; // placing j ahead of skipped agents
            double v = (last >= 0 ? W[(size_t)last * n + j] : 0) - kC * reg;
            out.push_back({v, j}); cnt++;
        }
        pinSk += pin[j]; oSk += o[j];
    }
    if (out.empty()) { for (int j = 0; j < n; j++) if (avail(s, j, p)) { out.push_back({0, j}); break; } }
    if (out.empty()) for (int j = 0; j < n; j++) if (!s.used[j]) { out.push_back({0, j}); break; }
    sort(out.begin(), out.end(), [](auto &a, auto &b) { return a.first > b.first; });
    if ((int)out.size() > cap) out.resize(cap);
}
double greedyComplete(St s) { // copy
    vector<pair<double, int>> c;
    while ((int)s.ord.size() < n) { cands(s, c, 1); place(s, c[0].second); }
    // window check
    for (int k = 0; k < n; k++) { int j = s.ord[k]; if (k + 1 < lw[j] || k + 1 > rw[j]) return -1e18; }
    return objective(s);
}
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    double t0 = now();
    cin >> n >> L >> Bud; q.resize(n); o.resize(n); pin.resize(n); pout.resize(n); Qs = 0;
    for (int i = 0; i < n; i++) { cin >> q[i] >> o[i] >> pin[i] >> pout[i]; Qs += q[i]; }
    S.resize((size_t)n * n); R.resize((size_t)n * n); W.resize((size_t)n * n);
    for (auto &x : S) cin >> x; for (auto &x : R) cin >> x;
    cin >> m; succ.assign(n, {}); pred.assign(n, {});
    for (int k = 0; k < m; k++) { int a, b; cin >> a >> b; a--; b--; succ[a].push_back(b); pred[b].push_back(a); }
    lw.resize(n); rw.resize(n); for (int i = 0; i < n; i++) cin >> lw[i] >> rw[i];
    sm.resize(n); iota(sm.begin(), sm.end(), 0);
    sort(sm.begin(), sm.end(), [&](int a, int b) { return (__int128)o[a] * pin[b] < (__int128)o[b] * pin[a]; });
    rk.resize(n); for (int t = 0; t < n; t++) rk[sm[t]] = t;
    K = getenv("RO_K") ? atoi(getenv("RO_K")) : 12; int NC = getenv("RO_C") ? atoi(getenv("RO_C")) : 8;
    double Gest = getenv("RO_G") ? atof(getenv("RO_G")) : 80.0 * (n - 1);
    for (int it = 0; it < 3; it++) { // fixed-point on the linearisation point using the greedy result
        kC = (Qs + Gest) / Bud; kR = 0.002 * (Qs + Gest);
        for (size_t i = 0; i < (size_t)n * n; i++) W[i] = S[i] - (float)kR * R[i];
        St s0{vector<char>(n, 0), vector<int>(n), {}, L, 0, 0, 0};
        for (int j = 0; j < n; j++) s0.npred[j] = pred[j].size();
        vector<pair<double, int>> c; St g = s0; while ((int)g.ord.size() < n) { cands(g, c, 1); place(g, c[0].second); }
        Gest = g.G; if (getenv("RO_V")) cerr << "greedy it " << it << " obj " << objective(g) << " G " << g.G << "\n";
    }
    int BW = getenv("BR_W") ? atoi(getenv("BR_W")) : 20, RM = getenv("BR_M") ? atoi(getenv("BR_M")) : 0;
    St s0{vector<char>(n, 0), vector<int>(n), {}, L, 0, 0, 0};
    for (int j2 = 0; j2 < n; j2++) s0.npred[j2] = pred[j2].size();
    struct BS { St st; double bv; };
    vector<BS> beam{{s0, 0}};
    vector<pair<double, int>> c; St s = s0;
    for (int d = 0; d < n; d++) {
        struct Ch { double key, bv; int par, j; };
        vector<Ch> ch;
        for (int b = 0; b < (int)beam.size(); b++) { cands(beam[b].st, c, NC); for (auto &pr : c) { double bvv = beam[b].bv + (pr.first > 1e8 ? 0 : pr.first); ch.push_back({bvv, bvv, b, pr.second}); } }
        sort(ch.begin(), ch.end(), [](const Ch &a, const Ch &b) { return a.key > b.key; });
        if (RM > 0) { int lim = min<int>(RM, ch.size()); for (int k = 0; k < lim; k++) { St t = beam[ch[k].par].st; place(t, ch[k].j); ch[k].key = 1e6 + greedyComplete(t) * 1e3; } sort(ch.begin(), ch.end(), [](const Ch &a, const Ch &b) { return a.key > b.key; }); }
        vector<BS> nb; for (int k = 0; k < (int)ch.size() && (int)nb.size() < BW; k++) { St t = beam[ch[k].par].st; place(t, ch[k].j); nb.push_back({t, ch[k].bv}); }
        beam.swap(nb);
    }
    double bo = -1e300; for (auto &b : beam) { bool ok = true; for (int k = 0; k < n; k++) { int jj = b.st.ord[k]; if (k + 1 < lw[jj] || k + 1 > rw[jj]) ok = false; } double v = ok ? objective(b.st) : -1e300; if (v > bo) bo = v, s = b.st; }
    if (getenv("RO_V")) cerr << "rollout obj " << objective(s) << " G " << s.G << " C/B " << (double)s.C / Bud << " E " << s.E << " t " << now() - t0 << "\n";
    for (int k = 0; k < n; k++) cout << s.ord[k] + 1 << (k + 1 < n ? ' ' : '\n');
}
