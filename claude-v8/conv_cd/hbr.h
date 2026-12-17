// hbr.h: compact release form of hbv.h (vector scan + NSP/PPP edge bounds + segment tournament).
// Dev-only: HBIT fixed iterations (stripped by port.py). HR_SELR: tournament on removal gain instead of boundary links.
#ifndef HR_T0
#define HR_T0 15
#endif
#ifndef HR_T1
#define HR_T1 6
#endif
#ifndef HR_LT
#define HR_LT 1
#endif
#ifndef HR_HT
#define HR_HT 1
#endif
#ifndef HR_MA
#define HR_MA 6
#endif
#ifndef HR_MB
#define HR_MB 6
#endif
#ifndef HR_DM
#define HR_DM 120
#endif
#ifndef HR_LM
#define HR_LM 4
#endif
#ifndef HR_PG
#define HR_PG 1288490188u
#endif
#ifndef HR_PM
#define HR_PM 1288490188u
#endif
#ifndef VB
#define VB 4
#endif
typedef float F8 __attribute__((vector_size(VB * 4)));
typedef int I8 __attribute__((vector_size(VB * 4)));
static std::vector<int> hbLS(int n, long long L0, long long Bl, double Q, const std::vector<long long>& o,
                             const std::vector<long long>& pn, const std::vector<long long>& po,
                             const std::vector<std::vector<double>>& S0, const std::vector<std::vector<double>>& R0,
                             const std::vector<std::vector<int>>& sc, const std::vector<std::vector<int>>& pr,
                             const std::vector<int>& l, const std::vector<int>& r, const std::function<double()>& el,
                             double lim, unsigned long long sd, std::vector<int> p) {
  using namespace std;
  const double B = (double)Bl;
  const size_t N = n, M = n + 1;
  vector<float> S(N * N), R(N * N), W(M * M, 0.f), WT(M * M, 0.f);
  for (int a = 0; a < n; a++)
    for (int b = 0; b < n; b++) S[a * N + b] = (float)S0[a][b], R[a * N + b] = (float)R0[a][b];
  bool hasE = false;
  for (int i = 0; i < n; i++)
    if (!sc[i].empty()) hasE = true;
  uint64_t x = 88172645463325252ULL ^ (sd * 0x9E3779B97F4A7C15ULL);
  auto rn = [&]() {
    x ^= x << 7;
    x ^= x >> 9;
    return (uint32_t)(x >> 11);
  };
  auto ri = [&](int m) { return (int)(((uint64_t)rn() * (uint32_t)m) >> 32); };
  const int PF = 16, Z = n + 2 * PF;
  vector<int> ps(n), NS(n, n), PS(n, -1), v1(Z, n), v2(Z, 1 << 29), v3(Z, 1 << 29);
  vector<double> PO(n + 1, 0), PP(n + 1, 0);
  vector<float> v4(Z, 0.f), v5(Z, 0.f), v6(Z, 0.f);
  int *P4 = &v1[PF], *FL = &v2[PF], *FR = &v3[PF];
  float *lk = &v4[PF], *Of = &v5[PF], *Pf = &v6[PF];
  double C = 0, G = 0, E = 0;
  auto fN = [&](int y) {
    int m = n;
    for (int v : sc[y]) m = min(m, ps[v]);
    NS[ps[y]] = m;
  };
  auto fP = [&](int y) {
    int m = -1;
    for (int u : pr[y]) m = max(m, ps[u]);
    PS[ps[y]] = m;
  };
  auto rb = [&](int a, int b) {
    for (int k = a; k < b; k++) {
      const int y = p[k];
      P4[k] = y;
      ps[y] = k;
      FL[k] = k - l[y];
      FR[k] = r[y] - k;
      PO[k + 1] = PO[k] + o[y];
      PP[k + 1] = PP[k] + pn[y];
      Of[k + 1] = (float)PO[k + 1];
      Pf[k + 1] = (float)PP[k + 1];
    }
    for (int k = max(0, a - 1); k < min(n - 1, b); k++) lk[k] = W[p[k] * M + p[k + 1]];
    if (hasE) {
      if (b - a >= n)
        for (int y = 0; y < n; y++) fN(y), fP(y);
      else
        for (int k = a; k < b; k++) {
          const int y = p[k];
          fN(y);
          fP(y);
          for (int u : pr[y]) fN(u);
          for (int v : sc[y]) fP(v);
        }
    }
  };
  double Dq = 0;
  for (int i = 0; i < n; i++) {
    float mx = 0;
    for (int j = 0; j < n; j++)
      if (i != j) mx = max(mx, S[i * N + j]);
    Dq += mx;
  }
  Dq = Q + .85 * Dq;
  auto bw = [&]() {
    float lm = (float)(.002 * Dq);
    for (size_t a = 0; a < N; a++)
      for (size_t b = 0; b < N; b++) WT[b * M + a] = W[a * M + b] = S[a * N + b] - lm * R[a * N + b];
  };
  bw();
  rb(0, n);
  for (int k = 0; k < n; k++) {
    C += pn[p[k]] * (L0 + PO[k]) + po[p[k]] * o[p[k]];
    if (k) G += S[p[k - 1] * N + p[k]], E += R[p[k - 1] * N + p[k]];
  }
  if (C > B) return vector<int>();
  auto w = [&](int a, int b) { return W[a * M + b]; };
  const double T0 = HR_T0, T1 = HR_T1;
  const int DM = HR_DM, K = 8;
  vector<int> rk(n), so(n), co(N * K);
  iota(so.begin(), so.end(), 0);
  sort(so.begin(), so.end(), [&](int a, int b) {
    double u = (double)o[a] * pn[b], v = (double)o[b] * pn[a];
    return u != v ? u < v : a < b;
  });
  for (int i = 0; i < n; i++) rk[so[i]] = i;
  {
    vector<int> id(n);
    for (int u = 0; u < n; u++) {
      int c = 0;
      for (int v = 0; v < n; v++)
        if (v != u && abs(rk[u] - rk[v]) <= 120) id[c++] = v;
      int k = min(K, c);
      partial_sort(id.begin(), id.begin() + k, id.begin() + c, [&](int a, int b) { return w(u, a) > w(u, b); });
      for (int t = 0; t < K; t++) co[u * K + t] = id[min(t, k - 1)];
    }
  }
  const int GM = 16383;
  vector<float> gu(GM + 65), lg(65536);
  {
    uint64_t y = 12345;
    for (int i = 0; i <= GM; i++) {
      y ^= y << 13;
      y ^= y >> 7;
      y ^= y << 17;
      gu[i] = (float)(-log(-log(((y >> 11) + .5) / 9007199254740992.0)));
    }
    for (int i = 0; i < 64; i++) gu[GM + 1 + i] = gu[i];
    for (int i = 0; i < 65536; i++) lg[i] = (float)log((i + .5) / 65536.);
  }
  vector<int> bs = p;
  double bo = C <= B ? log(Q + G) - C / B - .002 * E : -1e300;
  double T = T0, kap = Dq / B;
  long long it = 0;
#ifdef HR_ST0
  double fr = 0;
#endif
  const double t0 = el();
#ifdef HR_DEV
  static const long long HBIT = getenv("HBIT") ? atoll(getenv("HBIT")) : 0;
#endif
  auto rl = [&](int Lb, int Mb, int Rb, const float* F, size_t s) {
    int a = Lb ? p[Lb - 1] : -1, b1 = p[Lb], b2 = p[Mb - 1], c1 = p[Mb], c2 = p[Rb - 1], d = Rb < n ? p[Rb] : -1;
    double v = (double)F[c2 * s + b1] - F[b2 * s + c1];
    if (a >= 0) v += (double)F[a * s + c1] - F[a * s + b1];
    if (d >= 0) v += (double)F[b2 * s + d] - F[c2 * s + d];
    return v;
  };
  auto ap = [&](int Lb, int Mb, int Rb, double dC) {
    G += rl(Lb, Mb, Rb, S.data(), N);
    E += rl(Lb, Mb, Rb, R.data(), N);
    C += dC;
    rotate(p.begin() + Lb, p.begin() + Mb, p.begin() + Rb);
    rb(Lb, Rb);
    if (C <= B) {
      double t = log(Q + G) - C / B - .002 * E;
      if (t > bo) bo = t, bs = p;
    }
  };
  const float *Wp = W.data(), *WTp = WT.data(), *gp = gu.data();
  #if VB == 8
  const F8 IO = {0, 1, 2, 3, 4, 5, 6, 7};
#else
  const F8 IO = {0, 1, 2, 3};
#endif
  const F8 Z8 = {}, NG = Z8 - 1e30f;
  auto ga = [](const float* r, const int* q) {
#if VB == 8
    return (F8){r[q[0]], r[q[1]], r[q[2]], r[q[3]], r[q[4]], r[q[5]], r[q[6]], r[q[7]]};
#else
    return (F8){r[q[0]], r[q[1]], r[q[2]], r[q[3]]};
#endif
  };
  auto ld = [](F8& v, const float* s) { memcpy(&v, s, VB * 4); };
  auto any = [](I8 c) {
    uint64_t q[VB / 2];
    memcpy(q, &c, VB * 4);
    for (int t = 1; t < VB / 2; t++) q[0] |= q[t];
    return q[0] != 0;
  };
  for (;;) {
    if ((it & 255) == 0) {
      double e = el();
#ifdef HR_DEV
      if (HBIT ? it >= HBIT : e >= lim) break;
      double f = HBIT ? (double)it / HBIT : (e - t0) / max(1e-9, lim - t0);
#else
      if (e >= lim) break;
      double f = (e - t0) / max(1e-9, lim - t0);
#endif
      T = T0 * pow(T1 / T0, f);
#ifdef HR_ST0
      fr = f;
#endif
#ifdef HR_RC
      { double f2 = f * HR_RC - floor(f * HR_RC); T *= 1 + HR_RA * (1 - f2); }
#endif
      if ((it & 65535) == 0) Dq = Q + G, bw(), rb(0, n);
      kap = Dq / B;
    }
    it++;
    int len = 1;
    while (len < HR_LM && (rn() & 1)) len++;
    if (rn() < HR_PG) {  // .3 link move
      int u = ri(n);
#ifdef HR_LV
      int v = co[u * K + min(ri(K), ri(K))];
#else
      int v = co[u * K + ri(K)];
#endif
      int a = ps[u], b = ps[v];
      if (b == a + 1) continue;
      int Lb, Mb, Rb;
      bool s2 = rn() & 1;
      if (b > a) {
        if (s2)
          Lb = a + 1, Mb = b, Rb = min(n, b + len);
        else
          Lb = max(0, a - len + 1), Mb = a + 1, Rb = b;
      } else {
        if (s2)
          Lb = b, Mb = min(a, b + len), Rb = a + 1;
        else
          Lb = b, Mb = max(b + 1, a - len + 1), Rb = a + 1;
      }
      if (!(Lb < Mb && Mb < Rb)) continue;
      double dC = (PO[Rb] - PO[Mb]) * (PP[Mb] - PP[Lb]) - (PO[Mb] - PO[Lb]) * (PP[Rb] - PP[Mb]),
             d = rl(Lb, Mb, Rb, Wp, M) - kap * dC;
      if (d < 0 && d < HR_LT * T * lg[rn() & 65535]) continue;
      // feasibility (windows, precedence)
      int lb = Mb - Lb, lc = Rb - Mb, ok = 1;
      for (int k = Lb; k < Mb && ok; k++) ok = k + lc <= r[p[k]];
      for (int k = Mb; k < Rb && ok; k++) ok = k - lb >= l[p[k]];
      if (ok && hasE) {
        if (lb <= lc) {
          for (int k = Lb; k < Mb && ok; k++)
            for (int v : sc[p[k]]) ok &= !(ps[v] >= Mb && ps[v] < Rb);
        } else
          for (int k = Mb; k < Rb && ok; k++)
            for (int u : pr[p[k]]) ok &= !(ps[u] >= Lb && ps[u] < Mb);
      }
      if (ok) ap(Lb, Mb, Rb, dC);
      continue;
    }
    int i;
    if (rn() < HR_PM) {  // .3 weak-link macro segment
      int a = -1, b = -1;
      float av = 1e30f, bv = 1e30f;
      for (int t = 0; t < HR_MA; t++) {
        int q = 1 + ri(n - 1);
        if (lk[q - 1] < av) av = lk[q - 1], a = q;
      }
      for (int t = 0; t < HR_MB; t++) {
        int q = a + 5 + ri(56);
        if (q > n) continue;
        float v = q < n ? lk[q - 1] : 0.f;
        if (v < bv) bv = v, b = q;
      }
      if (b < 0) continue;
      i = a;
      len = b - a;
    } else {  // short segment: tournament of 2 starts, prefer the weaker boundary
      i = ri(n - len + 1);
      int j = ri(n - len + 1);
#ifdef HR_ST0
      if (fr < HR_ST0) j = i;
#endif
#ifdef HR_SELR
      auto sv = [&](int q) { return (q ? lk[q - 1] : 0.f) + lk[q + len - 1] - (q && q + len < n ? w(p[q - 1], p[q + len]) : 0.f); };
#else
      auto sv = [&](int q) { return (q ? lk[q - 1] : 0.f) + lk[q + len - 1]; };
#endif
#ifdef HR_SL
      {
        int l2 = 1;
        while (l2 < 4 && (rn() & 1)) l2++;
        int j2 = ri(n - l2 + 1);
        auto s2 = [&](int q, int L) { return (q ? lk[q - 1] : 0.f) + lk[q + L - 1]; };
        if (s2(j2, l2) < s2(i, len) && s2(j2, l2) < s2(j, len)) i = j2, len = l2; else if (sv(j) < sv(i)) i = j;
      }
#else
      if (sv(j) < sv(i)) i = j;
#endif
    }
    const int x1 = p[i], xl = p[i + len - 1], b0 = i + len;
    float rm = 0;
    if (i) rm -= w(p[i - 1], x1);
    if (b0 < n) rm -= w(xl, p[b0]);
    if (i && b0 < n) rm += w(p[i - 1], p[b0]);
    const double OX = PO[b0] - PO[i], PX = PP[b0] - PP[i];
    int lo = -n, hi = n, nm = n, pm = -1, nf = 0, pf = 0;
    for (int k = i; k < b0; k++) {
      lo = max(lo, -FL[k]);
      hi = min(hi, FR[k]);
      nf |= NS[k] < b0;
      pf |= PS[k] >= i;
      nm = min(nm, NS[k]);
      pm = max(pm, PS[k]);
    }
    const float *r1 = WTp + x1 * M, *r2 = Wp + xl * M, Tf = (float)(HR_HT * T), bv = gp[rn() & GM] * Tf;
    const uint32_t g0 = rn();
    // gap g value: r1[p[g]] + r2[p[g+1]] - lk[g] - (a1*PO[g+1] - a2*PP[g+1]) - c0
    const float a1 = (float)(kap * PX), a2 = (float)(kap * OX), c0 = a2 * Pf[b0] - a1 * Of[b0];
    const I8 LN = (I8){} + len;
    const F8 A1 = Z8 + a1, A2 = Z8 + a2, TF = Z8 + Tf;
    F8 mx = NG, mi = Z8;
    auto val = [&](int g, uint32_t go) {  // values of gaps g..g+VB-1
      F8 k8, o8, p8, g8;
      ld(k8, lk + g);
      ld(o8, Of + g + 1);
      ld(p8, Pf + g + 1);
      ld(g8, gp + (go & GM));
      return ga(r1, P4 + g) + ga(r2, P4 + g + 1) - k8 - (A1 * o8 - A2 * p8) + g8 * TF;
    };
    {  // forward: insert after j, j in [js, je)
      int je = min(min(n, b0 + DM), hi + b0), js = max(b0, lo + b0 - 1);
      if (hasE) {
        if (!nf)
          je = min(je, nm);
        else
          for (int k = i; k < b0; k++)
            for (int v : sc[p[k]])
              if (ps[v] >= b0) je = min(je, ps[v]);
      }
      for (int j = b0; j < min(js, je); j++)
        if (FL[j] < len) {
          je = j;
          break;
        }
      F8 lm = Z8 + (float)je;
      for (int j = js; j < je; j += VB) {
        I8 fl;
        memcpy(&fl, FL + j, VB * 4);
        I8 bl = fl < LN;
        if (any(bl)) {
          int t = 0;
          while (!bl[t]) t++;
          lm = Z8 + (float)min(je, j + t);
          je = j;
        }
        F8 jj = IO + (float)j, v = jj < lm ? val(j, g0 + j) : NG;
        I8 m = v > mx;
        mx = m ? v : mx;
        mi = m ? jj : mi;
      }
    }
    {  // backward: insert before j, j in (je, js]
      int je = max(max(-1, i - DM - 1), lo + i - 1), js = min(i - 1, hi + i);
      if (hasE) {
        if (!pf)
          je = max(je, pm);
        else
          for (int k = i; k < b0; k++)
            for (int u : pr[p[k]])
              if (ps[u] < i) je = max(je, ps[u]);
      }
      for (int j = i - 1; j > max(js, je); j--)
        if (FR[j] < len) {
          je = j;
          break;
        }
      F8 fo = Z8 + (float)je;
      for (int j = js - VB + 1; j + VB - 1 > je; j -= VB) {
        I8 fr;
        memcpy(&fr, FR + j, VB * 4);
        F8 jj = IO + (float)j;
        I8 bl = (fr < LN) & (jj > fo);
        if (any(bl)) {
          int t = VB - 1;
          while (!bl[t]) t--;
          fo = Z8 + (float)(j + t);
          je = j + VB - 1;
        }
        F8 v = jj > fo ? val(j - 1, g0 + 7919u + j) : NG;
        I8 m = v > mx;
        mx = m ? v : mx;
        mi = m ? jj : mi;
      }
    }
    float bt = mx[0];
    for (int t = 1; t < VB; t++) bt = max(bt, mx[t]);
    if (bt < -1e29f || rm + bt - c0 <= bv) continue;
    int bj = 0;
    for (int t = 0; t < VB; t++)
      if (mx[t] == bt) {
        bj = (int)mi[t];
        break;
      }
    if (bj >= b0)
      ap(i, b0, bj + 1, (PO[bj + 1] - PO[b0]) * PX - OX * (PP[bj + 1] - PP[b0]));
    else
      ap(bj, i, b0, OX * (PP[i] - PP[bj]) - (PO[i] - PO[bj]) * PX);
  }
#ifdef HR_DEV
  if (getenv("HBSTAT")) fprintf(stderr, "hbLS it=%lld bo=%.6f\n", it, bo);
#endif
  return bo > -1e299 ? bs : vector<int>();
}
