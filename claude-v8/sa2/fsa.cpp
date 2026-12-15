// fsa.cpp : fast cold-start annealer for CF 2291A (sa2 lab, 15 Dec 2026, written from scratch).
// usage: fsa < in > out
// env: SA_T seconds (1.9), SA_SEED, SA_INIT start-order file, SA_T0 SA_T1 (S-point temps), SA_D (or-opt distance),
//      SA_DG (guided max distance), SA_K (partner list), SA_PG SA_PS (prob guided / swap), SA_Q (final quench share)
// Objective F = ln(Q+G) - C/B - .002E, worked in S-units: dG - kC dV - kR dE with kC=(Q+G)/B, kR=.002(Q+G).
// State: ord[1..n] (1-based positions, ord[0]=ord[n+1]=dummy n with zero links), prefix sums PO/PP over positions.
// Every move is a block exchange [a,b)[b,c) -> [b,c)[a,b) (or a non-adjacent swap), O(1) delta, O(block) feasibility.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static char *ib; static size_t ip = 0, il = 0;
static double rdD() { while (ip < il && (ib[ip] <= ' ')) ip++; char *e; double v = strtod(ib + ip, &e); ip = e - ib; return v; }
static ll rdL() { return llround(rdD()); }
static uint64_t rs = 0x9E3779B97F4A7C15ULL;
static inline uint64_t xr() { rs ^= rs << 7; rs ^= rs >> 9; return rs; }
static inline uint32_t rnd(uint32_t k) { return (uint32_t)(((xr() >> 32) * (uint64_t)k) >> 32); }
static double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }
static double envd(const char *k, double d) { const char *v = getenv(k); return v ? atof(v) : d; }

int n, m, N1; ll L0, Bud, Cconst, Vmax;
double Qsum;
vector<ll> O, Pin, Pout; vector<int> lw, rw; vector<float> S, R, W;
vector<vector<int>> succ, pred;
vector<int> ord, pos; vector<ll> PO, PP; vector<int> slR, slL; // slR[k]=rw-k, slL[k]=k-lw at position k
vector<vector<int>> topS, topP;
bool anyWin = false, anyPrec = false;
ll curV; double curG, curE;

static inline float Wl(int a, int b) { return W[(size_t)a * N1 + b]; }
void fullStat(const vector<int> &od, ll &V, double &G, double &E) { // od 1-based with dummies
    V = 0; G = 0; E = 0; ll ctx = 0;
    for (int k = 1; k <= n; k++) { int a = od[k]; V += Pin[a] * ctx; ctx += O[a]; if (k < n) { G += S[(size_t)a * N1 + od[k + 1]]; E += R[(size_t)a * N1 + od[k + 1]]; } }
}
double Fof(ll V, double G, double E) { return log(Qsum + G) - (double)(Cconst + V) / Bud - 0.002 * E; }
double pointsOf(ll V, double G, double E) { double U = Qsum + 100.0 * (n - 1); return 100.0 * (Qsum + G) / U * exp(-(double)(Cconst + V) / Bud) * exp(-0.002 * E); }
bool valid(const vector<int> &od) {
    vector<int> p(n, -1); for (int k = 1; k <= n; k++) { int a = od[k]; if (a < 0 || a >= n || p[a] >= 0) return false; p[a] = k; }
    for (int a = 0; a < n; a++) if (p[a] < lw[a] || p[a] > rw[a]) return false;
    for (int a = 0; a < n; a++) for (int b : succ[a]) if (p[a] >= p[b]) return false;
    ll V; double G, E; fullStat(od, V, G, E); return Cconst + V <= Bud;
}
void setW() { double kR = 0.002 * (Qsum + curG); for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) W[(size_t)a * N1 + b] = S[(size_t)a * N1 + b] - (float)kR * R[(size_t)a * N1 + b]; }
void rebuild(int lo, int hi) { for (int k = lo; k <= hi; k++) { int a = ord[k]; pos[a] = k; PO[k + 1] = PO[k] + O[a]; PP[k + 1] = PP[k] + Pin[a]; slR[k] = rw[a] - k; slL[k] = k - lw[a]; } }

