// Multi-start Kanellakis-Papadimitriou search for asymmetric (non-reversing) tours.
// Candidate edges K (default 48 after the K=12 run missed the bars), weight S/(Q+G)-0.002*R, refreshed a few times.
// Best-improvement segment relocation (or-opt / non-reversing 3-opt), don't-look bits,
// no span cap. One candidate double-bridge kick per start, then re-descent.
// Budget: KP_LIMIT seconds wall (default 60). Does not reverse any segment.
#include <algorithm>
#include <atomic>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <thread>
#include <vector>

using namespace std;

static int gc() {
    static char b[1 << 16];
    static size_t p = 0, z = 0;
    if (p == z) {
        z = fread(b, 1, sizeof b, stdin);
        p = 0;
        if (!z) return -1;
    }
    return b[p++];
}
static double num() {
    int c;
    do c = gc();
    while (c >= 0 && c <= 32);
    long long v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + c - '0';
        c = gc();
    }
    double x = (double)v;
    if (c == '.') {
        double d = .1;
        while ((c = gc()) >= '0' && c <= '9') {
            x += (c - '0') * d;
            d *= .1;
        }
    }
    return x;
}
static long long numll() { return llround(num()); }

struct Rng {
    uint64_t s;
    explicit Rng(uint64_t seed) : s(seed ? seed : 0x9E3779B97F4A7C15ULL) {}
    uint32_t next() {
        s ^= s << 7;
        s ^= s >> 9;
        return (uint32_t)(s >> 11);
    }
    int operator()(int m) {
        if (m <= 1) return 0;
        return (int)(((uint64_t)next() * (uint32_t)m) >> 32);
    }
    double uni() { return (next() + 0.5) / 4294967296.0; }
};

static int n, m, K;
static long long L0, B;
static long double Q;
static vector<long long> o, pin, pout;
static vector<double> S, R;
static vector<vector<int>> succ, pred;
static vector<int> l, r, indeg0;
static vector<bitset<1024>> reach;
static chrono::steady_clock::time_point T0;
static double LIMIT;
static int NTHREADS;

static double elapsed() {
    return chrono::duration<double>(chrono::steady_clock::now() - T0).count();
}

static inline double Sg(int a, int b) { return S[(size_t)a * n + b]; }
static inline double Rg(int a, int b) { return R[(size_t)a * n + b]; }

static vector<int> p, pos, cand, nc;
static vector<char> isCand;
static vector<long long> PO, PP;
static long long C;
static double G, E;
static double candG = -1;
static int refreshes = 0;

struct Mv {
    int Lb = 0, Mb = 0, Rb = 0;
    double dF = 0;
    long long dC = 0;
    double dG = 0, dE = 0;
    bool ok = false;
};

static long double trueF() {
    return log((long double)Q + (long double)G) - (long double)C / (long double)B - 0.002L * (long double)E;
}
static long double pointsOf() {
    long double U = (long double)Q + 100.0L * (long double)(n - 1);
    long double qual = ((long double)Q + (long double)G) / U;
    return 100.0L * qual * expl(-(long double)C / (long double)B) * expl(-0.002L * (long double)E);
}

static void recompute() {
    PO[0] = PP[0] = 0;
    for (int k = 0; k < n; k++) {
        pos[p[k]] = k;
        PO[k + 1] = PO[k] + o[p[k]];
        PP[k + 1] = PP[k] + pin[p[k]];
    }
    long long context = L0;
    C = 0;
    G = 0;
    E = 0;
    for (int k = 0; k < n; k++) {
        int a = p[k];
        C += pin[a] * context + pout[a] * o[a];
        context += o[a];
        if (k + 1 < n) {
            G += Sg(a, p[k + 1]);
            E += Rg(a, p[k + 1]);
        }
    }
}

