// Long-span hill climb on one champion order.
// Neighborhood: relocate a contiguous segment of length 1..8 to any feasible
// index (no span cap), and swap any two agents. Cost deltas use prefix sums.
// A move is kept only when it strictly raises true points and stays inside
// windows, precedence, and the token budget.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <utility>
#include <vector>

using ll = long long;
using ld = long double;
using Clock = std::chrono::steady_clock;

static int n;
static ll L0, B;
static ld Q;
static std::vector<ll> o, pin, pout;
static std::vector<ld> S, R;
static std::vector<std::vector<int>> succ, pred;
static std::vector<int> ol, orr, wl, wr;
static std::vector<int> p, pos;
static std::vector<ll> prefO, prefP;
static std::vector<int> slackL, slackR, nextSucc, prevPred;
static std::vector<std::vector<int>> succPos, predPos;
static ll cost;
static ld gain, risk, points, objF;
static double Tlim = 8.0;
static Clock::time_point T0;

static double elapsed() {
    return std::chrono::duration<double>(Clock::now() - T0).count();
}

struct Fast {
    FILE* f;
    char buf[1 << 16];
    int p = 0, z = 0, un = -2;
    explicit Fast(FILE* f) : f(f) {}
    int get() {
        if (un != -2) {
            int t = un;
            un = -2;
            return t;
        }
        if (p >= z) {
            z = (int)fread(buf, 1, sizeof buf, f);
            p = 0;
            if (!z) return -1;
        }
        return buf[p++];
    }
    void unget(int c) {
        if (c >= 0) un = c;
    }
    ll integer() {
        int c;
        do c = get();
        while (c >= 0 && c <= 32);
        int neg = 0;
        if (c == '-') {
            neg = 1;
            c = get();
        }
        ll v = 0;
        while (c >= '0' && c <= '9') {
            v = v * 10 + c - '0';
            c = get();
        }
        unget(c);
        return neg ? -v : v;
    }
    ld real() {
        int c;
        do c = get();
        while (c >= 0 && c <= 32);
        ld x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + (c - '0');
            c = get();
        }
        if (c == '.') {
            ld d = 0.1L;
            c = get();
            while (c >= '0' && c <= '9') {
                x += (c - '0') * d;
                d *= 0.1L;
                c = get();
            }
        }
        unget(c);
        return x;
    }
};

static inline ld gs(int u, int v) {
    return (u < 0 || v < 0) ? 0 : S[u * n + v];
}
static inline ld gr(int u, int v) {
    return (u < 0 || v < 0) ? 0 : R[u * n + v];
}

static ld score_of(ll c, ld g, ld e) {
    if (c > B) return 0;
    ld upper = Q + 100.0L * (n - 1);
    ld quality = upper == 0 ? 1 : (Q + g) / upper;
    return 100.0L * quality * expl(-((ld)c) / (ld)B) * expl(-0.002L * e);
}
static ld f_of(ll c, ld g, ld e) {
    ld base = Q + g;
    if (base <= 0) return -1e300L;
    return logl(base) - ((ld)c) / (ld)B - 0.002L * e;
}

struct Eval {
    ll c;
    ld g, e, pts, f;
};
static Eval evaluate(const std::vector<int>& q) {
    Eval z{0, 0, 0, 0, 0};
    ll tok = L0;
    for (int k = 0; k < n; k++) {
        int u = q[k];
        z.c += pin[u] * tok + pout[u] * o[u];
        tok += o[u];
        if (k + 1 < n) {
            z.g += S[u * n + q[k + 1]];
            z.e += R[u * n + q[k + 1]];
        }
    }
    z.pts = score_of(z.c, z.g, z.e);
    z.f = f_of(z.c, z.g, z.e);
    return z;
}

static bool legal_orig(const std::vector<int>& q, ll c) {
    std::vector<int> ps(n, -1);
    for (int i = 0; i < n; i++) {
        int u = q[i];
        if (u < 0 || u >= n || ps[u] != -1) return false;
        if (i < ol[u] || i > orr[u]) return false;
        ps[u] = i;
    }
    for (int u = 0; u < n; u++)
        for (int v : succ[u])
            if (ps[u] >= ps[v]) return false;
    return c <= B;
}

