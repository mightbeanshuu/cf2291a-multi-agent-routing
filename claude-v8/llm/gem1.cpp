// gem1.cpp: Gemini round-6 polisher: Rank 3 multi-segment / scattered-hole exact bitmask-DP LNS (collapse-last) + Rank 2 cost-aware directed k-opt / ejection chains (12 Dec). Verbatim logic, compacted formatting.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iostream>
#include <limits>
#include <numeric>
#include <string>
#include <vector>
using namespace std;
static constexpr int DP_WIN_SZ = 5, DP_MAX_K_WIN = 15, DP_MAX_K_SCAT = 16, KOPT_MAX_DEPTH = 8, KOPT_CAND_K = 16, KOPT_ROOT_K = 10, KOPT_NODE_BUDGET = 360;
static constexpr int KOPT_BRANCH[9] = {0, 0, 12, 8, 5, 4, 3, 3, 0};
static constexpr double KOPT_SLACK[9] = {0, 0, 28.0, 24.0, 18.0, 12.0, 8.0, 5.0, 0.0};
static constexpr int DP_BATCH_SIZE = 36, DP_SCAT_MOD = 4;
static constexpr int MAXN = 505, WORDS = 8;
static constexpr double NEG_INF = 1e30;
static double cpu_seconds() { struct timespec ts; clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &ts); return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9; }
struct Rng { uint64_t s; explicit Rng(uint64_t seed = 42) : s(seed ? seed : 0x9e3779b97f4a7c15ULL) {}
  uint64_t next() { s ^= s >> 12; s ^= s << 25; s ^= s >> 27; return s * 0x2545F4914F6CDD1DULL; }
  int randint(int n) { return (int)(next() % (uint64_t)n); } };
struct EvalResult { bool valid = false; double G = 0.0, E = 0.0, obj = -NEG_INF; int64_t cost = 0; };
struct RankedEdge { uint16_t a, b; double wt; };
struct Cand { uint16_t to; double wt; };
static int N, M; static int64_t L0; static long double B_ld; static double B_dbl; static double Q_tot = 0.0; static int64_t cost_const = 0;
static int64_t O_val[MAXN], pin_val[MAXN], pout_val[MAXN]; static int low_pos[MAXN], high_pos[MAXN];
static double S_mat[MAXN][MAXN], R_mat[MAXN][MAXN], W_mat[MAXN][MAXN];
static vector<pair<int, int>> dag_edges; static vector<int> adj[MAXN], radj[MAXN];
static uint64_t anc_bits[MAXN][WORDS], desc_bits[MAXN][WORDS];
static int smith_ord[MAXN], s_idx[MAXN]; static int64_t smith_prefO[MAXN + 1], smith_prefP[MAXN + 1];
static double pair_regret[MAXN][MAXN]; static uint16_t sidney_mid_tbl[MAXN][MAXN];
static double beta_rate = 0.0, gamma_rate = 0.0; static double max_in_W[MAXN + 1];
static vector<Cand> cand_out[MAXN + 1]; static vector<RankedEdge> ranked_edges;
static int cur_p[MAXN], cur_pos[MAXN]; static int cur_succ[MAXN + 1], cur_pred[MAXN + 1];
static int64_t cur_prefO[MAXN + 1], cur_prefP[MAXN + 1];
static double cur_G = 0.0, cur_E = 0.0, cur_obj = -NEG_INF; static int64_t cur_cost = 0;
static Rng rng(42); static double t_start = 0.0, t_limit = 1.0;
static inline bool time_up() { return (cpu_seconds() - t_start) >= t_limit; }
static inline bool is_anc(int u, int v) { return (anc_bits[v][u >> 6] >> (u & 63)) & 1ULL; }
static inline double W_ext(int u, int v) { return (u == N || v == N) ? 0.0 : W_mat[u][v]; }
static inline double S_ext(int u, int v) { return (u == N || v == N) ? 0.0 : S_mat[u][v]; }
static inline double R_ext(int u, int v) { return (u == N || v == N) ? 0.0 : R_mat[u][v]; }
static EvalResult evaluate_full(const int *perm) {
  EvalResult res; static int seen[MAXN], ppos[MAXN]; memset(seen, 0, sizeof(int) * N);
  for (int k = 0; k < N; ++k) { int u = perm[k]; if (u < 0 || u >= N || seen[u]) return res; if (k < low_pos[u] || k > high_pos[u]) return res; seen[u] = 1; ppos[u] = k; }
  for (const auto &e : dag_edges) if (ppos[e.first] >= ppos[e.second]) return res;
  int64_t sumO = L0; __int128 c128 = cost_const; double G = 0.0, E = 0.0;
  for (int k = 0; k < N; ++k) { int u = perm[k]; c128 += (__int128)pin_val[u] * sumO; sumO += O_val[u];
    if (k + 1 < N) { G += S_mat[u][perm[k + 1]]; E += R_mat[u][perm[k + 1]]; } }
  if ((long double)c128 > B_ld) return res;
  res.valid = true; res.G = G; res.E = E; res.cost = (int64_t)c128;
  res.obj = log(Q_tot + G) - (double)res.cost / B_dbl - 0.002 * E; return res; }