static bool windows_of(const vector<int>& perm) {
    for (int k = 0; k < n; k++) {
        int a = perm[k];
        if (k < l[a] || k > r[a]) return false;
    }
    return true;
}
static bool prec_of(const vector<int>& perm) {
    if (!m) return true;
    vector<int> ps(n);
    for (int k = 0; k < n; k++) ps[perm[k]] = k;
    for (int u = 0; u < n; u++)
        for (int v : succ[u])
            if (ps[u] > ps[v]) return false;
    return true;
}

static bool metrics_perm(const vector<int>& perm, long long& cost, double& g, double& e) {
    if ((int)perm.size() != n) return false;
    vector<char> used(n, 0);
    for (int k = 0; k < n; k++) {
        int a = perm[k];
        if (a < 0 || a >= n || used[a]) return false;
        used[a] = 1;
        if (k < l[a] || k > r[a]) return false;
    }
    if (!prec_of(perm)) return false;
    long long context = L0;
    cost = 0;
    g = 0;
    e = 0;
    for (int k = 0; k < n; k++) {
        int a = perm[k];
        cost += pin[a] * context + pout[a] * o[a];
        context += o[a];
        if (k + 1 < n) {
            g += Sg(a, perm[k + 1]);
            e += Rg(a, perm[k + 1]);
        }
    }
    return cost <= B;
}

struct Delta {
    long long dC;
    double dG, dE;
};

static inline Delta formula(int Lb, int Mb, int Rb) {
    long long OB = PO[Mb] - PO[Lb], PB = PP[Mb] - PP[Lb];
    long long OC = PO[Rb] - PO[Mb], PC = PP[Rb] - PP[Mb];
    __int128 dC128 = (__int128)OC * PB - (__int128)OB * PC;
    Delta d;
    d.dC = (dC128 > (__int128)LLONG_MAX || dC128 < (__int128)LLONG_MIN) ? LLONG_MIN : (long long)dC128;
    int b1 = p[Lb], b2 = p[Mb - 1], c1 = p[Mb], c2 = p[Rb - 1];
    d.dG = Sg(c2, b1) - Sg(b2, c1);
    d.dE = Rg(c2, b1) - Rg(b2, c1);
    if (Lb > 0) {
        int a = p[Lb - 1];
        d.dG += Sg(a, c1) - Sg(a, b1);
        d.dE += Rg(a, c1) - Rg(a, b1);
    }
    if (Rb < n) {
        int dn = p[Rb];
        d.dG += Sg(b2, dn) - Sg(c2, dn);
        d.dE += Rg(b2, dn) - Rg(c2, dn);
    }
    return d;
}

static inline bool windows_block(int Lb, int Mb, int Rb) {
    int lenB = Mb - Lb, lenC = Rb - Mb;
    for (int k = Lb; k < Mb; k++)
        if (k + lenC > r[p[k]]) return false;
    for (int k = Mb; k < Rb; k++)
        if (k - lenB < l[p[k]]) return false;
    return true;
}
static inline bool prec_block(int Lb, int Mb, int Rb) {
    if (!m) return true;
    int lenB = Mb - Lb, lenC = Rb - Mb;
    if (lenB <= lenC) {
        for (int k = Lb; k < Mb; k++)
            for (int v : succ[p[k]]) {
                int pv = pos[v];
                if (pv >= Mb && pv < Rb) return false;
            }
    } else {
        for (int k = Mb; k < Rb; k++)
            for (int v : pred[p[k]]) {
                int pv = pos[v];
                if (pv >= Lb && pv < Mb) return false;
            }
    }
    return true;
}

