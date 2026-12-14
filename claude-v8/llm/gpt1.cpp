// gpt1.cpp: ChatGPT (GPT-6.2) round-6 polisher: alternating independent-position Hungarian + graph-selected subset DP + ejection cycles (12 Dec). Verbatim except formatting.
#include <bits/stdc++.h>
using namespace std;
using ll = long long; using ld = long double; using i128 = __int128_t;
constexpr double INF = 1e100; constexpr double BAD = -1e90;
constexpr int HUNGARIAN_PERCENT = 65; constexpr int DP_PERCENT = 25;
constexpr int MAX_ASSIGN = 120; constexpr int MIN_ASSIGN = 12;
constexpr int DP_MIN = 10; constexpr int DP_MAX = 14;
constexpr int EJECT_DEPTH = 7; constexpr int EJECT_BRANCH = 5; constexpr int EJECT_NODES = 5000;
constexpr int CAND_K = 24;
int n, m; ll L0, B; ld Q = 0;
vector<ll> O, pin, pout; vector<int> lo, hi;
vector<vector<double>> S, R; vector<vector<int>> pred, succ; vector<pair<int,int>> edges;
vector<vector<ll>> invCost; vector<vector<unsigned char>> reach;
vector<int> p, pos; vector<int> smith, srank; vector<vector<int>> bestOut, bestIn;
i128 constantCost = 0; mt19937_64 rng; clock_t startClock; double secondsLimit = 1.0;
long long iterations = 0, accepted = 0, hungAccepted = 0, dpAccepted = 0, ejectAccepted = 0;
struct Eval { bool valid = false; i128 cost = 0; ld g = 0; ld e = 0; ld f = -numeric_limits<ld>::infinity(); };
Eval cur;
double elapsed() { return double(clock() - startClock) / CLOCKS_PER_SEC; }
bool timeout() { return elapsed() >= secondsLimit; }
int rnd(int l, int r) { return uniform_int_distribution<int>(l, r)(rng); }
double urand() { return generate_canonical<double, 53>(rng); }
void updatePos() { for (int t = 0; t < n; ++t) pos[p[t]] = t; }
Eval evaluate(const vector<int>& a) {
  Eval z; if ((int)a.size() != n) return z;
  vector<int> at(n, -1); i128 length = L0; i128 cost = constantCost;
  for (int t = 0; t < n; ++t) { int v = a[t];
    if (v < 0 || v >= n || at[v] != -1) return z;
    if (t < lo[v] || t > hi[v]) return z;
    at[v] = t; cost += (i128)pin[v] * length; length += O[v];
    if (t > 0) { z.g += (ld)S[a[t-1]][v]; z.e += (ld)R[a[t-1]][v]; } }
  for (auto [u, v] : edges) if (at[u] >= at[v]) return z;
  if (cost > (i128)B) return z;
  if (Q + z.g <= 0 || B <= 0) return z;
  z.cost = cost; z.f = logl(Q + z.g) - (ld)cost / (ld)B - 0.002L * z.e; z.valid = true; return z; }
bool acceptCandidate(vector<int>& a, int type) {
  if (a == p) return false;
  Eval z = evaluate(a);
  if (!z.valid || !(z.f > cur.f + 1e-15L)) return false;
  p.swap(a); cur = z; updatePos(); ++accepted;
  if (type == 0) ++hungAccepted; if (type == 1) ++dpAccepted; if (type == 2) ++ejectAccepted;
  return true; }
ll regret(int a, int b) { return invCost[a][b]; }
double betaValue() { return (double)(0.002L * (Q + cur.g)); }
double lambdaValue() { return (double)((Q + cur.g) / (ld)B); }
double linkValue(int a, int b, double beta) { if (a < 0 || b < 0) return 0.0; return S[a][b] - beta * R[a][b]; }
double localValue(int t, double beta) { int a = t > 0 ? p[t-1] : -1; int b = t+1 < n ? p[t+1] : -1; return linkValue(a, p[t], beta) + linkValue(p[t], b, beta); }
void buildPreprocessing() {
  smith.resize(n); srank.resize(n); iota(smith.begin(), smith.end(), 0);
  sort(smith.begin(), smith.end(), [&](int a, int b) { i128 x = (i128)O[a] * pin[b]; i128 y = (i128)O[b] * pin[a]; if (x != y) return x < y; return a < b; });
  for (int i = 0; i < n; ++i) srank[smith[i]] = i;
  invCost.assign(n, vector<ll>(n, 0));
  for (int a = 0; a < n; ++a) for (int b = 0; b < n; ++b) { i128 d = (i128)O[a] * pin[b] - (i128)O[b] * pin[a]; if (d > 0) invCost[a][b] = (ll)d; }
  reach.assign(n, vector<unsigned char>(n, 0));
  for (auto [u, v] : edges) reach[u][v] = 1;
  for (int k = 0; k < n; ++k) for (int i = 0; i < n; ++i) { if (!reach[i][k]) continue; for (int j = 0; j < n; ++j) reach[i][j] |= reach[k][j]; } }