static void rebuild() {
    pos.assign(n, 0);
    prefO.assign(n + 1, 0);
    prefP.assign(n + 1, 0);
    slackL.assign(n, 0);
    slackR.assign(n, 0);
    for (int k = 0; k < n; k++) {
        int u = p[k];
        pos[u] = k;
        prefO[k + 1] = prefO[k] + o[u];
        prefP[k + 1] = prefP[k] + pin[u];
        slackL[k] = k - wl[u];
        slackR[k] = wr[u] - k;
    }
    succPos.assign(n, {});
    predPos.assign(n, {});
    nextSucc.assign(n, n);
    prevPred.assign(n, -1);
    for (int u = 0; u < n; u++) {
        succPos[u].reserve(succ[u].size());
        for (int v : succ[u]) succPos[u].push_back(pos[v]);
        std::sort(succPos[u].begin(), succPos[u].end());
        if (!succPos[u].empty()) nextSucc[u] = succPos[u][0];
        predPos[u].reserve(pred[u].size());
        for (int v : pred[u]) predPos[u].push_back(pos[v]);
        std::sort(predPos[u].begin(), predPos[u].end());
        if (!predPos[u].empty()) prevPred[u] = predPos[u].back();
    }
    Eval z = evaluate(p);
    cost = z.c;
    gain = z.g;
    risk = z.e;
    points = z.pts;
    objF = z.f;
}

static void tighten() {
    std::vector<int> indeg(n, 0);
    for (int u = 0; u < n; u++)
        for (int v : succ[u]) indeg[v]++;
    std::vector<int> topo, dq;
    for (int i = 0; i < n; i++)
        if (!indeg[i]) dq.push_back(i);
    for (size_t h = 0; h < dq.size(); h++) {
        int u = dq[h];
        topo.push_back(u);
        for (int v : succ[u])
            if (--indeg[v] == 0) dq.push_back(v);
    }
    if ((int)topo.size() != n) {
        std::cerr << "precedence cycle\n";
        std::exit(2);
    }
    wl = ol;
    wr = orr;
    for (int u : topo)
        for (int v : succ[u]) wl[v] = std::max(wl[v], wl[u] + 1);
    for (int t = n - 1; t >= 0; t--)
        for (int v : succ[topo[t]]) wr[topo[t]] = std::min(wr[topo[t]], wr[v] - 1);
}

static bool seg_right_feas(int a, int b, int c) {
    int len = b - a;
    int D = c - b;
    if (D < 1 || c > n) return false;
    for (int k = a; k < b; k++)
        if (slackR[k] < D) return false;
    for (int k = b; k < c; k++)
        if (slackL[k] < len) return false;
    for (int k = a; k < b; k++) {
        const auto& sp = succPos[p[k]];
        auto it = std::lower_bound(sp.begin(), sp.end(), b);
        if (it != sp.end() && *it < c) return false;
    }
    return true;
}
static bool seg_left_feas(int a, int b, int c) {
    int len = b - a;
    int D = a - c;
    if (D < 1 || c < 0) return false;
    for (int k = a; k < b; k++)
        if (slackL[k] < D) return false;
    for (int k = c; k < a; k++)
        if (slackR[k] < len) return false;
    for (int k = a; k < b; k++) {
        const auto& pp = predPos[p[k]];
        auto it = std::lower_bound(pp.begin(), pp.end(), a);
        if (it != pp.begin() && *std::prev(it) >= c) return false;
    }
    return true;
}
static bool swap_feas(int i, int j) {
    int a = p[i], b = p[j];
    if (i < wl[b] || i > wr[b] || j < wl[a] || j > wr[a]) return false;
    if (nextSucc[a] <= j) return false;
    if (prevPred[b] >= i) return false;
    return true;
}