static void buildCand(double gUse) {
    double D = (double)Q + gUse;
    if (D < 1e-9) D = 1e-9;
    fill(isCand.begin(), isCand.end(), 0);
    vector<int> id(n);
    for (int u = 0; u < n; u++) {
        int c = 0;
        for (int v = 0; v < n; v++) {
            if (v == u) continue;
            if (reach[v].test(u)) continue;
            if (!(l[u] + 1 <= r[v] && r[u] + 1 >= l[v])) continue;
            id[c++] = v;
        }
        int k = min(K, c);
        auto cmp = [&](int a, int b) {
            double wa = Sg(u, a) / D - 0.002 * Rg(u, a);
            double wb = Sg(u, b) / D - 0.002 * Rg(u, b);
            if (wa != wb) return wa > wb;
            return a < b;
        };
        if (k > 0) partial_sort(id.begin(), id.begin() + k, id.begin() + c, cmp);
        nc[u] = k;
        for (int t = 0; t < k; t++) {
            cand[(size_t)u * K + t] = id[t];
            isCand[(size_t)u * n + id[t]] = 1;
        }
    }
    candG = gUse;
    refreshes++;
}

static inline void consider_move(Mv& best, int Lb, int Mb, int Rb, const Delta& d, double invQG, double logQG) {
    if (d.dC == LLONG_MIN) return;
    __int128 nC = (__int128)C + d.dC;
    if (nC > (__int128)B) return;
    double nSum = (double)Q + G + d.dG;
    if (nSum <= 1e-12) return;
    double lin = d.dG * invQG - (double)d.dC / (double)B - 0.002 * d.dE;
    if (lin <= 0) return;
    double dF = log(nSum) - logQG - (double)d.dC / (double)B - 0.002 * d.dE;
    if (dF > best.dF) {
        best.Lb = Lb;
        best.Mb = Mb;
        best.Rb = Rb;
        best.dF = dF;
        best.dC = d.dC;
        best.dG = d.dG;
        best.dE = d.dE;
        best.ok = true;
    }
}

// Relocations that create the directed edge u -> v. No reversals, no span cap.
static Mv search_from(int u, const int* sr, const int* sl) {
    Mv best;
    int i = pos[u];
    double invQG = 1.0 / ((double)Q + G);
    double logQG = log((double)Q + G);
    for (int t = 0; t < nc[u]; t++) {
        int v = cand[(size_t)u * K + t];
        int j = pos[v];
        if (j == i + 1 || j == i) continue;
        if (j > i + 1) {
            // R1: move a segment starting at v to immediately after u.
            int Lb = i + 1, Mb = j;
            int lenB = Mb - Lb;
            int minSR = INT_MAX;
            for (int k = Lb; k < Mb; k++) minSR = min(minSR, sr[k]);
            int limit = n;
            if (m) {
                for (int k = Lb; k < Mb; k++)
                    for (int s : succ[p[k]]) {
                        int ps = pos[s];
                        if (ps >= Mb && ps < limit) limit = ps;
                    }
            }
            int maxLen = min(minSR, limit - Mb);
            if (maxLen > n - Mb) maxLen = n - Mb;
            if (maxLen >= 1) {
                int runSL = INT_MAX;
                for (int len = 1; len <= maxLen; len++) {
                    int idx = Mb + len - 1;
                    runSL = min(runSL, sl[idx]);
                    if (lenB > runSL) break;
                    int Rb = Mb + len;
                    consider_move(best, Lb, Mb, Rb, formula(Lb, Mb, Rb), invQG, logQG);
                }
            }
            // R2: move a segment ending at u to immediately before v.
            int Mb2 = i + 1, Rb2 = j;
            int lenC = Rb2 - Mb2;
            int minSL = INT_MAX;
            for (int k = Mb2; k < Rb2; k++) minSL = min(minSL, sl[k]);
            int maxB = min(minSL, Mb2);
            int runSR = INT_MAX;
            for (int lenB2 = 1; lenB2 <= maxB; lenB2++) {
                int Lb2 = Mb2 - lenB2;
                if (m) {
                    bool bad = false;
                    int node = p[Lb2];
                    for (int s : succ[node]) {
                        int ps = pos[s];
                        if (ps >= Mb2 && ps < Rb2) {
                            bad = true;
                            break;
                        }
                    }
                    if (bad) break;
                }
                runSR = min(runSR, sr[Lb2]);
                if (lenC > runSR) break;
                consider_move(best, Lb2, Mb2, Rb2, formula(Lb2, Mb2, Rb2), invQG, logQG);
            }
        } else if (j < i) {
            // L1: v is left of u. Split the open segment (v..u] so u lands just before v's block.
            const int Lb = j, Rb = i + 1;
            const int span = i - j;
            if (span < 1) continue;
            int pref[1024];
            int mn = INT_MAX;
            for (int tlen = 1; tlen <= span; tlen++) {
                mn = min(mn, sr[j + tlen - 1]);
                pref[tlen] = mn;
            }
            int suff[1024];
            mn = INT_MAX;
            for (int tlen = span; tlen >= 1; tlen--) {
                mn = min(mn, sl[j + tlen]);
                suff[tlen] = mn;
            }
            int diff[1024];
            if (m) {
                memset(diff, 0, (size_t)(span + 2) * sizeof(int));
                for (int k = j; k < i; k++) {
                    for (int s : succ[p[k]]) {
                        int ps = pos[s];
                        if (ps <= k || ps > i) continue;
                        int lo = k - j + 1;
                        int hi = ps - j;
                        if (lo < 1) lo = 1;
                        if (hi > span) hi = span;
                        if (lo <= hi) {
                            diff[lo]++;
                            diff[hi + 1]--;
                        }
                    }
                }
            }
            int viol = 0;
            for (int tlen = 1; tlen <= span; tlen++) {
                if (m) viol += diff[tlen];
                if (m && viol > 0) continue;
                int lenC = span - tlen + 1;
                if (lenC > pref[tlen]) continue;
                if (tlen > suff[tlen]) continue;
                int Mb = j + tlen;
                consider_move(best, Lb, Mb, Rb, formula(Lb, Mb, Rb), invQG, logQG);
            }
        }
    }
    return best;
}

