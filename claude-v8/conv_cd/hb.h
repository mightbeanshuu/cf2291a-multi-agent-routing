// readable hbLS (clustered heat-bath annealer) for conv_cd experiments.
// V0 = transcription of m7g_unshort.cpp hbLS. Variant macros:
//  HB_CF   : closed-form dC from prefix arrays (deep2 HBF, exact)
//  HB_LP   : position-indexed window arrays LP/RP (exact)
//  HB_EB   : edge check via bitmask of moved segment's succ/pred (exact)
//  HB_GQ   : sequential Gumbel reads from a random offset (inexact RNG stream)
//  HB_2P   : two-pass scan: find stop index first, then branch-free value pass (exact w/ HB_CF? no: float dC)
//  HB_BWI  : incremental W refresh (only lm changes): W = S - lm*R recomputed lazily
// Env HBIT = fixed iteration count (temperature by iteration fraction), HBSTAT = print stats.
#ifndef HB_DM
#define HB_DM 120
#endif
#ifndef HB_CF
#define HB_CF 0
#endif
#ifndef HB_LP
#define HB_LP 0
#endif
#ifndef HB_EB
#define HB_EB 0
#endif
#ifndef HB_GQ
#define HB_GQ 0
#endif
#ifndef HB_2P
#define HB_2P 0
#endif
static std::vector<int> hbLS(int n, long long L0, long long Bl, double Q, const std::vector<long long>& o,
                             const std::vector<long long>& pn, const std::vector<long long>& po,
                             const std::vector<std::vector<double>>& S0, const std::vector<std::vector<double>>& R0,
                             const std::vector<std::vector<int>>& sc, const std::vector<std::vector<int>>& pr,
                             const std::vector<int>& l, const std::vector<int>& r, const std::function<double()>& el,
                             double lim, unsigned long long sd, std::vector<int> p) {
  using namespace std;
  const double B = (double)Bl;
  const size_t N = n;
  vector<float> S(N * N), R(N * N), W(N * N), WT(N * N), lk(N + 1, 0);
  for (int a = 0; a < n; a++)
    for (int b = 0; b < n; b++) {
      S[a * N + b] = (float)S0[a][b];
      R[a * N + b] = (float)R0[a][b];
    }
  bool hasE = false;
  for (int i = 0; i < n; i++)
    if (!sc[i].empty()) hasE = true;
#if HB_EB
  const int EWD = (n + 63) / 64;
  vector<uint64_t> SUb((size_t)n * EWD, 0), PDb((size_t)n * EWD, 0);
  for (int i = 0; i < n; i++) {
    for (int u : sc[i]) SUb[(size_t)i * EWD + (u >> 6)] |= 1ULL << (u & 63);
    for (int u : pr[i]) PDb[(size_t)i * EWD + (u >> 6)] |= 1ULL << (u & 63);
  }
  uint64_t mF[8], mB[8];
#endif
  uint64_t x = 88172645463325252ULL ^ (sd * 0x9E3779B97F4A7C15ULL);
  auto rn = [&]() {
    x ^= x << 7;
    x ^= x >> 9;
    return (uint32_t)(x >> 11);
  };
  auto ri = [&](int m) { return (int)(((uint64_t)rn() * (uint32_t)m) >> 32); };
  vector<int> ps(n), st(n, 0);
#if HB_LP
  vector<int> LP(n), RP(n);
#endif
  vector<double> PO(n + 1, 0), PP(n + 1, 0);
  double C = 0, G = 0, E = 0;
  auto rb = [&](int a, int b) {
    for (int k = a; k < b; k++) {
      ps[p[k]] = k;
#if HB_LP
      LP[k] = l[p[k]];
      RP[k] = r[p[k]];
#endif
      PO[k + 1] = PO[k] + o[p[k]];
      PP[k + 1] = PP[k] + pn[p[k]];
    }
    for (int k = max(0, a - 1); k < min(n - 1, b); k++) lk[k] = W[p[k] * N + p[k + 1]];
  };
  auto fe = [&]() {
    C = 0;
    G = 0;
    E = 0;
    for (int k = 0; k < n; k++) {
      C += pn[p[k]] * (L0 + PO[k]) + po[p[k]] * o[p[k]];
      if (k) {
        G += S[p[k - 1] * N + p[k]];
        E += R[p[k - 1] * N + p[k]];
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
    for (size_t i = 0; i < N * N; i++) W[i] = S[i] - lm * R[i];
    for (size_t a = 0; a < N; a++)
      for (size_t b = 0; b < N; b++) WT[b * N + a] = W[a * N + b];
  };
  bw();
  rb(0, n);
  fe();
  if (C > B) return vector<int>();
  auto w = [&](int a, int b) { return W[a * N + b]; };
  const double T0 = 15, T1 = 6, PG = .3;
  const int DM = HB_DM, LM = 4, K = 8, BD = 120;
  const uint32_t thG = (uint32_t)(PG * 4294967295.0), thM = (uint32_t)(.3 * 4294967295.0);
  const int TK = 6, ML = 60, MN = 5;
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
        if (v != u && abs(rk[u] - rk[v]) <= BD) id[c++] = v;
      int k = min(K, c);
      partial_sort(id.begin(), id.begin() + k, id.begin() + c, [&](int a, int b) { return w(u, a) > w(u, b); });
      for (int t = 0; t < K; t++) co[u * K + t] = id[min(t, k - 1)];
    }
  }
  const int GM = 16383;
  vector<float> gu(GM + 1 + 512), lg(65536);
  {
    uint64_t y = 12345;
    for (int i = 0; i <= GM; i++) {
      y ^= y << 13;
      y ^= y >> 7;
      y ^= y << 17;
      double U = ((y >> 11) + .5) / 9007199254740992.0;
      gu[i] = (float)(-log(-log(U)));
    }
    for (int i = 0; i < 512; i++) gu[GM + 1 + i] = gu[i];
    for (int i = 0; i < 65536; i++) lg[i] = (float)log((i + .5) / 65536.);
  }
  vector<int> bs = p;
  double bo = C <= B ? log(Q + G) - C / B - .002 * E : -1e300;
  double T = T0, kap = Dq / B;
  long long it = 0;
  const double t0 = el();
  static const long long HBIT = getenv("HBIT") ? atoll(getenv("HBIT")) : 0;
  auto rdc = [&](int a, int b, int c) { return (PO[c] - PO[b]) * (PP[b] - PP[a]) - (PO[b] - PO[a]) * (PP[c] - PP[b]); };
  auto rl = [&](int Lb, int Mb, int Rb, const vector<float>& F) {
    int a = Lb ? p[Lb - 1] : -1, b1 = p[Lb], b2 = p[Mb - 1], c1 = p[Mb], c2 = p[Rb - 1], d = Rb < n ? p[Rb] : -1;
    double v = (double)F[c2 * N + b1] - F[b2 * N + c1];
    if (a >= 0) v += (double)F[a * N + c1] - F[a * N + b1];
    if (d >= 0) v += (double)F[b2 * N + d] - F[c2 * N + d];
    return v;
  };
  auto rf = [&](int Lb, int Mb, int Rb) {
    int lb = Mb - Lb, lc = Rb - Mb;
    for (int k = Lb; k < Mb; k++)
      if (k + lc > r[p[k]]) return false;
    for (int k = Mb; k < Rb; k++)
      if (k - lb < l[p[k]]) return false;
    if (!hasE) return true;
    if (lb <= lc) {
      for (int k = Lb; k < Mb; k++)
        for (int v : sc[p[k]]) {
          int q = ps[v];
          if (q >= Mb && q < Rb) return false;
        }
    } else {
      for (int k = Mb; k < Rb; k++)
        for (int v : pr[p[k]]) {
          int q = ps[v];
          if (q >= Lb && q < Mb) return false;
        }
    }
    return true;
  };
  long long nAp=0,lAp=0,nSc=0,nHb=0;
  auto ap = [&](int Lb, int Mb, int Rb, double dC) {
#ifdef HB_CNT
    nAp++; lAp+=Rb-Lb;
#endif
    G += rl(Lb, Mb, Rb, S);
    E += rl(Lb, Mb, Rb, R);
    C += dC;
    rotate(p.begin() + Lb, p.begin() + Mb, p.begin() + Rb);
    rb(Lb, Rb);
    if (C <= B) {
      double t = log(Q + G) - C / B - .002 * E;
      if (t > bo) {
        bo = t;
        bs = p;
      }
    }
  };
  const float* Wp = W.data();
  const float* WTp = WT.data();
  const float* gp = gu.data();
#if HB_2P
  vector<float> vb(2 * DM + 16);
#endif
  for (;;) {
    if ((it & 255) == 0) {
      double e = el();
      if (HBIT ? it >= HBIT : e >= lim) break;
      double f = HBIT ? (double)it / HBIT : (e - t0) / max(1e-9, lim - t0);
      T = T0 * pow(T1 / T0, f);
      if ((it & 65535) == 0) {
        Dq = Q + G;
        bw();
        rb(0, n);
      }
      kap = Dq / B;
    }
    it++;
    int len = 1;
    while (len < LM && (rn() & 1)) len++;
    if (rn() < thG) {
      int u = ri(n), v = co[u * K + ri(K)];
      int a = ps[u], b = ps[v];
      if (b == a + 1) continue;
      int Lb, Mb, Rb;
      bool sd2 = rn() & 1;
      if (b > a) {
        if (sd2) {
          Lb = a + 1;
          Mb = b;
          Rb = min(n, b + len);
        } else {
          Lb = max(0, a - len + 1);
          Mb = a + 1;
          Rb = b;
        }
      } else {
        if (sd2) {
          Lb = b;
          Mb = min(a, b + len);
          Rb = a + 1;
        } else {
          Lb = b;
          Mb = max(b + 1, a - len + 1);
          Rb = a + 1;
        }
      }
      if (!(Lb < Mb && Mb < Rb)) continue;
      double dC = rdc(Lb, Mb, Rb), d = rl(Lb, Mb, Rb, W) - kap * dC;
      if (d < 0 && d < T * lg[rn() & 65535]) continue;
      if (!rf(Lb, Mb, Rb)) continue;
      ap(Lb, Mb, Rb, dC);
      continue;
    }
    int i;
    if (rn() < thM) {
      int a = -1;
      float av = 1e30f;
      for (int t = 0; t < TK; t++) {
        int q = 1 + ri(n - 1);
        if (lk[q - 1] < av) {
          av = lk[q - 1];
          a = q;
        }
      }
      int b = -1;
      float bv2 = 1e30f;
      for (int t = 0; t < TK; t++) {
        int q = a + MN + ri(ML - MN + 1);
        if (q > n) continue;
        float v = q < n ? lk[q - 1] : 0.f;
        if (v < bv2) {
          bv2 = v;
          b = q;
        }
      }
      if (b < 0) continue;
      i = a;
      len = b - a;
    } else {
      i = ri(n - len + 1);
#ifdef HV_SEL
      for (int t = 1; t < HV_SEL; t++) {
        int i2 = ri(n - len + 1);
        float s1 = (i ? lk[i - 1] : 0.f) + lk[i + len - 1], s2 = (i2 ? lk[i2 - 1] : 0.f) + lk[i2 + len - 1];
        if (s2 < s1) i = i2;
      }
#endif
    }
#ifdef HB_CNT
    nHb++;
#endif
    int x1 = p[i], xl = p[i + len - 1], a = i ? p[i - 1] : -1, b = i + len < n ? p[i + len] : -1;
    double rm = 0;
    if (a >= 0) rm -= w(a, x1);
    if (b >= 0) rm -= w(xl, b);
    if (a >= 0 && b >= 0) rm += w(a, b);
    double OX = PO[i + len] - PO[i], PX = PP[i + len] - PP[i];
    int lo = -n, hi = n;
    const int sp = (int)it;
    for (int k = i; k < i + len; k++) {
      int y = p[k];
      lo = max(lo, l[y] - k);
      hi = min(hi, r[y] - k);
      st[y] = sp;
    }
#if HB_EB
    if (hasE) {
      for (int q = 0; q < EWD; q++) mF[q] = mB[q] = 0;
      for (int k = i; k < i + len; k++) {
        const uint64_t *su = &SUb[(size_t)p[k] * EWD], *pd = &PDb[(size_t)p[k] * EWD];
        for (int q = 0; q < EWD; q++) {
          mF[q] |= su[q];
          mB[q] |= pd[q];
        }
      }
    }
#endif
    const float *rx1 = WTp + x1 * N, *rxl = Wp + xl * N;
    float Tf = (float)T;
#if HB_GQ
    const uint32_t g0 = rn();
#define GUM(j) gp[(g0 + (uint32_t)(j)) & GM]
#else
#define GUM(j) gp[rn() & GM]
#endif
    float bv = gp[rn() & GM] * Tf;
    int bj = -1;
    double bd = 0;
    float frm = (float)rm, fk = (float)kap;
#if HB_2P
    {
      // forward: find stop index je (exclusive), i.e. scan j in [b0, je)
      const int b0 = i + len;
      int jm = min(n - 1, i + len - 1 + DM);
      int je = jm + 1;
      // s = j-len+1-i ; s>hi -> break at j > hi+len-1+i
      je = min(je, hi + len + i);
      for (int j = b0; j < je; j++) {
        int y = p[j];
#if HB_LP
        if (j - len < LP[j]) { je = j; break; }
#else
        if (j - len < l[y]) { je = j; break; }
#endif
        if (hasE) {
#if HB_EB
          if ((mF[y >> 6] >> (y & 63)) & 1) { je = j; break; }
#else
          bool bad = false;
          for (int u : pr[y])
            if (st[u] == sp) { bad = true; break; }
          if (bad) { je = j; break; }
#endif
        }
      }
      int js = max(b0, lo + len - 1 + i);  // s<lo -> skip
      if (js < je) {
        const double PO0 = PO[b0], PP0 = PP[b0];
        const float a1 = (float)(kap * PX), a2 = (float)(kap * OX);
        const int m = je - js;
        float* vv = vb.data();
        const int* pj = p.data() + js;
        const float* lkj = lk.data() + js;
        const float* gq = gp + ((g0 + (uint32_t)js) & GM);
        for (int t = 0; t < m; t++) {
          float in = rx1[pj[t]] + (js + t + 1 < n ? rxl[pj[t + 1]] - lkj[t] : 0.f);
          float dc = a1 * (float)(PO[js + t + 1] - PO0) - a2 * (float)(PP[js + t + 1] - PP0);
          vv[t] = in - dc + gq[t] * Tf;
        }
        float mv = -1e30f; int mt = -1;
        for (int t = 0; t < m; t++) if (vv[t] > mv) { mv = vv[t]; mt = t; }
        if (frm + mv > bv) {
          bv = frm + mv; bj = js + mt;
          bd = (PO[bj + 1] - PO0) * PX - OX * (PP[bj + 1] - PP0);
        }
      }
    }
    {
      const int jm = max(0, i - DM);
      int je = jm - 1;  // scan j from i-1 down to je+1
      // s = j-i ; s<lo -> break: j < lo+i
      je = max(je, lo + i - 1);
      for (int j = i - 1; j > je; j--) {
        int y = p[j];
#if HB_LP
        if (j + len > RP[j]) { je = j; break; }
#else
        if (j + len > r[y]) { je = j; break; }
#endif
        if (hasE) {
#if HB_EB
          if ((mB[y >> 6] >> (y & 63)) & 1) { je = j; break; }
#else
          bool bad = false;
          for (int u : sc[y])
            if (st[u] == sp) { bad = true; break; }
          if (bad) { je = j; break; }
#endif
        }
      }
      int js = min(i - 1, hi + i);  // s>hi -> skip: j > hi+i
      if (js > je) {
        const double POi = PO[i], PPi = PP[i];
        const float a1 = (float)(kap * OX), a2 = (float)(kap * PX);
        const int m = js - je;  // j = js - t
        float* vv = vb.data();
        for (int t = 0; t < m; t++) {
          int j = js - t;
          float in = rxl[p[j]] + (j ? rx1[p[j - 1]] - lk[j - 1] : 0.f);
          float dc = a1 * (float)(PPi - PP[j]) - a2 * (float)(POi - PO[j]);
          vv[t] = in - dc + gp[(g0 + 7919u + (uint32_t)j) & GM] * Tf;
        }
        float mv = -1e30f; int mt = -1;
        for (int t = 0; t < m; t++) if (vv[t] > mv) { mv = vv[t]; mt = t; }
        if (frm + mv > bv) {
          bv = frm + mv; bj = js - mt;
          bd = OX * (PPi - PP[bj]) - (POi - PO[bj]) * PX;
        }
      }
    }
#else
    {
#if HB_CF
      const int b0 = i + len;
      const double PO0 = PO[b0], PP0 = PP[b0];
#else
      double dC = 0;
#endif
      int jm = min(n - 1, i + len - 1 + DM);
      for (int j = i + len; j <= jm; j++) {
        int y = p[j];
#if HB_LP
        if (j - len < LP[j]) break;
#else
        if (j - len < l[y]) break;
#endif
        if (hasE) {
#if HB_EB
          if ((mF[y >> 6] >> (y & 63)) & 1) break;
#else
          bool bad = false;
          for (int u : pr[y])
            if (st[u] == sp) {
              bad = true;
              break;
            }
          if (bad) break;
#endif
        }
#if !HB_CF
        dC += o[y] * PX - OX * pn[y];
#endif
        int s = j - len + 1 - i;
        if (s > hi) break;
        if (s < lo) continue;
#if HB_CF
        double dC = (PO[j + 1] - PO0) * PX - OX * (PP[j + 1] - PP0);
#endif
        float in = rx1[y];
        if (j + 1 < n) in += rxl[p[j + 1]] - lk[j];
#ifdef KO_G
        float v = frm + in - fk * (float)dC;
#elif defined(KO_W)
        float v = frm - fk * (float)dC + GUM(j) * Tf;
#else
        float v = frm + in - fk * (float)dC + GUM(j) * Tf;
#endif
        if (v > bv) {
          bv = v;
          bj = j;
          bd = dC;
        }
      }
    }
    {
#if HB_CF
      const double POi = PO[i], PPi = PP[i];
#else
      double dC = 0;
#endif
      int jm = max(0, i - DM);
      for (int j = i - 1; j >= jm; j--) {
        int y = p[j];
#if HB_LP
        if (j + len > RP[j]) break;
#else
        if (j + len > r[y]) break;
#endif
        if (hasE) {
#if HB_EB
          if ((mB[y >> 6] >> (y & 63)) & 1) break;
#else
          bool bad = false;
          for (int u : sc[y])
            if (st[u] == sp) {
              bad = true;
              break;
            }
          if (bad) break;
#endif
        }
#if !HB_CF
        dC += OX * pn[y] - o[y] * PX;
#endif
        int s = j - i;
        if (s < lo) break;
        if (s > hi) continue;
#if HB_CF
        double dC = OX * (PPi - PP[j]) - (POi - PO[j]) * PX;
#endif
        float in = rxl[y];
        if (j) in += rx1[p[j - 1]] - lk[j - 1];
#ifdef KO_G
        float v = frm + in - fk * (float)dC;
#elif defined(KO_W)
        float v = frm - fk * (float)dC + GUM(j) * Tf;
#else
        float v = frm + in - fk * (float)dC + GUM(j) * Tf;
#endif
        if (v > bv) {
          bv = v;
          bj = j;
          bd = dC;
        }
      }
    }
#endif
#undef GUM
    if (bj < 0) continue;
    if (bj >= i + len)
      ap(i, i + len, bj + 1, bd);
    else
      ap(bj, i, i + len, bd);
  }
  if (getenv("HBSTAT")) fprintf(stderr, "hbLS it=%lld bo=%.6f ap=%lld avglen=%.1f hb=%lld scan=%lld\n", it, bo,nAp,(double)lAp/max(1LL,nAp),nHb,nSc);
  return bo > -1e299 ? bs : vector<int>();
}
