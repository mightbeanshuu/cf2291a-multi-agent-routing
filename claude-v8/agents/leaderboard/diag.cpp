// diag: decompose a solution's score and compare with a relaxation upper bound.
// usage: diag INSTANCE OUTPUT
// log(points/100) = log((Q+G)/U) - C/B - 0.002E.
// Edge part UB: log concave => log(Q+G) <= log(Q+G0) + (G-G0)/(Q+G0); maximise the linear
// edge weight w = S/(Q+G0) - 0.002 R over Hamiltonian paths, relaxed to an assignment with a
// dummy node (path = cycle through dummy). Cost part LB: Smith order (no windows/precedence).
#include <bits/stdc++.h>
#include <fstream>
#include <cmath>
using namespace std;
typedef long long ll;
int main(int argc, char** argv) {
  ifstream in(argv[1]), out(argv[2]);
  int n; ll L, B; in >> n >> L >> B;
  vector<double> q(n); vector<ll> o(n), pi(n), po(n); double Q = 0;
  for (int i = 0; i < n; i++) { in >> q[i] >> o[i] >> pi[i] >> po[i]; Q += q[i]; }
  vector<vector<double>> S(n, vector<double>(n)), R = S;
  for (auto& r : S) for (auto& x : r) in >> x;
  for (auto& r : R) for (auto& x : r) in >> x;
  int m; in >> m; for (int k = 0, u, v; k < m; k++) in >> u >> v;
  vector<int> l(n), r(n); int win = 0;
  for (int i = 0; i < n; i++) { in >> l[i] >> r[i]; if (l[i] > 1 || r[i] < n) win++; }
  vector<int> p(n); for (auto& x : p) { out >> x; x--; }
  auto cost = [&](const vector<int>& a) { ll c = 0, t = L; for (int u : a) { c += pi[u] * t + po[u] * o[u]; t += o[u]; } return c; };
  double G = 0, E = 0; for (int k = 1; k < n; k++) { G += S[p[k - 1]][p[k]]; E += R[p[k - 1]][p[k]]; }
  ll C = cost(p);
  vector<int> sm(n); iota(sm.begin(), sm.end(), 0);
  sort(sm.begin(), sm.end(), [&](int a, int b) { return (__int128)o[a] * pi[b] < (__int128)o[b] * pi[a]; });
  ll Cs = cost(sm); vector<int> rv(sm.rbegin(), sm.rend()); ll Cr = cost(rv);
  double U = Q + 100.0 * (n - 1);
  double pts = 100 * (Q + G) / U * exp(-double(C) / B - .002 * E);
  // displacement vs Smith rank
  vector<int> rk(n); for (int k = 0; k < n; k++) rk[sm[k]] = k;
  double disp = 0; int maxd = 0; for (int k = 0; k < n; k++) { int d = abs(rk[p[k]] - k); disp += d; maxd = max(maxd, d); }
  // assignment UB on w
  double G0 = G; int N = n + 1;
  vector<vector<double>> c(N, vector<double>(N));
  for (int a = 0; a < N; a++) for (int b = 0; b < N; b++)
    c[a][b] = a == b ? 1e9 : (a == n || b == n) ? 0 : -(S[a][b] / (Q + G0) - .002 * R[a][b]);
  vector<double> uu(N + 1), vv(N + 1); vector<int> mt(N + 1), way(N + 1);
  for (int row = 1; row <= N; row++) {
    mt[0] = row; int col = 0; vector<double> mn(N + 1, 1e18); vector<char> used(N + 1);
    do { used[col] = 1; int a = mt[col], nx = 0; double d = 1e18;
      for (int b = 1; b <= N; b++) if (!used[b]) { double v = c[a - 1][b - 1] - uu[a] - vv[b]; if (v < mn[b]) { mn[b] = v; way[b] = col; } if (mn[b] < d) { d = mn[b]; nx = b; } }
      for (int b = 0; b <= N; b++) if (used[b]) { uu[mt[b]] += d; vv[b] -= d; } else mn[b] -= d;
      col = nx; } while (mt[col]);
    do { int pr = way[col]; mt[col] = mt[pr]; col = pr; } while (col);
  }
  double wbest = 0, Gas = 0, Eas = 0;
  for (int b = 1; b <= N; b++) { int a = mt[b] - 1, bb = b - 1; if (a < n && bb < n) { wbest += -c[a][bb]; Gas += S[a][bb]; Eas += R[a][bb]; } }
  double edgeOurs = log(Q + G) - .002 * E;               // our edge part
  double edgeUB = log(Q + G0) + wbest - G0 / (Q + G0);   // linearised UB
  double costOurs = -double(C) / B, costUB = -double(Cs) / B;
  double logUB = edgeUB + costUB - log(U);
  printf("n=%d m=%d win=%.2f slack=%.3f spread=%.3f | pts=%.4f UB=%.4f gap=%.2f%% | edge gap=%.2f%% cost gap=%.2f%% | C/B=%.4f Cs/B=%.4f | G/edge=%.2f (assign %.2f) E/edge=%.3f (assign %.3f) | disp mean=%.1f max=%d\n",
         n, m, double(win) / n, double(B) / Cs, double(Cr - Cs) / B, pts, 100 * exp(logUB), 100 * (1 - pts / (100 * exp(logUB))),
         100 * (edgeUB - edgeOurs), 100 * (costOurs - costUB) * -1, double(C) / B, double(Cs) / B, G / (n - 1), Gas / (n - 1), E / (n - 1), Eas / (n - 1), disp / n, maxd);
}
