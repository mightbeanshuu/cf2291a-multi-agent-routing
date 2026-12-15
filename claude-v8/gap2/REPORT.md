# gap2/ — where is the ~5-point gap? per-family headroom on NON-dense families (15 Dec 2026)

Binary: gap2/big = basin/big.cpp (T17 release, BIGSEC/BIGW caps) + BIGSP env for the path-family beam cap (FBSECSP0 4.2).
1x = judge-equivalent: ROUTE_SECONDS=1.85, release caps (BIGW 12000, BIGSEC 4.5). kx = ROUTE_SECONDS=1.85k with all caps lifted
(BIGW 2e6, BIGSEC/BIGSP 1000). Clustered (#6/#19) routes to the hbLS annealer for the whole time budget, so kx = hbLS at k x time;
"nols" rows force the beam (pathFam) path on clustered copies (ROUTE_NOLS=1). Runner: run.sh, raw lines: res.txt.

Family routing of the copies (fam.py): sparse-iid gs10a/gs23a (sp2 genref m=n, most faithful), ms7e e10/e23, lp16 s10a/s23a;
clustered hbLS faith/cl f6_1 f6_2 f19_1 f19_2; corr #13 sp2 h13_.06 (h13a), h13b; planted #9/#22 faith/copies a09_2 a09_3
a22_2 a22_3 (route as ordinary beam, m 34/39); small allf f07 f16 f20 f24.

## 1. Copies at 1x / 8x / 30x (16:58-17:35; 1x = mean of 3 seeds, 8x/30x = mean of 2 seeds, 3 jobs in parallel)
```
fam    inst         1x       8x      30x     best   nols30 |     8x%    30x%   best%   maxMB
sparse gs10a   34.7279  35.0886  35.1370  35.1953        - |  +1.039  +1.178  +1.346    1152
sparse gs23a   33.8823  34.2041  34.3966  34.4479        - |  +0.950  +1.518  +1.669    1320
sparse e10     37.1185  37.4095  37.4330  37.5342        - |  +0.784  +0.847  +1.120    1180
sparse e23     35.7241  36.0776  36.1455  36.2042        - |  +0.990  +1.180  +1.344    1076
sparse s10a    36.3732  36.4574  36.5052  36.5360        - |  +0.232  +0.363  +0.448    1648
sparse s23a    34.9732  35.0347  35.3244  35.4058        - |  +0.176  +1.004  +1.237    1433
clust  c6_1    39.5734  39.8325  39.8938  39.9106  39.6925 |  +0.655  +0.810  +0.852     879
clust  c6_2    39.6451  39.7018  39.7347  39.7767  39.6147 |  +0.143  +0.226  +0.332     902
clust  c19_1   40.0917  40.1584  40.1705  40.2068  40.1852 |  +0.166  +0.197  +0.287    1248
clust  c19_2   40.1571  40.3188  40.2935  40.3480  40.3120 |  +0.403  +0.340  +0.475    1028
corr13 h13a    25.6078  25.6211  25.6306  25.6322        - |  +0.052  +0.089  +0.095    2477
corr13 h13b    25.3759  25.3858  25.3936  25.3966        - |  +0.039  +0.069  +0.081    1355
plant  a09_2   28.8231  28.8908  28.9219  28.9376        - |  +0.235  +0.343  +0.397    1850
plant  a09_3   29.1347  29.1315  29.2199  29.2248        - |  -0.011  +0.292  +0.309    1197
plant  a22_2   29.5138  29.5352  29.5648  29.5802        - |  +0.072  +0.173  +0.225     930
plant  a22_3   29.6348  29.7085  29.7428  29.7428        - |  +0.249  +0.365  +0.365    1850
small  f07     34.0440  34.0440        -  34.0440        - |  +0.000       -  +0.000    1023
small  f16     35.4992  35.4992        -  35.4992        - |  +0.000       -  +0.000    1232
small  f20     29.7191  29.7191        -  29.7191        - |  +0.000       -  +0.000    1017
small  f24     48.3193  48.3193        -  48.3193        - |  +0.000       -  +0.000    1045

sparse  n=6 mean 8x +0.695  30x +1.015  best +1.194
clust   n=4 mean 8x +0.342  30x +0.393  best +0.487
corr13  n=2 mean 8x +0.045  30x +0.079  best +0.088
plant   n=4 mean 8x +0.136  30x +0.293  best +0.324
small   n=4 mean 8x +0.000  30x -  best +0.000
```
Notes: nols30 = clustered copies on the forced beam path at 30x (1 seed): below hbLS 30x on c6 (-0.4/-0.3 %), equal on c19 -> the
annealer stays the right clustered path also at long time. Small copies (f07 f16 f20 f24): identical answer at 1x and 8x (all seeds),
as the exact checks already showed -> 0 headroom. #13 copies: +0.08 % at 30x; hidden #13 sits at share .995 of its bound -> ~0.
Sparse: still climbing from 8x to 30x on 5/6 copies (gs23a +0.95 -> +1.52, s23a +0.18 -> +1.00). Planted #9/#22 copies (route as
ordinary beam): +0.14 % at 8x, +0.29 % at 30x (still climbing). Peak RSS at 30x: sparse 1.1-1.6 GB, #13 2.5 GB.