static int g_stalls = 0;
static int descend() {
    vector<char> dl(n, 0);
    vector<int> sr(n), sl(n);
    int moves = 0;
    while (elapsed() < LIMIT) {
        for (int k = 0; k < n; k++) {
            sr[k] = r[p[k]] - k;
            sl[k] = k - l[p[k]];
        }
        int skipped = 0;
        for (int u = 0; u < n; u++)
            if (dl[u]) skipped++;
        vector<Mv> bests(NTHREADS);
        vector<thread> ts;
        int chunk = (n + NTHREADS - 1) / NTHREADS;
        for (int t = 0; t < NTHREADS; t++) {
            int lo = t * chunk, hi = min(n, lo + chunk);
            if (lo >= hi) continue;
            ts.emplace_back([&, t, lo, hi] {
                Mv b;
                const int* srp = sr.data();
                const int* slp = sl.data();
                for (int u = lo; u < hi; u++) {
                    if (dl[u]) continue;
                    Mv m = search_from(u, srp, slp);
                    if (!m.ok) dl[u] = 1;
                    else if (!b.ok || m.dF > b.dF) b = m;
                }
                bests[t] = b;
            });
        }
        for (auto& th : ts) th.join();
        Mv best;
        for (auto& b : bests)
            if (b.ok && (!best.ok || b.dF > best.dF)) best = b;
        if (!best.ok) {
            if (skipped == 0) break;
            fill(dl.begin(), dl.end(), 0);
            continue;
        }
        long double before = trueF();
        vector<int> saved = p;
        rotate(p.begin() + best.Lb, p.begin() + best.Mb, p.begin() + best.Rb);
        recompute();
        bool feas = C <= B && windows_of(p) && prec_of(p);
        long double after = trueF();
        if (!feas || after <= before + 1e-12) {
            p = saved;
            recompute();
            g_stalls++;
            break;
        }
        moves++;
        int Lb = best.Lb, Rb = best.Rb;
        for (int k = max(0, Lb - 1); k <= min(n - 1, Rb); k++) dl[p[k]] = 0;
    }
    return moves;
}

