# LSRA log (Layer-Shared Residual Assignment, sandwich bound)
Sun Dec 13 15:49:34 IST 2026

## Build v1 (lsra.cpp, exactly as specified: shared AP per layer, sparse K=20, sandwich DS + M with direct-arc broken matching, LS_PEN 20)
- First run sp11/t10 tail 150 W 200 (TB_COST=2 TB_CW=.5 TB_LAM=.9): +0.353 % (scorer 36.4073 -> 36.5360), cpu 2.9 s (tailbeam W200 t10: +0.57 % at ~1.1 s).
  30 estimates per kept state (bound-order early stop barely prunes), avg |U| 95, avg |U\R| 19.9, avg broken k 8.1, k>12 0.6 %, PENALTY USED IN 99.9 % of estimates.
  Shared AP: 229 augmentations over the whole run, 0 failures (warm start is essentially free).
## Step 1 correctness (LS_CHECK, ~2000 random scored states each, exact AP* by dense Hungarian from scratch on the state's rows/cols)
- sp11/t10: N 1998 | lower violations 0 | upper violations among non-penalty states 0 (but only 0.1 % of states are penalty-free) | upper violated (pen states) 381/1998
  mean AP*-DS 98.8 S-units, mean DS+M-AP* 25.6, mean M 124.4, mean broken k 8.2; sparse-arc AP* - dense(all feasible arcs) AP* = 2.36 (K=20 loses little)
  global Pearson est~AP* 0.9999 (meaningless: depth dominates). WITHIN-DEPTH Pearson est~AP* 0.880, DS~AP* 0.792; Spearman est 0.872, DS 0.781
- nw9/s10: N 2215 | lower viol 0 | non-pen upper viol 0 | pen frac 0.996 | AP*-DS 106.1, DS+M-AP* 27.4, M 133.5, k 9.4
  within-depth Pearson est~AP* 0.832, DS~AP* 0.735; Spearman est 0.819, DS 0.722