## 2. Longer runs (1 seed): sparse 60x, planted 80x, clustered hbLS 100x (% vs the 1x 3-seed mean)
- sparse: gs10a 35.2666 (+1.55 %), gs23a 34.4296 (+1.61 %), e10 37.6593 (+1.46 %), e23 36.2471 (+1.46 %) -> still rising from 30x
  (+1.18/+1.52/+0.85/+1.18). Sparse is NOT converged at 60x (~1.4 GB RSS).
- clustered hbLS 100x: c6_1 39.8884 (+0.80), c6_2 39.7818 (+0.35), c19_1 40.2910 (+0.50), c19_2 40.3770 (+0.55) -> annealer still
  creeping up (c19 30x +0.20/+0.34 -> 100x +0.50/+0.55).
- planted 80x: a09_2 28.9467 (+0.43), a22_2 29.5915 (+0.26) (30x +0.34/+0.17).

## 3. Plausible points per test (est.py; gains.json)
gain % per test = mean over that test's copies of (longest run mean / 1x mean - 1) ["conv"] and of (best found / 1x mean - 1) ["best"].
Dense rows are NOT new runs: conv = speed/b3 8x 2-seed gain where the copy exists (f02 f05 f12 f18 f25 mt03 mt15), else basin
"vs judge-emu"; best = basin best found vs clean 1.85 s. #17 from FINDINGS 955 (gt17a). Points = official median (243 rounds of
harvest/results.txt) x gain. "over bank" = max(0, median x (1+conv) - bank) = what converged search adds on top of best.json.
Hidden share of bound / room = probes PQ (hidden assignment bound, decode step 0.2 pt).