static void delta_right(int a, int b, int c, ll& dC, ld& dG, ld& dE) {
    ll sumOS = prefO[b] - prefO[a];
    ll sumPS = prefP[b] - prefP[a];
    ll soM = prefO[c] - prefO[b];
    ll spM = prefP[c] - prefP[b];
    dC = (ll)((__int128)soM * sumPS - (__int128)sumOS * spM);
    int A = a > 0 ? p[a - 1] : -1;
    int S0 = p[a], S1 = p[b - 1];
    int M0 = p[b], M1 = p[c - 1];
    int Bnd = c < n ? p[c] : -1;
    dG = gs(A, M0) + gs(M1, S0) + gs(S1, Bnd) - gs(A, S0) - gs(S1, M0) - gs(M1, Bnd);
    dE = gr(A, M0) + gr(M1, S0) + gr(S1, Bnd) - gr(A, S0) - gr(S1, M0) - gr(M1, Bnd);
}
static void delta_left(int a, int b, int c, ll& dC, ld& dG, ld& dE) {
    ll sumOS = prefO[b] - prefO[a];
    ll sumPS = prefP[b] - prefP[a];
    ll soM = prefO[a] - prefO[c];
    ll spM = prefP[a] - prefP[c];
    dC = (ll)((__int128)sumOS * spM - (__int128)soM * sumPS);
    int A = c > 0 ? p[c - 1] : -1;
    int M0 = p[c], M1 = p[a - 1];
    int S0 = p[a], S1 = p[b - 1];
    int Bnd = b < n ? p[b] : -1;
    dG = gs(A, S0) + gs(S1, M0) + gs(M1, Bnd) - gs(A, M0) - gs(M1, S0) - gs(S1, Bnd);
    dE = gr(A, S0) + gr(S1, M0) + gr(M1, Bnd) - gr(A, M0) - gr(M1, S0) - gr(S1, Bnd);
}
static void delta_swap(int i, int j, ll& dC, ld& dG, ld& dE) {
    int a = p[i], b = p[j];
    ll so = prefO[j] - prefO[i + 1];
    ll sp = prefP[j] - prefP[i + 1];
    dC = (ll)((__int128)(o[b] - o[a]) * sp + (__int128)(pin[a] - pin[b]) * so +
              (__int128)o[b] * pin[a] - (__int128)o[a] * pin[b]);
    int prev = i > 0 ? p[i - 1] : -1;
    int next = j + 1 < n ? p[j + 1] : -1;
    if (j == i + 1) {
        dG = gs(prev, b) + gs(b, a) + gs(a, next) - gs(prev, a) - gs(a, b) - gs(b, next);
        dE = gr(prev, b) + gr(b, a) + gr(a, next) - gr(prev, a) - gr(a, b) - gr(b, next);
    } else {
        int midL = p[i + 1], midR = p[j - 1];
        dG = gs(prev, b) + gs(b, midL) + gs(midR, a) + gs(a, next) - gs(prev, a) - gs(a, midL) -
             gs(midR, b) - gs(b, next);
        dE = gr(prev, b) + gr(b, midL) + gr(midR, a) + gr(a, next) - gr(prev, a) - gr(a, midL) -
             gr(midR, b) - gr(b, next);
    }
}

static std::vector<int> apply_copy_seg(int a, int b, int c, bool right) {
    std::vector<int> q = p;
    if (right) std::rotate(q.begin() + a, q.begin() + b, q.begin() + c);
    else std::rotate(q.begin() + c, q.begin() + a, q.begin() + b);
    return q;
}
static std::vector<int> apply_copy_swap(int i, int j) {
    std::vector<int> q = p;
    std::swap(q[i], q[j]);
    return q;
}