static void sync_state_arrays() {
  cur_prefO[0] = 0; cur_prefP[0] = 0;
  for (int k = 0; k < N; ++k) { int u = cur_p[k]; cur_pos[u] = k; cur_prefO[k + 1] = cur_prefO[k] + O_val[u]; cur_prefP[k + 1] = cur_prefP[k] + pin_val[u]; }
  int D = N; cur_succ[D] = cur_p[0]; cur_pred[cur_p[0]] = D;
  for (int k = 0; k + 1 < N; ++k) { cur_succ[cur_p[k]] = cur_p[k + 1]; cur_pred[cur_p[k + 1]] = cur_p[k]; }
  cur_succ[cur_p[N - 1]] = D; cur_pred[D] = cur_p[N - 1]; }
static bool try_commit(const int *cand_p) {
  EvalResult ev = evaluate_full(cand_p); if (!ev.valid || ev.obj <= cur_obj + 1e-12) return false;
  memcpy(cur_p, cand_p, sizeof(int) * N); cur_G = ev.G; cur_E = ev.E; cur_cost = ev.cost; cur_obj = ev.obj; sync_state_arrays(); return true; }
static void build_dag_closure() {
  vector<int> indeg(N, 0), topo; topo.reserve(N);
  for (int u = 0; u < N; ++u) indeg[u] = (int)radj[u].size();
  for (int u = 0; u < N; ++u) if (indeg[u] == 0) topo.push_back(u);
  for (size_t i = 0; i < topo.size(); ++i) { int u = topo[i]; for (int v : adj[u]) if (--indeg[v] == 0) topo.push_back(v); }
  for (int u : topo) for (int v : adj[u]) { anc_bits[v][u >> 6] |= (1ULL << (u & 63)); for (int w = 0; w < WORDS; ++w) anc_bits[v][w] |= anc_bits[u][w]; }
  for (int i = (int)topo.size() - 1; i >= 0; --i) { int u = topo[i]; for (int v : adj[u]) { desc_bits[u][v >> 6] |= (1ULL << (v & 63)); for (int w = 0; w < WORDS; ++w) desc_bits[u][w] |= desc_bits[v][w]; } } }
static inline bool smith_less_ratio(int64_t Oa, int64_t Pa, int64_t Ob, int64_t Pb) {
  if (Pa == 0 && Pb == 0) return Oa < Ob; if (Pa == 0) return false; if (Pb == 0) return true; return (__int128)Oa * Pb < (__int128)Ob * Pa; }
static void build_smith_and_regret() {
  iota(smith_ord, smith_ord + N, 0);
  sort(smith_ord, smith_ord + N, [](int a, int b) {
    if (pin_val[a] == 0 && pin_val[b] == 0) return (O_val[a] != O_val[b]) ? O_val[a] < O_val[b] : a < b;
    if (pin_val[a] == 0) return false; if (pin_val[b] == 0) return true;
    __int128 lhs = (__int128)O_val[a] * pin_val[b]; __int128 rhs = (__int128)O_val[b] * pin_val[a]; return (lhs != rhs) ? lhs < rhs : a < b; });
  smith_prefO[0] = 0; smith_prefP[0] = 0;
  for (int k = 0; k < N; ++k) { int u = smith_ord[k]; s_idx[u] = k; smith_prefO[k + 1] = smith_prefO[k] + O_val[u]; smith_prefP[k + 1] = smith_prefP[k] + pin_val[u]; }
  for (int a = 0; a < N; ++a) { int ia = s_idx[a]; int64_t Oa = O_val[a], Pa = pin_val[a];
    for (int b = 0; b < N; ++b) {
      if (a == b) { pair_regret[a][b] = 0.0; sidney_mid_tbl[a][b] = (uint16_t)ia; continue; }
      int ib = s_idx[b]; int64_t Ob = O_val[b], Pb = pin_val[b]; int64_t Oab = Oa + Ob, Pab = Pa + Pb;
      int lo = min(ia, ib), hi = max(ia, ib); int l = lo + 1, r = hi;
      while (l < r) { int mid = (l + r) >> 1; int x = smith_ord[mid]; if (smith_less_ratio(O_val[x], pin_val[x], Oab, Pab)) l = mid + 1; else r = mid; }
      int m = l; sidney_mid_tbl[a][b] = (uint16_t)(m < N ? m : N - 1);
      __int128 reg = 0;
      if (ia < ib) { int64_t dO1 = smith_prefO[m] - smith_prefO[ia + 1], dP1 = smith_prefP[m] - smith_prefP[ia + 1];
        int64_t dO2 = smith_prefO[ib] - smith_prefO[m], dP2 = smith_prefP[ib] - smith_prefP[m];
        reg = (__int128)Pa * dO1 - (__int128)Oa * dP1 + (__int128)Ob * dP2 - (__int128)Pb * dO2;
      } else { int64_t dO1 = smith_prefO[m] - smith_prefO[ib + 1], dP1 = smith_prefP[m] - smith_prefP[ib + 1];
        int64_t dO2 = smith_prefO[ia] - smith_prefO[m], dP2 = smith_prefP[ia] - smith_prefP[m];
        reg = (__int128)Pb * dO1 - (__int128)Ob * dP1 + (__int128)Oa * dP2 - (__int128)Pa * dO2 + (__int128)Oa * Pb - (__int128)Ob * Pa; }
      pair_regret[a][b] = (reg > 0) ? (double)reg : 0.0; } } }
