# learn/ — learned state evaluation for the c5 beam (12 Dec, learn agent)
Goal: better beam state evaluation from data (features -> label residual), measure Spearman, then in-beam.
Tools: mkdump.py -> dump.cpp (c5 + FIXW harness; last beam round dumps K states per depth from the deduped candidate pool
(top 12 + log-spaced ranks up to 2W), completes each with a forced-prefix fastBeam at widths LN_WC, same round knobs).
run.sh LIST (2 procs) -> out/TAG.txt ; feat.py (numpy features + apfeat.cpp AP bound) -> npz/ ; quick.py per-group ; fit.py ridge on train, holdout = mirror7.
Data: train = retune/inst d*,m* + win/inst w*_1,2 + fam/inst s*_1..4 (42), holdout = mirror7 20 beam tests. W=2000, K=24, depths n/8,n/4,n/2, labels C500,C1500.

## Data step (19:00-19:35): 61 instances, 1,6k labelled states (old-format files d01/d14/s10_1,3/d15/m05/m18/m21/w03/w17: K=32, 4 depths, C1000/C3000)
- label reliability Spearman(C500,C1500) per group: dense .61, prec .79, win .62, sparse .35 (caps the attainable rho)
- rho(pm, label) mean: train .337, holdout(mirror7, 57 groups) .355
- ridge on all 45 features: holdout .355 -> .467 (win .35 -> .51, prec .44 -> .59, dense .32 -> .33, sparse .24 -> .31)
- forward selection (6-fold CV by instance on train): FIRST feature everywhere = WINDOW URGENCY
  uinv = sum over unplaced x of 1/(rt[x]-d+1) (rt = tightened right window bound, d = #placed). CV .340 -> .456 alone; +val_st,frontier,debtO -> .471.
  per family first pick: dense urg, prec frontier then urg, win urg (.33 -> .46), sparse val_st.
- uinv natural coefficient (group-demeaned OLS, pm coef 1): train -0.00248, holdout -0.00271; same at all 3 depths; truncation to rt-d<32 loses nothing.
- link-quality features (AP bound of the remaining set (apfeat.cpp), 2nd-best links, contention, orphans): small (<= +.01 rho each).
- decomposition of pm (free coefs, train/hold): val .65/.79, cost 1.24/1.43, H .80/.93 -> cost under-weighted relative to links.

## In-beam (FIXW 2000, per-call FS deltas vs c5; u1.cpp = mku.py: value -= UC*sum_{0<=rt-d<32} 1/(rt-d+1), incremental: per-layer weights uw[t], per-parent sum over the band list, +uw[t] per candidate)
- UC=0 -> hashes identical to c5 (t17).
- mirror7 19 tests: UC .003 -0.052 +-.039 (prec -0.13, 0/16 wins!); UC .0015 +0.054 +-.043 (win +0.22 +-.11, prec -0.05, dense -0.01)
- beam LAM x1.3: -0.027 (win +0.08, sparse -0.76); x1.6: -0.009 (win +0.12, dense -0.11) -> not a general knob.
- WINDOWED set (win/inst 24 + mirror7 t03 t04 t09 t16 t17 t22), UC .0015: +0.187 % +- 0.036 per call, 62/87 wins.

## Judge budget (limit 4.75, ROUTE_CLOCK 2.55; k1clk vs u2clk = build_sc(mku2.py clk), gate m==0 && >=30 % windowed agents; 2 seeds; jb.py)
- judge-equivalent widths on windowed: ~3000-4800 (FBW), larger than the FIXW 2000 test width.
- FIXW 2000 best-of-calls (final beam) gain: UC .0008 +0.144 +-.034, .0015 +0.121 (per-call +0.2 incl. the W300 calibration call).
- winset (30 inst x 2 seeds): UC .00025 +0.029 +-.014 | .0005 +0.093 +-.019 | .001 +0.054 +-.020 | .002 +0.014 +-.021
  split: recipe B (wf .50, spread windows, slack 1.02-1.06: w04 w17 t04 t17) +0.15..+0.21 (se .03-.045); recipe A (wf .75: w03 w09 w16 w22 t03 t09 t16 t22) -0.05..+0.04.
- FRESH holdout (learn/inst, 18 new windowed instances, gen.sh seeds 60000+, 2 seeds), UC .0007: see below
- winset, LM (beam cost weight, only when gated) with UC .0007: LM 1.3 +0.111 +-.021 (39/55; A +.048, B +.238) | LM 1.6 +0.087 | LM 1.3 alone (UC 1e-9) -0.012 -> LM only helps together with the urgency term.
- FRESH HOLDOUT (18 new windowed instances x 4 seeds = 72 pairs):
  UC .0007        +0.091 % se .019 (45/62; A +.053, B +.168)
  UC .0007 LM 1.3 +0.123 % se .0175 (55/72; A +.079, B +.211)   <- release bar met (> +0.1, se < half)
- other mirror7 tests at judge budget (u2clk default): t07 t20 t24 t12 identical scores; t01 t05 t13 t10 t06 t19 timing noise only
  (gate off: FIXW hashes identical to c5 on t05). Gate fires on mirror7 t03 t04 t07 t09 t16 t17 t20 t22 (windowed frac >= .47; dense max .23).

## RELEASE releases/v14Lw/submission.cpp = build_sc(learn/u2.cpp)  (u2.cpp = mku2.py: c5 + gated urgency UC .0007 + LM 1.3)
- 64778 B, 0 pragmas, fakewin 0 errors, unique first line, valid 24/24 benchmarks/*.in (max 4.79 s wall locally).
- extension tests (u2clk env, judge budget, 2 seeds): precedence (mirror7 6 + retune m* 12, gate opened LN_UG=1): +0.000 +-.013 (12/24) -> keep m==0.
  dense (mirror7 5 + retune d* 10, gate opened to >=10 % windowed, LN_UW=1): +0.024 +-.017 (19/30) -> not significant, keep gate .3.
- Remaining learnable signal after uinv (CV forward selection): windowed none; dense +.035 rho from weak link features (minRank, orphans, debtO); prec frontier/urg30/bOut3m +.045.
Files kept: out/ (raw labelled dumps), npz/ (features), inst/ (18 fresh windowed holdout instances), bin/u2clk (test build with ROUTE_CLOCK + LN_UC/LN_LM/LN_UG/LN_UW), bin/v14Lw.
