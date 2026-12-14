// gem8: Gemini round-8 local search (candidate-edge 3-opt, ratio chain relocation, block swaps, ILS cycles, Sidney sweep)
// transcribed from Gemini answer 12 Dec; harness main() added (polisher I/O like gpt1.cpp)
#include <bits/stdc++.h>
using namespace std;

struct Instance {
  int N = 0; double Q = 0.0, B = 1.0, L0 = 0.0;
  vector<double> O, pin, pout; vector<int> l, r;
  vector<vector<double>> S, R; vector<vector<int>> prec_out;
};

namespace {
struct Rng {
  uint64_t s;
  explicit Rng(uint64_t seed = 0x9e3779b97f4a7c15ULL) : s(seed ? seed : 1) {}
  inline uint64_t next() { s ^= s >> 12; s ^= s << 25; s ^= s >> 27; return s * 0x2545F4914F6CDD1DULL; }
  inline int randint(int n) { return (int)(next() % (uint64_t)n); }
  inline int randrange(int lo, int hi) { return lo + randint(hi - lo + 1); }
  inline double uniform() { return (next() >> 11) * (1.0 / 9007199254740992.0); }
};
struct Bitset512 {
  array<uint64_t, 8> w{};
  inline void set(int i) { w[i >> 6] |= (1ULL << (i & 63)); }
  inline bool test(int i) const { return (w[i >> 6] >> (i & 63)) & 1ULL; }
  inline void or_with(const Bitset512& o) { for (int k = 0; k < 8; ++k) w[k] |= o.w[k]; }
  inline bool intersects(const Bitset512& o) const { for (int k = 0; k < 8; ++k) if (w[k] & o.w[k]) return true; return false; }
};

class LocalSearchSolver {
  static constexpr int MAX_K = 24;
  const Instance& inst; int N; double invB, const_cost; bool has_windows = false, has_prec = false;
  vector<int> L, Rwin; vector<vector<int>> prec_in; vector<Bitset512> anc, desc;
  vector<double> smith_ratio; vector<int> smith_rank;
  vector<array<int, MAX_K>> top_out, top_in; vector<int> top_out_sz, top_in_sz;
  vector<double> Sflat, Rflat;
  vector<int> ord, pos, tmp; vector<double> prefO, prefP;
  double curG = 0, curE = 0, curCost = 0, curObj = -1e100, cur_ov_pen = 50.0, max_allowed_cost = 1e100, cur_alpha = 1e-4;
  vector<int> best_ord; double bestF = -1e100; bool has_feas_best = false; double min_seen_cost = 1e100;
  Rng rng;
public:
  uint64_t acc[6] = {0,0,0,0,0,0};
private:
  inline double getS(int u, int v) const { return Sflat[u * N + v]; }
  inline double getR(int u, int v) const { return Rflat[u * N + v]; }
  inline double edge_w(int u, int v) const { return cur_alpha * getS(u, v) - 0.002 * getR(u, v); }
  inline double true_F(double g, double e, double cost) const { return log(inst.Q + g) - cost * invB - 0.002 * e; }
  inline double penalized_obj(double g, double e, double cost) const {
    double f = true_F(g, e, cost); if (cost > inst.B) f -= cur_ov_pen * (cost - inst.B) * invB; return f; }
  inline int ratio_to_pos(double rho) const {
    auto it = lower_bound(smith_ratio.begin(), smith_ratio.end(), rho); int r = (int)(it - smith_ratio.begin()); return min(r, N - 1); }