static void refresh_rates_and_candidates(bool rebuild_lists) {
  beta_rate = 0.002 * (Q_tot + cur_G); gamma_rate = (Q_tot + cur_G) / B_dbl;
  for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) W_mat[i][j] = S_mat[i][j] - beta_rate * R_mat[i][j];
  for (int j = 0; j < N; ++j) { double mx = -NEG_INF; for (int i = 0; i < N; ++i) if (i != j && W_mat[i][j] > mx) mx = W_mat[i][j]; max_in_W[j] = (mx > -1e20) ? mx : 0.0; }
  max_in_W[N] = 0.0; if (!rebuild_lists) return;
  ranked_edges.clear(); vector<Cand> tmp; tmp.reserve(N);
  for (int a = 0; a < N; ++a) { tmp.clear();
    for (int b = 0; b < N; ++b) { if (a == b) continue; if (is_anc(b, a)) continue; if (low_pos[a] >= high_pos[b]) continue;
      double wt = W_mat[a][b] - gamma_rate * pair_regret[a][b]; tmp.push_back({(uint16_t)b, wt}); }
    int keep = min((int)tmp.size(), KOPT_CAND_K);
    if (keep > 0) partial_sort(tmp.begin(), tmp.begin() + keep, tmp.end(), [](const Cand &x, const Cand &y) { return x.wt > y.wt; });
    cand_out[a].assign(tmp.begin(), tmp.begin() + keep);
    for (int i = 0; i < keep; ++i) ranked_edges.push_back({(uint16_t)a, tmp[i].to, tmp[i].wt});
    if (s_idx[a] >= N - 20 && high_pos[a] == N - 1) cand_out[a].push_back({(uint16_t)N, 0.0}); }
  cand_out[N].clear();
  for (int k = 0; k < min(N, 24); ++k) { int b = smith_ord[k]; if (low_pos[b] == 0) cand_out[N].push_back({(uint16_t)b, 0.0}); }
  sort(ranked_edges.begin(), ranked_edges.end(), [](const RankedEdge &x, const RankedEdge &y) { return x.wt > y.wt; }); }
struct LayerCache { bool ready = false; vector<vector<uint32_t>> masks; vector<uint16_t> rank_in_layer; };
static LayerCache dp_cache[DP_MAX_K_SCAT + 1];
static void ensure_layer_cache(int k) {
  if (dp_cache[k].ready) return; auto &lc = dp_cache[k]; lc.masks.assign(k + 1, {}); uint32_t lim = 1u << k;
  if (k <= DP_MAX_K_WIN) lc.rank_in_layer.resize(lim);
  for (uint32_t m = 0; m < lim; ++m) { int pc = __builtin_popcount(m); if (k <= DP_MAX_K_WIN) lc.rank_in_layer[m] = (uint16_t)lc.masks[pc].size(); lc.masks[pc].push_back(m); }
  lc.ready = true; }