void buildCandidates() {
  double beta = betaValue(); bestOut.assign(n, {}); bestIn.assign(n, {});
  vector<int> a(n); iota(a.begin(), a.end(), 0); int k = min(CAND_K + 1, n);
  for (int i = 0; i < n; ++i) {
    partial_sort(a.begin(), a.begin()+k, a.end(), [&](int x, int y) { return linkValue(i, x, beta) > linkValue(i, y, beta); });
    for (int j = 0; j < k; ++j) if (a[j] != i) bestOut[i].push_back(a[j]);
    partial_sort(a.begin(), a.begin()+k, a.end(), [&](int x, int y) { return linkValue(x, i, beta) > linkValue(y, i, beta); });
    for (int j = 0; j < k; ++j) if (a[j] != i) bestIn[i].push_back(a[j]); } }
bool hungarian(const vector<vector<double>>& a, vector<int>& assignment) {
  int k = (int)a.size();
  vector<double> u(k+1), v(k+1), minv(k+1); vector<int> match(k+1), way(k+1); vector<unsigned char> used(k+1);
  for (int i = 1; i <= k; ++i) {
    if (timeout()) return false;
    match[0] = i; fill(minv.begin(), minv.end(), INF); fill(used.begin(), used.end(), 0); int j0 = 0;
    do { used[j0] = 1; int i0 = match[j0]; int j1 = 0; double delta = INF;
      for (int j = 1; j <= k; ++j) { if (used[j]) continue; double c = a[i0-1][j-1];
        if (c < INF / 4) { double x = c - u[i0] - v[j]; if (x < minv[j]) { minv[j] = x; way[j] = j0; } }
        if (minv[j] < delta) { delta = minv[j]; j1 = j; } }
      if (j1 == 0 || delta >= INF / 4) return false;
      for (int j = 0; j <= k; ++j) { if (used[j]) { u[match[j]] += delta; v[j] -= delta; } else if (minv[j] < INF / 4) { minv[j] -= delta; } }
      j0 = j1; } while (match[j0] != 0);
    do { int j1 = way[j0]; match[j0] = match[j1]; j0 = j1; } while (j0); }
  assignment.assign(k, -1);
  for (int j = 1; j <= k; ++j) { if (match[j] == 0) return false; assignment[match[j]-1] = j-1; }
  return true; }
struct FreeModel { int k = 0; vector<int> slots, agents, low, high; vector<unsigned char> freeAgent, freeSlot;
  vector<vector<ll>> fixed; vector<vector<double>> linear; vector<vector<double>> links; vector<unsigned> pmask; };