| test | family | official median | bank | conv. gain % | best-found % | pts (conv) | pts (best) | pts over bank (conv) | hidden share of bound | bound room % |
|---|---|---|---|---|---|---|---|---|---|---|
| #23 | sparse | 35.937 | 36.192 | +1.36 | +1.46 | 0.49 | 0.52 | 0.23 | 0.837 | 18.0 |
| #10 | sparse | 36.909 | 37.148 | +1.12 | +1.15 | 0.41 | 0.43 | 0.18 | 0.842 | 17.6 |
| #6 | clustered | 38.328 | 38.426 | +0.57 | +0.60 | 0.22 | 0.23 | 0.12 | 0.890 | 12.2 |
| #19 | clustered | 40.319 | 40.506 | +0.52 | +0.52 | 0.21 | 0.21 | 0.02 | 0.902 | 11.1 |
| #12 | dense | 27.532 | 27.539 | +0.55 | +0.71 | 0.15 | 0.20 | 0.15 | 0.912 | 9.7 |
| #25 | dense | 27.864 | 27.865 | +0.51 | +1.13 | 0.14 | 0.32 | 0.14 | 0.917 | 9.1 |
| #18 | dense | 30.197 | 30.197 | +0.44 | +0.67 | 0.13 | 0.20 | 0.13 | 0.914 | 9.3 |
| #15 | dense | 44.407 | 44.523 | +0.26 | +0.33 | 0.11 | 0.14 | 0.00 | 0.941 | 6.3 |
| #14 | dense | 46.792 | 46.873 | +0.23 | +0.47 | 0.11 | 0.22 | 0.03 | 0.948 | 5.6 |
| #9 | planted | 29.384 | 29.408 | +0.36 | +0.37 | 0.11 | 0.11 | 0.08 | 0.930 | 7.5 |
| #2 | dense | 43.759 | 43.831 | +0.24 | +0.49 | 0.10 | 0.22 | 0.03 | 0.944 | 6.0 |
| #1 | dense | 47.980 | 48.036 | +0.20 | +0.26 | 0.09 | 0.13 | 0.04 | 0.944 | 5.9 |
| #22 | planted | 29.854 | 29.886 | +0.31 | +0.31 | 0.09 | 0.09 | 0.06 | 0.933 | 7.2 |
| #5 | dense | 30.025 | 30.053 | +0.27 | +0.40 | 0.08 | 0.12 | 0.05 | 0.911 | 9.9 |
| #4 | dense | 32.998 | 33.041 | +0.21 | +0.23 | 0.07 | 0.07 | 0.03 | 0.934 | 7.3 |
| #3 | dense | 35.216 | 35.260 | +0.16 | +0.37 | 0.06 | 0.13 | 0.01 | 0.926 | 7.9 |
| #13 | corr#13 | 25.459 | 25.465 | +0.08 | +0.09 | 0.02 | 0.02 | 0.01 | 0.995 | 0.6 |
| #17 | dense | 33.352 | 33.457 | +0.05 | +0.07 | 0.02 | 0.02 | 0.00 | 0.931 | 7.3 |
| #21 | dense | 41.240 | 41.241 | +0.03 | +0.04 | 0.01 | 0.02 | 0.01 | 0.964 | 3.8 |
| #8 | dense | 39.803 | 39.831 | +0.03 | +0.04 | 0.01 | 0.02 | 0.00 | 0.966 | 3.5 |
| #11 | dense | 46.861 | 46.904 | +0.02 | +0.16 | 0.01 | 0.08 | 0.00 | 0.940 | 6.3 |
| #24 | small | 47.797 | 47.797 | +0.00 | +0.00 | 0.00 | 0.00 | 0.00 | 0.945 | 5.9 |
| #20 | small | 29.281 | 29.281 | +0.00 | +0.00 | 0.00 | 0.00 | 0.00 | 0.877 | 14.1 |
| #16 | small | 36.132 | 36.132 | +0.00 | +0.00 | 0.00 | 0.00 | 0.00 | 0.936 | 6.8 |
| #7 | small | 32.115 | 32.115 | +0.00 | +0.00 | 0.00 | 0.00 | 0.00 | 0.902 | 10.9 |
| sum | | 909.54 | 911.01 | | | 2.66 | 3.49 | 1.33 | | |

| family | pts (conv) | pts (best) | over bank (conv) |
|---|---|---|---|
| dense | 1.11 | 1.88 | 0.62 |
| sparse | 0.90 | 0.95 | 0.41 |
| clustered | 0.43 | 0.44 | 0.14 |
| planted | 0.20 | 0.20 | 0.14 |
| corr#13 | 0.02 | 0.02 | 0.01 |
| small | 0.00 | 0.00 | 0.00 |