static double dp_col[1u << DP_MAX_K_SCAT]; static uint16_t par_col[1u << DP_MAX_K_SCAT]; static int64_t mask_O_tbl[1u << DP_MAX_K_SCAT];
static double dp_exp[2][6435 * 16]; static uint8_t par_exp[(1u << DP_MAX_K_WIN) * 16];
static int solve_dp_holes(const int *H, int k, double gamma_eff, bool &hit_budget) {
  hit_budget = false; if (k < 2) return 0;
  bool has_adj = false; bool adj_prev[DP_MAX_K_SCAT], adj_next[DP_MAX_K_SCAT];
  for (int t = 0; t < k; ++t) { adj_prev[t] = (t > 0 && H[t] == H[t - 1] + 1); adj_next[t] = (t + 1 < k && H[t + 1] == H[t] + 1); if (adj_prev[t]) has_adj = true; }
  if (has_adj && k > DP_MAX_K_WIN) return 0; if (!has_adj && k > DP_MAX_K_SCAT) return 0;
  ensure_layer_cache(k);
  int U[DP_MAX_K_SCAT]; static bool is_hole[MAXN]; memset(is_hole, 0, sizeof(bool) * N);
  for (int t = 0; t < k; ++t) { U[t] = cur_p[H[t]]; is_hole[H[t]] = true; }
  int64_t fixedO_before[DP_MAX_K_SCAT], fixedP_after[DP_MAX_K_SCAT]; int64_t runO = 0; int hi_ptr = 0;
  for (int pos = 0; pos < N; ++pos) { if (is_hole[pos]) fixedO_before[hi_ptr++] = runO; else runO += O_val[cur_p[pos]]; }
  int64_t runP = 0; hi_ptr = k - 1;
  for (int pos = N - 1; pos >= 0; --pos) { if (is_hole[pos]) fixedP_after[hi_ptr--] = runP; else runP += pin_val[cur_p[pos]]; }
  int eff_l[DP_MAX_K_SCAT], eff_r[DP_MAX_K_SCAT]; uint32_t sub_anc[DP_MAX_K_SCAT];
  for (int i = 0; i < k; ++i) { int u = U[i]; int el = low_pos[u], er = high_pos[u];
    for (int pos = 0; pos < N; ++pos) { if (is_hole[pos]) continue; int f = cur_p[pos]; if (is_anc(f, u)) el = max(el, pos + 1); if (is_anc(u, f)) er = min(er, pos - 1); }
    eff_l[i] = el; eff_r[i] = er; uint32_t sa = 0;
    for (int j = 0; j < k; ++j) if (i != j && is_anc(U[j], u)) sa |= (1u << j);
    sub_anc[i] = sa; }
  double subW[DP_MAX_K_SCAT][DP_MAX_K_SCAT]; double g_pin[DP_MAX_K_SCAT];
  for (int i = 0; i < k; ++i) { g_pin[i] = gamma_eff * (double)pin_val[U[i]]; for (int j = 0; j < k; ++j) subW[i][j] = W_mat[U[i]][U[j]]; }
  uint32_t full_mask = (1u << k) - 1u; mask_O_tbl[0] = 0;
  for (uint32_t m = 1; m <= full_mask; ++m) { uint32_t lb = m & -m; mask_O_tbl[m] = mask_O_tbl[m ^ lb] + O_val[U[__builtin_ctz(lb)]]; }
  const auto &lc = dp_cache[k]; dp_col[0] = 0.0; int cur_exp = 0;
  for (int t = 0; t < k; ++t) {
    bool from_exp = adj_prev[t]; bool to_exp = adj_next[t]; int nxt_exp = cur_exp ^ 1;
    const auto &nxt_masks = lc.masks[t + 1];
    if (!to_exp) { for (uint32_t nm : nxt_masks) dp_col[nm] = -NEG_INF; }
    else { double *dst = dp_exp[nxt_exp]; size_t cnt = nxt_masks.size() * 16; for (size_t z = 0; z < cnt; ++z) dst[z] = -NEG_INF; }
    uint32_t allow_t = 0; double base_val[DP_MAX_K_SCAT]; int pos_t = H[t];
    int64_t L_pref = L0 + fixedO_before[t]; int64_t P_suff = fixedP_after[t];
    for (int i = 0; i < k; ++i) {
      if (eff_l[i] <= pos_t && pos_t <= eff_r[i]) { allow_t |= (1u << i); int u = U[i]; double bv = 0.0;
        if (!from_exp && pos_t > 0) bv += W_mat[cur_p[pos_t - 1]][u];
        if (!to_exp && pos_t + 1 < N) bv += W_mat[u][cur_p[pos_t + 1]];
        __int128 c0 = (__int128)pin_val[u] * L_pref + (__int128)O_val[u] * P_suff;
        bv -= gamma_eff * (double)c0; base_val[i] = bv; } }
    if (allow_t == 0) return 0;
    const auto &cur_masks = lc.masks[t];
    if (!from_exp && !to_exp) {
      for (uint32_t m : cur_masks) { double v = dp_col[m]; if (v <= -1e29) continue; uint32_t av = allow_t & ~m; double mO = (double)mask_O_tbl[m];
        while (av) { int i = __builtin_ctz(av); av &= av - 1; if ((m & sub_anc[i]) != sub_anc[i]) continue;
          double nv = v + base_val[i] - g_pin[i] * mO; uint32_t nm = m | (1u << i);
          if (nv > dp_col[nm]) { dp_col[nm] = nv; par_col[nm] = (uint16_t)i; } } }
    } else if (!from_exp && to_exp) {
      double *dst = dp_exp[nxt_exp]; const auto &rk = lc.rank_in_layer;
      for (uint32_t m : cur_masks) { double v = dp_col[m]; if (v <= -1e29) continue; uint32_t av = allow_t & ~m; double mO = (double)mask_O_tbl[m];
        while (av) { int i = __builtin_ctz(av); av &= av - 1; if ((m & sub_anc[i]) != sub_anc[i]) continue;
          double nv = v + base_val[i] - g_pin[i] * mO; uint32_t nm = m | (1u << i); dst[(size_t)rk[nm] * 16 + i] = nv; } }
    } else if (from_exp && to_exp) {
      const double *src = dp_exp[cur_exp]; double *dst = dp_exp[nxt_exp]; const auto &rk = lc.rank_in_layer;
      for (uint32_t m : cur_masks) { uint32_t av = allow_t & ~m; if (!av) continue; const double *row = src + (size_t)rk[m] * 16;
        int act_p[16]; double act_v[16]; int na = 0; uint32_t pm = m;
        while (pm) { int p = __builtin_ctz(pm); pm &= pm - 1; if (row[p] > -1e29) { act_p[na] = p; act_v[na] = row[p]; ++na; } }
        if (na == 0) continue; double mO = (double)mask_O_tbl[m];
        while (av) { int i = __builtin_ctz(av); av &= av - 1; if ((m & sub_anc[i]) != sub_anc[i]) continue;
          double best_v = -NEG_INF; int best_p = act_p[0];
          for (int a = 0; a < na; ++a) { double c = act_v[a] + subW[act_p[a]][i]; if (c > best_v) { best_v = c; best_p = act_p[a]; } }
          double nv = best_v + base_val[i] - g_pin[i] * mO; uint32_t nm = m | (1u << i);
          dst[(size_t)rk[nm] * 16 + i] = nv; par_exp[(nm << 4) | i] = (uint8_t)best_p; } }
    } else {
      const double *src = dp_exp[cur_exp]; const auto &rk = lc.rank_in_layer;
      for (uint32_t m : cur_masks) { uint32_t av = allow_t & ~m; if (!av) continue; const double *row = src + (size_t)rk[m] * 16;
        int act_p[16]; double act_v[16]; int na = 0; uint32_t pm = m;
        while (pm) { int p = __builtin_ctz(pm); pm &= pm - 1; if (row[p] > -1e29) { act_p[na] = p; act_v[na] = row[p]; ++na; } }
        if (na == 0) continue; double mO = (double)mask_O_tbl[m];
        while (av) { int i = __builtin_ctz(av); av &= av - 1; if ((m & sub_anc[i]) != sub_anc[i]) continue;
          double best_v = -NEG_INF; int best_p = act_p[0];
          for (int a = 0; a < na; ++a) { double c = act_v[a] + subW[act_p[a]][i]; if (c > best_v) { best_v = c; best_p = act_p[a]; } }
          double nv = best_v + base_val[i] - g_pin[i] * mO; uint32_t nm = m | (1u << i);
          if (nv > dp_col[nm]) { dp_col[nm] = nv; par_col[nm] = (uint16_t)((i << 5) | best_p); } } } }
    if (to_exp) cur_exp = nxt_exp; }
  if (dp_col[full_mask] <= -1e29) return 0;
  int sol[DP_MAX_K_SCAT]; uint32_t mask = full_mask; bool in_exp = false; int cur_last = -1;
  for (int t = k - 1; t >= 0; --t) {
    if (!in_exp) { uint16_t code = par_col[mask];
      if (adj_prev[t]) { int i = code >> 5; int pl = code & 31; sol[t] = U[i]; mask ^= (1u << i); in_exp = true; cur_last = pl; }
      else { int i = (int)code; sol[t] = U[i]; mask ^= (1u << i); in_exp = false; cur_last = -1; }
    } else { int i = cur_last; sol[t] = U[i];
      if (adj_prev[t]) { int pl = par_exp[(mask << 4) | i]; mask ^= (1u << i); in_exp = true; cur_last = pl; }
      else { mask ^= (1u << i); in_exp = false; cur_last = -1; } } }
  bool changed = false; for (int t = 0; t < k; ++t) if (sol[t] != U[t]) { changed = true; break; }
  if (!changed) return 0;
  int cand_p[MAXN]; memcpy(cand_p, cur_p, sizeof(int) * N); for (int t = 0; t < k; ++t) cand_p[H[t]] = sol[t];
  EvalResult ev = evaluate_full(cand_p);
  if (!ev.valid) { int64_t sumO = L0; __int128 c128 = cost_const;
    for (int pos = 0; pos < N; ++pos) { c128 += (__int128)pin_val[cand_p[pos]] * sumO; sumO += O_val[cand_p[pos]]; }
    if ((long double)c128 > B_ld) hit_budget = true; return 0; }
  if (ev.obj > cur_obj + 1e-12) { memcpy(cur_p, cand_p, sizeof(int) * N); cur_G = ev.G; cur_E = ev.E; cur_cost = ev.cost; cur_obj = ev.obj; sync_state_arrays(); return 1; }
  return 0; }