bool buildModel(const vector<int>& slots, FreeModel& fm, double beta) {
  fm.slots = slots; fm.k = (int)slots.size(); int k = fm.k;
  fm.agents.resize(k); fm.low.resize(k); fm.high.resize(k); fm.freeAgent.assign(n, 0); fm.freeSlot.assign(n, 0);
  for (int i = 0; i < k; ++i) { fm.agents[i] = p[slots[i]]; fm.freeAgent[fm.agents[i]] = 1; fm.freeSlot[slots[i]] = 1; }
  fm.fixed.assign(k, vector<ll>(k)); fm.linear.assign(k, vector<double>(k)); fm.links.assign(k, vector<double>(k));
  for (int i = 0; i < k; ++i) {
    if (timeout()) return false;
    int x = fm.agents[i]; int l = lo[x]; int r = hi[x];
    for (int y = 0; y < n; ++y) { if (fm.freeAgent[y]) continue; if (reach[y][x]) l = max(l, pos[y] + 1); if (reach[x][y]) r = min(r, pos[y] - 1); }
    fm.low[i] = l; fm.high[i] = r;
    ll fixedCost = 0;
    for (int y = 0; y < n; ++y) if (!fm.freeAgent[y]) fixedCost += regret(x, y);
    int next = 0;
    for (int t = 0; t < n && next < k; ++t) {
      if (fm.freeSlot[t]) { fm.fixed[i][next] = fixedCost; double w = 0;
        if (t > 0 && !fm.freeSlot[t-1]) w += linkValue(p[t-1], x, beta);
        if (t+1 < n && !fm.freeSlot[t+1]) w += linkValue(x, p[t+1], beta);
        fm.links[i][next] = w; ++next;
      } else { int y = p[t]; fixedCost += regret(y, x) - regret(x, y); } }
    ll ff = 0;
    for (int j = 0; j < k; ++j) { if (i == j) continue; ff += regret(x, fm.agents[j]); }
    for (int j = 0; j < k; ++j) { int y = fm.agents[j];
      if (i == j) { fm.linear[i][j] = (double)ff; }
      else { ll d = regret(y, x) - regret(x, y); fm.linear[i][j] = (double)ff + 0.5 * (double)d; ff += d; } } }
  if (k <= 30) { fm.pmask.assign(k, 0);
    for (int i = 0; i < k; ++i) for (int j = 0; j < k; ++j) if (reach[fm.agents[j]][fm.agents[i]]) fm.pmask[i] |= 1u << j; }
  return true; }
vector<int> independentSlots(int target) {
  vector<int> order(n); iota(order.begin(), order.end(), 0);
  int mode = rnd(0, 3); double beta = betaValue(); vector<double> priority(n);
  int center = rnd(0, n-1); int parity = rnd(0, 1);
  for (int t = 0; t < n; ++t) { double noise = 100.0 * urand();
    if (mode == 0) priority[t] = noise;
    else if (mode == 1) priority[t] = -localValue(t, beta) + 80.0 * urand();
    else if (mode == 2) priority[t] = -1.5 * abs(t-center) + 80.0 * urand();
    else priority[t] = (t % 2 == parity ? 200.0 : 0.0) + noise; }
  sort(order.begin(), order.end(), [&](int a, int b) { return priority[a] > priority[b]; });
  vector<unsigned char> used(n, 0); vector<int> slots;
  for (int t : order) { if ((t > 0 && used[t-1]) || (t+1 < n && used[t+1])) continue; slots.push_back(t); used[t] = 1; if ((int)slots.size() >= target) break; }
  sort(slots.begin(), slots.end()); return slots; }
bool assignmentMove() {
  int upper = min(MAX_ASSIGN, (n+1)/2); if (upper < 2) return false;
  int lower = min(MIN_ASSIGN, upper); int target;
  if (rnd(0, 3) == 0) target = upper; else target = rnd(lower, upper);
  vector<int> slots = independentSlots(target); if (slots.size() < 2) return false;
  double beta = betaValue(); double lambda = lambdaValue();
  FreeModel fm; if (!buildModel(slots, fm, beta)) return false;
  int k = fm.k; static const int radii[] = {8, 16, 24, 40, 64, 96, 160, 500};
  int radius = radii[rnd(0, 7)]; double price = 1.0; int mode = rnd(0, 5);
  if (mode == 0) price = 0.8; if (mode == 1) price = 1.2; if (mode == 2) price = 1.6; if (mode == 3) price = 2.4;
  ld slack = ((ld)B - (ld)cur.cost) / (ld)B; if (slack < 0.005L) price = max(price, 1.2);
  vector<vector<double>> a(k, vector<double>(k));
  for (int attempt = 0; attempt < 4; ++attempt) {
    if (timeout()) return false;
    double lam = lambda * price;
    for (int i = 0; i < k; ++i) { int original = slots[i];
      for (int j = 0; j < k; ++j) { int t = slots[j];
        if (t < fm.low[i] || t > fm.high[i] || abs(t-original) > radius) { a[i][j] = INF; continue; }
        double dg = fm.links[i][j] - fm.links[i][i];
        double dc = (double)(fm.fixed[i][j] - fm.fixed[i][i]) + fm.linear[i][j] - fm.linear[i][i];
        a[i][j] = -dg + lam * dc; } }
    vector<int> asg; if (!hungarian(a, asg)) return false;
    vector<int> candidate = p; bool changed = false;
    for (int i = 0; i < k; ++i) { int j = asg[i]; if (j < 0 || a[i][j] >= INF/4) return false; candidate[slots[j]] = fm.agents[i]; changed |= (i != j); }
    if (changed && acceptCandidate(candidate, 0)) return true;
    radius = max(2, radius / 2); price *= 1.25; }
  return false; }