  void build_candidates(double alpha) {
    cur_alpha = alpha; vector<pair<double, int>> buf; buf.reserve(N);
    for (int u = 0; u < N; ++u) {
      buf.clear();
      for (int v = 0; v < N; ++v) {
        if (u == v) continue;
        if (has_windows && max(L[u], L[v] - 1) > min(Rwin[u], Rwin[v] - 1)) continue;
        if (has_prec) { if (anc[u].test(v)) continue; if (desc[u].intersects(anc[v])) continue; }
        buf.emplace_back(alpha * getS(u, v) - 0.002 * getR(u, v), v);
      }
      int k = min<int>(MAX_K, (int)buf.size());
      if (k > 0) { partial_sort(buf.begin(), buf.begin() + k, buf.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        for (int i = 0; i < k; ++i) top_out[u][i] = buf[i].second; }
      top_out_sz[u] = k;
    }
    for (int v = 0; v < N; ++v) {
      buf.clear();
      for (int u = 0; u < N; ++u) {
        if (u == v) continue;
        if (has_windows && max(L[u], L[v] - 1) > min(Rwin[u], Rwin[v] - 1)) continue;
        if (has_prec) { if (anc[u].test(v)) continue; if (desc[u].intersects(anc[v])) continue; }
        buf.emplace_back(alpha * getS(u, v) - 0.002 * getR(u, v), u);
      }
      int k = min<int>(MAX_K, (int)buf.size());
      if (k > 0) { partial_sort(buf.begin(), buf.begin() + k, buf.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        for (int i = 0; i < k; ++i) top_in[v][i] = buf[i].second; }
      top_in_sz[v] = k;
    }
  }
  void recompute_state() {
    prefO[0] = 0; prefP[0] = 0; double g = 0, e = 0, inv_cost = 0;
    for (int i = 0; i < N; ++i) { int u = ord[i]; pos[u] = i; inv_cost += prefO[i] * inst.pin[u];
      prefO[i + 1] = prefO[i] + inst.O[u]; prefP[i + 1] = prefP[i] + inst.pin[u];
      if (i + 1 < N) { g += getS(u, ord[i + 1]); e += getR(u, ord[i + 1]); } }
    curG = g; curE = e; curCost = const_cost + inv_cost; curObj = penalized_obj(curG, curE, curCost); record_if_best();
  }
  inline void record_if_best() {
    if (curCost <= inst.B + 1e-9) { double f = true_F(curG, curE, curCost);
      if (!has_feas_best || f > bestF) { has_feas_best = true; bestF = f; best_ord = ord; } }
    else if (!has_feas_best && curCost < min_seen_cost) { min_seen_cost = curCost; best_ord = ord; }
  }
  inline bool metro(double dObj, double T) {
    if (T <= 0.0) return dObj > 1e-12;
    if (dObj < 0.0) { double x = dObj / T; if (x < -40.0 || rng.uniform() >= exp(x)) return false; }
    return true;
  }
  bool try_adj_block_swap(int a, int b, int c, double T, bool force_accept = false) {
    if (a < 0 || a > b || b >= c || c >= N) return false;
    double oX = prefO[b + 1] - prefO[a], pX = prefP[b + 1] - prefP[a];
    double oY = prefO[c + 1] - prefO[b + 1], pY = prefP[c + 1] - prefP[b + 1];
    double dCost = oY * pX - oX * pY, newCost = curCost + dCost;
    if (newCost > max_allowed_cost) return false;
    int ua = ord[a], ub = ord[b], ub1 = ord[b + 1], uc = ord[c];
    double dG = getS(uc, ua) - getS(ub, ub1), dE = getR(uc, ua) - getR(ub, ub1);
    if (a > 0) { int up = ord[a - 1]; dG += getS(up, ub1) - getS(up, ua); dE += getR(up, ub1) - getR(up, ua); }
    if (c + 1 < N) { int un = ord[c + 1]; dG += getS(ub, un) - getS(uc, un); dE += getR(ub, un) - getR(uc, un); }
    double newG = curG + dG, newE = curE + dE, newObj = penalized_obj(newG, newE, newCost), dObj = newObj - curObj;
    if (!force_accept && !metro(dObj, T)) return false;
    int lenX = b - a + 1, lenY = c - b;
    if (has_windows) {
      for (int t = a; t <= b; ++t) if (t + lenY > Rwin[ord[t]]) return false;
      for (int t = b + 1; t <= c; ++t) if (t - lenX < L[ord[t]]) return false;
    }
    if (has_prec) {
      if (lenX <= lenY) { for (int t = a; t <= b; ++t) for (int v : inst.prec_out[ord[t]]) if (pos[v] > b && pos[v] <= c) return false; }
      else { for (int t = b + 1; t <= c; ++t) for (int u : prec_in[ord[t]]) if (pos[u] >= a && pos[u] <= b) return false; }
    }
    rotate(ord.begin() + a, ord.begin() + b + 1, ord.begin() + c + 1);
    for (int t = a; t <= c; ++t) { int u = ord[t]; pos[u] = t; prefO[t + 1] = prefO[t] + inst.O[u]; prefP[t + 1] = prefP[t] + inst.pin[u]; }
    curG = newG; curE = newE; curCost = newCost; curObj = newObj; record_if_best(); return true;
  }
  bool try_swap_blocks(int i, int j, int p, int q, double T, bool force_accept = false) {
    if (i < 0 || i > j || j >= p || p > q || q >= N) return false;
    if (j + 1 == p) return try_adj_block_swap(i, j, q, T, force_accept);
    double oA = prefO[j + 1] - prefO[i], pA = prefP[j + 1] - prefP[i];
    double oM = prefO[p] - prefO[j + 1], pM = prefP[p] - prefP[j + 1];
    double oC = prefO[q + 1] - prefO[p], pC = prefP[q + 1] - prefP[p];
    double dCost = oC * (pM + pA) - oA * (pM + pC) + oM * (pA - pC), newCost = curCost + dCost;
    if (newCost > max_allowed_cost) return false;
    int ui = ord[i], uj = ord[j], uj1 = ord[j + 1], up1 = ord[p - 1], up = ord[p], uq = ord[q];
    double dG = (getS(uq, uj1) + getS(up1, ui)) - (getS(uj, uj1) + getS(up1, up));
    double dE = (getR(uq, uj1) + getR(up1, ui)) - (getR(uj, uj1) + getR(up1, up));
    if (i > 0) { int ul = ord[i - 1]; dG += getS(ul, up) - getS(ul, ui); dE += getR(ul, up) - getR(ul, ui); }
    if (q + 1 < N) { int ur = ord[q + 1]; dG += getS(uj, ur) - getS(uq, ur); dE += getR(uj, ur) - getR(uq, ur); }
    double newG = curG + dG, newE = curE + dE, newObj = penalized_obj(newG, newE, newCost), dObj = newObj - curObj;
    if (!force_accept && !metro(dObj, T)) return false;
    int lenA = j - i + 1, lenC = q - p + 1;
    if (has_windows) {
      int shiftA = q - j, shiftC = p - i;
      for (int t = i; t <= j; ++t) if (t + shiftA > Rwin[ord[t]]) return false;
      for (int t = p; t <= q; ++t) if (t - shiftC < L[ord[t]]) return false;
      int dM = lenC - lenA;
      if (dM > 0) { for (int t = j + 1; t < p; ++t) if (t + dM > Rwin[ord[t]]) return false; }
      else if (dM < 0) { for (int t = j + 1; t < p; ++t) if (t + dM < L[ord[t]]) return false; }
    }
    if (has_prec) {
      for (int t = i; t <= j; ++t) for (int v : inst.prec_out[ord[t]]) if (pos[v] > j && pos[v] <= q) return false;
      for (int t = p; t <= q; ++t) for (int u : prec_in[ord[t]]) if (pos[u] >= i && pos[u] < p) return false;
    }
    int idx = 0;
    for (int t = p; t <= q; ++t) tmp[idx++] = ord[t];
    for (int t = j + 1; t < p; ++t) tmp[idx++] = ord[t];
    for (int t = i; t <= j; ++t) tmp[idx++] = ord[t];
    for (int t = 0; t < idx; ++t) { int pt = i + t, u = tmp[t]; ord[pt] = u; pos[u] = pt; prefO[pt + 1] = prefO[pt] + inst.O[u]; prefP[pt + 1] = prefP[pt] + inst.pin[u]; }
    curG = newG; curE = newE; curCost = newCost; curObj = newObj; record_if_best(); return true;
  }
  bool try_reverse(int i, int j, double T) {
    if (i < 0 || i >= j || j >= N) return false;
    if (has_prec) for (int t = i; t <= j; ++t) for (int v : inst.prec_out[ord[t]]) if (pos[v] >= i && pos[v] <= j) return false;
    if (has_windows) for (int t = i; t <= j; ++t) { int np = i + j - t, u = ord[t]; if (np < L[u] || np > Rwin[u]) return false; }
    double dCost = 0, sO = 0, sP = 0;
    for (int t = i; t <= j; ++t) { int u = ord[t]; dCost += inst.O[u] * sP - inst.pin[u] * sO; sO += inst.O[u]; sP += inst.pin[u]; }
    double newCost = curCost + dCost; if (newCost > max_allowed_cost) return false;
    double dG = 0, dE = 0;
    for (int t = i; t < j; ++t) { int u = ord[t], v = ord[t + 1]; dG += getS(v, u) - getS(u, v); dE += getR(v, u) - getR(u, v); }
    if (i > 0) { int ul = ord[i - 1]; dG += getS(ul, ord[j]) - getS(ul, ord[i]); dE += getR(ul, ord[j]) - getR(ul, ord[i]); }
    if (j + 1 < N) { int ur = ord[j + 1]; dG += getS(ord[i], ur) - getS(ord[j], ur); dE += getR(ord[i], ur) - getR(ord[j], ur); }
    double newG = curG + dG, newE = curE + dE, newObj = penalized_obj(newG, newE, newCost), dObj = newObj - curObj;
    if (!metro(dObj, T)) return false;
    reverse(ord.begin() + i, ord.begin() + j + 1);
    for (int t = i; t <= j; ++t) { int u = ord[t]; pos[u] = t; prefO[t + 1] = prefO[t] + inst.O[u]; prefP[t + 1] = prefP[t] + inst.pin[u]; }
    curG = newG; curE = newE; curCost = newCost; curObj = newObj; record_if_best(); return true;
  }
  inline bool relocate_block(int i, int j, int k_start, double T, bool force = false) {
    int len = j - i + 1; k_start = clamp(k_start, 0, N - len);
    if (k_start == i) return false;
    if (k_start < i) return try_adj_block_swap(k_start, i - 1, j, T, force);
    return try_adj_block_swap(i, j, k_start + len - 1, T, force);
  }
  void expand_chain(int c, int max_len, int& i, int& j) {
    double thresh = cur_alpha * rng.randrange(45, 92) - 0.002 * rng.randrange(0, 8);
    i = j = c;
    while (i > 0 && (j - i + 1) < max_len && edge_w(ord[i - 1], ord[i]) >= thresh) --i;
    while (j + 1 < N && (j - i + 1) < max_len && edge_w(ord[j], ord[j + 1]) >= thresh) ++j;
  }
  bool move_candidate_3opt(double T) {
    int i = rng.randint(N), u = ord[i], sz = top_out_sz[u];
    if (sz == 0) return false;
    int lim = (rng.next() & 3) ? min(sz, 10) : sz;
    int v = top_out[u][rng.randint(lim)], k = pos[v];
    if (k == i + 1) return false;
    if (i < k) {
      int bL = i + 1, bR = k - 1, lenB = bR - bL + 1, mode = rng.randint(20);
      if (mode < 8) {
        if (rng.next() & 1) {
          int head = ord[bL], isz = top_in_sz[head];
          if (isz > 0) { int w = top_in[head][rng.randint(min(isz, 12))], pw = pos[w];
            if (pw < i) return try_adj_block_swap(pw + 1, i, bR, T);
            if (pw >= k) return try_adj_block_swap(bL, bR, pw, T); }
        } else {
          int tail = ord[bR], osz = top_out_sz[tail];
          if (osz > 0) { int z = top_out[tail][rng.randint(min(osz, 12))], pz = pos[z];
            if (pz <= i) return try_adj_block_swap(pz, i, bR, T);
            if (pz > k) return try_adj_block_swap(bL, bR, pz - 1, T); }
        }
      }
      if (mode < 17) {
        double oB = prefO[bR + 1] - prefO[bL], pB = prefP[bR + 1] - prefP[bL];
        double rho = (pB > 1e-12) ? (oB / pB) : 1e30;
        int target = ratio_to_pos(rho) - lenB / 2 + rng.randrange(-14, 14);
        return relocate_block(bL, bR, target, T);
      }
      return relocate_block(bL, bR, bL + rng.randrange(-16, 16), T);
    } else {
      int p = -1, mode = rng.randint(10);
      if (mode < 4 && k > 0) {
        int ul = ord[k - 1], osz = min(top_out_sz[ul], 12);
        for (int t = 0; t < osz; ++t) { int pz = pos[top_out[ul][t]]; if (pz > k && pz <= i) { p = pz - 1; break; } }
      } else if (mode < 8 && i + 1 < N) {
        int ur = ord[i + 1], isz = min(top_in_sz[ur], 12);
        for (int t = 0; t < isz; ++t) { int pw = pos[top_in[ur][t]]; if (pw >= k && pw < i) { p = pw; break; } }
      }
      if (p < 0) {
        double worst = 1e100;
        if (i - k <= 24) { for (int t = k; t < i; ++t) { double w = edge_w(ord[t], ord[t + 1]); if (w < worst) { worst = w; p = t; } } }
        else { int cands[6] = {k, i - 1, rng.randrange(k, i - 1), rng.randrange(k, i - 1), rng.randrange(k, i - 1), rng.randrange(k, i - 1)};
          for (int t : cands) { double w = edge_w(ord[t], ord[t + 1]); if (w < worst) { worst = w; p = t; } } }
      }
      return try_adj_block_swap(k, p, i, T);
    }
  }
  bool move_ratio_chain(double T) {
    int i, j; expand_chain(rng.randint(N), min(N - 1, 56), i, j);
    int len = j - i + 1; if (len >= N) return false;
    double oB = prefO[j + 1] - prefO[i], pB = prefP[j + 1] - prefP[i];
    double rho = (pB > 1e-12) ? (oB / pB) : 1e30;
    int target = ratio_to_pos(rho) - len / 2 + rng.randrange(-18, 18);
    return relocate_block(i, j, target, T);
  }
  bool move_block_swap(double T) {
    int i, j;
    if (rng.next() & 1) expand_chain(rng.randint(N), min(N / 3, 28), i, j);
    else { i = rng.randint(N); j = min(N - 1, i + rng.randint(6)); }
    int lenA = j - i + 1; if (lenA >= N - 1) return false;
    double oA = prefO[j + 1] - prefO[i], pA = prefP[j + 1] - prefP[i];
    double rhoA = (pA > 1e-12) ? (oA / pA) : 1e30;
    int center = (rng.next() & 1) ? ratio_to_pos(rhoA) : i;
    int p = clamp(center + rng.randrange(-45, 45), 0, N - 1), q;
    if (has_windows && (rng.randint(10) < 7)) q = min(N - 1, p + lenA - 1);
    else if (rng.next() & 1) q = min(N - 1, p + max(0, lenA - 1 + rng.randrange(-2, 2)));
    else { int p2, q2; expand_chain(p, min(N / 3, 28), p2, q2); p = p2; q = q2; }
    if (j < p) return try_swap_blocks(i, j, p, q, T);
    if (q < i) return try_swap_blocks(p, q, i, j, T);
    return false;
  }
  bool move_single_node(double T) {
    int i = rng.randint(N), u = ord[i], m = rng.randint(4);
    if (m == 0 && top_in_sz[u] > 0) { int w = top_in[u][rng.randint(min(top_in_sz[u], 12))], pw = pos[w];
      if (pw < i) return try_adj_block_swap(pw + 1, i - 1, i, T);
      if (pw > i) return try_adj_block_swap(i, i, pw, T); return false; }
    if (m == 1 && top_out_sz[u] > 0) { int z = top_out[u][rng.randint(min(top_out_sz[u], 12))], pz = pos[z];
      if (pz < i) return try_adj_block_swap(pz, i - 1, i, T);
      if (pz > i + 1) return try_adj_block_swap(i, i, pz - 1, T); return false; }
    if (m == 2) { int target = smith_rank[u] + rng.randrange(-24, 24); return relocate_block(i, i, target, T); }
    int p = clamp(((rng.next() & 1) ? smith_rank[u] : i) + rng.randrange(-20, 20), 0, N - 1);
    if (p == i) return false;
    return (i < p) ? try_swap_blocks(i, i, p, p, T) : try_swap_blocks(p, p, i, i, T);
  }
  void sidney_chain_sweep() {
    double saved_pen = cur_ov_pen, saved_max = max_allowed_cost;
    cur_ov_pen = 500.0; max_allowed_cost = inst.B + 1e-9; curObj = penalized_obj(curG, curE, curCost);
    vector<double> ws; ws.reserve(N);
    for (int i = 0; i + 1 < N; ++i) ws.push_back(edge_w(ord[i], ord[i + 1]));
    nth_element(ws.begin(), ws.begin() + ws.size() / 4, ws.end());
    double cut_thr = ws[ws.size() / 4];
    for (int pass = 0; pass < 2; ++pass) {
      bool improved = false; vector<pair<int, int>> chains; int s = 0;
      for (int i = 0; i + 1 < N; ++i) if (edge_w(ord[i], ord[i + 1]) <= cut_thr) { chains.emplace_back(s, i); s = i + 1; }
      chains.emplace_back(s, N - 1);
      for (auto [ci, cj] : chains) {
        if (ci < 0 || cj >= N || cj - ci + 1 >= N) continue;
        int len = cj - ci + 1;
        double oC = prefO[cj + 1] - prefO[ci], pC = prefP[cj + 1] - prefP[ci];
        double rho = (pC > 1e-12) ? (oC / pC) : 1e30;
        int r0 = ratio_to_pos(rho) - len / 2; bool moved = false;
        for (int d = -10; d <= 10 && !moved; ++d) if (relocate_block(ci, cj, r0 + d, 0.0)) moved = true;
        if (moved) { improved = true; break; }
      }
      if (!improved) break;
    }
    cur_ov_pen = saved_pen; max_allowed_cost = saved_max; curObj = penalized_obj(curG, curE, curCost);
  }
  void ils_kick(int strength) {
    ord = best_ord; recompute_state(); max_allowed_cost = inst.B * 1.03;
    int done = 0;
    for (int tries = 0; tries < strength * 25 && done < strength; ++tries) {
      int i, j; expand_chain(rng.randint(N), min(N / 4, 20), i, j);
      int len = j - i + 1; if (len >= N - 2) continue;
      if (rng.next() & 1) {
        int p = clamp(i + rng.randrange(-35, 35), 0, N - 1), q = min(N - 1, p + len - 1);
        if (j < p && try_swap_blocks(i, j, p, q, 0.0, true)) ++done;
        else if (q < i && try_swap_blocks(p, q, i, j, 0.0, true)) ++done;
      } else { if (relocate_block(i, j, i + rng.randrange(-30, 30), 0.0, true)) ++done; }
    }
    recompute_state();
  }
public:
  LocalSearchSolver(const Instance& instance, const vector<int>& start_ord, uint64_t seed)
    : inst(instance), N(instance.N), invB(1.0 / max(1e-12, instance.B)), L(N), Rwin(N), prec_in(N), anc(N), desc(N),
      smith_ratio(N), smith_rank(N), top_out(N), top_in(N), top_out_sz(N, 0), top_in_sz(N, 0), Sflat(N * N), Rflat(N * N),
      ord(start_ord), pos(N), tmp(N), prefO(N + 1), prefP(N + 1), best_ord(start_ord), rng(seed) {
    double sum_pin = 0, sum_poutO = 0;
    for (int u = 0; u < N; ++u) {
      sum_pin += inst.pin[u]; sum_poutO += inst.pout[u] * inst.O[u];
      L[u] = inst.l[u] - 1; Rwin[u] = inst.r[u] - 1;
      if (L[u] > 0 || Rwin[u] < N - 1) has_windows = true;
      for (int v : inst.prec_out[u]) { prec_in[v].push_back(u); has_prec = true; }
      for (int v = 0; v < N; ++v) { Sflat[u * N + v] = inst.S[u][v]; Rflat[u * N + v] = inst.R[u][v]; }
    }
    const_cost = inst.L0 * sum_pin + sum_poutO;
    if (has_prec) {
      for (int idx = 0; idx < N; ++idx) { int u = ord[idx]; for (int v : inst.prec_out[u]) { anc[v].or_with(anc[u]); anc[v].set(u); } }
      for (int idx = N - 1; idx >= 0; --idx) { int u = ord[idx]; for (int v : inst.prec_out[u]) { desc[u].or_with(desc[v]); desc[u].set(v); } }
    }
    vector<pair<double, int>> sr(N);
    for (int u = 0; u < N; ++u) { double r = (inst.pin[u] > 1e-12) ? (inst.O[u] / inst.pin[u]) : (inst.O[u] > 0.0 ? 1e30 : 0.0); sr[u] = {r, u}; }
    sort(sr.begin(), sr.end());
    for (int i = 0; i < N; ++i) { smith_ratio[i] = sr[i].first; smith_rank[sr[i].second] = i; }
    recompute_state(); build_candidates(1.0 / max(1.0, inst.Q + curG));
  }
  double startF() { return bestF; }
  vector<int> run(double time_limit_sec) {
    if (N <= 2) return ord;
    auto t0 = chrono::steady_clock::now();
    auto elapsed = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - t0).count(); };
    int num_cycles = getenv("G8_CYC") ? atoi(getenv("G8_CYC")) : ((time_limit_sec >= 2.0) ? 5 : 2);
    double tsm = getenv("G8_TS") ? atof(getenv("G8_TS")) : 2.5;
    double polish_sec = min(0.35, time_limit_sec * 0.12), cycle_sec = (time_limit_sec - polish_sec) / num_cycles;
    for (int cyc = 0; cyc < num_cycles; ++cyc) {
      if (cyc > 0) { build_candidates(1.0 / max(1.0, inst.Q + curG)); ils_kick(4 + (cyc % 4) * 2); }
      double c_start = elapsed(), c_end = min(time_limit_sec - polish_sec, c_start + cycle_sec);
      double d_link = 50.0 / max(1.0, inst.Q + curG);
      double T_start = clamp((cyc == 0 ? tsm : 1.1) * d_link, 1.5e-4, 2.0e-2), T_end = min(2.0e-6, 0.002 * d_link);
      double log_ratio = log(T_end / T_start);
      uint64_t iter = 0, accepted = 0; double T = T_start;
      while (true) {
        if ((iter & 511) == 0) {
          double now = elapsed(); if (now >= c_end) break;
          double prog = (now - c_start) / max(1e-6, c_end - c_start);
          T = T_start * exp(log_ratio * prog); cur_ov_pen = 5.0 + 245.0 * prog * prog;
          max_allowed_cost = inst.B * (1.04 - 0.039 * prog); curObj = penalized_obj(curG, curE, curCost);
        }
        int r = rng.randint(100); bool ok = false; int ty;
        if (r < 35) { ty = 0; ok = move_candidate_3opt(T); }
        else if (r < 60) { ty = 1; ok = move_ratio_chain(T); }
        else if (r < 80) { ty = 2; ok = move_block_swap(T); }
        else if (r < 95) { ty = 3; ok = move_single_node(T); }
        else { ty = 4; int i = rng.randint(N - 1), j = min(N - 1, i + rng.randrange(1, 5)); ok = try_reverse(i, j, T); }
        if (ok) { acc[ty]++; if ((++accepted & 16383) == 0) recompute_state(); }
        ++iter;
      }
      if (has_feas_best) { ord = best_ord; recompute_state(); sidney_chain_sweep(); }
    }
    if (has_feas_best) {
      ord = best_ord; max_allowed_cost = inst.B + 1e-9; cur_ov_pen = 500.0; recompute_state();
      double p_start = elapsed(), d_link = 50.0 / max(1.0, inst.Q + curG);
      double T_start = 0.05 * d_link, T_end = 1e-7, log_ratio = log(T_end / T_start);
      uint64_t iter = 0; double T = T_start;
      while (true) {
        if ((iter & 511) == 0) { double now = elapsed(); if (now >= time_limit_sec) break;
          double prog = (now - p_start) / max(1e-6, time_limit_sec - p_start); T = T_start * exp(log_ratio * prog); }
        int r = rng.randint(100);
        if (r < 40) move_candidate_3opt(T); else if (r < 65) move_ratio_chain(T); else if (r < 85) move_block_swap(T); else move_single_node(T);
        ++iter;
      }
      ord = best_ord; recompute_state(); sidney_chain_sweep();
    }
    return best_ord;
  }
  double finalF() { return bestF; }
};
}  // namespace