- Theorem holds where it applies (0 violations), but the direct-arc completion almost never exists on top-20 lists, so M is a penalty heuristic in practice.
- RESULT spec           tail 150 W 200 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 | mean gain +0.066 % (raw beam -0.065 %) | mean cpu 5.26 s | est/state 32.0 | t10 +0.00 t23 +0.00 t30 +0.00 t31 +0.00 t41 +0.22 t42 +0.03 t43 +0.00 t44 +0.00 s10 +0.36
- RESULT ord1e3         tail 150 W 200 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_ORD=1 LS_EMAX=3 | mean gain +0.060 % (raw beam -0.104 %) | mean cpu 0.48 s | est/state 3.1 | t10 +0.25 t23 +0.00 t30 +0.00 t31 +0.00 t41 +0.03 t42 +0.00 t43 +0.03 t44 +0.00 s10 +0.24
- RESULT ord1e3m1       tail 150 W 200 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_ORD=1 LS_EMAX=3 LS_MODE=1 | mean gain +0.071 % (raw beam -0.069 %) | mean cpu 0.98 s | est/state 2.8 | t10 +0.00 t23 +0.00 t30 +0.00 t31 +0.00 t41 +0.36 t42 +0.00 t43 +0.00 t44 +0.00 s10 +0.28
- RESULT spec_t0        tail 150 W 200 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_TIGHT=0 | mean gain +0.039 % (raw beam -0.331 %) | mean cpu 3.60 s | est/state 37.6 | t10 +0.00 t23 +0.00 t30 +0.00 t31 +0.00 t41 +0.00 t42 +0.00 t43 +0.00 t44 +0.00 s10 +0.35
## v2: LS_TIGHT (one-pass dual tightening of broken rows/cols: valid, DS+M unchanged, LB gap 100 -> 50), LS_MODE=1 (M from residual shortest-path distances, not a bound), LS_ORD=1 (order children by parent est like tailbeam's bound), LS_EMAX cap (estimates per layer <= EMAX*W)
- Check with tightening (sp11/t10, nw9/s10, W200): lower viol 0, non-pen upper viol 0; AP*-DS 50.7 / DS+M-AP* 51.9 (s10); within-depth Pearson est 0.884, DS 0.884 (s10)
- Noise analysis (chk2.py): within-depth sd of AP* among scored states 40-51 S-units; sd(est-AP*) 20-25; sd(DS_tight-AP*) 18-20 -> estimate noise is ~0.4-0.5 of the signal. Greedy (k>12) adds a +18..+31 bias.
- Mode 1 (path distances): DS+M-AP* = -38 (overlapping paths underestimate), quality worse on t10.
- RESULT a0             tail 150 W 200 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_ALPHA=0 | mean gain +0.067 % (raw beam -0.059 %) | mean cpu 0.70 s | est/state 4.1 | t10 +0.29 t23 +0.04 t30 +0.00 t31 +0.00 t41 +0.00 t42 +0.00 t43 +0.00 t44 +0.00 s10 +0.27
- RESULT a0o1e3         tail 150 W 200 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_ALPHA=0 LS_ORD=1 LS_EMAX=3 | mean gain +0.069 % (raw beam -0.138 %) | mean cpu 0.46 s | est/state 2.7 | t10 +0.09 t23 +0.00 t30 +0.00 t31 +0.00 t41 +0.14 t42 +0.00 t43 +0.00 t44 +0.00 s10 +0.39
- RESULT hk20o1e3       tail 150 W 200 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_HK=20 LS_ORD=1 LS_EMAX=3 | mean gain +0.074 % (raw beam -0.076 %) | mean cpu 0.49 s | est/state 3.1 | t10 +0.15 t23 +0.07 t30 +0.00 t31 +0.00 t41 +0.16 t42 +0.00 t43 +0.03 t44 +0.00 s10 +0.26
- RESULT un1o1e3        tail 150 W 200 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_UN=1 LS_ORD=1 LS_EMAX=3 | mean gain +0.074 % (raw beam -0.088 %) | mean cpu 0.45 s | est/state 3.1 | t10 +0.32 t23 +0.00 t30 +0.00 t31 +0.00 t41 +0.11 t42 +0.00 t43 +0.03 t44 +0.00 s10 +0.21
- RESULT diag_ex1       tail 150 W 50 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_EXACT=1 LS_ORD=1 LS_EMAX=3 | mean gain +0.077 % (raw beam -0.161 %) | mean cpu 5.66 s | est/state 3.5 | t10 +0.00 t41 +0.00 s10 +0.23
- RESULT diag_ex2       tail 150 W 50 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_EXACT=2 LS_ORD=1 LS_EMAX=3 | mean gain +0.077 % (raw beam -0.161 %) | mean cpu 6.06 s | est/state 3.5 | t10 +0.00 t41 +0.00 s10 +0.23
- RESULT diag_est       tail 150 W 50 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_ORD=1 LS_EMAX=3 | mean gain +0.030 % (raw beam -0.134 %) | mean cpu 0.10 s | est/state 3.0 | t10 +0.00 t41 +0.00 s10 +0.09
- RESULT diag_tb        tail 150 W 50 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 | mean gain +0.169 % (raw beam +0.101 %) | mean cpu 0.23 s | est/state 0.0 | t10 +0.00 t41 +0.12 s10 +0.39
- RESULT diag_tb        tail 150 W 200 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 | mean gain +0.239 % (raw beam +0.239 %) | mean cpu 0.85 s | est/state 0.0 | t10 +0.22 t41 +0.11 s10 +0.39
## Re-measured baselines on lsra/ord (copies of why's tb/ orders as found now; tailbeam W200 t10 gives +0.22 here vs +0.57 in why/tb_results, so the files there were apparently replaced after section 10: all comparisons below use these same orders, same load)
- RESULT base_tb        tail 150 W 200 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 | mean gain +0.121 % (raw beam +0.052 %) | mean cpu 0.94 s | est/state 0.0 | t10 +0.22 t23 +0.20 t30 +0.00 t31 +0.00 t41 +0.11 t42 +0.18 t43 +0.00 t44 +0.00 s10 +0.39
- RESULT base_tb        tail 150 W 1000 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 | mean gain +0.307 % (raw beam +0.307 %) | mean cpu 4.27 s | est/state 0.0 | t10 +0.46 t23 +0.38 t30 +0.07 t31 +0.23 t41 +0.36 t42 +0.24 t43 +0.03 t44 +0.58 s10 +0.41
- RESULT base_ctl           tail 150 CLK 8 CONTROL champion re-solve | mean gain +0.307 % (raw +0.307 %) | mean cpu 0.58 s | t10 +0.21 t23 +0.40 t30 +0.04 t31 +0.22 t41 +0.59 t42 +0.14 t43 +0.15 t44 +0.67 s10 +0.35
- RESULT base_ctl           tail 150 CLK 2.55 CONTROL champion re-solve | mean gain +0.392 % (raw +0.392 %) | mean cpu 1.85 s | t10 +0.43 t23 +0.40 t30 +0.39 t31 +0.22 t41 +0.56 t42 +0.22 t43 +0.15 t44 +0.67 s10 +0.50
## Step 2 grid (tail 150, 9 sparse orders, TB_COST=2 TB_CW=.5 TB_LAM=.9; cheap config = LS_ORD=1 LS_EMAX=3 LS_HK=20, tightening on)
- RESULT grid           tail 150 W 1000 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_ORD=1 LS_EMAX=3 LS_HK=20 | mean gain +0.198 % (raw beam +0.174 %) | mean cpu 35.73 s | est/state 36.6 | t10 +0.59 t23 +0.10 t30 +0.00 t31 +0.00 t41 +0.66 t42 +0.00 t43 +0.00 t44 +0.02 s10 +0.40
- RESULT repro          tail 150 W 1000 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_ORD=1 LS_EMAX=3 LS_HK=20 | mean gain +0.318 % (raw beam +0.318 %) | mean cpu 3.30 s | est/state 2.6 | t10 +0.31 t23 +0.16 t41 +0.48
- RESULT repro2         tail 150 W 200 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_ORD=1 LS_EMAX=3 LS_HK=20 | mean gain +0.328 % (raw beam +0.328 %) | mean cpu 0.33 s | est/state 2.7 | t10 +0.33
- !! CORRECTION: every lsset.py RESULT line above (spec, ord1e3, ord1e3m1, spec_t0, a0, a0o1e3, hk20o1e3, un1o1e3, diag_*, base_tb, grid) was run with
  the env string passed as ONE argument (zsh does not word-split $B), so only TB_COST=2 took effect: TB_CW=1.0 and TB_LAM=1.0 (defaults), and in
  'grid' also LS_ORD/LS_EMAX/LS_HK were lost (= spec ordering, no cap: hence 36 est/state, 35.7 s). The labels print the intended env. Treat those
  lines as CW=1 LAM=1 runs (internally comparable only). base_ctl lines are unaffected. 'repro'/'repro2' lines are correct (explicit args).
  All lines below use ${=B} (correct splitting).