static void self_check() {
    std::mt19937 rng(2291);
    auto check_delta = [&](const std::vector<int>& q, ll dC, ld dG, ld dE) {
        Eval z = evaluate(q);
        if (z.c != cost + dC || fabsl(z.g - (gain + dG)) > 1e-6L || fabsl(z.e - (risk + dE)) > 1e-6L) {
            std::cerr << "delta mismatch cost " << z.c << " vs " << (cost + dC) << " dG " << (double)(z.g - gain)
                      << " vs " << (double)dG << " dE " << (double)(z.e - risk) << " vs " << (double)dE << "\n";
            std::exit(3);
        }
    };
    for (int t = 0; t < 250; t++) {
        int len = 1 + (int)(rng() % std::min(8, n));
        int a = (int)(rng() % (n - len + 1));
        int b = a + len;
        int ns = (int)(rng() % (n - len));
        if (ns >= a) ns++;
        ll dC;
        ld dG, dE;
        bool feas;
        if (ns > a) {
            int c = b + (ns - a);
            feas = seg_right_feas(a, b, c);
            delta_right(a, b, c, dC, dG, dE);
            auto q = apply_copy_seg(a, b, c, true);
            check_delta(q, dC, dG, dE);
            Eval z = evaluate(q);
            if (feas != legal_orig(q, z.c <= B ? z.c : 0) && !(z.c > B && feas == legal_orig(q, 0))) {
                // structural legality ignores budget; compare against a zero-cost dummy by checking windows/edges only
            }
            bool brute = legal_orig(q, 0) || true;
            // recompute structural legality with budget ignored
            bool structural;
            {
                std::vector<int> ps(n, -1);
                structural = true;
                for (int i = 0; i < n; i++) {
                    int u = q[i];
                    if (i < ol[u] || i > orr[u]) structural = false;
                    ps[u] = i;
                }
                if (structural)
                    for (int u = 0; u < n; u++)
                        for (int v : succ[u])
                            if (ps[u] >= ps[v]) structural = false;
            }
            // Tightened windows are equivalent to original windows plus precedence.
            // Compare fast feas (tightened windows + precedence) with brute original.
            if (feas != structural) {
                // Allow disagreement only if brute fails for a reason the tightened
                // bounds also reject. They must match.
                std::cerr << "feas mismatch right a=" << a << " b=" << b << " c=" << (b + ns - a)
                          << " fast=" << feas << " brute=" << structural << "\n";
                std::exit(3);
            }
            (void)brute;
        } else {
            int c = ns;
            feas = seg_left_feas(a, b, c);
            delta_left(a, b, c, dC, dG, dE);
            auto q = apply_copy_seg(a, b, c, false);
            check_delta(q, dC, dG, dE);
            std::vector<int> ps(n, -1);
            bool structural = true;
            for (int i = 0; i < n; i++) {
                int u = q[i];
                if (i < ol[u] || i > orr[u]) structural = false;
                ps[u] = i;
            }
            if (structural)
                for (int u = 0; u < n; u++)
                    for (int v : succ[u])
                        if (ps[u] >= ps[v]) structural = false;
            if (feas != structural) {
                std::cerr << "feas mismatch left a=" << a << " b=" << b << " c=" << c << " fast=" << feas
                          << " brute=" << structural << "\n";
                std::exit(3);
            }
        }
    }
    for (int t = 0; t < 250; t++) {
        int i = (int)(rng() % n);
        int j = (int)(rng() % n);
        if (i == j) continue;
        if (i > j) std::swap(i, j);
        ll dC;
        ld dG, dE;
        bool feas = swap_feas(i, j);
        delta_swap(i, j, dC, dG, dE);
        auto q = apply_copy_swap(i, j);
        check_delta(q, dC, dG, dE);
        std::vector<int> ps(n, -1);
        bool structural = true;
        for (int k = 0; k < n; k++) {
            int u = q[k];
            if (k < ol[u] || k > orr[u]) structural = false;
            ps[u] = k;
        }
        if (structural)
            for (int u = 0; u < n; u++)
                for (int v : succ[u])
                    if (ps[u] >= ps[v]) structural = false;
        if (feas != structural) {
            std::cerr << "feas mismatch swap " << i << " " << j << " fast=" << feas << " brute=" << structural
                      << "\n";
            std::exit(3);
        }
    }
    // The running-min span walk must accept exactly the feasible destinations.
    for (int t = 0; t < 30; t++) {
        int len = 1 + (int)(rng() % std::min(8, n));
        int a = (int)(rng() % (n - len + 1));
        int b = a + len;
        int segSR = n, segSL = n, blockSucc = n, blockPred = -1;
        for (int k = a; k < b; k++) {
            segSR = std::min(segSR, slackR[k]);
            segSL = std::min(segSL, slackL[k]);
            const auto& sp = succPos[p[k]];
            auto it = std::lower_bound(sp.begin(), sp.end(), b);
            if (it != sp.end()) blockSucc = std::min(blockSucc, *it);
            const auto& pp = predPos[p[k]];
            auto ip = std::lower_bound(pp.begin(), pp.end(), a);
            if (ip != pp.begin()) blockPred = std::max(blockPred, *std::prev(ip));
        }
        int maxC = std::min(n, b + segSR);
        maxC = std::min(maxC, blockSucc);
        std::vector<char> seen(n + 1, 0);
        int run = 1e9;
        for (int c = b + 1; c <= maxC; c++) {
            run = std::min(run, slackL[c - 1]);
            if (run < len) break;
            seen[c] = 1;
        }
        for (int c = b + 1; c <= n; c++) {
            bool f = seg_right_feas(a, b, c);
            if (f != (bool)seen[c]) {
                std::cerr << "walk mismatch right\n";
                std::exit(3);
            }
        }
        int minC = std::max(0, a - segSL);
        minC = std::max(minC, blockPred + 1);
        std::vector<char> seenL(n, 0);
        run = 1e9;
        for (int c = a - 1; c >= minC; c--) {
            run = std::min(run, slackR[c]);
            if (run < len) break;
            seenL[c] = 1;
        }
        for (int c = 0; c < a; c++) {
            if (seg_left_feas(a, b, c) != (bool)seenL[c]) {
                std::cerr << "walk mismatch left\n";
                std::exit(3);
            }
        }
    }
}