int main(int argc, char** argv) {
  if (argc != 3) { cerr << "usage: gem8 INST ORDER\n"; return 1; }
  ifstream in(argv[1]); Instance I; long long L0, B; int n;
  in >> n >> L0 >> B; I.N = n; I.L0 = L0; I.B = B;
  I.O.resize(n); I.pin.resize(n); I.pout.resize(n); I.l.resize(n); I.r.resize(n);
  for (int i = 0; i < n; ++i) { double q; in >> q >> I.O[i] >> I.pin[i] >> I.pout[i]; I.Q += q; }
  I.S.assign(n, vector<double>(n)); I.R.assign(n, vector<double>(n));
  for (auto& row : I.S) for (auto& x : row) in >> x;
  for (auto& row : I.R) for (auto& x : row) in >> x;
  int m; in >> m; I.prec_out.assign(n, {});
  for (int i = 0; i < m; ++i) { int u, v; in >> u >> v; I.prec_out[u - 1].push_back(v - 1); }
  for (int i = 0; i < n; ++i) in >> I.l[i] >> I.r[i];
  ifstream oi(argv[2]); vector<int> ord(n); for (auto& x : ord) { oi >> x; --x; }
  double sec = getenv("POLISH_SECONDS") ? atof(getenv("POLISH_SECONDS")) : 1.0;
  uint64_t seed = getenv("POLISH_SEED") ? strtoull(getenv("POLISH_SEED"), nullptr, 10) : 42;
  LocalSearchSolver S(I, ord, seed * 7919 + 1);
  double f0 = S.startF();
  vector<int> res = S.run(sec);
  for (int i = 0; i < n; ++i) cout << res[i] + 1 << (i + 1 < n ? ' ' : '\n');
  cerr << "f0=" << f0 << " f1=" << S.finalF() << " acc=" << S.acc[0] << "," << S.acc[1] << "," << S.acc[2] << "," << S.acc[3] << "," << S.acc[4] << "\n";
}