vector<int> graphSlots(int k) {
  vector<int> slots; vector<unsigned char> chosen(n, 0); double beta = betaValue();
  int root = rnd(0, n-1);
  for (int z = 0; z < 8; ++z) { int t = rnd(0, n-1); if (localValue(t, beta) < localValue(root, beta)) root = t; }
  auto add = [&](int t) { if (t < 0 || t >= n || chosen[t]) return; if ((int)slots.size() >= k) return; chosen[t] = 1; slots.push_back(t); };
  add(root); int mode = rnd(0, 3); if (mode == 0) add(root+1);
  while ((int)slots.size() < k) {
    int best = -1; double bestScore = BAD;
    for (int t : slots) { int x = p[t];
      for (int y : bestOut[x]) { int q = pos[y]; if (chosen[q]) continue;
        double old = t+1 < n ? linkValue(x, p[t+1], beta) : 0;
        double score = linkValue(x, y, beta) - old - 0.15 * abs(q-t) + 30.0 * urand();
        if (score > bestScore) { bestScore = score; best = q; } }
      for (int y : bestIn[x]) { int q = pos[y]; if (chosen[q]) continue;
        double old = t > 0 ? linkValue(p[t-1], x, beta) : 0;
        double score = linkValue(y, x, beta) - old - 0.15 * abs(q-t) + 30.0 * urand();
        if (score > bestScore) { bestScore = score; best = q; } } }
    if (best < 0 || rnd(0, 7) == 0) { do { best = rnd(0, n-1); } while (chosen[best]); }
    add(best);
    if (mode == 0 || mode == 1) { if (rnd(0, 2) == 0) add(best + (rnd(0, 1) ? 1 : -1)); } }
  sort(slots.begin(), slots.end()); return slots; }
bool subsetMove() {
  int upper = min(DP_MAX, n); if (upper < 2) return false;
  int lower = min(DP_MIN, upper); int k = rnd(lower, upper);
  if (secondsLimit - elapsed() < 0.015 && k > 11) k = 11;
  k = min(k, n);
  double beta = betaValue(); double lambda = lambdaValue(); int mode = rnd(0, 4);
  if (mode == 0) lambda *= 0.8; if (mode == 1) lambda *= 1.3; if (mode == 2) lambda *= 2.0;
  vector<int> slots = graphSlots(k);
  FreeModel fm; if (!buildModel(slots, fm, beta)) return false;
  int states = 1 << k; int full = states - 1;
  vector<ll> rc((size_t)states * k, 0);
  for (int mask = 1; mask < states; ++mask) {
    if ((mask & 255) == 0 && timeout()) return false;
    int b = __builtin_ctz((unsigned)mask); int prev = mask & (mask-1);
    size_t a = (size_t)mask * k; size_t c = (size_t)prev * k;
    for (int x = 0; x < k; ++x) rc[a+x] = rc[c+x] + regret(fm.agents[b], fm.agents[x]); }
  vector<vector<double>> unary(k, vector<double>(k, BAD)); vector<vector<double>> w(k, vector<double>(k));
  for (int x = 0; x < k; ++x) for (int j = 0; j < k; ++j) { int t = slots[j];
      if (t >= fm.low[x] && t <= fm.high[x]) unary[x][j] = fm.links[x][j] - lambda * (double)fm.fixed[x][j];
      w[x][j] = linkValue(fm.agents[x], fm.agents[j], beta); }
  vector<double> dp((size_t)states * k, BAD); vector<signed char> parent((size_t)states * k, -1);
  for (int x = 0; x < k; ++x) { if (fm.pmask[x] != 0 || unary[x][0] <= BAD/2) continue; dp[(size_t)(1 << x)*k+x] = unary[x][0]; }
  for (int mask = 1; mask < full; ++mask) {
    if ((mask & 63) == 0 && timeout()) return false;
    int j = __builtin_popcount((unsigned)mask); bool adjacent = slots[j] == slots[j-1]+1;
    size_t base = (size_t)mask * k; unsigned remain = (unsigned)(full ^ mask);
    while (remain) { int x = __builtin_ctz(remain); remain &= remain-1;
      if ((fm.pmask[x] & (unsigned)mask) != fm.pmask[x]) continue;
      if (unary[x][j] <= BAD/2) continue;
      double add = unary[x][j] - lambda * (double)rc[base+x];
      double best = BAD; int bestLast = -1; unsigned lasts = (unsigned)mask;
      while (lasts) { int y = __builtin_ctz(lasts); lasts &= lasts-1; double old = dp[base+y]; if (old <= BAD/2) continue;
        double value = old + add; if (adjacent) value += w[y][x];
        if (value > best) { best = value; bestLast = y; } }
      if (bestLast < 0) continue;
      int nm = mask | (1 << x); size_t idx = (size_t)nm*k+x;
      if (best > dp[idx]) { dp[idx] = best; parent[idx] = (signed char)bestLast; } } }
  int last = -1; double best = BAD;
  for (int x = 0; x < k; ++x) { double value = dp[(size_t)full*k+x]; if (value > best) { best = value; last = x; } }
  if (last < 0) return false;
  vector<int> candidate = p; int mask = full;
  for (int j = k-1; j >= 0; --j) { if (last < 0) return false; candidate[slots[j]] = fm.agents[last];
    int prev = parent[(size_t)mask*k+last]; mask ^= 1 << last; last = prev; }
  return acceptCandidate(candidate, 1); }