static int build_three_window_holes(int a, int b, int jitter, int *H_out) {
  int pa = cur_pos[a], pb = cur_pos[b]; int mid = (int)sidney_mid_tbl[a][b]; if (mid >= N) mid = N - 1;
  int centers[3] = {pa, mid, pb}; int half = DP_WIN_SZ / 2; static bool mark[MAXN]; memset(mark, 0, sizeof(bool) * N);
  for (int c = 0; c < 3; ++c) { int ctr = max(0, min(N - 1, centers[c] + (c == 1 ? jitter : 0))); int lo = max(0, ctr - half); int hi = min(N - 1, lo + DP_WIN_SZ - 1); lo = max(0, hi - DP_WIN_SZ + 1);
    for (int p = lo; p <= hi; ++p) mark[p] = true; }
  int cnt = 0; for (int p = 0; p < N; ++p) if (mark[p]) ++cnt;
  int target_k = min(N, DP_MAX_K_WIN - 1); int step = 0;
  while (cnt < target_k && step < N) { bool added = false;
    for (int p = 0; p < N && cnt < target_k; ++p) { if (!mark[p] && ((p > 0 && mark[p - 1]) || (p + 1 < N && mark[p + 1]))) { mark[p] = true; ++cnt; added = true; break; } }
    if (!added) break; ++step; }
  int k = 0; for (int p = 0; p < N; ++p) if (mark[p] && k < DP_MAX_K_WIN) H_out[k++] = p;
  return k; }