static uint64_t tourHash() {
    uint64_t h = 14695981039346656037ULL;
    for (int x : p) {
        h ^= (uint64_t)(x + 1);
        h *= 1099511628211ULL;
    }
    return h;
}

static bool construct(Rng& rng, int variant, double eps, int topk, double stay) {
    vector<char> used(n, 0);
    vector<int> deg = indeg0;
    vector<int> cnt(n + 1, 0);
    vector<int> feas;
    feas.reserve(n);
    vector<int> built(n);
    for (int t = 0; t < n; t++) {
        fill(cnt.begin(), cnt.end(), 0);
        for (int u = 0; u < n; u++)
            if (!used[u]) cnt[r[u]]++;
        int acc = 0, dcrit = -1;
        for (int d = t; d < n; d++) {
            acc += cnt[d];
            if (acc >= d - t + 1) {
                dcrit = d;
                break;
            }
        }
        feas.clear();
        for (int u = 0; u < n; u++) {
            if (used[u] || deg[u] || l[u] > t || r[u] < t) continue;
            if (dcrit >= 0 && r[u] > dcrit) continue;
            feas.push_back(u);
        }
        if (feas.empty()) {
            for (int u = 0; u < n; u++)
                if (!used[u] && !deg[u] && l[u] <= t && r[u] >= t) feas.push_back(u);
        }
        if (feas.empty()) {
            for (int u = 0; u < n; u++)
                if (!used[u] && !deg[u] && l[u] <= t) feas.push_back(u);
        }
        if (feas.empty()) return false;
        auto ratio = [&](int u) {
            return pin[u] > 0 ? (double)o[u] / (double)pin[u] : 1e300;
        };
        int pick = feas[0];
        if (variant == 0) {
            for (int u : feas)
                if (ratio(u) < ratio(pick) || (ratio(u) == ratio(pick) && (r[u] < r[pick] || (r[u] == r[pick] && u < pick))))
                    pick = u;
        } else if (variant == 4) {
            pick = feas[rng(feas.size())];
            for (int u : feas) {
                if (r[u] < r[pick] || (r[u] == r[pick] && ratio(u) < ratio(pick))) pick = u;
            }
        } else if (variant == 2) {
            sort(feas.begin(), feas.end(), [&](int a, int b) {
                double ra = ratio(a), rb = ratio(b);
                if (ra != rb) return ra < rb;
                return a < b;
            });
            int k = min(topk, (int)feas.size());
            pick = feas[rng(k)];
        } else if (variant == 3) {
            sort(feas.begin(), feas.end(), [&](int a, int b) {
                double ra = ratio(a), rb = ratio(b);
                if (ra != rb) return ra < rb;
                return a < b;
            });
            int idx = 0;
            while (idx + 1 < (int)feas.size() && rng.uni() > stay) idx++;
            pick = feas[idx];
        } else if (variant == 5 && rng.uni() < 0.35) {
            pick = feas[0];
            for (int u : feas)
                if (r[u] < r[pick] || (r[u] == r[pick] && ratio(u) < ratio(pick))) pick = u;
        } else {
            pick = feas[0];
            double bestS = 1e300;
            for (int u : feas) {
                double noise = 1.0 + eps * (rng.uni() * 2.0 - 1.0);
                if (noise < 0.05) noise = 0.05;
                double sc = ratio(u) * noise;
                if (sc < bestS) {
                    bestS = sc;
                    pick = u;
                }
            }
        }
        used[pick] = 1;
        built[t] = pick;
        for (int v : succ[pick]) deg[v]--;
    }
    long long cost;
    double g, e;
    if (!metrics_perm(built, cost, g, e)) return false;
    p = built;
    recompute();
    return true;
}

