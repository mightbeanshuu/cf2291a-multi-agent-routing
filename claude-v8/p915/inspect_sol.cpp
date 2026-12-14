#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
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

    vector<vector<bool>> reach(n, vector<bool>(n, false));
    for (auto [u, v] : I.edges) reach[u][v] = true;
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++) if (reach[i][k])
            for (int j = 0; j < n; j++) if (reach[k][j]) reach[i][j] = true;

    double gs = 0, es = 0;
    ll cs = 0, T = I.L0;
    for (int k = 0; k < n; k++) {
        int u = p[k];
        cs += I.pin[u] * T + I.pout[u] * I.O[u];
        T += I.O[u];
        if (k + 1 < n) {
            gs += I.S[(size_t)u * n + p[k + 1]];
            es += I.R[(size_t)u * n + p[k + 1]];
        }
    }
    double sc = 100.0 * (I.Q + gs) / I.U * exp(-(double)cs / I.B) * exp(-0.002 * es);
    int n_win = 0; double sum_w = 0;
    for (int i = 0; i < n; i++) {
        int w = I.r[i] - I.l[i] + 1;
        if (I.l[i] > 0 || I.r[i] < n - 1) { n_win++; sum_w += w; }
    }
    double max_out = 0, max_in = 0, s_ge80 = 0;
    int cnt_compat80 = 0;
    for (int i = 0; i < n; i++) {
        double bo = 0, bi = 0;
        for (int j = 0; j < n; j++) if (j != i) {
            if (!reach[j][i] && I.l[i] < I.r[j]) {
                bo = max(bo, I.S[(size_t)i * n + j]);
                if (I.S[(size_t)i * n + j] >= 80) cnt_compat80++;
            }
            if (!reach[i][j] && I.l[j] < I.r[i]) bi = max(bi, I.S[(size_t)j * n + i]);
        }
        max_out += bo; max_in += bi;
    }
    printf("FILE %s | n=%d m=%d win=%d(avgw=%.1f) | score=%.4f | Q=%.0f G=%.1f(%.2f/step) E=%.2f C/B=%.5f | compat80=%d maxOutS=%.0f maxInS=%.0f\n",
           argv[1], n, I.m, n_win, n_win ? sum_w / n_win : (double)n,
           sc, I.Q, gs, gs / (n - 1), es, (double)cs / I.B, cnt_compat80, max_out, max_in);

    int bins = 10;
    int bsz = (n + bins - 1) / bins;
    for (int b = 0; b < bins; b++) {
        int st = b * bsz, en = min(n - 1, (b + 1) * bsz);
        if (st >= n - 1) break;
        double sg = 0, se = 0, sr = 0, sw = 0, sb = 0, spin = 0, so = 0, srat = 0;
        int cnt = 0;
        for (int k = st; k < en; k++) {
            int u = p[k], v = p[k + 1];
            double bo = 0; int rk = 0;
            for (int j = 0; j < n; j++) if (j != u && !reach[j][u] && I.l[u] < I.r[j]) {
                double s = I.S[(size_t)u * n + j];
                bo = max(bo, s);
                if (s > I.S[(size_t)u * n + v]) rk++;
            }
            sg += I.S[(size_t)u * n + v];
            se += I.R[(size_t)u * n + v];
            sb += bo;
            sr += rk;
            sw += (I.r[u] - I.l[u] + 1);
            spin += I.pin[u];
            so += I.O[u];
            srat += (double)I.pin[u] / max(1LL, I.O[u]);
            cnt++;
        }
        printf("  [%3d..%3d] S=%4.1f bestS=%4.1f reg=%4.1f R=%4.2f rk=%4.1f win=%3.0f pin/O=%.2f\n",
               st, en - 1, sg / cnt, sb / cnt, (sb - sg) / cnt, se / cnt, sr / cnt, sw / cnt, srat / cnt);
    }

    if (argc >= 4) {
        vector<int> pos(n);
        for (int k = 0; k < n; k++) pos[p[k]] = k;
        int unused = 0, blk_pos_ok = 0, blk_win_ok = 0, both_free = 0, one_free = 0, zero_free = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) if (i != j && I.S[(size_t)i * n + j] >= 80 && !reach[j][i] && I.l[i] < I.r[j]) {
                if (pos[i] + 1 == pos[j]) continue;
                unused++;
                bool ou = (pos[i] + 1 < n && I.S[(size_t)i * n + p[pos[i] + 1]] >= 80);
                bool iu = (pos[j] > 0 && I.S[(size_t)p[pos[j] - 1] * n + j] >= 80);
                if (!ou && !iu) both_free++;
                else if (!ou || !iu) one_free++;
                else zero_free++;
                if (pos[i] < pos[j]) blk_pos_ok++;
                if (max(I.l[i], I.l[j] - 1) <= min(I.r[i], I.r[j] - 1)) blk_win_ok++;
            }
        }
        printf("  Unused S>=80 compat=%d | i<j:%d | winOverlap(i,j-1):%d | bothEnds<80:%d oneEnd<80:%d bothEnds>=80:%d\n",
               unused, blk_pos_ok, blk_win_ok, both_free, one_free, zero_free);
    }
    return 0;
}