static int build_scattered_holes(int a, int b, int *H_out) {
  int pa = cur_pos[a], pb = cur_pos[b]; int mid = (int)sidney_mid_tbl[a][b]; if (mid >= N) mid = N - 1;
  static bool mark[MAXN]; memset(mark, 0, sizeof(bool) * N); int k = 0;
  auto try_add = [&](int p) { if (k >= DP_MAX_K_SCAT || p < 0 || p >= N) return; if (mark[p] || (p > 0 && mark[p - 1]) || (p + 1 < N && mark[p + 1])) return; mark[p] = true; ++k; };
  if (rng.next() & 1) { try_add(pa); if (pb > 0) try_add(pb - 1); } else { try_add(pb); if (pa + 1 < N) try_add(pa + 1); }
  try_add(mid); int anchors[3] = {pa, mid, pb};
  for (int d = 2; d <= 18 && k < DP_MAX_K_SCAT; d += 2) for (int c = 0; c < 3 && k < DP_MAX_K_SCAT; ++c) { try_add(anchors[c] - d); try_add(anchors[c] + d); }
  int out_k = 0; for (int p = 0; p < N; ++p) if (mark[p]) H_out[out_k++] = p;
  return out_k; }
struct KOptRunner {
  bool cut_used[MAXN + 1]; int broken_cut[KOPT_MAX_DEPTH]; int link_cut[KOPT_MAX_DEPTH];
  int nodes_left = 0; bool improved = false; int best_p[MAXN]; double best_obj = -NEG_INF;
  static inline int cut_id(int u) { return (u == N) ? 0 : (cur_pos[u] + 1); }
  static inline int cut_tail(int c) { return (c == 0) ? N : cur_p[c - 1]; }
  static inline int cut_head(int c) { return (c == N) ? N : cur_p[c]; }
  void evaluate_closed(int d) {
    int sc[KOPT_MAX_DEPTH], st_raw[KOPT_MAX_DEPTH];
    for (int i = 0; i < d; ++i) { sc[i] = broken_cut[i]; st_raw[i] = link_cut[i]; }
    for (int i = 1; i < d; ++i) { int kc = sc[i], kt = st_raw[i], j = i - 1; while (j >= 0 && sc[j] > kc) { sc[j + 1] = sc[j]; st_raw[j + 1] = st_raw[j]; --j; } sc[j + 1] = kc; st_raw[j + 1] = kt; }
    int target_idx[KOPT_MAX_DEPTH];
    for (int i = 0; i < d; ++i) { int t = 0; while (sc[t] != st_raw[i]) ++t; target_idx[i] = t; }
    int order[KOPT_MAX_DEPTH]; int cur = d - 1;
    for (int step = 0; step < d; ++step) { int nxt = target_idx[(cur + 1 == d) ? 0 : (cur + 1)]; order[step] = nxt; cur = nxt; if (step < d - 1 && cur == d - 1) return; }
    if (cur != d - 1) return;
    struct Iv { int L, R, newL, shift; }; Iv iv[KOPT_MAX_DEPTH + 2]; int m = 0, run_pos = 0;
    if (sc[0] > 0) { iv[m++] = {0, sc[0] - 1, run_pos, run_pos - 0}; run_pos += sc[0]; }
    for (int step = 0; step < d - 1; ++step) { int seg = order[step]; int L = sc[seg], R = sc[seg + 1] - 1; iv[m++] = {L, R, run_pos, run_pos - L}; run_pos += (R - L + 1); }
    if (sc[d - 1] < N) { int L = sc[d - 1], R = N - 1; iv[m++] = {L, R, run_pos, run_pos - L}; run_pos += (R - L + 1); }
    __int128 old_cross = 0, new_cross = 0; int64_t runO = 0;
    for (int i = 0; i < m; ++i) { int64_t segO = cur_prefO[iv[i].R + 1] - cur_prefO[iv[i].L]; int64_t segP = cur_prefP[iv[i].R + 1] - cur_prefP[iv[i].L];
      old_cross += (__int128)cur_prefO[iv[i].L] * segP; new_cross += (__int128)runO * segP; runO += segO; }
    __int128 new_cost = (__int128)cur_cost + (new_cross - old_cross);
    if ((long double)new_cost > B_ld) return;
    double dS = 0.0, dR = 0.0;
    for (int i = 0; i < d; ++i) { int a = cut_tail(broken_cut[i]); int bo = cut_head(broken_cut[i]); int bn = cut_head(link_cut[i]);
      dS += S_ext(a, bn) - S_ext(a, bo); dR += R_ext(a, bn) - R_ext(a, bo); }
    double new_G = cur_G + dS, new_E = cur_E + dR;
    double new_obj = log(Q_tot + new_G) - (double)new_cost / B_dbl - 0.002 * new_E;
    if (new_obj <= best_obj + 1e-12) return;
    for (int i = 0; i < m; ++i) { int sh = iv[i].shift; if (sh == 0) continue;
      for (int pos = iv[i].L; pos <= iv[i].R; ++pos) { int u = cur_p[pos]; int np = pos + sh; if (np < low_pos[u] || np > high_pos[u]) return; } }
    auto get_new_pos = [&](int old_p) -> int { for (int i = 0; i < m; ++i) if (old_p >= iv[i].L && old_p <= iv[i].R) return old_p + iv[i].shift; return old_p; };
    for (int i = 0; i < m; ++i) {
      if (iv[i].shift > 0) { for (int pos = iv[i].L; pos <= iv[i].R; ++pos) { int u = cur_p[pos], npu = pos + iv[i].shift; for (int v : adj[u]) if (npu >= get_new_pos(cur_pos[v])) return; } }
      else if (iv[i].shift < 0) { for (int pos = iv[i].L; pos <= iv[i].R; ++pos) { int v = cur_p[pos], npv = pos + iv[i].shift; for (int u : radj[v]) if (get_new_pos(cur_pos[u]) >= npv) return; } } }
    int idx = 0; for (int i = 0; i < m; ++i) for (int pos = iv[i].L; pos <= iv[i].R; ++pos) best_p[idx++] = cur_p[pos];
    best_obj = new_obj; improved = true; }
  void dfs(int d, int x, int b_open, int c_open, double gainW) {
    if (improved || nodes_left <= 0) return; --nodes_left;
    if (d >= 3 && x != N - 0 && b_open != cur_succ[x]) { if (gainW + W_ext(x, b_open) > -35.0) { link_cut[d - 1] = c_open; evaluate_closed(d); if (improved) return; } }
    else if (d >= 3 && x == N && b_open != cur_succ[N]) { if (gainW + W_ext(x, b_open) > -35.0) { link_cut[d - 1] = c_open; evaluate_closed(d); if (improved) return; } }
    if (d >= KOPT_MAX_DEPTH || nodes_left <= 0) return;
    struct Ext { int y, cy, x_next; double ngain, prio; }; Ext exts[64]; int ne = 0;
    double slack = KOPT_SLACK[d]; double close_ub = max_in_W[b_open];
    for (const auto &c : cand_out[x]) { int y = (int)c.to; if (y == cur_succ[x] || y == b_open) continue;
      int xn = cur_pred[y]; int cy = cut_id(xn); if (cut_used[cy]) continue;
      double ng = gainW + W_ext(x, y) - W_ext(xn, y); if (ng + close_ub < -slack) continue;
      double pr = ng + 0.25 * c.wt; exts[ne++] = {y, cy, xn, ng, pr}; }
    if (ne == 0) return;
    int blim = min(ne, KOPT_BRANCH[d]);
    partial_sort(exts, exts + blim, exts + ne, [](const Ext &a, const Ext &b) { return a.prio > b.prio; });
    for (int i = 0; i < blim && !improved && nodes_left > 0; ++i) { int cy = exts[i].cy; cut_used[cy] = true; broken_cut[d] = cy; link_cut[d - 1] = cy;
      dfs(d + 1, exts[i].x_next, b_open, c_open, exts[i].ngain); cut_used[cy] = false; } }
  int run_sweep(int &iters_done) {
    if (N < 4) return 0; int accepted = 0; vector<int> roots(N + 1); iota(roots.begin(), roots.end(), 0);
    for (int i = N; i > 0; --i) swap(roots[i], roots[rng.randint(i + 1)]);
    memset(cut_used, 0, sizeof(bool) * (N + 1));
    for (int u : roots) { if (time_up()) break; int lim = min((int)cand_out[u].size(), KOPT_ROOT_K);
      for (int ci = 0; ci < lim; ++ci) { if (time_up()) break;
        int v = (int)cand_out[u][ci].to; if (v == cur_succ[u]) continue;
        int b_open = cur_succ[u]; int x1 = cur_pred[v]; int c0 = cut_id(u); int c1 = cut_id(x1); if (c0 == c1) continue;
        double g0 = W_ext(u, v) - W_ext(u, b_open) - W_ext(x1, v); ++iters_done;
        cut_used[c0] = cut_used[c1] = true; broken_cut[0] = c0; broken_cut[1] = c1; link_cut[0] = c1;
        nodes_left = KOPT_NODE_BUDGET; improved = false; best_obj = cur_obj;
        dfs(2, x1, b_open, c0, g0); cut_used[c0] = cut_used[c1] = false;
        if (improved && try_commit(best_p)) { ++accepted; break; } } }
    return accepted; } };