bool ejectionMove() {
  int target = min(64, (n+1)/2); if (target < 3) return false;
  vector<int> slots = independentSlots(target); int k = (int)slots.size(); if (k < 3 || k > 64) return false;
  double beta = betaValue(); double lambda = lambdaValue();
  FreeModel fm; if (!buildModel(slots, fm, beta)) return false;
  vector<vector<double>> gain(k, vector<double>(k, BAD)); vector<vector<int>> cand(k);
  int radius = rnd(0, 2) == 0 ? n : rnd(20, 100);
  for (int i = 0; i < k; ++i) {
    for (int j = 0; j < k; ++j) { int t = slots[j];
      if (t < fm.low[i] || t > fm.high[i]) continue; if (abs(t-slots[i]) > radius) continue;
      double dc = (double)(fm.fixed[i][j]-fm.fixed[i][i]) + fm.linear[i][j]-fm.linear[i][i];
      gain[i][j] = fm.links[i][j] - fm.links[i][i] - lambda * dc; if (i != j) cand[i].push_back(j); }
    sort(cand[i].begin(), cand[i].end(), [&](int a, int b) { return gain[i][a] > gain[i][b]; });
    if ((int)cand[i].size() > EJECT_BRANCH+2) cand[i].resize(EJECT_BRANCH+2); }
  int nodes = 0; int root = 0; vector<int> path; vector<int> roots(k);
  iota(roots.begin(), roots.end(), 0); shuffle(roots.begin(), roots.end(), rng);
  function<bool(int,uint64_t,double)> dfs = [&](int x, uint64_t used, double total) -> bool {
    ++nodes; if (nodes > EJECT_NODES) return false; if ((nodes & 63) == 0 && timeout()) return false;
    if (path.size() >= 2 && gain[x][root] > BAD/2) { double approx = total + gain[x][root];
      if (approx > -20.0) { vector<int> candidate = p; int len = (int)path.size();
        for (int j = 0; j < len; ++j) { int from = path[j]; int to = path[(j+1)%len]; candidate[slots[to]] = fm.agents[from]; }
        if (acceptCandidate(candidate, 2)) return true; } }
    if ((int)path.size() >= EJECT_DEPTH) return false;
    int branches = 0;
    for (int y : cand[x]) { if (used & (uint64_t(1) << y)) continue; if (++branches > EJECT_BRANCH) break;
      path.push_back(y); if (dfs(y, used | (uint64_t(1) << y), total + gain[x][y])) return true; path.pop_back();
      if (nodes >= EJECT_NODES) break; }
    return false; };
  for (int r : roots) { if (timeout() || nodes >= EJECT_NODES) break; root = r; path.clear(); path.push_back(root);
    if (dfs(root, uint64_t(1) << root, 0.0)) return true; }
  return false; }
