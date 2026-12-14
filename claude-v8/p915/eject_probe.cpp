#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <random>
#include <vector>
using namespace std;
using ll = long long;

struct Inst {
    int n, m;
    ll L0, B;
    vector<double> Qv;
    vector<ll> O, pin, pout;
    double Q = 0, U = 0;
    vector<double> S, R;
    vector<pair<int,int>> edges;
    vector<int> l, r;
};

static Inst read_inst(const char* path) {
    FILE* f = fopen(path, "r");
    if (!f) { fprintf(stderr, "open fail %s\n", path); exit(1); }
    Inst I;
    if (fscanf(f, "%d %lld %lld", &I.n, &I.L0, &I.B) != 3) exit(1);
    int n = I.n;
    I.Qv.resize(n); I.O.resize(n); I.pin.resize(n); I.pout.resize(n);
    for (int i = 0; i < n; i++) {
        if (fscanf(f, "%lf %lld %lld %lld", &I.Qv[i], &I.O[i], &I.pin[i], &I.pout[i]) != 4) exit(1);
        I.Q += I.Qv[i];
    }
    I.U = I.Q + 100.0 * (n - 1);
    I.S.resize((size_t)n * n); I.R.resize((size_t)n * n);
    for (size_t i = 0; i < (size_t)n * n; i++) if (fscanf(f, "%lf", &I.S[i]) != 1) exit(1);
    for (size_t i = 0; i < (size_t)n * n; i++) if (fscanf(f, "%lf", &I.R[i]) != 1) exit(1);
    if (fscanf(f, "%d", &I.m) != 1) exit(1);
    I.edges.resize(I.m);
    for (int i = 0; i < I.m; i++) {
        int u, v;
        if (fscanf(f, "%d %d", &u, &v) != 2) exit(1);
        I.edges[i] = {u - 1, v - 1};
    }
    I.l.resize(n); I.r.resize(n);
    for (int i = 0; i < n; i++) {
        int a, b;
        if (fscanf(f, "%d %d", &a, &b) != 2) exit(1);
        I.l[i] = a - 1; I.r[i] = b - 1;
    }
    fclose(f);
    return I;
}