static KOptRunner kopt;
int main(int argc, char **argv) {
  ios::sync_with_stdio(false); cin.tie(nullptr); t_start = cpu_seconds();
  if (argc < 3) { cerr << "Usage: " << argv[0] << " INSTANCE_FILE ORDER_FILE\n"; return 1; }
  if (const char *env_t = getenv("POLISH_SECONDS")) { double v = atof(env_t); if (v > 0.0) t_limit = v; }
  if (const char *env_s = getenv("POLISH_SEED")) rng = Rng((uint64_t)strtoull(env_s, nullptr, 10));
  ifstream fin(argv[1]); if (!fin) { cerr << "Failed to open instance file\n"; return 1; }
  fin >> N >> L0 >> B_ld; B_dbl = (double)B_ld; Q_tot = 0.0; __int128 sum_po = 0, sum_p = 0;
  for (int i = 0; i < N; ++i) { double qi; fin >> qi >> O_val[i] >> pin_val[i] >> pout_val[i]; Q_tot += qi; sum_po += (__int128)pout_val[i] * O_val[i]; sum_p += (__int128)pout_val[i]; }
  for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) fin >> S_mat[i][j];
  for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) fin >> R_mat[i][j];
  fin >> M; dag_edges.reserve(M);
  for (int i = 0; i < M; ++i) { int u, v; fin >> u >> v; --u; --v; dag_edges.push_back({u, v}); adj[u].push_back(v); radj[v].push_back(u); }
  for (int i = 0; i < N; ++i) { int l, r; fin >> l >> r; low_pos[i] = l - 1; high_pos[i] = r - 1; }
  fin.close();
  ifstream ford(argv[2]); if (!ford) { cerr << "Failed to open order file\n"; return 1; }
  for (int k = 0; k < N; ++k) { int id; ford >> id; cur_p[k] = id - 1; }
  ford.close();
  cost_const = (int64_t)sum_po; EvalResult init_ev = evaluate_full(cur_p);
  if (!init_ev.valid) { cost_const = (int64_t)sum_p; init_ev = evaluate_full(cur_p); }
  if (!init_ev.valid) { cost_const = 0; init_ev = evaluate_full(cur_p); }
  if (!init_ev.valid) { cerr << "ERROR: Input order is infeasible!\n"; return 2; }
  int init_p[MAXN]; memcpy(init_p, cur_p, sizeof(int) * N);
  cur_G = init_ev.G; cur_E = init_ev.E; cur_cost = init_ev.cost; cur_obj = init_ev.obj; double obj_before = cur_obj; sync_state_arrays();
  build_dag_closure(); build_smith_and_regret(); refresh_rates_and_candidates(true);
  int accepted_kopt = 0, accepted_dp = 0; int iters_kopt = 0, iters_dp = 0; size_t edge_cursor = 0; int dp_pass = 0;
  while (!time_up()) {
    int acc2 = kopt.run_sweep(iters_kopt); accepted_kopt += acc2; if (acc2 > 0) refresh_rates_and_candidates(false);
    if (time_up()) break;
    int n_edges = (int)ranked_edges.size(); int batch_acc = 0;
    for (int b = 0; b < DP_BATCH_SIZE && !time_up() && n_edges > 0; ++b) {
      int a = -1, tgt = -1; int scanned = 0; int scan_cap = min(n_edges, max(400, 4 * N));
      while (scanned < scan_cap) { if (edge_cursor >= (size_t)n_edges) { edge_cursor = 0; ++dp_pass; }
        const auto &re = ranked_edges[edge_cursor++]; ++scanned; if (cur_succ[re.a] != re.b) { a = re.a; tgt = re.b; break; } }
      if (a < 0) break;
      int H[DP_MAX_K_SCAT]; int k = 0; bool use_scat = (N >= 24) && ((iters_dp % DP_SCAT_MOD) == (DP_SCAT_MOD - 1));
      if (use_scat) k = build_scattered_holes(a, tgt, H); else { int jitter = (dp_pass == 0) ? 0 : (rng.randint(5) - 2); k = build_three_window_holes(a, tgt, jitter, H); }
      ++iters_dp; bool hit_budget = false; int got = solve_dp_holes(H, k, gamma_rate, hit_budget);
      if (!got && hit_budget && !time_up()) got = solve_dp_holes(H, k, gamma_rate * 1.8, hit_budget);
      if (got) { ++accepted_dp; ++batch_acc; if ((accepted_dp & 3) == 0) refresh_rates_and_candidates(false); } }
    if (batch_acc > 0) refresh_rates_and_candidates(true); }
  EvalResult final_ev = evaluate_full(cur_p);
  if (!final_ev.valid || final_ev.obj < obj_before) { memcpy(cur_p, init_p, sizeof(int) * N); final_ev = init_ev; }
  for (int k = 0; k < N; ++k) { if (k) cout << ' '; cout << (cur_p[k] + 1); } cout << '\n';
  cerr.setf(ios::fixed); cerr.precision(8);
  cerr << "accepted=" << (accepted_kopt + accepted_dp) << " (kopt=" << accepted_kopt << ", dp=" << accepted_dp << ")" << " obj_before=" << obj_before << " obj_after=" << final_ev.obj
       << " delta=" << (final_ev.obj - obj_before) << " iters=" << (iters_kopt + iters_dp) << " (kopt=" << iters_kopt << ", dp=" << iters_dp << ")" << " cpu=" << (cpu_seconds() - t_start) << "s\n";
  return 0; }
