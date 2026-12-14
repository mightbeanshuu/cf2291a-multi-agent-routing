// wbeam: wide constructive beam over prefixes (leaderboard hypothesis H-B test, standalone).
// State = (set of placed agents, last agent). Expansion = place one more agent among the first D
// unplaced agents in Smith order (or a forced agent whose window ends now). Exact windows/precedence.
// Ranking uses the decided cost: C(prefix) + O(P)*Pin(not P) + Smith lower bound of the complement's
// internal pairs, which is exact for everything already fixed and a valid LB for the rest.
// usage: wbeam < instance > order      env: WB_W (width, 4000), WB_D (band, 32), WB_LAM (cost weight, 1)
#include <bits/stdc++.h>
#include <cmath>
#include <random>
#include <unordered_map>
#include <numeric>
#include <algorithm>
#include <array>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
static double envd(const char* k, double d) { const char* s = getenv(k); return s ? atof(s) : d; }
int main() {
  int n; ll L, B;
  if (scanf("%d %lld %lld", &n, &L, &B) != 3) return 1;
  vector<double> q(n); vector<ll> o(n), pin(n), pout(n); double Q = 0;
  for (int i = 0; i < n; i++) { scanf("%lf %lld %lld %lld", &q[i], &o[i], &pin[i], &pout[i]); Q += q[i]; }
  vector<double> S((size_t)n * n), R((size_t)n * n);
  for (auto& x : S) scanf("%lf", &x);
  for (auto& x : R) scanf("%lf", &x);
  int m; scanf("%d", &m);
  vector<vector<int>> in(n), out(n);
  for (int k = 0, u, v; k < m; k++) { scanf("%d %d", &u, &v); u--; v--; out[u].push_back(v); in[v].push_back(u); }
  vector<int> l(n), r(n);
  for (int i = 0; i < n; i++) { scanf("%d %d", &l[i], &r[i]); l[i]--; r[i]--; }
  // tighten windows along the DAG
  vector<int> deg(n), topo; for (int i = 0; i < n; i++) { deg[i] = in[i].size(); if (!deg[i]) topo.push_back(i); }
  for (size_t t = 0; t < topo.size(); t++) for (int v : out[topo[t]]) if (!--deg[v]) topo.push_back(v);
  for (int u : topo) for (int v : out[u]) l[v] = max(l[v], l[u] + 1);
  for (int t = n - 1; t >= 0; t--) for (int v : out[topo[t]]) r[topo[t]] = min(r[topo[t]], r[v] - 1);
  const int W = (int)envd("WB_W", 4000), D = (int)envd("WB_D", 32); const double LAM = envd("WB_LAM", 1.0);
  const int WD = (n + 63) / 64;
  vector<int> sm(n); iota(sm.begin(), sm.end(), 0);
  sort(sm.begin(), sm.end(), [&](int a, int b) { return (__int128)o[a] * pin[b] < (__int128)o[b] * pin[a]; });
  vector<int> rk(n); for (int k = 0; k < n; k++) rk[sm[k]] = k;
  vector<array<ull, 8>> predBits(n);
  for (int v = 0; v < n; v++) for (int u : in[v]) predBits[v][u / 64] |= 1ULL << (u % 64);
  vector<vector<int>> byR(n); for (int i = 0; i < n; i++) byR[r[i]].push_back(i);
  mt19937_64 rng(2291); vector<ull> zh(n); for (auto& x : zh) x = rng();
  // Smith internal pair cost of all agents: sum_{a before b in Smith} o_a pin_b
  ll totO = 0, totP = 0; for (int i = 0; i < n; i++) { totO += o[i]; totP += pin[i]; }
  long double intAll = 0; { long double so = 0; for (int k = 0; k < n; k++) { intAll += so * pin[sm[k]]; so += o[sm[k]]; } }
  ll constC = 0; for (int i = 0; i < n; i++) constC += pin[i] * L + pout[i] * o[i];
  struct St { array<ull, 8> placed; ll c; double g, e; long double lbInt; ll oP, pP; int last, minRank, parent; ull h; };
  vector<St> beam(1), nxt; beam[0] = St{}; beam[0].c = 0; beam[0].g = beam[0].e = 0; beam[0].lbInt = intAll; beam[0].oP = beam[0].pP = 0; beam[0].last = -1; beam[0].minRank = 0; beam[0].parent = -1; beam[0].h = 0;
  vector<vector<pair<int, int>>> hist(n);  // per step: (parent index, agent)
  struct Pr { double merit; int parent, v; ll c; double g, e; long double lbInt; ull key; };
  vector<Pr> props; unordered_map<ull, int> seen;
  auto isPlaced = [&](const St& s, int v) { return (s.placed[v / 64] >> (v % 64)) & 1; };
  for (int k = 0; k < n; k++) {
    props.clear(); seen.clear(); seen.reserve(W * 8);
    for (int pi = 0; pi < (int)beam.size(); pi++) {
      const St& s = beam[pi];
      // forced agents: unplaced with r == k
      int forced = -1, nf = 0;
      for (int u : byR[k]) if (!isPlaced(s, u)) { forced = u; nf++; }
      if (nf > 1) continue;
      // band scan in Smith order from minRank; collect unplaced with prefix sums for LB delta
      ll T = L + s.oP; ll remP = totP - s.pP;
      ll accO = 0, accP = 0;  // sums over unplaced agents with smaller Smith rank in band
      auto consider = [&](int v, ll aO, ll aP) {
        if (l[v] > k || r[v] < k) return;
        for (int w = 0; w < WD; w++) if (predBits[v][w] & ~s.placed[w]) return;
        ll c = s.c + pin[v] * T;  // pair part (L0 and pout terms are in constC)
        c += 0;  // T already includes L
        // decided = c - L*pinP... keep it simple: full prefix cost c (incl. L*pin), plus O(P+v)*Pin(rest)
        ll oP = s.oP + o[v], pPn = s.pP + pin[v];
        // complement internal LB loses pairs involving v
        long double lb = s.lbInt - ((long double)aO * pin[v] + (long double)o[v] * (remP - pin[v] - aP));
        long double decided = (long double)c + (long double)oP * (totP - pPn) + lb + (long double)L * (totP - pPn);
        double g = s.g + (s.last >= 0 ? S[(size_t)s.last * n + v] : 0), e = s.e + (s.last >= 0 ? R[(size_t)s.last * n + v] : 0);
        long double full = decided;  // + sum pout*o is constant
        for (int w = 0; w < 1; w++) {}
        double costFrac = double((full + 0.0L) / (long double)B);
        if ((long double)full + 0 > (long double)B * 1.0L + 0 - 0) {}
        double merit = log(max(1e-9, Q + g)) - 0.002 * e - LAM * costFrac;
        ull key = (s.h ^ zh[v]) * 0x9E3779B97F4A7C15ULL ^ zh[v] * 31;
        auto it = seen.find(key);
        Pr p{merit, pi, v, c, g, e, lb, key};
        if (it == seen.end()) { seen[key] = props.size(); props.push_back(p); }
        else if (props[it->second].merit < merit) props[it->second] = p;
      };
      // budget LB prune uses constant part: total = decided + sum pout*o (pout part constant)
      if (forced >= 0) {
        // need aO/aP for forced: unplaced with smaller Smith rank
        ll aO = 0, aP = 0; for (int t = s.minRank; t < rk[forced]; t++) { int u = sm[t]; if (!isPlaced(s, u)) { aO += o[u]; aP += pin[u]; } }
        consider(forced, aO, aP);
        continue;
      }
      int cnt = 0;
      for (int t = s.minRank; t < n && cnt < D; t++) {
        int v = sm[t]; if (isPlaced(s, v)) continue;
        consider(v, accO, accP); accO += o[v]; accP += pin[v]; cnt++;
      }
    }
    if (props.empty()) { fprintf(stderr, "dead at step %d\n", k); return 2; }
    // budget prune: decided cost (+pout const) must be <= B
    ll poutC = 0; for (int i = 0; i < n; i++) poutC += pout[i] * o[i];
    int keep = min((int)props.size(), W);
    nth_element(props.begin(), props.begin() + keep - 1, props.end(), [](const Pr& a, const Pr& b) { return a.merit > b.merit; });
    props.resize(keep);
    nxt.clear(); nxt.reserve(keep); hist[k].clear();
    for (auto& p : props) {
      const St& s = beam[p.parent]; St t = s;
      t.placed[p.v / 64] |= 1ULL << (p.v % 64); t.c = p.c; t.g = p.g; t.e = p.e; t.lbInt = p.lbInt; t.oP += o[p.v]; t.pP += pin[p.v]; t.last = p.v; t.h = s.h ^ zh[p.v];
      while (t.minRank < n && isPlaced(t, sm[t.minRank])) t.minRank++;
      long double decided = (long double)t.c + (long double)t.oP * (totP - t.pP) + t.lbInt + (long double)L * (totP - t.pP) + poutC;
      if (decided > (long double)B) continue;
      t.parent = hist[k].size(); hist[k].push_back({p.parent, p.v});
      nxt.push_back(t);
    }
    if (nxt.empty()) { fprintf(stderr, "budget dead at step %d\n", k); return 3; }
    swap(beam, nxt);
  }
  // best final by true score
  double U = Q + 100.0 * (n - 1); int bi = -1; double bs = -1;
  for (int i = 0; i < (int)beam.size(); i++) {
    ll C = beam[i].c + 0; ll poutC = 0; for (int j = 0; j < n; j++) poutC += pout[j] * o[j];
    C += poutC; if (C > B) continue;
    double sc = 100 * (Q + beam[i].g) / U * exp(-double(C) / B - .002 * beam[i].e);
    if (sc > bs) { bs = sc; bi = i; }
  }
  if (bi < 0) { fprintf(stderr, "no feasible final\n"); return 4; }
  vector<int> order(n); int idx = bi;
  for (int k = n - 1; k >= 0; k--) { order[k] = hist[k][idx].second; idx = hist[k][idx].first; }
  for (int k = 0; k < n; k++) printf("%d%c", order[k] + 1, k + 1 < n ? ' ' : '\n');
  fprintf(stderr, "wbeam score %.4f\n", bs);
}