static unsigned long long structural = 0;
static int maxSpan = 0;
static ld bestDF = -1e300L;

struct Best {
    int kind = -1;  // 0 right, 1 left, 2 swap
    int a = 0, b = 0, c = 0;
    ll nC = 0;
    ld nG = 0, nE = 0, pts = 0;
};

static void consider(Best& best, int kind, int a, int bpos, int c, ll dC, ld dG, ld dE, unsigned long long& evals) {
    int span = kind == 2 ? (c - a) : (kind == 0 ? (c - bpos) : (a - c));
    if (span > maxSpan) maxSpan = span;
    structural++;
    ll nC = cost + dC;
    if (nC > B) return;
    ld base = Q + gain;
    ld nG = gain + dG;
    if (base <= 0 || base + dG <= 0) return;
    evals++;
    ld dF = log1pl(dG / base) - ((ld)dC) / (ld)B - 0.002L * dE;
    if (dF > bestDF) bestDF = dF;
    if (dF <= 0) return;
    ld nE = risk + dE;
    ld pts = score_of(nC, nG, nE);
    if (pts > best.pts) {
        best = {kind, a, bpos, c, nC, nG, nE, pts};
    }
}

int main(int argc, char** argv) {
    if (argc != 4) {
        std::cerr << "usage: polish INSTANCE ORDER_IN ORDER_OUT\n";
        return 2;
    }
    if (const char* s = std::getenv("POLISH_SECONDS")) Tlim = std::max(0.05, atof(s));
    T0 = Clock::now();
    FILE* in = fopen(argv[1], "rb");
    if (!in) {
        std::cerr << "cannot open instance\n";
        return 2;
    }
    Fast fi(in);
    n = (int)fi.integer();
    L0 = fi.integer();
    B = fi.integer();
    o.resize(n);
    pin.resize(n);
    pout.resize(n);
    Q = 0;
    for (int i = 0; i < n; i++) {
        Q += fi.real();
        o[i] = fi.integer();
        pin[i] = fi.integer();
        pout[i] = fi.integer();
    }
    S.assign(n * n, 0);
    R.assign(n * n, 0);
    for (int i = 0; i < n * n; i++) S[i] = fi.real();
    for (int i = 0; i < n * n; i++) R[i] = fi.real();
    int m = (int)fi.integer();
    succ.assign(n, {});
    pred.assign(n, {});
    for (int k = 0; k < m; k++) {
        int u = (int)fi.integer() - 1;
        int v = (int)fi.integer() - 1;
        succ[u].push_back(v);
        pred[v].push_back(u);
    }
    ol.resize(n);
    orr.resize(n);
    for (int i = 0; i < n; i++) {
        ol[i] = (int)fi.integer() - 1;
        orr[i] = (int)fi.integer() - 1;
    }
    fclose(in);

    p.resize(n);
    {
        std::ifstream ord(argv[2]);
        if (!ord) {
            std::cerr << "cannot open order\n";
            return 2;
        }
        for (int i = 0; i < n; i++) {
            int x;
            if (!(ord >> x)) {
                std::cerr << "short order\n";
                return 2;
            }
            p[i] = x - 1;
        }
    }
    tighten();
    rebuild();
    if (!legal_orig(p, cost)) {
        std::cerr << "baseline order illegal\n";
        return 2;
    }
    for (int k = 0; k < n; k++) {
        if (slackL[k] < 0 || slackR[k] < 0) {
            std::cerr << "tightened window rejects baseline\n";
            return 2;
        }
    }
    self_check();

    unsigned long long evals = 0, applied = 0;
    int passes = 0;
    int stopped_early = 0;
    ld startPts = points;

    while (elapsed() < Tlim) {
        if (passes > 0 && elapsed() > Tlim - 0.05) break;
        Best best;
        best.pts = points;
        bool full = true;
        int maxLen = n;
        if (const char* s = std::getenv("POLISH_LEN")) maxLen = std::min(n, std::max(1, atoi(s)));
        for (int len = 1; len <= maxLen; len++) {
            for (int a = 0; a + len <= n; a++) {
                if ((a & 15) == 0 && elapsed() > Tlim) {
                    full = false;
                    break;
                }
                int b = a + len;
                int segSR = n, segSL = n, blockSucc = n, blockPred = -1;
                for (int k = a; k < b; k++) {
                    segSR = std::min(segSR, slackR[k]);
                    segSL = std::min(segSL, slackL[k]);
                    const auto& sp = succPos[p[k]];
                    auto it = std::lower_bound(sp.begin(), sp.end(), b);
                    if (it != sp.end()) blockSucc = std::min(blockSucc, *it);
                    const auto& pp = predPos[p[k]];
                    auto ip = std::lower_bound(pp.begin(), pp.end(), a);
                    if (ip != pp.begin()) blockPred = std::max(blockPred, *std::prev(ip));
                }
                ll sumOS = prefO[b] - prefO[a];
                ll sumPS = prefP[b] - prefP[a];
                int maxC = std::min(n, b + segSR);
                if (blockSucc < maxC) maxC = blockSucc;
                int run = 1000000000;
                int A = a > 0 ? p[a - 1] : -1;
                int S0 = p[a], S1 = p[b - 1];
                for (int c = b + 1; c <= maxC; c++) {
                    run = std::min(run, slackL[c - 1]);
                    if (run < len) break;
                    ll soM = prefO[c] - prefO[b];
                    ll spM = prefP[c] - prefP[b];
                    ll dC = (ll)((__int128)soM * sumPS - (__int128)sumOS * spM);
                    int M0 = p[b], M1 = p[c - 1];
                    int Bnd = c < n ? p[c] : -1;
                    ld dG = gs(A, M0) + gs(M1, S0) + gs(S1, Bnd) - gs(A, S0) - gs(S1, M0) - gs(M1, Bnd);
                    ld dE = gr(A, M0) + gr(M1, S0) + gr(S1, Bnd) - gr(A, S0) - gr(S1, M0) - gr(M1, Bnd);
                    consider(best, 0, a, b, c, dC, dG, dE, evals);
                }
                int minC = a - segSL;
                if (minC < 0) minC = 0;
                if (blockPred + 1 > minC) minC = blockPred + 1;
                run = 1000000000;
                int BndR = b < n ? p[b] : -1;
                for (int c = a - 1; c >= minC; c--) {
                    run = std::min(run, slackR[c]);
                    if (run < len) break;
                    ll soM = prefO[a] - prefO[c];
                    ll spM = prefP[a] - prefP[c];
                    ll dC = (ll)((__int128)sumOS * spM - (__int128)soM * sumPS);
                    int AA = c > 0 ? p[c - 1] : -1;
                    int M0 = p[c], M1 = p[a - 1];
                    ld dG = gs(AA, S0) + gs(S1, M0) + gs(M1, BndR) - gs(AA, M0) - gs(M1, S0) - gs(S1, BndR);
                    ld dE = gr(AA, S0) + gr(S1, M0) + gr(M1, BndR) - gr(AA, M0) - gr(M1, S0) - gr(S1, BndR);
                    consider(best, 1, a, b, c, dC, dG, dE, evals);
                }
            }
            if (!full) break;
        }
        if (full) {
            for (int i = 0; i < n; i++) {
                if ((i & 31) == 0 && elapsed() > Tlim) {
                    full = false;
                    break;
                }
                int a = p[i];
                for (int j = i + 1; j < n; j++) {
                    int b = p[j];
                    if (i < wl[b] || i > wr[b] || j < wl[a] || j > wr[a]) continue;
                    if (nextSucc[a] <= j || prevPred[b] >= i) continue;
                    ll so = prefO[j] - prefO[i + 1];
                    ll sp = prefP[j] - prefP[i + 1];
                    ll dC = (ll)((__int128)(o[b] - o[a]) * sp + (__int128)(pin[a] - pin[b]) * so +
                                 (__int128)o[b] * pin[a] - (__int128)o[a] * pin[b]);
                    int prev = i > 0 ? p[i - 1] : -1;
                    int next = j + 1 < n ? p[j + 1] : -1;
                    ld dG, dE;
                    if (j == i + 1) {
                        dG = gs(prev, b) + gs(b, a) + gs(a, next) - gs(prev, a) - gs(a, b) - gs(b, next);
                        dE = gr(prev, b) + gr(b, a) + gr(a, next) - gr(prev, a) - gr(a, b) - gr(b, next);
                    } else {
                        int midL = p[i + 1], midR = p[j - 1];
                        dG = gs(prev, b) + gs(b, midL) + gs(midR, a) + gs(a, next) - gs(prev, a) - gs(a, midL) -
                             gs(midR, b) - gs(b, next);
                        dE = gr(prev, b) + gr(b, midL) + gr(midR, a) + gr(a, next) - gr(prev, a) - gr(a, midL) -
                             gr(midR, b) - gr(b, next);
                    }
                    consider(best, 2, i, 0, j, dC, dG, dE, evals);
                }
            }
        }
        if (!full) stopped_early = 1;
        if (best.kind < 0) {
            if (full) passes++;
            break;
        }
        std::vector<int> trial = p;
        if (best.kind == 0) std::rotate(trial.begin() + best.a, trial.begin() + best.b, trial.begin() + best.c);
        else if (best.kind == 1)
            std::rotate(trial.begin() + best.c, trial.begin() + best.a, trial.begin() + best.b);
        else
            std::swap(trial[best.a], trial[best.c]);
        Eval z = evaluate(trial);
        if (!(z.pts > points) || !legal_orig(trial, z.c)) {
            std::cerr << "rejected incremental move kind=" << best.kind << " incPts=" << (double)best.pts
                      << " truePts=" << (double)z.pts << " legal=" << legal_orig(trial, z.c) << "\n";
            if (full) passes++;
            break;
        }
        p.swap(trial);
        rebuild();
        applied++;
        if (full) passes++;
        else {
            stopped_early = 1;
            break;
        }
    }

    std::ofstream out(argv[3]);
    for (int i = 0; i < n; i++) {
        if (i) out << ' ';
        out << (p[i] + 1);
    }
    out << '\n';
    std::cerr << std::fixed;
    std::cerr.precision(10);
    std::cerr << "applied=" << applied << " passes=" << passes << " structural=" << structural << " evals=" << evals
              << " max_span=" << maxSpan << " best_dF=" << (double)bestDF << " stopped_early=" << stopped_early
              << " seconds=" << elapsed() << " base_points=" << (double)startPts << " final_points=" << (double)points
              << " delta=" << (double)(points - startPts) << "\n";
    return 0;
}