int main(int argc, char** argv) {
    if (argc < 3) return 1;
    Inst I = read_inst(argv[1]);
    int n = I.n;
    vector<int> p(n);
    FILE* fo = fopen(argv[2], "r");
    if (!fo) exit(1);
    for (int i = 0; i < n; i++) { if (fscanf(fo, "%d", &p[i]) != 1) exit(1); p[i]--; }
    fclose(fo);

    int W = (n + 63) / 64;
    vector<vector<uint64_t>> reach(n, vector<uint64_t>(W, 0));
    vector<vector<uint64_t>> rreach(n, vector<uint64_t>(W, 0));
    for (auto [u, v] : I.edges) {
        reach[u][v >> 6] |= 1ULL << (v & 63);
        rreach[v][u >> 6] |= 1ULL << (u & 63);
    }
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            if ((reach[i][k >> 6] >> (k & 63)) & 1)
                for (int w = 0; w < W; w++) reach[i][w] |= reach[k][w];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if ((reach[i][j >> 6] >> (j & 63)) & 1) rreach[j][i >> 6] |= 1ULL << (i & 63);
    auto is_reach = [&](int u, int v) -> bool { return (reach[u][v >> 6] >> (v & 63)) & 1; };

    auto eval_full = [&](const vector<int>& perm, double* oG = nullptr, double* oE = nullptr, ll* oC = nullptr) -> double {
        ll T = I.L0, C = 0; double G = 0, E = 0;
        for (int i = 0; i < n; i++) {
            int x = perm[i];
            if (i < I.l[x] || i > I.r[x]) return -1e9;
            C += I.pin[x] * T + I.pout[x] * I.O[x];
            T += I.O[x];
            if (i + 1 < n) { G += I.S[(size_t)x * n + perm[i + 1]]; E += I.R[(size_t)x * n + perm[i + 1]]; }
        }
        if (C > I.B) return -1e9;
        if (I.m > 0) {
            vector<int> pos(n);
            for (int i = 0; i < n; i++) pos[perm[i]] = i;
            for (auto [u, v] : I.edges) if (pos[u] >= pos[v]) return -1e9;
        }
        if (oG) *oG = G; if (oE) *oE = E; if (oC) *oC = C;
        return 100.0 * (I.Q + G) / I.U * exp(-(double)C / I.B) * exp(-0.002 * E);
    };

    double curG, curE, cur_sc; ll curC;
    cur_sc = eval_full(p, &curG, &curE, &curC);
    double start_sc = cur_sc;

    auto t0 = chrono::steady_clock::now();
    ll var_checked = 0, var_impr = 0;
    ll cyc_checked = 0, cyc_impr = 0;
    ll soft_impr = 0;

    // Helper: bitset check if segment [lo..hi) precedes or succeeds element u
    auto no_edge_between_seg = [&](int a1, int b1, int a2, int b2) -> bool {
        // Check if ANY node in p[a2..b2) must precede ANY node in p[a1..b1) -> invalid when moving [a2..b2) before [a1..b1)
        // Wait: in P = ... [A=a1..b1) [M=b1..a2) [B=a2..b2) ... -> new is ... [B] [M] [A] ...
        // Must NOT have A -> B, A -> M, or M -> B!
        if (I.m == 0) return true;
        uint64_t maskM[8] = {}, maskB[8] = {};
        for (int i = b1; i < a2; i++) { int x = p[i]; maskM[x >> 6] |= 1ULL << (x & 63); }
        for (int i = a2; i < b2; i++) { int x = p[i]; maskB[x >> 6] |= 1ULL << (x & 63); }
        for (int i = a1; i < b1; i++) {
            int u = p[i];
            for (int w = 0; w < W; w++) if (reach[u][w] & (maskM[w] | maskB[w])) return false;
        }
        for (int i = b1; i < a2; i++) {
            int u = p[i];
            for (int w = 0; w < W; w++) if (reach[u][w] & maskB[w]) return false;
        }
        return true;
    };

    // Sweep 1: Generalized Block Exchange [A][M][B] -> [B][M][A] (lenA in 1..4, lenB in 0..4, full range if lenA+lenB<=4 else span<=100)
    // Also includes forward relocate (lenB=0) and backward relocate (swap roles: move B before M, i.e., lenA=0 -> move B into a1!).
    // Wait: moving [a..a+L) to position j<a is [B][M][A] with A=[j..j+0) empty (actually move A=[j..a) past B=[a..a+L) = M=[j..a), A empty!
    // Wait with general [A][M][B] -> [B][M][A]:
    //   - lenA >= 1, lenB == 0 -> [M][A] (relocate A forward past M!)
    //   - lenA == 0, lenB >= 1 -> [B][M] (relocate B backward before M!)
    //   - lenA >= 1, lenB >= 1 -> exchange segments A and B across M (even M empty)!
    while (true) {
        bool any = false;
        vector<ll> PO(n + 1, 0), PP(n + 1, 0);
        for (int i = 0; i < n; i++) { PO[i + 1] = PO[i] + I.O[p[i]]; PP[i + 1] = PP[i] + I.pin[p[i]]; }
        auto Sij = [&](int x, int y) { return I.S[(size_t)x * n + y]; };
        auto Rij = [&](int x, int y) { return I.R[(size_t)x * n + y]; };

        double best_nsc = cur_sc;
        int ba1 = -1, bl1 = 0, ba2 = -1, bl2 = 0;

        for (int a1 = 0; a1 < n; a1++) {
            for (int l1 = 0; l1 <= 4; l1++) {
                if (a1 + l1 > n) break;
                for (int l2 = 0; l2 <= 4; l2++) {
                    if (l1 == 0 && l2 == 0) continue;
                    int max_span = (l1 + l2 <= 3 ? n : 120);
                    int a2_lo = a1 + l1;
                    int a2_hi = min(n - l2, a1 + l1 + max_span);
                    for (int a2 = a2_lo; a2 <= a2_hi; a2++) {
                        int b1 = a1 + l1, b2 = a2 + l2;
                        if (b1 == a2 && (l1 == 0 || l2 == 0)) continue; // trivial
                        // O(1) cost delta:
                        ll oA = PO[b1] - PO[a1], pA = PP[b1] - PP[a1];
                        ll oM = PO[a2] - PO[b1], pM = PP[a2] - PP[b1];
                        ll oB = PO[b2] - PO[a2], pB = PP[b2] - PP[a2];
                        ll dC = pA * (oB + oM) - pB * (oA + oM) + pM * (oB - oA);
                        ll nC = curC + dC;
                        if (nC > I.B) continue;

                        // O(1) edge delta on [Pref][A][M][B][Suff] -> [Pref][B][M][A][Suff]
                        // Identify segments in old & new:
                        double oldG = 0, oldE = 0, newG = 0, newE = 0;
                        // Old internal boundaries touching A, M, B:
                        // Breakpoints in old: (a1-1|a1), (b1-1|b1) [only if A nonempty and M nonempty], (a2-1|a2) [only if M nonempty or A-B adjacent], (b2-1|b2)
                        // Easier: list non-empty blocks among {Pref, A, M, B, Suff} in OLD and NEW (at most 5 blocks -> 4 junctions!)
                        struct Seg { int lo, hi; }; // [lo, hi)
                        Seg oldS[5]; int oc = 0;
                        if (a1 > 0) oldS[oc++] = {0, a1};
                        if (l1 > 0) oldS[oc++] = {a1, b1};
                        if (a2 > b1) oldS[oc++] = {b1, a2};
                        if (l2 > 0) oldS[oc++] = {a2, b2};
                        if (b2 < n) oldS[oc++] = {b2, n};
                        for (int j = 0; j + 1 < oc; j++) {
                            int u = p[oldS[j].hi - 1], v = p[oldS[j + 1].lo];
                            oldG += Sij(u, v); oldE += Rij(u, v);
                        }
                        Seg newS[5]; int nc = 0;
                        if (a1 > 0) newS[nc++] = {0, a1};
                        if (l2 > 0) newS[nc++] = {a2, b2};
                        if (a2 > b1) newS[nc++] = {b1, a2};
                        if (l1 > 0) newS[nc++] = {a1, b1};
                        if (b2 < n) newS[nc++] = {b2, n};
                        for (int j = 0; j + 1 < nc; j++) {
                            int u = p[newS[j].hi - 1], v = p[newS[j + 1].lo];
                            newG += Sij(u, v); newE += Rij(u, v);
                        }
                        double nG = curG - oldG + newG;
                        double nE = curE - oldE + newE;
                        double nsc = 100.0 * (I.Q + nG) / I.U * exp(-(double)nC / I.B) * exp(-0.002 * nE);
                        var_checked++;
                        if (nsc <= best_nsc + 1e-9) continue;

                        // Check windows! A moves by +(o_idx: (b2 - b1)), B moves by -(a2 - a1), M moves by (l2 - l1)
                        bool wok = true;
                        int offA = b2 - b1, offB = -(a2 - a1), offM = l2 - l1;
                        for (int i = a1; i < b1; i++) { int x = p[i]; if (i + offA < I.l[x] || i + offA > I.r[x]) { wok = false; break; } }
                        if (!wok) continue;
                        for (int i = a2; i < b2; i++) { int x = p[i]; if (i + offB < I.l[x] || i + offB > I.r[x]) { wok = false; break; } }
                        if (!wok) continue;
                        for (int i = b1; i < a2; i++) { int x = p[i]; if (i + offM < I.l[x] || i + offM > I.r[x]) { wok = false; break; } }
                        if (!wok) continue;

                        if (!no_edge_between_seg(a1, b1, a2, b2)) continue;
                        best_nsc = nsc;
                        ba1 = a1; bl1 = l1; ba2 = a2; bl2 = l2;
                    }
                }
            }
            if (chrono::duration<double>(chrono::steady_clock::now() - t0).count() > 5.0) break;
        }
        if (ba1 >= 0) {
            vector<int> np;
            np.reserve(n);
            for (int i = 0; i < ba1; i++) np.push_back(p[i]);
            for (int i = ba2; i < ba2 + bl2; i++) np.push_back(p[i]);
            for (int i = ba1 + bl1; i < ba2; i++) np.push_back(p[i]);
            for (int i = ba1; i < ba1 + bl1; i++) np.push_back(p[i]);
            for (int i = ba2 + bl2; i < n; i++) np.push_back(p[i]);
            double vsc = eval_full(np, &curG, &curE, &curC);
            if (vsc > cur_sc + 1e-9) {
                p.swap(np); cur_sc = vsc; var_impr++; any = true;
            }
        }
        if (!any) break;
    }

    // Sweep 2: Soft-Penalty Ejection / Alternating Repair!
    // Force insert top unused strong edge (u, v) OR break weakest edges, allow window/DAG repair via k=3..8 cascading shifts/ejections!
    // Specifically: find strong unused (u -> v) or weak link breaks; try moving u immediately before v (or v right after u),
    // compute exact conflicting/out-of-window elements, and eject/repair by greedy-best valid reinsertion or swap-back-of-blocking-element!
    {
        vector<int> pos(n);
        for (int i = 0; i < n; i++) pos[p[i]] = i;
        struct CandEdge { double gain; int u, v; };
        vector<CandEdge> ce;
        for (int u = 0; u < n; u++) {
            int pu = pos[u];
            double cur_out = (pu + 1 < n ? I.S[(size_t)u * n + p[pu + 1]] - 15.0 * I.R[(size_t)u * n + p[pu + 1]] : 0);
            for (int v = 0; v < n; v++) if (u != v && pos[u] + 1 != pos[v] && !is_reach(v, u) && I.l[u] < I.r[v]) {
                int pv = pos[v];
                double cur_in = (pv > 0 ? I.S[(size_t)p[pv - 1] * n + v] - 15.0 * I.R[(size_t)p[pv - 1] * n + v] : 0);
                double sg = I.S[(size_t)u * n + v] - 15.0 * I.R[(size_t)u * n + v] - 0.5 * (cur_out + cur_in);
                if (sg > 5.0) ce.push_back({sg, u, v});
            }
        }
        sort(ce.begin(), ce.end(), [](const CandEdge& A, const CandEdge& B) { return A.gain > B.gain; });
        int lim = min(1500, (int)ce.size());
        for (int ci = 0; ci < lim; ci++) {
            if (chrono::duration<double>(chrono::steady_clock::now() - t0).count() > 8.0) break;
            int u = ce[ci].u, v = ce[ci].v;
            int pu = pos[u], pv = pos[v];
            for (int mode = 0; mode < 2; mode++) {
                vector<int> q = p;
                if (mode == 0) {
                    // Move u to just before v
                    q.erase(q.begin() + pu);
                    int npv = (pu < pv ? pv - 1 : pv);
                    q.insert(q.begin() + npv, u);
                } else {
                    // Move v to just after u
                    q.erase(q.begin() + pv);
                    int npu = (pv < pu ? pu - 1 : pu);
                    q.insert(q.begin() + npu + 1, v);
                }
                // Check violations: windows + DAG, plus repair loop up to 8 ejections!
                bool fixed = true;
                for (int rep = 0; rep < 8; rep++) {
                    int bad_i = -1;
                    // Check DAG first, then window
                    if (I.m > 0) {
                        vector<int> qp(n);
                        for (int i = 0; i < n; i++) qp[q[i]] = i;
                        for (auto [a, b] : I.edges) if (qp[a] >= qp[b]) {
                            // Eject the one NOT in {u, v}, or whichever moved
                            bad_i = (q[qp[a]] == u || q[qp[a]] == v) ? qp[b] : qp[a];
                            break;
                        }
                    }
                    if (bad_i == -1) {
                        for (int i = 0; i < n; i++) if (i < I.l[q[i]] || i > I.r[q[i]]) { bad_i = i; break; }
                    }
                    if (bad_i == -1) break;
                    int x = q[bad_i];
                    // Find best valid slot for x in [l[x]..r[x]] preserving (u, v) adjacency if possible
                    int lo = I.l[x], hi = I.r[x];
                    if (I.m > 0) {
                        for (int i = 0; i < n; i++) if (i != bad_i) {
                            if (is_reach(q[i], x)) lo = max(lo, i + (i < bad_i ? 1 : 0));
                            if (is_reach(x, q[i])) hi = min(hi, i - (i > bad_i ? 1 : 0));
                        }
                    }
                    if (lo > hi) { fixed = false; break; }
                    int best_j = -1; double best_d = -1e18;
                    q.erase(q.begin() + bad_i);
                    for (int j = lo; j <= hi && j < n; j++) {
                        // Don't split u->v if we just created it!
                        if (j > 0 && j < n - 1 && q[j - 1] == u && q[j] == v) continue;
                        double d = (j > 0 ? I.S[(size_t)q[j - 1] * n + x] : 0) + (j < n - 1 ? I.S[(size_t)x * n + q[j]] : 0);
                        if (j > 0 && j < n - 1) d -= I.S[(size_t)q[j - 1] * n + q[j]];
                        // Bias toward valid window positions
                        if (d > best_d) { best_d = d; best_j = j; }
                    }
                    if (best_j < 0) { fixed = false; break; }
                    q.insert(q.begin() + best_j, x);
                    if (rep == 7) {
                        // final check done outside
                    }
                }
                cyc_checked++;
                if (fixed) {
                    double nsc = eval_full(q);
                    if (nsc > cur_sc + 1e-9) {
                        p.swap(q);
                        cur_sc = eval_full(p, &curG, &curE, &curC);
                        for (int i = 0; i < n; i++) pos[p[i]] = i;
                        cyc_impr++;
                        break;
                    }
                }
            }
        }
    }

    double t = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("EJECT_PROBE %s | start=%.6f end=%.6f (%+.4f%%) | var=%lld/%lld cyc=%lld/%lld | t=%.2fs\n",
           argv[1], start_sc, cur_sc, (cur_sc / start_sc - 1.0) * 100.0,
           var_impr, var_checked, cyc_impr, cyc_checked, t);
    return 0;
}
