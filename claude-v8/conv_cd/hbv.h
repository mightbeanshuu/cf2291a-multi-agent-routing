// hbv.h: hbLS with an 8-wide vectorised heat-bath scan (GCC/clang vector extensions).
// Same move set / schedule as m7g hbLS. Differences (inexact, statistically equivalent):
//  - scan values in float with closed-form cost (prefix sums as float), Gumbel noise read sequentially
//    from the table at a random offset per move (one rn() per move instead of one per position);
//  - stop index from window slack arrays FL/FR (block test) and edge positions (O(deg) per move).
// Macros: HV_W16 (store W/WT rows as int16 x100) -- optional; HV_BW2 (bw() from pre-transposed S/R).
#ifndef KOE
#define KOE 0
#endif
#ifndef HV_BW2
#define HV_BW2 1
#endif
typedef float hvf8 __attribute__((vector_size(32)));
typedef int hvi8 __attribute__((vector_size(32)));
static std::vector<int> hbLS(int n, long long L0, long long Bl, double Q, const std::vector<long long>& o,
                             const std::vector<long long>& pn, const std::vector<long long>& po,
                             const std::vector<std::vector<double>>& S0, const std::vector<std::vector<double>>& R0,
                             const std::vector<std::vector<int>>& sc, const std::vector<std::vector<int>>& pr,
                             const std::vector<int>& l, const std::vector<int>& r, const std::function<double()>& el,
                             double lim, unsigned long long sd, std::vector<int> p) {
  using namespace std;
  const double B = (double)Bl;
  const size_t N = n, NS = n + 1;  // W/WT row stride with a zero sentinel column n
  vector<float> S(N * N), R(N * N), W(NS * NS, 0.f), WT(NS * NS, 0.f), lk(N + 1, 0);
  for (int a = 0; a < n; a++)
    for (int b = 0; b < n; b++) {
      S[a * N + b] = (float)S0[a][b];
      R[a * N + b] = (float)R0[a][b];
    }
#if HV_BW2
  vector<float> ST(N * N), RT(N * N);
  for (int a = 0; a < n; a++)
    for (int b = 0; b < n; b++) {
      ST[b * N + a] = S[a * N + b];
      RT[b * N + a] = R[a * N + b];
    }
#endif
  bool hasE = false;
  for (int i = 0; i < n; i++)
    if (!sc[i].empty()) hasE = true;
  vector<int> SCo(n + 1, 0), PRo(n + 1, 0), SCe, PRe;  // CSR edge lists
  for (int i = 0; i < n; i++) {
    for (int v : sc[i]) SCe.push_back(v);
    for (int u : pr[i]) PRe.push_back(u);
    SCo[i + 1] = SCe.size();
    PRo[i + 1] = PRe.size();
  }
  SCe.push_back(0);
  PRe.push_back(0);
  uint64_t x = 88172645463325252ULL ^ (sd * 0x9E3779B97F4A7C15ULL);
  auto rn = [&]() {
    x ^= x << 7;
    x ^= x >> 9;
    return (uint32_t)(x >> 11);
  };
  auto ri = [&](int m) { return (int)(((uint64_t)rn() * (uint32_t)m) >> 32); };
  vector<int> ps(n);
  vector<double> PO(n + 1, 0), PP(n + 1, 0);
  // padded position arrays: index k in [-PF, n+PF)
  const int PF = 16;
  vector<int> P4v(n + 2 * PF, n), FLv(n + 2 * PF, 1 << 29), FRv(n + 2 * PF, 1 << 29);
  vector<float> LKv(n + 2 * PF, 0.f), POv(n + 2 * PF, 0.f), PPv(n + 2 * PF, 0.f);
  int *P4 = P4v.data() + PF, *FL = FLv.data() + PF, *FR = FRv.data() + PF;
  float *LK = LKv.data() + PF, *POf = POv.data() + PF, *PPf = PPv.data() + PF;
  double C = 0, G = 0, E = 0;
  vector<int> NSP(n, n), PPP(n, -1);  // per position: min successor position / max predecessor position
  auto rb = [&](int a, int b) {
    for (int k = a; k < b; k++) {
      const int y = p[k];
      ps[y] = k;
      P4[k] = y;
      FL[k] = k - l[y];
      FR[k] = r[y] - k;
      PO[k + 1] = PO[k] + o[y];
      PP[k + 1] = PP[k] + pn[y];
      POf[k + 1] = (float)PO[k + 1];
      PPf[k + 1] = (float)PP[k + 1];
    }
    for (int k = max(0, a - 1); k < min(n - 1, b); k++) LK[k] = lk[k] = W[p[k] * NS + p[k + 1]];
    if (hasE) {
      auto fN = [&](int y) {
        int m = n;
        for (int e = SCo[y], ee = SCo[y + 1]; e < ee; e++) m = min(m, ps[SCe[e]]);
        NSP[ps[y]] = m;
      };
      auto fP = [&](int y) {
        int m = -1;
        for (int e = PRo[y], ee = PRo[y + 1]; e < ee; e++) m = max(m, ps[PRe[e]]);
        PPP[ps[y]] = m;
      };
      if (b - a >= n) {
        for (int y = 0; y < n; y++) fN(y), fP(y);
      } else
        for (int k = a; k < b; k++) {
          const int y = p[k];
          fN(y);
          fP(y);
          for (int e = PRo[y], ee = PRo[y + 1]; e < ee; e++) fN(PRe[e]);
          for (int e = SCo[y], ee = SCo[y + 1]; e < ee; e++) fP(SCe[e]);
        }
    }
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
    for (size_t a = 0; a < N; a++) {
      float *w = &W[a * NS], *wt = &WT[a * NS];
      const float *s = &S[a * N], *rr = &R[a * N];
#if HV_BW2
      const float *st = &ST[a * N], *rt = &RT[a * N];
      for (size_t b = 0; b < N; b++) {
        w[b] = s[b] - lm * rr[b];
        wt[b] = st[b] - lm * rt[b];
      }
#else
      for (size_t b = 0; b < N; b++) w[b] = s[b] - lm * rr[b];
#endif
    }
#if !HV_BW2
    for (size_t a = 0; a < N; a++)
      for (size_t b = 0; b < N; b++) WT[b * NS + a] = W[a * NS + b];
#endif
  };
  bw();
  for (int k = n + 1; k < n + PF; k++) POf[k] = PPf[k] = 0.f;
  rb(0, n);
  fe();
  if (C > B) return vector<int>();
  auto w = [&](int a, int b) { return W[a * NS + b]; };
  const double T0 = 15, T1 = 6, PG = .3;
  const int DM = 120, LM = 4, K = 8, BD = 120;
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
  vector<float> gu(GM + 1 + 64), lg(65536);
  {
    uint64_t y = 12345;
    for (int i = 0; i <= GM; i++) {
      y ^= y << 13;
      y ^= y >> 7;
      y ^= y << 17;
      double U = ((y >> 11) + .5) / 9007199254740992.0;
      gu[i] = (float)(-log(-log(U)));
    }
    for (int i = 0; i < 64; i++) gu[GM + 1 + i] = gu[i];
    for (int i = 0; i < 65536; i++) lg[i] = (float)log((i + .5) / 65536.);
  }
  vector<int> bs = p;
  double bo = C <= B ? log(Q + G) - C / B - .002 * E : -1e300;
  double T = T0, kap = Dq / B;
  long long it = 0;
  const double t0 = el();
  static const long long HBIT = getenv("HBIT") ? atoll(getenv("HBIT")) : 0;
  auto rdc = [&](int a, int b, int c) { return (PO[c] - PO[b]) * (PP[b] - PP[a]) - (PO[b] - PO[a]) * (PP[c] - PP[b]); };
  auto rl = [&](int Lb, int Mb, int Rb, const float* F, size_t st) {
    int a = Lb ? p[Lb - 1] : -1, b1 = p[Lb], b2 = p[Mb - 1], c1 = p[Mb], c2 = p[Rb - 1], d = Rb < n ? p[Rb] : -1;
    double v = (double)F[c2 * st + b1] - F[b2 * st + c1];
    if (a >= 0) v += (double)F[a * st + c1] - F[a * st + b1];
    if (d >= 0) v += (double)F[b2 * st + d] - F[c2 * st + d];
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
  auto ap = [&](int Lb, int Mb, int Rb, double dC) {
    G += rl(Lb, Mb, Rb, S.data(), N);
    E += rl(Lb, Mb, Rb, R.data(), N);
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
  const hvf8 IOTA = {0, 1, 2, 3, 4, 5, 6, 7};
  const hvf8 NEG = {-1e30f, -1e30f, -1e30f, -1e30f, -1e30f, -1e30f, -1e30f, -1e30f};
  auto anyv = [](hvi8 c) {
    uint64_t q[4];
    memcpy(q, &c, 32);
    return (q[0] | q[1] | q[2] | q[3]) != 0;
  };
  long long nSc = 0;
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
      int u = ri(n);
#ifdef HV_LSEL
      {
        int u2 = ri(n);
        if (lk[ps[u2]] < lk[ps[u]]) u = u2;
      }
#endif
      int v = co[u * K + ri(K)];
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
      double dC = rdc(Lb, Mb, Rb), d = rl(Lb, Mb, Rb, Wp, NS) - kap * dC;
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
    } else
    {
      i = ri(n - len + 1);
#ifdef HV_SEL
      // tournament: prefer the start whose two boundary links are weaker
#ifdef HV_SELP
      if (rn() < (uint32_t)(HV_SELP * 4294967.295))
#endif
      for (int t = 1; t < HV_SEL; t++) {
        int i2 = ri(n - len + 1);
#ifdef HV_SELR
        auto sc2 = [&](int q) { return (q ? lk[q - 1] : 0.f) + lk[q + len - 1] - (q && q + len < n ? w(p[q - 1], p[q + len]) : 0.f); };
        float s1 = sc2(i), s2 = sc2(i2);
#else
        float s1 = (i ? lk[i - 1] : 0.f) + lk[i + len - 1], s2 = (i2 ? lk[i2 - 1] : 0.f) + lk[i2 + len - 1];
#endif
        if (s2 < s1) i = i2;
      }
#endif
    }
    const int x1 = p[i], xl = p[i + len - 1], b0 = i + len;
    float rm = 0;
    if (i) rm -= w(p[i - 1], x1);
    if (b0 < n) rm -= w(xl, p[b0]);
    if (i && b0 < n) rm += w(p[i - 1], p[b0]);
    const double OX = PO[b0] - PO[i], PX = PP[b0] - PP[i];
    int lo = -n, hi = n, nmin = n, pmax = -1, nfb = 0, pfb = 0;
    for (int k = i; k < b0; k++) {
      lo = max(lo, -FL[k]);
      hi = min(hi, FR[k]);
      const int qn = NSP[k], qp = PPP[k];
      nfb |= qn < b0;
      pfb |= qp >= i;
      nmin = min(nmin, qn);
      pmax = max(pmax, qp);
    }
    const float *rx1 = WTp + x1 * NS, *rxl = Wp + xl * NS;
    const float Tf = (float)T;
    float bv = gp[rn() & GM] * Tf;
    const uint32_t g0 = rn();
    // value of inserting X into gap g (between positions g and g+1, outside X):
    //   rx1[p[g]] + rxl[p[g+1]] - lk[g] - (a1*PO[g+1] - a2*PP[g+1]) - c0, with c0 = -(a1*PO[b0]-a2*PP[b0])
    const float a1 = (float)(kap * PX), a2 = (float)(kap * OX);
    const float c0 = -(a1 * POf[b0] - a2 * PPf[b0]);
    const hvi8 LEN = (hvi8){0, 0, 0, 0, 0, 0, 0, 0} + len;
    const hvf8 A1 = (hvf8){0, 0, 0, 0, 0, 0, 0, 0} + a1, A2 = (hvf8){0, 0, 0, 0, 0, 0, 0, 0} + a2,
               TF = (hvf8){0, 0, 0, 0, 0, 0, 0, 0} + Tf;
    hvf8 mx = NEG, mi = {};
    int bj = -1;  // bj: original scan index j (forward j>=b0: insert after j; backward j<i: insert before j)
    {  // forward: j in [b0, je), gap g = j
      int je = min(n, b0 + DM);
      je = min(je, hi + b0);
      if (!nfb)
        je = min(je, nmin);
      else
        for (int k = i; k < b0; k++) {
          const int q0 = NSP[k];
          if (q0 >= b0) {
            je = min(je, q0);
            continue;
          }
          const int y = P4[k];
          for (int e = SCo[y], ee = SCo[y + 1]; e < ee; e++) {
            int q = ps[SCe[e]];
            je = (q >= b0 && q < je) ? q : je;
          }
        }
      int js = max(b0, lo + b0 - 1);
      for (int j = b0; j < min(js, je); j++)
        if (FL[j] < len) {
          je = j;
          break;
        }
      if (js < je) {
        float lim = (float)je;
        for (int j = js; j < je; j += 8) {
          hvi8 fl;
          memcpy(&fl, FL + j, 32);
          hvf8 jj = IOTA + (float)j;
          hvi8 bl = fl < LEN;
          if (anyv(bl)) {
            int t = 0;
            while (!bl[t]) t++;
            if (j + t < je) lim = (float)(j + t);
            je = j;
          }
          const int* q = P4 + j;
          hvf8 lk8, po8, pp8, gg;
          memcpy(&lk8, LK + j, 32);
          memcpy(&po8, POf + j + 1, 32);
          memcpy(&pp8, PPf + j + 1, 32);
          memcpy(&gg, gp + ((g0 + (uint32_t)j) & GM), 32);
          hvf8 g1 = {rx1[q[0]], rx1[q[1]], rx1[q[2]], rx1[q[3]], rx1[q[4]], rx1[q[5]], rx1[q[6]], rx1[q[7]]};
          hvf8 g2 = {rxl[q[1]], rxl[q[2]], rxl[q[3]], rxl[q[4]], rxl[q[5]], rxl[q[6]], rxl[q[7]], rxl[q[8]]};
          hvf8 v = g1 + g2 - lk8 - (A1 * po8 - A2 * pp8) + gg * TF;
          v = (jj < lim) ? v : NEG;
          hvi8 m = v > mx;
          mx = m ? v : mx;
          mi = m ? jj : mi;
        }
        nSc += (int)lim - js;
      }
    }
    {  // backward: j in (je, js], gap g = j-1; values use P4[j-1], P4[j], LK[j-1], PO/PP[j]
      int je = max(-1, i - DM - 1);
      je = max(je, lo + i - 1);
      if (!pfb)
        je = max(je, pmax);
      else
        for (int k = i; k < b0; k++) {
          const int q0 = PPP[k];
          if (q0 < i) {
            je = max(je, q0);
            continue;
          }
          const int y = P4[k];
          for (int e = PRo[y], ee = PRo[y + 1]; e < ee; e++) {
            int q = ps[PRe[e]];
            je = (q < i && q > je) ? q : je;
          }
        }
      int js = min(i - 1, hi + i);
      for (int j = i - 1; j > max(js, je); j--)
        if (FR[j] < len) {
          je = j;
          break;
        }
      if (js > je) {
        float flo = (float)je;
        for (int j = js - 7; j + 7 > je; j -= 8) {
          hvi8 fr;
          memcpy(&fr, FR + j, 32);
          hvf8 jj = IOTA + (float)j;
          hvi8 bl = (fr < LEN) & (jj > flo);
          if (anyv(bl)) {
            int t = 7;
            while (!bl[t]) t--;
            flo = (float)(j + t);
            je = j + 7;
          }
          const int* q = P4 + j;
          hvf8 lk8, po8, pp8, gg;
          memcpy(&lk8, LK + j - 1, 32);
          memcpy(&po8, POf + j, 32);
          memcpy(&pp8, PPf + j, 32);
          memcpy(&gg, gp + ((g0 + 7919u + (uint32_t)j) & GM), 32);
          hvf8 g1 = {rx1[q[-1]], rx1[q[0]], rx1[q[1]], rx1[q[2]], rx1[q[3]], rx1[q[4]], rx1[q[5]], rx1[q[6]]};
          hvf8 g2 = {rxl[q[0]], rxl[q[1]], rxl[q[2]], rxl[q[3]], rxl[q[4]], rxl[q[5]], rxl[q[6]], rxl[q[7]]};
          hvf8 v = g1 + g2 - lk8 - (A1 * po8 - A2 * pp8) + gg * TF;
          v = (jj > flo) ? v : NEG;
          hvi8 m = v > mx;
          mx = m ? v : mx;
          mi = m ? jj : mi;
        }
        nSc += js - (int)flo;
      }
    }
    float best = mx[0];
    for (int t = 1; t < 8; t++) best = max(best, mx[t]);
    if (best < -1e29f || rm + best - c0 <= bv) continue;
    for (int t = 0; t < 8; t++)
      if (mx[t] == best) {
        bj = (int)mi[t];
        break;
      }
    double bd;
    if (bj >= b0) {
      bd = (PO[bj + 1] - PO[b0]) * PX - OX * (PP[bj + 1] - PP[b0]);
      ap(i, b0, bj + 1, bd);
    } else {
      bd = OX * (PP[i] - PP[bj]) - (PO[i] - PO[bj]) * PX;
      ap(bj, i, b0, bd);
    }
  }
  if (getenv("HBSTAT")) fprintf(stderr, "hbLS it=%lld bo=%.6f scan=%lld\n", it, bo, nSc);
  return bo > -1e299 ? bs : vector<int>();
}
