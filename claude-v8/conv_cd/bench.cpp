// bench.cpp INSTANCE ORDER [MOVES] : time hbLS scan variants on a fixed order (no moves applied)
#include <bits/stdc++.h>
using namespace std;
static inline uint64_t now_ns() { return chrono::duration_cast<chrono::nanoseconds>(chrono::steady_clock::now().time_since_epoch()).count(); }
static int FIXR = getenv("FIXR") ? 1 : 0; static int NOVAL = getenv("NOVAL") ? 1 : 0;
int n; long long L0, Bl; double Q = 0;
vector<long long> o, pn, po; vector<int> l, r, p, ps; vector<vector<int>> sc, pr;
vector<float> S, R, W, WT, lk; vector<double> PO, PP; vector<float> POf, PPf; vector<int> LP, RP, FL, FR;
int EWD; vector<uint64_t> SUb, PDb; vector<float> gu; const int GM = 16383;
static inline float AMAX(float* v, int m) {
  float a0 = -1e30f, a1 = -1e30f, a2 = -1e30f, a3 = -1e30f; int t = 0;
  for (; t + 4 <= m; t += 4) { a0 = max(a0, v[t]); a1 = max(a1, v[t + 1]); a2 = max(a2, v[t + 2]); a3 = max(a3, v[t + 3]); }
  for (; t < m; t++) a0 = max(a0, v[t]);
  return max(max(a0, a1), max(a2, a3));
}
struct Mv { int i, len; uint64_t seed; };
int main(int argc, char** argv) {
  FILE* f = fopen(argv[1], "r");
  fscanf(f, "%d %lld %lld", &n, &L0, &Bl); o.resize(n); pn.resize(n); po.resize(n);
  for (int i = 0; i < n; i++) { double q; fscanf(f, "%lf %lld %lld %lld", &q, &o[i], &pn[i], &po[i]); Q += q; }
  size_t N = n; S.resize(N * N); R.resize(N * N); W.resize(N * N); WT.resize(N * N);
  for (size_t i = 0; i < N * N; i++) { double x; fscanf(f, "%lf", &x); S[i] = x; }
  for (size_t i = 0; i < N * N; i++) { double x; fscanf(f, "%lf", &x); R[i] = x; }
  int m; fscanf(f, "%d", &m); sc.assign(n, {}); pr.assign(n, {});
  for (int e = 0; e < m; e++) { int u, v; fscanf(f, "%d %d", &u, &v); u--; v--; sc[u].push_back(v); pr[v].push_back(u); }
  l.resize(n); r.resize(n);
  for (int i = 0; i < n; i++) { fscanf(f, "%d %d", &l[i], &r[i]); l[i]--; r[i]--; }
  fclose(f);
  FILE* g = fopen(argv[2], "r"); p.resize(n); ps.resize(n);
  for (int k = 0; k < n; k++) { fscanf(g, "%d", &p[k]); p[k]--; ps[p[k]] = k; }
  fclose(g);
  int MV = argc > 3 ? atoi(argv[3]) : 2000000;
  double G = 0; for (int k = 1; k < n; k++) G += S[p[k - 1] * N + p[k]];
  float lm = .002 * (Q + G);
  for (size_t i = 0; i < N * N; i++) W[i] = S[i] - lm * R[i];
  for (size_t a = 0; a < N; a++) for (size_t b = 0; b < N; b++) WT[b * N + a] = W[a * N + b];
  PO.assign(n + 1, 0); PP.assign(n + 1, 0); POf.assign(n + 1, 0); PPf.assign(n + 1, 0); lk.assign(n + 1, 0);
  LP.resize(n); RP.resize(n); FL.resize(n); FR.resize(n);
  for (int k = 0; k < n; k++) { PO[k + 1] = PO[k] + o[p[k]]; PP[k + 1] = PP[k] + pn[p[k]]; LP[k] = l[p[k]]; RP[k] = r[p[k]]; FL[k] = k - l[p[k]]; FR[k] = r[p[k]] - k; }
  for (int k = 0; k <= n; k++) { POf[k] = PO[k]; PPf[k] = PP[k]; }
  for (int k = 0; k + 1 < n; k++) lk[k] = W[p[k] * N + p[k + 1]];
  bool hasE = m > 0; EWD = (n + 63) / 64; SUb.assign(n * EWD, 0); PDb.assign(n * EWD, 0);
  for (int i = 0; i < n; i++) { for (int u : sc[i]) SUb[i * EWD + (u >> 6)] |= 1ULL << (u & 63); for (int u : pr[i]) PDb[i * EWD + (u >> 6)] |= 1ULL << (u & 63); }
  gu.resize(GM + 1 + 1024);
  { uint64_t y = 12345; for (int i = 0; i <= GM; i++) { y ^= y << 13; y ^= y >> 7; y ^= y << 17; double U = ((y >> 11) + .5) / 9007199254740992.0; gu[i] = -log(-log(U)); } for (int i = 0; i < 1024; i++) gu[GM + 1 + i] = gu[i]; }
  mt19937_64 rng(7); vector<Mv> mv(MV);
  for (auto& z : mv) { int len = 1; while (len < 4 && (rng() & 1)) len++; z.len = len; z.i = rng() % (n - len + 1); z.seed = rng() | 1; }
  const double B = Bl; const double kap = (Q + G) / B; const float T = 8.f; const int DM = 120;
  vector<int> st(n, 0);
  const float* gp = gu.data();
  // ---------------- V0: original
  auto V0 = [&](const Mv& z, int sp) -> int {
    uint64_t x = z.seed; auto rn = [&]() { x ^= x << 7; x ^= x >> 9; return (uint32_t)(x >> 11); };
    int i = z.i, len = z.len; int x1 = p[i], xl = p[i + len - 1];
    double OX = PO[i + len] - PO[i], PX = PP[i + len] - PP[i]; int lo = -n, hi = n;
    for (int k = i; k < i + len; k++) { int y = p[k]; lo = max(lo, l[y] - k); hi = min(hi, r[y] - k); st[y] = sp; }
    const float *rx1 = WT.data() + (FIXR ? 0 : x1) * N, *rxl = W.data() + (FIXR ? 1 : xl) * N; float Tf = T, bv = gp[rn() & GM] * Tf; int bj = -1; float frm = 0, fk = kap;
    { double dC = 0; int jm = min(n - 1, i + len - 1 + DM);
      for (int j = i + len; j <= jm; j++) { int y = p[j]; if (j - len < l[y]) break;
        if (hasE) { bool bad = false; for (int u : pr[y]) if (st[u] == sp) { bad = true; break; } if (bad) break; }
        dC += o[y] * PX - OX * pn[y]; int s = j - len + 1 - i; if (s > hi) break; if (s < lo) continue;
        float in = rx1[y]; if (j + 1 < n) in += rxl[p[j + 1]] - lk[j];
        float v = frm + in - fk * (float)dC + gp[rn() & GM] * Tf; if (v > bv) { bv = v; bj = j; } } }
    { double dC = 0; int jm = max(0, i - DM);
      for (int j = i - 1; j >= jm; j--) { int y = p[j]; if (j + len > r[y]) break;
        if (hasE) { bool bad = false; for (int u : sc[y]) if (st[u] == sp) { bad = true; break; } if (bad) break; }
        dC += OX * pn[y] - o[y] * PX; int s = j - i; if (s < lo) break; if (s > hi) continue;
        float in = rxl[y]; if (j) in += rx1[p[j - 1]] - lk[j - 1];
        float v = frm + in - fk * (float)dC + gp[rn() & GM] * Tf; if (v > bv) { bv = v; bj = j; } } }
    return bj;
  };
  // ---------------- V2: stop index from FL/FR + edge positions, then branch-free value pass (float), argmax
  vector<float> vb(2 * DM + 64);
  long long totPos = 0;
  auto V2 = [&](const Mv& z, int sp) -> int {
    uint64_t x = z.seed; auto rn = [&]() { x ^= x << 7; x ^= x >> 9; return (uint32_t)(x >> 11); };
    int i = z.i, len = z.len; int x1 = p[i], xl = p[i + len - 1];
    double OX = PO[i + len] - PO[i], PX = PP[i + len] - PP[i]; int lo = -n, hi = n;
    for (int k = i; k < i + len; k++) { int y = p[k]; lo = max(lo, l[y] - k); hi = min(hi, r[y] - k); }
    const float *rx1 = WT.data() + (FIXR ? 0 : x1) * N, *rxl = W.data() + (FIXR ? 1 : xl) * N; float Tf = T; float bv = gp[rn() & GM] * Tf; int bj = -1;
    const uint32_t g0 = rn();
    // forward
    { const int b0 = i + len; int je = min(n, i + len + DM); je = min(je, hi + len + i);
      if (hasE) for (int k = i; k < b0; k++) for (int v : sc[p[k]]) { int q = ps[v]; if (q >= b0 && q < je) je = q; }
      for (int j = b0; j < je; j++) if (FL[j] < len) { je = j; break; }
      int js = max(b0, lo + len - 1 + i);
      if (js < je) {
        const float a1 = kap * PX, a2 = kap * OX, c0 = -(a1 * POf[b0] - a2 * PPf[b0]);
        int mm = je - js; float* vv = vb.data(); const int* pj = p.data() + js; const float* lkj = lk.data() + js;
        const float* po1 = POf.data() + js + 1; const float* pp1 = PPf.data() + js + 1; const float* gq = gp + ((g0 + js) & GM);
        int last = (je == n) ? mm - 1 : mm;
        for (int t = 0; t < last; t++) vv[t] = rx1[pj[t]] + rxl[pj[t + 1]] - lkj[t] - (a1 * po1[t] - a2 * pp1[t]) + gq[t] * Tf;
        if (last < mm) vv[last] = rx1[pj[last]] - (a1 * po1[last] - a2 * pp1[last]) + gq[last] * Tf;
        float mv = AMAX(vv, mm); int mt = 0; while (vv[mt] != mv) mt++;
        mv -= c0; if (mv > bv) { bv = mv; bj = js + mt; } totPos += mm; } }
    // backward
    { int je = max(-1, i - DM - 1); je = max(je, lo + i - 1);
      if (hasE) for (int k = i; k < i + len; k++) for (int u : pr[p[k]]) { int q = ps[u]; if (q < i && q > je) je = q; }
      for (int j = i - 1; j > je; j--) if (FR[j] < len) { je = j; break; }
      int js = min(i - 1, hi + i);
      if (js > je) {
        const float a1 = kap * OX, a2 = kap * PX, c0 = a1 * PPf[i] - a2 * POf[i];
        // value(j) = rxl[p[j]] + rx1[p[j-1]] - lk[j-1] - (c0 - a1*PP[j] + a2*PO[j])
        int lo2 = je + 1, mm = js - lo2 + 1; float* vv = vb.data();
        int st0 = lo2; if (lo2 == 0) { vv[0] = rxl[p[0]] - (-a1 * PPf[0] + a2 * POf[0]) + gp[(g0 + 7919u) & GM] * Tf; st0 = 1; }
        const float* gq = gp + ((g0 + 7919u + lo2) & GM);
        for (int j = st0; j <= js; j++) { int t = j - lo2; vv[t] = rxl[p[j]] + rx1[p[j - 1]] - lk[j - 1] - (-a1 * PPf[j] + a2 * POf[j]) + gq[t] * Tf; }
        float mv = AMAX(vv, mm); int mt = 0; while (vv[mt] != mv) mt++;
        mv -= c0; if (mv > bv) { bv = mv; bj = lo2 + mt; } totPos += mm; } }
    return bj;
  };

  // ---------------- V3: vector-extension 8-wide value loop with padded arrays
  const int NS = n + 1;
  vector<float> Wq((size_t)(n + 1) * NS, 0.f), WTq((size_t)(n + 1) * NS, 0.f);
  for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) { Wq[a * NS + b] = W[a * N + b]; WTq[a * NS + b] = WT[a * N + b]; }
  vector<int> pqv(n + 32, n); int* pq = pqv.data() + 1; for (int k = 0; k < n; k++) pq[k] = p[k];
  vector<float> lkv(n + 32, 0.f); float* lkq = lkv.data() + 1; for (int k = 0; k < n; k++) lkq[k] = lk[k];
  vector<float> POv(n + 32, 0.f), PPv(n + 32, 0.f); for (int k = 0; k <= n; k++) { POv[k] = POf[k]; PPv[k] = PPf[k]; }
  typedef float f8 __attribute__((vector_size(32)));
  typedef int i8 __attribute__((vector_size(32)));
  const f8 IOTA = {0, 1, 2, 3, 4, 5, 6, 7};
  auto V3 = [&](const Mv& z, int sp) -> int {
    uint64_t x = z.seed; auto rn = [&]() { x ^= x << 7; x ^= x >> 9; return (uint32_t)(x >> 11); };
    int i = z.i, len = z.len; int x1 = p[i], xl = p[i + len - 1];
    double OX = PO[i + len] - PO[i], PX = PP[i + len] - PP[i]; int lo = -n, hi = n;
    for (int k = i; k < i + len; k++) { int y = p[k]; lo = max(lo, l[y] - k); hi = min(hi, r[y] - k); }
    const float *rx1 = WTq.data() + (size_t)x1 * NS, *rxl = Wq.data() + (size_t)xl * NS; const float Tf = T; float bv = gp[rn() & GM] * Tf; int bj = -1;
    const uint32_t g0 = rn();
    { const int b0 = i + len; int je = min(n, i + len + DM); je = min(je, hi + len + i);
      if (hasE) for (int k = i; k < b0; k++) for (int v : sc[p[k]]) { int q = ps[v]; if (q >= b0 && q < je) je = q; }
      for (int j = b0; j < je; j++) if (FL[j] < len) { je = j; break; }
      int js = max(b0, lo + len - 1 + i);
      if (NOVAL) { totPos += je - js; js = je; }
      if (js < je) {
        const float a1 = kap * PX, a2 = kap * OX, c0 = -(a1 * POv[b0] - a2 * PPv[b0]);
        f8 mx = {-1e30f, -1e30f, -1e30f, -1e30f, -1e30f, -1e30f, -1e30f, -1e30f}, mi = {};
        const float lim = (float)(je - js);
        for (int j = js; j < je; j += 8) {
          const int* q = pq + j; f8 g1, g2, lkv8, po8, pp8, gg;
          memcpy(&lkv8, lkq + j, 32); memcpy(&po8, POv.data() + j + 1, 32); memcpy(&pp8, PPv.data() + j + 1, 32);
          memcpy(&gg, gp + ((g0 + j) & GM), 32);
          g1 = f8{rx1[q[0]], rx1[q[1]], rx1[q[2]], rx1[q[3]], rx1[q[4]], rx1[q[5]], rx1[q[6]], rx1[q[7]]};
          g2 = f8{rxl[q[1]], rxl[q[2]], rxl[q[3]], rxl[q[4]], rxl[q[5]], rxl[q[6]], rxl[q[7]], rxl[q[8]]};
          f8 v = g1 + g2 - lkv8 - (a1 * po8 - a2 * pp8) + gg * Tf;
          f8 tt = IOTA + (float)(j - js);
          v = (tt < lim) ? v : -1e30f;
          i8 m = v > mx; mx = m ? v : mx; mi = m ? tt : mi;
        }
        float mv = mx[0]; float mt = mi[0]; for (int t = 1; t < 8; t++) if (mx[t] > mv) { mv = mx[t]; mt = mi[t]; }
        mv -= c0; if (mv > bv) { bv = mv; bj = js + (int)mt; } totPos += je - js; } }
    { int je = max(-1, i - DM - 1); je = max(je, lo + i - 1);
      if (hasE) for (int k = i; k < i + len; k++) for (int u : pr[p[k]]) { int q = ps[u]; if (q < i && q > je) je = q; }
      for (int j = i - 1; j > je; j--) if (FR[j] < len) { je = j; break; }
      int js = min(i - 1, hi + i);
      if (NOVAL) { totPos += js - je; js = je; }
      if (js > je) {
        const float a1 = kap * OX, a2 = kap * PX, c0 = a1 * PPv[i] - a2 * POv[i];
        const int lo2 = je + 1; const float lim = (float)(js - lo2 + 1);
        f8 mx = {-1e30f, -1e30f, -1e30f, -1e30f, -1e30f, -1e30f, -1e30f, -1e30f}, mi = {};
        for (int j = lo2; j <= js; j += 8) {
          const int* q = pq + j; f8 g1, g2, lkv8, po8, pp8, gg;
          memcpy(&lkv8, lkq + j - 1, 32); memcpy(&po8, POv.data() + j, 32); memcpy(&pp8, PPv.data() + j, 32);
          memcpy(&gg, gp + ((g0 + 7919u + j) & GM), 32);
          g1 = f8{rxl[q[0]], rxl[q[1]], rxl[q[2]], rxl[q[3]], rxl[q[4]], rxl[q[5]], rxl[q[6]], rxl[q[7]]};
          g2 = f8{rx1[q[-1]], rx1[q[0]], rx1[q[1]], rx1[q[2]], rx1[q[3]], rx1[q[4]], rx1[q[5]], rx1[q[6]]};
          f8 v = g1 + g2 - lkv8 - (a2 * po8 - a1 * pp8) + gg * Tf;
          f8 tt = IOTA + (float)(j - lo2);
          v = (tt < lim) ? v : -1e30f;
          i8 m = v > mx; mx = m ? v : mx; mi = m ? tt : mi;
        }
        float mv = mx[0]; float mt = mi[0]; for (int t = 1; t < 8; t++) if (mx[t] > mv) { mv = mx[t]; mt = mi[t]; }
        mv -= c0; if (mv > bv) { bv = mv; bj = lo2 + (int)mt; } totPos += js - lo2 + 1; } }
    return bj;
  };

  // ---------------- V4: fused stop search (block-any) + 8-wide values, front/back padded arrays
  const int PF = 16;
  vector<int> pq4(n + 2 * PF + 16, n), FL4(n + 2 * PF + 16, 1 << 29), FR4(n + 2 * PF + 16, 1 << 29);
  vector<float> lk4(n + 2 * PF + 16, 0.f), PO4(n + 2 * PF + 16, 0.f), PP4(n + 2 * PF + 16, 0.f);
  int *P4 = pq4.data() + PF, *FL4p = FL4.data() + PF, *FR4p = FR4.data() + PF; float *LK4 = lk4.data() + PF, *PO4p = PO4.data() + PF, *PP4p = PP4.data() + PF;
  for (int k = 0; k < n; k++) { P4[k] = p[k]; LK4[k] = lk[k]; FL4p[k] = FL[k]; FR4p[k] = FR[k]; }
  for (int k = 0; k <= n; k++) { PO4p[k] = POf[k]; PP4p[k] = PPf[k]; }
  for (int k = n + 1; k < n + PF; k++) { PO4p[k] = POf[n]; PP4p[k] = PPf[n]; }
  auto anyv = [](i8 c) { uint64_t w[4]; memcpy(w, &c, 32); return (w[0] | w[1] | w[2] | w[3]) != 0; };
  auto V4 = [&](const Mv& z, int sp) -> int {
    uint64_t x = z.seed; auto rn = [&]() { x ^= x << 7; x ^= x >> 9; return (uint32_t)(x >> 11); };
    int i = z.i, len = z.len; int x1 = p[i], xl = p[i + len - 1];
    double OX = PO[i + len] - PO[i], PX = PP[i + len] - PP[i]; int lo = -n, hi = n;
    for (int k = i; k < i + len; k++) { int y = p[k]; lo = max(lo, l[y] - k); hi = min(hi, r[y] - k); }
    const float *rx1 = WTq.data() + (size_t)x1 * NS, *rxl = Wq.data() + (size_t)xl * NS; const float Tf = T; float bv = gp[rn() & GM] * Tf; int bj = -1;
    const uint32_t g0 = rn();
    const float a1 = kap * PX, a2 = kap * OX;  // kap*dC(gap g) = a1*PO[g+1] - a2*PP[g+1] + c0
    const float c0 = -(a1 * PO4p[i + len] - a2 * PP4p[i + len]);
    const i8 LEN = (i8){0,0,0,0,0,0,0,0} + len;
    { const int b0 = i + len; int je = min(n, i + len + DM); je = min(je, hi + len + i);
      if (hasE) for (int k = i; k < b0; k++) for (int v : sc[p[k]]) { int q = ps[v]; if (q >= b0 && q < je) je = q; }
      int js = max(b0, lo + len - 1 + i);
      for (int j = b0; j < min(js, je); j++) if (FL4p[j] < len) { je = j; break; }
      if (js < je) {
        f8 mx = {-1e30f, -1e30f, -1e30f, -1e30f, -1e30f, -1e30f, -1e30f, -1e30f}, mi = {};
        float lim = (float)(je - js);
        for (int j = js; j < je; j += 8) {
          i8 fl; memcpy(&fl, FL4p + j, 32);
          i8 bl = fl < LEN; f8 tt = IOTA + (float)(j - js);
          if (anyv(bl)) { int t = 0; while (!bl[t]) t++; lim = min(lim, (float)(j - js + t)); je = j; }
          const int* q = P4 + j; f8 lkv8, po8, pp8, gg;
          memcpy(&lkv8, LK4 + j, 32); memcpy(&po8, PO4p + j + 1, 32); memcpy(&pp8, PP4p + j + 1, 32);
          memcpy(&gg, gp + ((g0 + j) & GM), 32);
          f8 g1 = f8{rx1[q[0]], rx1[q[1]], rx1[q[2]], rx1[q[3]], rx1[q[4]], rx1[q[5]], rx1[q[6]], rx1[q[7]]};
          f8 g2 = f8{rxl[q[1]], rxl[q[2]], rxl[q[3]], rxl[q[4]], rxl[q[5]], rxl[q[6]], rxl[q[7]], rxl[q[8]]};
          f8 v = g1 + g2 - lkv8 - (a1 * po8 - a2 * pp8) + gg * Tf;
          v = (tt < lim) ? v : -1e30f;
          i8 m = v > mx; mx = m ? v : mx; mi = m ? tt : mi;
        }
        float mv = mx[0]; float mt = mi[0]; for (int t = 1; t < 8; t++) if (mx[t] > mv) { mv = mx[t]; mt = mi[t]; }
        if (mv > -1e29f) { mv -= c0; if (mv > bv) { bv = mv; bj = js + (int)mt; } } totPos += (int)lim; } }
    { int je = max(-1, i - DM - 1); je = max(je, lo + i - 1);
      if (hasE) for (int k = i; k < i + len; k++) for (int u : pr[p[k]]) { int q = ps[u]; if (q < i && q > je) je = q; }
      int js = min(i - 1, hi + i);
      for (int j = i - 1; j > max(js, je); j--) if (FR4p[j] < len) { je = j; break; }
      if (js > je) {
        // blocks descending: lanes j-7..j, gap g=j-1 ; value uses P4[j-1],P4[j], LK4[j-1], PO/PP at j
        f8 mx = {-1e30f, -1e30f, -1e30f, -1e30f, -1e30f, -1e30f, -1e30f, -1e30f}, mi = {};
        float flo = (float)je;  // valid lanes: jj > flo
        for (int j = js - 7; j + 7 > je; j -= 8) {
          i8 fr; memcpy(&fr, FR4p + j, 32);
          f8 jj = IOTA + (float)j;
          i8 bl = (fr < LEN) & (jj > flo);
          if (anyv(bl)) { int t = 7; while (!bl[t]) t--; flo = (float)(j + t); je = j + 7; }
          const int* q = P4 + j; f8 lkv8, po8, pp8, gg;
          memcpy(&lkv8, LK4 + j - 1, 32); memcpy(&po8, PO4p + j, 32); memcpy(&pp8, PP4p + j, 32);
          memcpy(&gg, gp + ((g0 + 7919u + j) & GM), 32);
          f8 g1 = f8{rxl[q[0]], rxl[q[1]], rxl[q[2]], rxl[q[3]], rxl[q[4]], rxl[q[5]], rxl[q[6]], rxl[q[7]]};
          f8 g2 = f8{rx1[q[-1]], rx1[q[0]], rx1[q[1]], rx1[q[2]], rx1[q[3]], rx1[q[4]], rx1[q[5]], rx1[q[6]]};
          f8 v = g1 + g2 - lkv8 - (a1 * po8 - a2 * pp8) + gg * Tf;
          v = (jj > flo) ? v : -1e30f;
          i8 m = v > mx; mx = m ? v : mx; mi = m ? jj : mi;
        }
        float mv = mx[0]; float mt = mi[0]; for (int t = 1; t < 8; t++) if (mx[t] > mv) { mv = mx[t]; mt = mi[t]; }
        if (mv > -1e29f) { mv -= c0; if (mv > bv) { bv = mv; bj = (int)mt; } } totPos += js - (int)flo; } }
    return bj;
  };
  for (int rep = 0; rep < 3; rep++) {
    long long cs = 0; uint64_t t0 = now_ns(); int sp = 1;
    for (auto& z : mv) cs += V0(z, ++sp);
    uint64_t t1 = now_ns(); long long cs2 = 0; totPos = 0;
    for (auto& z : mv) cs2 += V2(z, ++sp);
    uint64_t t2 = now_ns(); long long cs3 = 0; long long tp2 = totPos; totPos = 0;
    for (auto& z : mv) cs3 += V3(z, ++sp);
    uint64_t t3 = now_ns(); long long cs4 = 0; long long tp3 = totPos; totPos = 0;
    for (auto& z : mv) cs4 += V4(z, ++sp);
    uint64_t t4 = now_ns(); printf("V4 %.1f ns/move pos %.1f cs4 %lld\n", (t4 - t3) / (double)MV, totPos / (double)MV, cs4); totPos = tp3;
    printf("V0 %.1f  V2 %.1f  V3 %.1f ns/move (pos/move %.1f %.1f)  cs %lld %lld %lld\n", (t1 - t0) / (double)MV, (t2 - t1) / (double)MV, (t3 - t2) / (double)MV, tp2 / (double)MV, totPos / (double)MV, cs, cs2, cs3);
  }
}