## 4. Are the copies faithful? Share of the SAME bound (probes/sent_pq_pr/PQ.cpp built locally as gap2/pqb, PR_FAST=1 PR_V=1)
Copy share = 1x champion / PQ bound of the copy; hidden share = official median / decoded hidden PQ bound (step 0.2 pt).
| test | copy | copy bound | copy share @1x | hidden share | note |
|---|---|---|---|---|---|
| #1 | allf f01 | 50.78 | .942 | .944 | dense allf copies (basin clean 1.85 s as 1x) |
| #2 | f02 | 46.27 | .935 | .943 | |
| #4 | f04 | 34.93 | .935 | .932 | |
| #5 | f05 | 33.73 | .917 | .910 | |
| #8 | f08 | 42.23 | .962 | .966 | |
| #11 | f11 | 49.86 | .944 | .941 | |
| #12 | f12 | 34.05 | .921 | .912 | |
| #14 | f14 | 48.54 | .937 | .947 | |
| #18 | f18 | 34.24 | .914 | .915 | |
| #21 | f21 | 42.66 | .963 | .964 | |
| #25 | f25 | 33.89 | .915 | .917 | |
| #10 | gs10a / e10 / s10a | 41.23 / 43.00 / 41.26 | .842 / .863 / .882 | .850 | gs (genref, m=n) = hidden |
| #23 | gs23a / e23 / s23a | 39.88 / 41.81 / 39.95 | .850 / .854 / .875 | .848 | gs = hidden |
| #6 | f6_1 / f6_2 | 43.50 / 43.45 | .910 / .912 | .891 | hidden 2 % lower share |
| #19 | f19_1 / f19_2 | 44.02 / 43.95 | .911 / .914 | .900 | hidden 1.2 % lower |
| #13 | h13a / h13b | 26.18 / 25.91 | .978 / .979 | .994 | hidden closer to its bound |
| #9 | a09_2 / a09_3 | 31.67 / 31.60 | .910 / .922 | .930 | hidden closer to its bound |
| #22 | a22_2 / a22_3 | 32.35 / 32.31 | .912 / .917 | .933 | hidden closer to its bound |
| #7 #16 #20 #24 | allf f07 f16 f20 f24 | | .927 .936 .929 .946 | .902 .936 .877 .945 | at optimum (exact checks) |
=> The "uniform -1.5 % dense share offset" in FINDINGS (PQ vs mirror9 copies) DISAPPEARS with the faithful allf copies: all 11
allf dense copies match the hidden share within -0.010..+0.008 (mean -0.002). The dense copies are faithful; there is no hidden
dense headroom beyond what the copies show. The genref sparse copies gs10a/gs23a match hidden #10/#23 exactly (.842/.850 vs
.850/.848) -> their gains (+1.55 / +1.61 % at 60x, the largest of all copies) are the best estimate for the hidden sparse tests.
Clustered hidden tests sit ~1.5 % lower in share than our copies (some extra room or looser bound); #9/#22/#13 hidden sit HIGHER
than their copies (less room than the copies show).