// construction: tightened windows, Smith-first greedy with link choice, deadline-count safety; fallback EDF
vector<int> construct(bool pureEDF, int band) {
    vector<int> lt(lw), rt(rw), indeg(n), topo, q;
    for (int a = 0; a < n; a++) indeg[a] = pred[a].size();
    for (int a = 0; a < n; a++) if (!indeg[a]) q.push_back(a);
    for (size_t h = 0; h < q.size(); h++) { int a = q[h]; topo.push_back(a); for (int b : succ[a]) if (--indeg[b] == 0) q.push_back(b); }
    for (int a : topo) for (int b : succ[a]) lt[b] = max(lt[b], lt[a] + 1);
    for (int h = n - 1; h >= 0; h--) { int a = topo[h]; for (int b : succ[a]) rt[a] = min(rt[a], rt[b] - 1); }
    vector<int> od(n + 2, n), done(n, 0); for (int a = 0; a < n; a++) indeg[a] = pred[a].size();
    vector<int> cnt(n + 2);
    int last = n;
    for (int k = 1; k <= n; k++) {
        vector<int> av; int minr = INT_MAX;
        for (int a = 0; a < n; a++) if (!done[a] && !indeg[a] && lt[a] <= k) { av.push_back(a); minr = min(minr, rt[a]); }
        if (av.empty()) { for (int a = 0; a < n; a++) if (!done[a] && !indeg[a]) { av.push_back(a); minr = min(minr, rt[a]); } }
        int pick = -1;
        auto edf = [&]() { int b = -1; for (int a : av) if (b < 0 || rt[a] < rt[b] || (rt[a] == rt[b] && O[a] * Pin[b] < O[b] * Pin[a])) b = a; return b; };
        if (pureEDF || minr <= k) pick = edf();
        else {
            sort(av.begin(), av.end(), [&](int x, int y) { return O[x] * Pin[y] < O[y] * Pin[x]; });
            // deadline counts of unplaced
            fill(cnt.begin(), cnt.end(), 0); for (int a = 0; a < n; a++) if (!done[a]) cnt[min(max(rt[a], 0), n + 1)]++;
            vector<int> pre(n + 2); { int s = 0; for (int d = 0; d <= n + 1; d++) { s += cnt[d]; pre[d] = s; } }
            double bw = -1e30;
            for (int h = 0; h < (int)av.size() && h < band; h++) {
                int a = av[h]; bool ok = true; // after placing a at k, unplaced with rt<=d must fit in positions k+1..d
                for (int d = k; d <= n; d++) { int c = pre[d] - (rt[a] <= d ? 1 : 0); if (c > d - k) { ok = false; break; } }
                if (!ok) continue;
                double w = (last < n ? Wl(last, a) : 0) - 2.0 * h;
                if (w > bw) bw = w, pick = a;
            }
            if (pick < 0) pick = edf();
        }
        od[k] = pick; done[pick] = 1; last = pick; for (int b : succ[pick]) indeg[b]--;
    }
    return od;
}

