# roll/ — rollout autopsy of the prefix beam (12 Dec)
Base: base.cpp = releases/v14a1 (v14Lb differs only on the clustered gate; clustered skipped).
dev.cpp = mkdev.py(base.cpp): env ROUTE_ROLL=1 dumps, in every MAIN beam round, at depths n/4,n/2,3n/4 the
states at beam ranks 0..19 + 40 log-spaced ranks up to We (K=60), with pm (beam score = steered val - lam*cost/B + H term),
then completes each prefix with a forced-prefix fastBeam (same evaluator, same round knobs: steering, auction, lam, Gest)
at widths 400/2000/8000, prints true objective log(Q+G)-C/B-.002E. Also traces the round's winning final state back
to its rank at each depth ("win@d"). Completion time is subtracted from the time budget (rlSkip), so the run still ends normally.
Run: run1.sh tXX -> out/tXX.err ; analysis: python3 ana.py out

## Step 1 interim (t01,t14)
```
obj units: 0.001 = 0.1 % score. rho = Spearman(beam score pm, completion value); rel = Spearman(comp W400 or W2000, comp W8000)
inst rd depth  We   win@d | rho400 rho2k rho8k | rel400 rel2k | best8k@rank  gap8k(best-r0)  r0-8k  beam  final | top20best-r0  cmax-final | mean8k-beam pick400-beam pick2k-beam
t01  0   68  8548    16 |  0.25  0.45  0.44 |  0.53  0.61 |   123  +0.0029  9.8911 9.8923 9.8929 | +0.0028 +0.0011 | -0.0009 +0.0006 +0.0016
t01  0  137  7554    36 |  0.19  0.24  0.28 |  0.52  0.76 |    36  +0.0017  9.8915 9.8923 9.8929 | +0.0016 +0.0003 | -0.0012 +0.0008 +0.0001
t01  0  206  9357    61 |  0.06  0.02  0.04 |  0.94  0.96 |    18  +0.0020  9.8899 9.8923 9.8929 | +0.0020 -0.0011 | -0.0026 -0.0005 -0.0005
t01  1   68  3561    91 |  0.26  0.40  0.34 |  0.57  0.75 |    10  +0.0024  9.8919 9.8929 9.8929 | +0.0024 +0.0015 | -0.0006 +0.0008 +0.0006
t01  1  137  3079     0 |  0.52  0.38  0.41 |  0.70  0.76 |    23  +0.0007  9.8930 9.8929 9.8929 | +0.0004 +0.0007 | -0.0012 +0.0007 +0.0002
t01  1  206  3980    41 |  0.16  0.14  0.17 |  0.95  0.98 |   166  +0.0010  9.8926 9.8929 9.8929 | +0.0001 +0.0007 | -0.0018 +0.0002 +0.0002
t14  0   78  6796     9 |  0.32  0.25  0.47 |  0.45  0.42 |     8  +0.0005  9.9983 9.9980 9.9984 | +0.0005 +0.0004 | -0.0011 -0.0014 -0.0006
t14  0  157  6580    12 |  0.41  0.57  0.61 |  0.48  0.72 |    19  +0.0003  9.9985 9.9980 9.9984 | +0.0003 +0.0004 | -0.0008 +0.0003 +0.0007
t14  0  236  7794  6414 |  0.21  0.14  0.16 |  0.94  0.97 |  1121  +0.0025  9.9943 9.9980 9.9984 | +0.0017 -0.0016 | -0.0050 -0.0012 -0.0018
t14  1   78  3692     0 |  0.32  0.46  0.44 |  0.41  0.69 |     0  +0.0000  10.0003 9.9984 9.9984 | +0.0000 +0.0019 | -0.0015 -0.0017 +0.0019
t14  1  157  3243   441 | -0.14 -0.09 -0.09 |  0.56  0.76 |    13  +0.0017  9.9975 9.9984 9.9984 | +0.0017 +0.0008 | -0.0010 -0.0003 +0.0003
t14  1  236  4360   964 |  0.27  0.28  0.27 |  0.95  0.97 |    10  +0.0018  9.9968 9.9984 9.9984 | +0.0018 +0.0002 | -0.0022 +0.0002 +0.0002
Spearman with W8000 completion: pm | steered committed (val-lam*c/B) | H=pm-committed | true committed a*S-.002R-c/B | cost only | true logobj (log(Q+Gpre)...) 
t01 rd0 d 68  pm +0.44  com +0.42  H +0.09  true +0.46  cost +0.39   sd: c8 0.0010 pm 0.0006 com 0.0006 H 0.0003 true 0.0005
t01 rd0 d137  pm +0.28  com -0.01  H +0.30  true +0.08  cost +0.29   sd: c8 0.0009 pm 0.0004 com 0.0005 H 0.0004 true 0.0004
t01 rd0 d206  pm +0.04  com +0.23  H -0.17  true +0.29  cost +0.30   sd: c8 0.0010 pm 0.0004 com 0.0006 H 0.0006 true 0.0005
t01 rd1 d 68  pm +0.34  com +0.22  H +0.08  true +0.15  cost +0.16   sd: c8 0.0009 pm 0.0005 com 0.0006 H 0.0006 true 0.0005
t01 rd1 d137  pm +0.41  com +0.47  H -0.28  true +0.48  cost +0.01   sd: c8 0.0011 pm 0.0004 com 0.0006 H 0.0006 true 0.0007
t01 rd1 d206  pm +0.17  com +0.31  H -0.21  true +0.24  cost +0.43   sd: c8 0.0011 pm 0.0004 com 0.0007 H 0.0006 true 0.0006
t14 rd0 d 78  pm +0.47  com +0.16  H +0.18  true +0.26  cost +0.36   sd: c8 0.0008 pm 0.0005 com 0.0006 H 0.0006 true 0.0006
t14 rd0 d157  pm +0.61  com +0.43  H +0.01  true +0.43  cost +0.10   sd: c8 0.0007 pm 0.0004 com 0.0005 H 0.0003 true 0.0003
t14 rd0 d236  pm +0.16  com +0.06  H +0.13  true +0.02  cost -0.05   sd: c8 0.0015 pm 0.0004 com 0.0006 H 0.0005 true 0.0005
t14 rd1 d 78  pm +0.44  com +0.56  H -0.32  true +0.58  cost -0.11   sd: c8 0.0011 pm 0.0004 com 0.0007 H 0.0006 true 0.0006
t14 rd1 d157  pm -0.09  com +0.14  H -0.21  true +0.14  cost -0.37   sd: c8 0.0008 pm 0.0003 com 0.0005 H 0.0004 true 0.0004
t14 rd1 d236  pm +0.27  com +0.14  H +0.05  true +0.20  cost +0.24   sd: c8 0.0013 pm 0.0004 com 0.0006 H 0.0005 true 0.0005
```
- 3n/4: completions deterministic (rel400 .94-.97) but pm rho .04-.27; winner ancestor ranks 61, 6414/7794 (t14 rd0!) -> late-depth ranking ~ uninformative, width carries it.
- picking among 60 sampled states by W400/W2000 rollout then W8000 completion: -0.18..+0.19 % vs the round's own beam (mostly ~0); best-of-60 oracle +0.05..0.25 % over rank-0 but rarely beats the beam/final.