static bool double_bridge(Rng& rng) {
    long double curF = trueF();
    vector<vector<int>> worse, any;
    int feasibleHits = 0;
    auto eval = [&](int a, int b, int c, int d) {
        if (!(0 <= a && a < b && b < c && c < d && d <= n)) return;
        vector<int> np;
        np.reserve(n);
        np.insert(np.end(), p.begin(), p.begin() + a);
        np.insert(np.end(), p.begin() + c, p.begin() + d);
        np.insert(np.end(), p.begin() + b, p.begin() + c);
        np.insert(np.end(), p.begin() + a, p.begin() + b);
        np.insert(np.end(), p.begin() + d, p.end());
        if ((int)np.size() != n) return;
        long long cost;
        double g, e;
        if (!metrics_perm(np, cost, g, e)) return;
        long double F = log((long double)Q + (long double)g) - (long double)cost / (long double)B - 0.002L * (long double)e;
        feasibleHits++;
        if (F < curF) worse.push_back(np);
        any.push_back(std::move(np));
    };
    for (int att = 0; att < 2500 && feasibleHits < 24 && elapsed() < LIMIT; att++) {
        bool strict = att < 1800;
        int x = rng(n);
        if (!nc[x]) continue;
        int y = cand[(size_t)x * K + rng(nc[x])];
        int ix = pos[x], iy = pos[y];
        int a = -1, c = -1;
        if (iy > ix + 1) {
            a = ix + 1;
            c = iy;
            if (c >= n || c < a + 2) a = -1;
            else if (strict && !isCand[(size_t)p[c - 1] * n + p[a]]) a = -1;
        } else if (iy < ix) {
            a = iy;
            c = ix + 1;
            if (c >= n || c < a + 2) a = -1;
            else if (strict && a > 0 && !isCand[(size_t)p[a - 1] * n + p[c]]) a = -1;
        }
        if (a < 0) continue;
        int b = a + 1 + rng(c - a - 1);
        int d = c + 1 + rng(n - c);
        eval(a, b, c, d);
    }
    if (any.empty()) return false;
    // Leave the basin when a worsening candidate bridge exists.
    vector<vector<int>>& pool = worse.empty() ? any : worse;
    p = pool[rng((int)pool.size())];
    recompute();
    return true;
}

static int variant_of(int s) {
    if (s == 0) return 0;
    return 1 + (s - 1) % 5;
}