## 5. Convergence tails (1 seed) and FINAL estimate (supersedes the table in section 3)
- e10 150x 37.5590 (+1.19 %, 3.5 GB RSS) < 60x 37.6593 (+1.46 %): sparse beam plateaus ~+1.2-1.6 % (glassy, non-monotone).
- clustered hbLS 300x: c6_1 39.9462 (+0.94 %), c19_1 40.2925 (+0.50 %, = 100x). Clustered plateaus ~+0.5-0.9 %.
conv % = best k-mean among k >= 30 (the converged level); best % = best single answer. Sparse rows use the genref copies gs10a/gs23a
only (their bound share equals hidden #10/#23, section 4); est_all.md has the 3-copy-mean variant (sparse 0.90 instead of 1.15 pts).

| test | family | official median | bank | conv. gain % | best-found % | pts (conv) | pts (best) | pts over bank (conv) | hidden share of bound | bound room % |
|---|---|---|---|---|---|---|---|---|---|---|
| #23 | sparse(gs) | 35.937 | 36.192 | +1.61 | +1.67 | 0.58 | 0.60 | 0.33 | 0.837 | 18.0 |
| #10 | sparse(gs) | 36.909 | 37.148 | +1.55 | +1.55 | 0.57 | 0.57 | 0.33 | 0.842 | 17.6 |
| #6 | clustered | 38.328 | 38.426 | +0.64 | +0.64 | 0.25 | 0.25 | 0.15 | 0.890 | 12.2 |
| #19 | clustered | 40.319 | 40.506 | +0.52 | +0.52 | 0.21 | 0.21 | 0.02 | 0.902 | 11.1 |
| #12 | dense | 27.532 | 27.539 | +0.55 | +0.71 | 0.15 | 0.20 | 0.15 | 0.912 | 9.7 |
| #25 | dense | 27.864 | 27.865 | +0.51 | +1.13 | 0.14 | 0.32 | 0.14 | 0.917 | 9.1 |
| #18 | dense | 30.197 | 30.197 | +0.44 | +0.67 | 0.13 | 0.20 | 0.13 | 0.914 | 9.3 |
| #15 | dense | 44.407 | 44.523 | +0.26 | +0.33 | 0.11 | 0.14 | 0.00 | 0.941 | 6.3 |
| #14 | dense | 46.792 | 46.873 | +0.23 | +0.47 | 0.11 | 0.22 | 0.03 | 0.948 | 5.6 |
| #9 | planted | 29.384 | 29.408 | +0.36 | +0.37 | 0.11 | 0.11 | 0.08 | 0.930 | 7.5 |
| #2 | dense | 43.759 | 43.831 | +0.24 | +0.49 | 0.10 | 0.22 | 0.03 | 0.944 | 6.0 |
| #1 | dense | 47.980 | 48.036 | +0.20 | +0.26 | 0.09 | 0.13 | 0.04 | 0.944 | 5.9 |
| #22 | planted | 29.854 | 29.886 | +0.31 | +0.31 | 0.09 | 0.09 | 0.06 | 0.933 | 7.2 |
| #5 | dense | 30.025 | 30.053 | +0.27 | +0.40 | 0.08 | 0.12 | 0.05 | 0.911 | 9.9 |
| #4 | dense | 32.998 | 33.041 | +0.21 | +0.23 | 0.07 | 0.07 | 0.03 | 0.934 | 7.3 |
| #3 | dense | 35.216 | 35.260 | +0.16 | +0.37 | 0.06 | 0.13 | 0.01 | 0.926 | 7.9 |
| #13 | corr#13 | 25.459 | 25.465 | +0.08 | +0.09 | 0.02 | 0.02 | 0.01 | 0.995 | 0.6 |
| #17 | dense | 33.352 | 33.457 | +0.05 | +0.07 | 0.02 | 0.02 | 0.00 | 0.931 | 7.3 |
| #21 | dense | 41.240 | 41.241 | +0.03 | +0.04 | 0.01 | 0.02 | 0.01 | 0.964 | 3.8 |
| #8 | dense | 39.803 | 39.831 | +0.03 | +0.04 | 0.01 | 0.02 | 0.00 | 0.966 | 3.5 |
| #11 | dense | 46.861 | 46.904 | +0.02 | +0.16 | 0.01 | 0.08 | 0.00 | 0.940 | 6.3 |
| #24 | small | 47.797 | 47.797 | +0.00 | +0.00 | 0.00 | 0.00 | 0.00 | 0.945 | 5.9 |
| #20 | small | 29.281 | 29.281 | +0.00 | +0.00 | 0.00 | 0.00 | 0.00 | 0.877 | 14.1 |
| #16 | small | 36.132 | 36.132 | +0.00 | +0.00 | 0.00 | 0.00 | 0.00 | 0.936 | 6.8 |
| #7 | small | 32.115 | 32.115 | +0.00 | +0.00 | 0.00 | 0.00 | 0.00 | 0.902 | 10.9 |
| sum | | 909.54 | 911.01 | | | 2.94 | 3.73 | 1.61 | | |

| family | pts (conv) | pts (best) | over bank (conv) |
|---|---|---|---|
| sparse(gs) | 1.15 | 1.17 | 0.66 |
| dense | 1.11 | 1.88 | 0.62 |
| clustered | 0.46 | 0.46 | 0.17 |
| planted | 0.20 | 0.20 | 0.14 |
| corr#13 | 0.02 | 0.02 | 0.01 |
| small | 0.00 | 0.00 | 0.00 |

## Conclusion
Converging every family inside our own search space (beam uncapped 30-150x, hbLS 100-300x) is worth +2.9 points over our one-shot
median (909.5 -> ~912.5); taking the best single answer ever found per copy, +3.7 (-> ~913.3). Measured against the bank (911.0),
only +1.6 (conv) / ~+2.4 (best) is new, because harvest already banked the lucky tail on #6/#10/#15/#19/#23. Leaders' single runs
(914.5) are +5.0 over our one-shot median: our own converged search explains ~60 % of it (75 % with best-found), and the copies are
faithful by bound share on dense (allf, mean offset -0.002) and sparse (gs), so the remaining ~1.3-2 points are NOT hiding in a
family our copies misrepresent; they need answers better than our converged beam/annealer on the same instances.
Where the reachable part sits: sparse #10/#23 = 1.15 pts (largest per test, +1.6 %, only 2 tests); dense = 1.1 (conv) - 1.9 (best),
concentrated on large-n tight-budget #12 #25 #18 (+0.4-0.6) and n 300-450 loose #14 #2 #15 #1 #5 (+0.5); clustered #6/#19 0.46;
planted #9/#22 0.20; #13 0.02 (hidden at .995 of its bound); small tests 0. 911 -> 914 (3 points over the bank) is NOT reachable by
converging our current families (max ~+1.6-2.4 over the bank); 914 requires a solver that reaches our 30-60x converged level in 5 s
AND then beats it by a further ~0.25-0.4 % per test. Aim first at sparse (cheapest per point: +1.6 % on 2 tests, the beam is still
compute-starved there) and large-n dense, but treat a different search algorithm, not more beam speed, as the only route to 914.