- RESULT base_tb_ok     tail 150 W 200 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 | mean gain +0.232 % (raw beam +0.224 %) | mean cpu 0.76 s | est/state 0.0 | t10 +0.57 t23 +0.21 t30 +0.08 t31 +0.00 t41 +0.27 t42 +0.28 t43 +0.00 t44 +0.09 s10 +0.58
- RESULT spec_ok        tail 150 W 200 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 | mean gain +0.091 % (raw beam -0.004 %) | mean cpu 4.95 s | est/state 29.4 | t10 +0.20 t23 +0.02 t30 +0.00 t31 +0.11 t41 +0.14 t42 +0.00 t43 +0.00 t44 +0.00 s10 +0.34
- RESULT cheap_ok       tail 150 W 200 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_ORD=1 LS_EMAX=3 LS_HK=20 | mean gain +0.096 % (raw beam -0.043 %) | mean cpu 0.44 s | est/state 3.0 | t10 +0.33 t23 +0.00 t30 +0.02 t31 +0.00 t41 +0.19 t42 +0.00 t43 +0.00 t44 +0.00 s10 +0.34
- NOTE: base_tb_ok reproduces why/tb_results exactly (+0.232 %), so lsra/ord = the original champion seed-1 orders; the 're-measured baselines' heading above was wrong (it was the quoting bug). Control (time-clocked k1clk) re-measured today: CLK 8 +0.307 % 0.58 s, CLK 2.55 +0.392 % 1.85 s (why/ had +0.250 / +0.341 solo).
- RESULT cheap_ok       tail 150 W 1000 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_ORD=1 LS_EMAX=3 LS_HK=20 | mean gain +0.195 % (raw beam +0.165 %) | mean cpu 3.11 s | est/state 2.7 | t10 +0.31 t23 +0.16 t30 +0.07 t31 +0.00 t41 +0.48 t42 +0.13 t43 +0.00 t44 +0.03 s10 +0.58
- RESULT cheap_ok       tail 150 W 4000 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_ORD=1 LS_EMAX=3 LS_HK=20 | mean gain +0.310 % (raw beam +0.300 %) | mean cpu 16.07 s | est/state 2.5 | t10 +0.48 t23 +0.20 t30 +0.22 t31 +0.07 t41 +0.45 t42 +0.30 t43 +0.00 t44 +0.55 s10 +0.52
- RESULT cheap_ok       tail 150 W 12000 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_ORD=1 LS_EMAX=3 LS_HK=20 | mean gain +0.383 % (raw beam +0.383 %) | mean cpu 56.56 s | est/state 2.4 | t10 +0.50 t23 +0.26 t30 +0.22 t31 +0.25 t41 +0.62 t42 +0.32 t43 +0.08 t44 +0.63 s10 +0.58
- KILL CHECK (step 2): <=0.6 s: LSRA +0.096 % (W200, 0.44 s) vs control +0.25 % (why/, solo) / +0.307 % (today) -> FAIL; ~1.8 s: LSRA between W200 (+0.096) and W1000 (+0.195 % @3.1 s) vs control +0.34 / +0.392 -> FAIL. Dead as a tail solver. Even vs tailbeam at equal W it is worse (W200 .096 vs .232, W1000 .195 vs .321, W4000 .310 vs .438), and LSRA W12000 (+0.383 %, 56.6 s) < tailbeam W4000 (+0.438 %, 19.5 s).
## Step 3 deep tail (D0 = n/3, tail 300 for n=450; WD up to 8 words), W 300 (~3-4 s), vs control at the same tail
- RESULT deep           tail f0.6667 W 300 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_ORD=1 LS_EMAX=3 LS_HK=20 | mean gain +0.130 % (raw beam -0.137 %) | mean cpu 2.00 s | est/state 3.5 | t10 +0.38 t23 +0.00 t30 +0.09 t31 +0.00 t41 +0.00 t42 +0.00 t43 +0.00 t44 +0.00 s10 +0.70
- RESULT deep_ctl           tail 300 CLK 1.5 CONTROL champion re-solve | mean gain +0.824 % (raw +0.824 %) | mean cpu 3.14 s | t10 +1.18 t23 +0.83 t30 +0.69 t31 +1.16 t41 +1.05 t42 +0.26 t43 +0.17 t44 +1.36 s10 +0.71
- RESULT deep           tail f0.6667 W 600 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_ORD=1 LS_EMAX=3 LS_HK=20 | mean gain +0.274 % (raw beam +0.226 %) | mean cpu 3.83 s | est/state 3.0 | t10 +0.00 t23 +0.13 t30 +0.00 t31 +0.00 t41 +0.19 t42 +0.52 t43 +0.00 t44 +0.80 s10 +0.82
## Step 3b edge copies lp16 s10a/s23a/t01a (precedence edges), champion orders splice/ord/<name>.1
- RESULT lp16           tail 150 W 1000 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_ORD=1 LS_EMAX=3 LS_HK=20 | mean gain +0.049 % (raw beam -0.002 %) | mean cpu 2.48 s | est/state 2.6 | s10a +0.00 s23a +0.15 t01a +0.00
- RESULT lp16deep       tail f0.6667 W 600 TB_COST=2 TB_CW=0.5 TB_LAM=0.9 LS_ORD=1 LS_EMAX=3 LS_HK=20 | mean gain +0.104 % (raw beam -0.084 %) | mean cpu 2.79 s | est/state 2.8 | s10a +0.00 s23a +0.31 t01a +0.00
- RESULT lp16_ctl           tail 150 CLK 2.55 CONTROL champion re-solve | mean gain +0.326 % (raw +0.326 %) | mean cpu 1.84 s | s10a +0.38 s23a +0.42 t01a +0.18
- RESULT lp16deep_ctl       tail 300 CLK 1.5 CONTROL champion re-solve | mean gain +0.587 % (raw +0.587 %) | mean cpu 3.14 s | s10a +0.38 s23a +0.79
- RESULT lp16deep_ctl       tail 183 CLK 1.5 CONTROL champion re-solve | mean gain +0.275 % (raw +0.275 %) | mean cpu 3.14 s | t01a +0.28
## VERDICT
- Sandwich theorem verified (0 lower / 0 non-penalty upper violations on ~4000 states), but with top-20 lists the direct broken-row/col completion almost never exists (penalty in 99 % of states), and the estimate noise sd is 20-25 S-units against a within-layer AP* sd of 40-50 (within-depth r est~AP* 0.83-0.88).
- Exactly as specified (score all, valid-bound pruning) it is SLOWER than tailbeam: 29 estimates per kept state, 4.95 s at W200 (+0.091 %). Cheap variant (order by parent estimate, cap 3W estimates per layer): ~2.5-3.5 est/state, but each estimate (~20-30 removed agents, ~10 broken, Hungarian, tightening) costs about as much as one tailbeam augmenting path.
- Tail 150: W200 +0.096 % 0.44 s | W1000 +0.195 % 3.1 s | W4000 +0.310 % 16.1 s | W12000 +0.383 % 56.6 s. Tailbeam: +0.232/0.76 s, +0.321/5.1 s, +0.438/19.5 s. Control: +0.307/0.58 s, +0.392/1.85 s.
- Deep tail (n/3): W300 +0.130 % 2.0 s, W600 +0.274 % 3.8 s vs control +0.824 % 3.1 s. Edge copies lp16: tail 150 W1000 +0.049 % (2.5 s) vs control +0.326 % (1.8 s); deep W600 +0.104 % (2.8 s) vs control +0.587/+0.275 % (3.1 s).
- DEAD. The deep-tail control result (+0.82 % at 3 s on sparse) is the useful by-product: the champion re-solving from n/3 gains much more than from tail 150 (+0.39 %).