static int run_checks() {
    Rng rng(1);
    if (!construct(rng, 0, 0, 2, 0.5)) {
        fprintf(stderr, "CHECK construct failed\n");
        return 1;
    }
    buildCand(G);
    int badF = 0, badW = 0, badE = 0, tested = 0;
    Rng rr(99);
    for (int trial = 0; trial < 4000; trial++) {
        int Lb = rr(n - 2);
        int Mb = Lb + 1 + rr(n - 1 - Lb);
        int Rb = Mb + 1 + rr(n - Mb);
        Delta d = formula(Lb, Mb, Rb);
        vector<int> np = p;
        rotate(np.begin() + Lb, np.begin() + Mb, np.begin() + Rb);
        long long cost;
        double g, e;
        bool feas = metrics_perm(np, cost, g, e);
        bool win = windows_of(np);
        bool pre = prec_of(np);
        // recompute cost even if over budget
        long long context = L0, cost2 = 0;
        double g2 = 0, e2 = 0;
        for (int k = 0; k < n; k++) {
            int a = np[k];
            cost2 += pin[a] * context + pout[a] * o[a];
            context += o[a];
            if (k + 1 < n) {
                g2 += Sg(a, np[k + 1]);
                e2 += Rg(a, np[k + 1]);
            }
        }
        long long dC = cost2 - C;
        double dG = g2 - G, dE = e2 - E;
        tested++;
        if (d.dC != dC || fabs(d.dG - dG) > 1e-6 || fabs(d.dE - dE) > 1e-6) badF++;
        bool wform = windows_block(Lb, Mb, Rb);
        if (wform != win) badW++;
        bool pform = prec_block(Lb, Mb, Rb);
        if (pform != pre) badE++;
        (void)feas;
    }
    int badEdge = 0, edgeTests = 0;
    vector<int> sr(n), sl(n);
    for (int k = 0; k < n; k++) {
        sr[k] = r[p[k]] - k;
        sl[k] = k - l[p[k]];
    }
    for (int u = 0; u < n; u += max(1, n / 30)) {
        int i = pos[u];
        for (int t = 0; t < nc[u]; t++) {
            int v = cand[(size_t)u * K + t];
            int j = pos[v];
            if (j == i || j == i + 1) continue;
            vector<tuple<int, int, int>> moves;
            if (j > i + 1) {
                int maxL = min(8, n - j);
                for (int len = 1; len <= maxL; len++) moves.push_back({i + 1, j, j + len});
                int maxB = min(8, i + 1);
                for (int lenB = 1; lenB <= maxB; lenB++) moves.push_back({i + 1 - lenB, i + 1, j});
            } else if (j < i) {
                int span = i - j;
                for (int tlen = 1; tlen <= span; tlen += max(1, span / 6))
                    moves.push_back({j, j + tlen, i + 1});
            }
            for (auto [Lb, Mb, Rb] : moves) {
                if (!(0 <= Lb && Lb < Mb && Mb < Rb && Rb <= n)) {
                    badEdge++;
                    continue;
                }
                vector<int> np = p;
                rotate(np.begin() + Lb, np.begin() + Mb, np.begin() + Rb);
                int pu = -1, pv = -1;
                for (int k = 0; k < n; k++) {
                    if (np[k] == u) pu = k;
                    if (np[k] == v) pv = k;
                }
                edgeTests++;
                if (pv != pu + 1) badEdge++;
                bool wform = windows_block(Lb, Mb, Rb);
                bool win = windows_of(np);
                if (wform != win) badW++;
            }
        }
    }
    fprintf(stderr, "CHECK tested %d formula_bad %d window_bad %d prec_bad %d edge_tests %d edge_bad %d F %.6Lf\n",
            tested, badF, badW, badE, edgeTests, badEdge, trueF());
    return (badF || badW || badE || badEdge) ? 1 : 0;
}

