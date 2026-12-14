// ib.cpp : INSERTION beam for CF 2291A (prototype, ignores windows/precedence).
// Agents are inserted one by one in Smith order (o/pin ascending) at any position of a growing partial sequence.
// Exact decomposition: cost = C_smith + sum over inverted pairs (x placed before an earlier-Smith y) of (o_x*pin_y - o_y*pin_x);
// links: inserting x between a,b changes W by W(a,x)+W(x,b)-W(a,b), W = S - kR*R. State value = links - kC*inversion cost (exact).
// env: IB_W (beam width, default 2000), IB_V
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }
int n, m; ll L, Bud; vector<ll> o, pin, pout; vector<double> q; vector<int> lw, rw; vector<float> S, R, W; double Qs;
struct Cand { double v; int par, p; };
vector<int> run(int BW, double Gest, double &objOut) {
    double kR = 0.002 * (Qs + Gest), kC = (Qs + Gest) / (double)Bud;
    for (size_t i = 0; i < (size_t)n * n; i++) W[i] = S[i] - (float)kR * R[i];
    vector<int> sm(n); iota(sm.begin(), sm.end(), 0);
    sort(sm.begin(), sm.end(), [&](int a, int b) { return (__int128)o[a] * pin[b] < (__int128)o[b] * pin[a]; });
    vector<short> cur((size_t)BW * n), nxt((size_t)BW * n); vector<double> val(BW), nval(BW); int cnt = 1;
    cur[0] = sm[0]; val[0] = 0;
    vector<Cand> cs; cs.reserve((size_t)BW * n);
    vector<double> suf(n + 1);
    for (int k = 1; k < n; k++) {
        int x = sm[k]; cs.clear();
        for (int s = 0; s < cnt; s++) {
            const short *sq = &cur[(size_t)s * n];
            // suffix inversion sums: inv(p) = sum_{j>=p} (o_x pin_y - o_y pin_x)
            suf[k] = 0;
            for (int j = k - 1; j >= 0; j--) { int y = sq[j]; suf[j] = suf[j + 1] + (double)o[x] * pin[y] - (double)o[y] * pin[x]; }
            for (int p = 0; p <= k; p++) {
                int a = p > 0 ? sq[p - 1] : -1, b = p < k ? sq[p] : -1;
                double dw = (a >= 0 ? W[(size_t)a * n + x] : 0) + (b >= 0 ? W[(size_t)x * n + b] : 0) - (a >= 0 && b >= 0 ? W[(size_t)a * n + b] : 0);
                cs.push_back({val[s] + dw - kC * suf[p], s, p});
            }
        }
        int keep = min<int>(BW, cs.size());
        if ((int)cs.size() > keep) nth_element(cs.begin(), cs.begin() + keep, cs.end(), [](const Cand &a, const Cand &b) { return a.v > b.v; });
        for (int i = 0; i < keep; i++) {
            const short *sq = &cur[(size_t)cs[i].par * n]; short *d = &nxt[(size_t)i * n]; int p = cs[i].p;
            memcpy(d, sq, p * sizeof(short)); d[p] = x; memcpy(d + p + 1, sq + p, (k - p) * sizeof(short)); nval[i] = cs[i].v;
        }
        cnt = keep; swap(cur, nxt); swap(val, nval);
    }
    // pick the best by the exact objective among the final states
    double bo = -1e300; int bi = 0;
    for (int s = 0; s < cnt; s++) {
        const short *sq = &cur[(size_t)s * n]; ll ctx = L; __int128 C = 0; double G = 0, E = 0;
        for (int k = 0; k < n; k++) { int a = sq[k]; C += (__int128)pin[a] * ctx + (__int128)pout[a] * o[a]; ctx += o[a]; if (k + 1 < n) { G += S[(size_t)a * n + sq[k + 1]]; E += R[(size_t)a * n + sq[k + 1]]; } }
        double ob = C > Bud ? -1e300 : log(Qs + G) - (double)C / Bud - 0.002 * E;
        if (ob > bo) bo = ob, bi = s;
    }
    objOut = bo; vector<int> r(n); for (int k = 0; k < n; k++) r[k] = cur[(size_t)bi * n + k]; return r;
}
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr); double t0 = now();
    cin >> n >> L >> Bud; q.resize(n); o.resize(n); pin.resize(n); pout.resize(n); Qs = 0;
    for (int i = 0; i < n; i++) { cin >> q[i] >> o[i] >> pin[i] >> pout[i]; Qs += q[i]; }
    S.resize((size_t)n * n); R.resize((size_t)n * n); W.resize((size_t)n * n);
    for (auto &x : S) cin >> x; for (auto &x : R) cin >> x;
    cin >> m; for (int k = 0; k < m; k++) { int a, b; cin >> a >> b; }
    lw.resize(n); rw.resize(n); for (int i = 0; i < n; i++) cin >> lw[i] >> rw[i];
    int BW = getenv("IB_W") ? atoi(getenv("IB_W")) : 2000;
    double ob; double G = 85.0 * (n - 1);
    vector<int> r = run(64, G, ob);
    { double g = 0; for (int k = 0; k + 1 < n; k++) g += S[(size_t)r[k] * n + r[k + 1]]; G = g; }
    r = run(BW, G, ob);
    if (getenv("IB_V")) cerr << "obj " << ob << " W " << BW << " t " << now() - t0 << " m " << m << "\n";
    for (int k = 0; k < n; k++) cout << r[k] + 1 << (k + 1 < n ? ' ' : '\n');
}