## Step 1 full table: python3 ana3.py out t01 t14 t03 t17 t18 t10 t23  (t23 partial: disk-full truncated stderr at n/2 rank 16)
Verdict: ranking weak (rho .0-.66, median ~.3; ~0 at n/2 windowed/sparse and 3n/4 dense, where completions ARE deterministic, rel .9+),
but CHEAP to live with: best sampled W8000 completion beats the champion final by <=+0.1 % in most cells, negative on precedence/windowed;
only sparse n/4 (+0.4..0.5, rel .3-.6 = width chaos) higher. Cheap rollouts do not predict: rel(W1) -.07..+.42, rel(W16) .17-.45.
H vs committed split is selection-confounded (pm ~ const among kept => corr(H) ~ -corr(com)); signs flip by cell -> no HT-schedule fix.

## Step 2: late rollout rerank (LRR) in dev.cpp, env ROUTE_LRM/LRW/LRB/LRD; binary ./lrr; ab.sh same-time pairs, abs.py
- v1 M64 W32 beta1 d.5n: -0.260 % (se .080, 2/23 wins)  [bonus propagates to descendants -> beam collapses on one lineage]
- v1b same, beta 0 (rollout cost only, rollout solutions offered): -0.127 % (se .057, 3/23); sparse t10 -1.14, t23 -0.61
- v1c beta .08: -0.27 % on first 4 (run killed by disk full, ENOSPC)
DEAD. No release.