bool readInstance(const string& file) {
  ifstream in(file); if (!(in >> n >> L0 >> B)) return false; if (n < 1 || n > 500 || B <= 0) return false;
  O.resize(n); pin.resize(n); pout.resize(n); lo.resize(n); hi.resize(n); Q = 0; constantCost = 0;
  for (int i = 0; i < n; ++i) { ld q; if (!(in >> q >> O[i] >> pin[i] >> pout[i])) return false; Q += q; constantCost += (i128)O[i] * pout[i]; }
  S.assign(n, vector<double>(n)); R.assign(n, vector<double>(n));
  for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) if (!(in >> S[i][j])) return false;
  for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) if (!(in >> R[i][j])) return false;
  if (!(in >> m) || m < 0 || m > 5000) return false;
  pred.assign(n, {}); succ.assign(n, {}); edges.clear();
  for (int i = 0; i < m; ++i) { int u, v; if (!(in >> u >> v)) return false; --u; --v; if (u < 0 || u >= n || v < 0 || v >= n) return false;
    edges.emplace_back(u, v); succ[u].push_back(v); pred[v].push_back(u); }
  for (int i = 0; i < n; ++i) { if (!(in >> lo[i] >> hi[i])) return false; --lo[i]; --hi[i]; if (lo[i] < 0 || hi[i] >= n || lo[i] > hi[i]) return false; }
  return true; }
bool readOrder(const string& file) { ifstream in(file); p.resize(n); pos.resize(n);
  for (int i = 0; i < n; ++i) { if (!(in >> p[i])) return false; --p[i]; if (p[i] < 0 || p[i] >= n) return false; } return true; }
void printOrder(const vector<int>& a) { for (int i = 0; i < (int)a.size(); ++i) { if (i) cout << ' '; cout << a[i]+1; } cout << '\n'; }
int main(int argc, char** argv) {
  ios::sync_with_stdio(false); cin.tie(nullptr); startClock = clock();
  if (argc != 3) { cerr << "Usage: ./polish INSTANCE_FILE ORDER_FILE\n"; return 1; }
  if (const char* s = getenv("POLISH_SECONDS")) { double x = atof(s); if (isfinite(x) && x >= 0) secondsLimit = x; }
  uint64_t seed = 123456789ULL; if (const char* s = getenv("POLISH_SEED")) seed = strtoull(s, nullptr, 10); rng.seed(seed);
  if (!readInstance(argv[1])) { cerr << "Invalid instance file\n"; return 1; }
  if (!readOrder(argv[2])) { cerr << "Invalid order file\n"; return 1; }
  vector<int> original = p; Eval initial = evaluate(original);
  if (!initial.valid) { cerr << "Input order failed feasibility/objective check.\n"; printOrder(original); return 2; }
  cur = initial; updatePos();
  if (!timeout() && n >= 2) { buildPreprocessing(); if (!timeout()) buildCandidates(); }
  long long lastRefresh = 0;
  while (!timeout() && n >= 2) { ++iterations; int type = rnd(0, 99);
    if (type < HUNGARIAN_PERCENT) assignmentMove(); else if (type < HUNGARIAN_PERCENT + DP_PERCENT) subsetMove(); else ejectionMove();
    if (accepted-lastRefresh >= 8 && !timeout()) { buildCandidates(); lastRefresh = accepted; } }
  Eval finalEval = evaluate(p);
  if (!finalEval.valid || finalEval.f < initial.f) { p = original; finalEval = initial; cerr << "Final verification triggered rollback\n"; }
  printOrder(p);
  cerr << fixed << setprecision(15);
  cerr << "accepted=" << accepted << " before=" << initial.f << " after=" << finalEval.f << " iterations=" << iterations << '\n';
  cerr << "hungarian=" << hungAccepted << " subset_dp=" << dpAccepted << " ejection=" << ejectAccepted << '\n';
  cerr << "relative_gain_pct=" << 100.0L * expm1l(finalEval.f-initial.f) << " cpu_seconds=" << elapsed() << '\n';
  return 0; }