int main() {
    { string s((istreambuf_iterator<char>(cin)), istreambuf_iterator<char>()); il = s.size(); ib = (char *)malloc(il + 1); memcpy(ib, s.data(), il); ib[il] = 0; }
    double t0 = now();
    n = (int)rdL(); L0 = rdL(); Bud = rdL(); N1 = n + 1;
    vector<double> Qv(n); O.resize(n + 1); Pin.resize(n + 1); Pout.resize(n + 1);
    for (int i = 0; i < n; i++) { Qv[i] = rdD(); O[i] = rdL(); Pin[i] = rdL(); Pout[i] = rdL(); }
    O[n] = 0; Pin[n] = 0;
    S.assign((size_t)N1 * N1, 0.f); R.assign((size_t)N1 * N1, 0.f); W.assign((size_t)N1 * N1, 0.f);
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) S[(size_t)i * N1 + j] = (float)rdD();
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) R[(size_t)i * N1 + j] = (float)rdD();
    m = (int)rdL(); succ.assign(n + 1, {}); pred.assign(n + 1, {});
    for (int k = 0; k < m; k++) { int a = (int)rdL() - 1, b = (int)rdL() - 1; succ[a].push_back(b); pred[b].push_back(a); }
    anyPrec = m > 0;
    lw.assign(n + 1, 0); rw.assign(n + 1, n + 1);
    for (int i = 0; i < n; i++) { lw[i] = (int)rdL(); rw[i] = (int)rdL(); if (lw[i] > 1 || rw[i] < n) anyWin = true; }
    lw[n] = -1000000; rw[n] = 1000000;
    Qsum = 0; for (int i = 0; i < n; i++) Qsum += Qv[i];
    Cconst = 0; for (int i = 0; i < n; i++) Cconst += Pout[i] * O[i] + Pin[i] * L0;
    Vmax = Bud - Cconst;
    if (n == 1) { puts("1"); return 0; }
    double TL = envd("SA_T", 1.9);
    if (getenv("SA_SEED")) { rs ^= (uint64_t)atoll(getenv("SA_SEED")) * 0xD1B54A32D192ED03ULL; for (int i = 0; i < 10; i++) xr(); }
    double T0 = envd("SA_T0", 8), T1 = envd("SA_T1", 0.3);
    int D = (int)envd("SA_D", 40), DG = (int)envd("SA_DG", 150), K = (int)envd("SA_K", 8);
    double KCM = envd("SA_KCM", 1.0); double PG = envd("SA_PG", 0.5), PS = envd("SA_PS", 0.1), QSH = envd("SA_Q", 0.0);
    int verbose = (int)envd("SA_V", 1);

    ord.assign(n + 2, n); pos.assign(n + 1, 0); PO.assign(n + 3, 0); PP.assign(n + 3, 0); slR.assign(n + 2, 1 << 29); slL.assign(n + 2, 1 << 29);
    bool have = false;
    if (const char *f = getenv("SA_INIT")) { ifstream in(f); vector<int> od(n + 2, n); bool ok = true; for (int k = 1; k <= n; k++) { int a; if (!(in >> a)) { ok = false; break; } od[k] = a - 1; } if (ok && valid(od)) { ord = od; have = true; } else if (verbose) fprintf(stderr, "init invalid\n"); }
    if (!have) { vector<int> od = construct(false, (int)envd("SA_BAND", 6)); if (valid(od)) ord = od, have = true; }
    if (!have) { vector<int> od = construct(true, 1); if (valid(od)) ord = od, have = true; else if (verbose) fprintf(stderr, "EDF start invalid\n"); ord = od; }
    ord[0] = n; ord[n + 1] = n;
    rebuild(1, n);
    fullStat(ord, curV, curG, curE);
    setW();
    // partner lists by W (restricted to window-compatible agents)
    topS.assign(n, {}); topP.assign(n, {});
    {
        vector<int> c; c.reserve(n);
        for (int a = 0; a < n; a++) {
            c.clear(); for (int b = 0; b < n; b++) if (b != a && lw[b] <= rw[a] + 1 && lw[a] <= rw[b] + 1) c.push_back(b);
            int k = min<int>(K, c.size());
            partial_sort(c.begin(), c.begin() + k, c.end(), [&](int x, int y) { return Wl(a, x) > Wl(a, y); }); topS[a].assign(c.begin(), c.begin() + k);
            partial_sort(c.begin(), c.begin() + k, c.end(), [&](int x, int y) { return Wl(x, a) > Wl(y, a); }); topP[a].assign(c.begin(), c.begin() + k);
        }
    }
    double QG = Qsum + curG, kC = QG / Bud, kCe = kC * KCM;
    double startF = Fof(curV, curG, curE), startP = pointsOf(curV, curG, curE);
    vector<int> best = ord; double bestF = startF;
    double curFS = 0, bestFS = 0; // linear S-unit tracker relative to last resync
    const int LT = 1 << 16; static float lgt[1 << 16]; for (int i = 0; i < LT; i++) lgt[i] = (float)log((i + 0.5) / LT);
    double tS = now(), tE = t0 + TL, span = max(0.02, tE - tS);
    double T = T0, lT0 = log(T0), lT1 = log(T1);
    ll it = 0, acc = 0, nfeas = 0; ll cntG = 0, accG = 0, accS = 0, accO = 0;
    double thr = 0; // current acceptance threshold (negative); delta must be >= thr
    // --- block exchange [a,b)[b,c): a<b<c, 1<=a, c<=n+1
    auto tryBX = [&](int a, int b, int c) -> int {
        int xa = ord[a - 1], ya = ord[a], xb = ord[b - 1], yb = ord[b], xc = ord[c - 1], yc = ord[c];
        float dl = Wl(xa, yb) + Wl(xc, ya) + Wl(xb, yc) - Wl(xa, ya) - Wl(xb, yb) - Wl(xc, yc);
        ll OA = PO[b] - PO[a], PA = PP[b] - PP[a], OB = PO[c] - PO[b], PB = PP[c] - PP[b];
        ll dV = PA * OB - PB * OA;
        double d = (double)dl - kCe * (double)dV;
        if (d < thr) return 0;
        if (curV + dV > Vmax) return 0;
        int la = b - a, lb = c - b;
        nfeas++;
        if (anyWin) {
            for (int k = a; k < b; k++) if (slR[k] < lb) return 0;
            for (int k = b; k < c; k++) if (slL[k] < la) return 0;
        }
        if (anyPrec) {
            if (la <= lb) { for (int k = a; k < b; k++) for (int v : succ[ord[k]]) { int p = pos[v]; if (p >= b && p < c) return 0; } }
            else { for (int k = b; k < c; k++) for (int u : pred[ord[k]]) { int p = pos[u]; if (p >= a && p < b) return 0; } }
        }
        // apply
        rotate(ord.begin() + a, ord.begin() + b, ord.begin() + c);
        rebuild(a, c - 1);
        curV += dV; curG += (double)(S[(size_t)xa * N1 + yb] + S[(size_t)xc * N1 + ya] + S[(size_t)xb * N1 + yc] - S[(size_t)xa * N1 + ya] - S[(size_t)xb * N1 + yb] - S[(size_t)xc * N1 + yc]);
        curE += (double)(R[(size_t)xa * N1 + yb] + R[(size_t)xc * N1 + ya] + R[(size_t)xb * N1 + yc] - R[(size_t)xa * N1 + ya] - R[(size_t)xb * N1 + yb] - R[(size_t)xc * N1 + yc]);
        curFS += d; acc++;
        return 1;
    };
    // swap positions p<q, q-p>=2
    auto trySW = [&](int p, int q) -> int {
        int i = ord[p], j = ord[q], pp_ = ord[p - 1], pn = ord[p + 1], qp = ord[q - 1], qn = ord[q + 1];
        float dl = Wl(pp_, j) + Wl(j, pn) + Wl(qp, i) + Wl(i, qn) - Wl(pp_, i) - Wl(i, pn) - Wl(qp, j) - Wl(j, qn);
        ll OM = PO[q] - PO[p + 1], PM = PP[q] - PP[p + 1];
        ll dV = Pin[i] * (OM + O[j]) - Pin[j] * (OM + O[i]) + PM * (O[j] - O[i]);
        double d = (double)dl - kCe * (double)dV;
        if (d < thr) return 0;
        if (curV + dV > Vmax) return 0;
        nfeas++;
        if (anyWin) { if (q > rw[i] || p < lw[j]) return 0; }
        if (anyPrec) { for (int v : succ[i]) if (pos[v] <= q) return 0; for (int u : pred[j]) if (pos[u] >= p) return 0; }
        swap(ord[p], ord[q]); rebuild(p, q);
        curV += dV;
        auto s4 = [&](vector<float> &M) { return (double)(M[(size_t)pp_ * N1 + j] + M[(size_t)j * N1 + pn] + M[(size_t)qp * N1 + i] + M[(size_t)i * N1 + qn] - M[(size_t)pp_ * N1 + i] - M[(size_t)i * N1 + pn] - M[(size_t)qp * N1 + j] - M[(size_t)j * N1 + qn]); };
        curG += s4(S); curE += s4(R); curFS += d; acc++;
        return 1;
    };
    // create link u->v by a block exchange with one random free cut
    auto makeLink = [&](int u, int v) -> int {
        int pu = pos[u], pv = pos[v];
        if (pv == pu + 1) return 0;
        if (pv > pu + 1) {
            if (pv - pu > DG) return 0;
            if (xr() & 1) { int c = pv + 1 + rnd(min(4, n + 1 - pv)); return tryBX(pu + 1, pv, c); } // pull v's block back
            else { int a = pu - rnd(min(3, pu)); return tryBX(a, pu + 1, pv); } // push u's block forward
        } else {
            if (pu - pv > DG) return 0;
            // A=[pv,x) B=[x,pu+1): result u then v ; x in (pv, pu]
            int x; if (xr() & 1) x = pu - rnd(min(3, pu - pv)); else x = pv + 1 + rnd(min(3, pu - pv));
            return tryBX(pv, x, pu + 1);
        }
    };
    int nextChk = 0; double frac = 0;
    double tQ = 1.0 - QSH;
    while (true) {
        if (--nextChk < 0) {
            nextChk = 255;
            double tn = now(); if (tn >= tE) break;
            frac = (tn - tS) / span;
            double f2 = min(1.0, frac / tQ);
            T = frac >= tQ ? 1e-9 : exp(lT0 + (lT1 - lT0) * f2);
            kCe = kC * (KCM + (1.0 - KCM) * min(1.0, frac / 0.8));
        }
        it++;
        thr = T * lgt[xr() & (LT - 1)];
        uint32_t r = rnd(1000);
        if (r < PG * 1000) {
            cntG++;
            int x = rnd(n), y; uint32_t k = rnd(topS[x].size());
            if (xr() & 1) { y = topS[x][k]; accG += makeLink(x, y); } else { y = topP[x][k]; accG += makeLink(y, x); }
        } else if (r < (PG + PS) * 1000) {
            int p = 1 + rnd(n), d = 2 + rnd(D); int q = p + d; if (q > n) continue;
            accS += trySW(p, q);
        } else {
            int len = 1 + (rnd(8) < 5 ? 0 : rnd(3)), p = 1 + rnd(n); if (p + len > n + 1) continue;
            int d = 1 + rnd(D);
            if (xr() & 1) { int c = p + len + d; if (c > n + 1) continue; accO += tryBX(p, p + len, c); }
            else { int a = p - d; if (a < 1) continue; accO += tryBX(a, p, p + len); }
        }
        if (curFS > bestFS + 1e-9) { // candidate best: verify exactly
            ll V; double G, E; fullStat(ord, V, G, E); double cF = Fof(V, G, E);
            if (cF > bestF) { bestF = cF; best = ord; }
            bestFS = curFS + (bestF - cF) * QG;
        }
        if ((it & ((1 << 18) - 1)) == 0) { // re-anchor linear tracker to exact F
            ll V; double G, E; fullStat(best, V, G, E); double bF = Fof(V, G, E);
            fullStat(ord, V, G, E); double cF = Fof(V, G, E);
            if (cF > bF) { best = ord; bF = cF; }
            bestF = bF; QG = Qsum + curG; kC = QG / Bud;
            bestFS = (bF - cF) * QG; curFS = 0;
            setW();
        }
    }
    { ll V; double G, E; fullStat(best, V, G, E); double bF = Fof(V, G, E); fullStat(ord, V, G, E); if (Fof(V, G, E) > bF) best = ord; }
    if (!valid(best)) { if (verbose) fprintf(stderr, "BEST INVALID\n"); }
    ll V; double G, E; fullStat(best, V, G, E);
    if (verbose) fprintf(stderr, "n %d it %lld (%.1f M/s) acc %lld feas %lld | G %lld acc %lld S %lld O %lld | start %.4f -> %.4f  C/B %.4f G/l %.2f E/l %.3f\n",
                n, it, it / 1e6 / (now() - tS), acc, nfeas, cntG, accG, accS, accO, startP, pointsOf(V, G, E), (double)(Cconst + V) / Bud, G / (n - 1), E / (n - 1));
    string out; for (int k = 1; k <= n; k++) { out += to_string(best[k] + 1); out += k < n ? ' ' : '\n'; }
    fputs(out.c_str(), stdout);
}