int main() {
    n = (int)numll();
    L0 = numll();
    B = numll();
    if (n > 1000) {
        fprintf(stderr, "n too large\n");
        return 1;
    }
    o.assign(n, 0);
    pin.assign(n, 0);
    pout.assign(n, 0);
    Q = 0;
    for (int i = 0; i < n; i++) {
        double q = num();
        o[i] = numll();
        pin[i] = numll();
        pout[i] = numll();
        Q += q;
    }
    S.assign((size_t)n * n, 0);
    R.assign((size_t)n * n, 0);
    for (size_t i = 0; i < (size_t)n * n; i++) S[i] = num();
    for (size_t i = 0; i < (size_t)n * n; i++) R[i] = num();
    m = (int)numll();
    succ.assign(n, {});
    pred.assign(n, {});
    indeg0.assign(n, 0);
    for (int k = 0; k < m; k++) {
        int u = (int)numll() - 1, v = (int)numll() - 1;
        succ[u].push_back(v);
        pred[v].push_back(u);
        indeg0[v]++;
    }
    l.assign(n, 0);
    r.assign(n, n - 1);
    for (int i = 0; i < n; i++) {
        l[i] = (int)numll() - 1;
        r[i] = (int)numll() - 1;
    }
    reach.assign(n, {});
    vector<int> top, deg = indeg0;
    for (int i = 0; i < n; i++)
        if (!deg[i]) top.push_back(i);
    for (size_t t = 0; t < top.size(); t++)
        for (int v : succ[top[t]])
            if (!--deg[v]) top.push_back(v);
    for (int u : top)
        for (int v : succ[u]) l[v] = max(l[v], l[u] + 1);
    if ((int)top.size() == n) {
        for (int t = n - 1; t >= 0; t--)
            for (int v : succ[top[t]]) r[top[t]] = min(r[top[t]], r[v] - 1);
        for (int t = n - 1; t >= 0; t--) {
            int u = top[t];
            for (int v : succ[u]) {
                reach[u].set(v);
                reach[u] |= reach[v];
            }
        }
    }
    K = getenv("KP_K") ? atoi(getenv("KP_K")) : 48;
    if (K < 1) K = 1;
    if (K > n - 1) K = n - 1;
    LIMIT = getenv("KP_LIMIT") ? atof(getenv("KP_LIMIT")) : 60.0;
    NTHREADS = getenv("KP_THREADS") ? atoi(getenv("KP_THREADS")) : (int)thread::hardware_concurrency();
    if (NTHREADS < 1) NTHREADS = 1;
    if (NTHREADS > 8) NTHREADS = 8;

    p.assign(n, 0);
    pos.assign(n, 0);
    PO.assign(n + 1, 0);
    PP.assign(n + 1, 0);
    cand.assign((size_t)n * K, 0);
    nc.assign(n, 0);
    isCand.assign((size_t)n * n, 0);

    T0 = chrono::steady_clock::now();
    if (getenv("KP_CHECK")) return run_checks();

    vector<int> bestP;
    long double bestF = -1e300, bestPts = -1;
    bool have = false;
    auto consider_best = [&]() {
        if (C > B || !windows_of(p) || !prec_of(p)) return;
        long double f = trueF();
        if (!have || f > bestF) {
            have = true;
            bestF = f;
            bestPts = pointsOf();
            bestP = p;
        }
    };

    vector<uint64_t> seen;
    int starts = 0, kicks = 0, attempts = 0;
    while (elapsed() < LIMIT && starts < 100000) {
        Rng rng(0xC0FFEEULL ^ (0x9E3779B97F4A7C15ULL * (uint64_t)(attempts + 1)));
        attempts++;
        int var = (starts == 0) ? 0 : (1 + (attempts % 5));
        double eps = 0.25 * (1 + (attempts % 9));
        int topk = 2 + (attempts % 24);
        double stay = 0.30 + 0.08 * (attempts % 8);
        bool ok = construct(rng, var, eps, topk, stay);
        if (!ok) continue;
        uint64_t h = tourHash();
        if (find(seen.begin(), seen.end(), h) != seen.end()) continue;
        seen.push_back(h);

        double gUse = G;
        bool need = refreshes == 0;
        if (!need && refreshes < 5 && fabs(gUse - candG) > 0.05 * max(1.0, fabs(candG))) need = true;
        if (need) buildCand(gUse);

        int mv1 = descend();
        consider_best();
        int kicked = 0, mv2 = 0;
        if (elapsed() < LIMIT && double_bridge(rng)) {
            kicked = 1;
            kicks++;
            mv2 = descend();
            consider_best();
        }
        starts++;
        if (starts <= 20 || starts % 50 == 0) {
            fprintf(stderr,
                    "start %d var %d moves %d+%d kick %d cur %.4Lf best %.4Lf stalls %d elapsed %.2f\n",
                    starts, var, mv1, mv2, kicked, pointsOf(), bestPts, g_stalls, elapsed());
            fflush(stderr);
        }
    }
    if (!have) {
        fprintf(stderr, "no feasible tour\n");
        return 1;
    }
    p = bestP;
    recompute();
    fprintf(stderr, "DONE starts %d attempts %d refreshes %d kicks %d pts %.6Lf F %.6Lf elapsed %.2f\n",
            starts, attempts, refreshes, kicks, pointsOf(), trueF(), elapsed());
    for (int k = 0; k < n; k++) {
        if (k) putchar(' ');
        printf("%d", bestP[k] + 1);
    }
    putchar('\n');
    return 0;
}
