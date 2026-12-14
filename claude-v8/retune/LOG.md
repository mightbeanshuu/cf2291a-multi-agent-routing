# retune agent log (12 Dec 2026) — re-tuning v14SC at judge-equivalent compute

## Setup
- src/exp.cpp = mkexp.py(speed/r4/w16.cpp + clu2/rel_d.h gate) = v14SC with env knobs (EV macro) and ROUTE_TS clock scale.
  Defaults reproduce v14SC (build_sc.py w16.cpp is byte-identical to releases/v14SC/submission.cpp).
- **Emulation choice**: ROUTE_SECONDS=1.85 is NOT a faithful judge stand-in for v14SC: the source holds absolute-second
  constants (ordinary beam = min(4.3, limit-t-.35), sparse min(4.2, limit-t-.4), finishing local beam until limit-.12,
  subset DP until limit-.035, corrFam SA until limit-3.2, hbLS until limit-.02). At ROUTE_SECONDS=1.85 the post-beam tail
  is ~.45 s = 24 % of the budget; on the judge it is ~.45 judge-s = ~10 % (same as local 4.75). So the primary mode here is
  **judge mode**: limit 4.75 kept, elapsed() multiplied by ROUTE_TS = per-test judge/local CPU ratio from judgespeed
  (judge_W2000 vs local_times W2000; tiny/capped tests t07/t13/t20/t24 -> median 2.59). Fresh siblings use their family's ratio.
- pair.py: A and B concurrently (2 processes), per (instance, seed); st.py: total delta %, se over instances, wins.
- Families on mirror7 (ROUTE_DBG): ordinary 2-round beam = t01-05,07-09,11,12,14-18,20-22,24,25 (t07/t20/t24 solved exactly);
  sparse iid = t10,t23; clustered hbLS = t06,t19; corrFam (no beam, SA epochs + local beam) = t13.
- Holdout instances: retune/inst (gen.sh: d01/d02/d11/d14/d15 dense m=0, m05/m08/m12/m18/m21/m25 precedence, 2 seeds each),
  claude-v8/win/inst (24 windowed), claude-v8/fam/inst (sparse s10/s23, clustered c06/g06/g19).

## Results
- Coordinator note (mid-run): use clock scaling, not ROUTE_SECONDS=1.85 — already the design here (ROUTE_TS = coordinator's ROUTE_CLOCK).
  Per-test measured ratios are the default (MODE=judge); MODE=u255 gives the uniform 2.55 clock for confirmation runs.

### Round 1: ordinary knobs (mirror7 17 ordinary tests x seeds 1,2, judge mode; B vs A=v14SC defaults)
```
o_tail25       n=34 inst=17  A=625.726 B=625.965  delta +0.038% (se 0.013%)  per-25-tests +0.35 pts  wins 17/34 losses 8
o_tail75       n=34 inst=17  A=625.858 B=625.921  delta +0.010% (se 0.014%)  per-25-tests +0.09 pts  wins 14/34 losses 8
o_r0f35        n=34 inst=17  A=625.779 B=625.729  delta -0.008% (se 0.018%)  per-25-tests -0.07 pts  wins 14/34 losses 13
o_r0f65        n=34 inst=17  A=625.744 B=625.699  delta -0.007% (se 0.018%)  per-25-tests -0.07 pts  wins 10/34 losses 15
o_rnd1         n=34 inst=17  A=625.900 B=625.491  delta -0.065% (se 0.030%)  per-25-tests -0.60 pts  wins 10/34 losses 18
o_rnd3         n=34 inst=17  A=625.616 B=625.467  delta -0.024% (se 0.030%)  per-25-tests -0.22 pts  wins 12/34 losses 16
o_ht35         n=34 inst=17  A=625.746 B=625.489  delta -0.041% (se 0.025%)  per-25-tests -0.38 pts  wins 10/34 losses 18
o_ht70         n=34 inst=17  A=625.913 B=625.684  delta -0.037% (se 0.016%)  per-25-tests -0.34 pts  wins 14/34 losses 14
o_hg45         n=34 inst=17  A=625.810 B=625.961  delta +0.024% (se 0.016%)  per-25-tests +0.22 pts  wins 12/34 losses 9
o_hg80         n=34 inst=17  A=625.944 B=625.884  delta -0.010% (se 0.021%)  per-25-tests -0.09 pts  wins 9/34 losses 13
o_ag4          n=34 inst=17  A=625.868 B=626.006  delta +0.022% (se 0.016%)  per-25-tests +0.20 pts  wins 13/34 losses 8
o_ag16         n=34 inst=17  A=625.683 B=625.728  delta +0.007% (se 0.023%)  per-25-tests +0.07 pts  wins 14/34 losses 14
o_hb48         n=34 inst=17  A=625.900 B=625.723  delta -0.028% (se 0.017%)  per-25-tests -0.26 pts  wins 11/34 losses 17
o_hb1_64       n=34 inst=17  A=625.907 B=625.518  delta -0.062% (se 0.022%)  per-25-tests -0.57 pts  wins 9/34 losses 17
o_asr35        n=34 inst=17  A=625.776 B=625.657  delta -0.019% (se 0.023%)  per-25-tests -0.18 pts  wins 12/34 losses 16
o_asr70        n=34 inst=17  A=625.902 B=625.949  delta +0.007% (se 0.019%)  per-25-tests +0.07 pts  wins 12/34 losses 11
o_hm2          n=34 inst=17  A=625.992 B=625.358  delta -0.101% (se 0.033%)  per-25-tests -0.93 pts  wins 7/34 losses 17
o_hm6          n=34 inst=17  A=625.808 B=625.870  delta +0.010% (se 0.021%)  per-25-tests +0.09 pts  wins 15/34 losses 10
```
tail25 = FBSECORD 4.5 (beam to limit-.35; base min(4.3,..)), tail75 = FBSECORD 4.0. Ordinary family is flat at judge compute: every knob within +-0.1 %; only HM1 2 (-0.10 %) and rounds 1 (-0.065 %) clearly hurt. Weak positives: shorter tail, HG1 .45, AG 4.

### Round 3 (ordinary tail/finish, corrFam)
```
o_to10         n=34 inst=17  A=625.617 B=625.563  delta -0.009% (se 0.013%)  per-25-tests -0.08 pts  wins 13/34 losses 14
o_finb06       n=34 inst=17  A=625.802 B=625.869  delta +0.011% (se 0.015%)  per-25-tests +0.10 pts  wins 16/34 losses 8
o_finb20       n=34 inst=17  A=625.860 B=625.854  delta -0.001% (se 0.013%)  per-25-tests -0.01 pts  wins 14/34 losses 12
o_bw128        n=34 inst=17  A=625.998 B=625.979  delta -0.003% (se 0.014%)  per-25-tests -0.03 pts  wins 10/34 losses 10
o_bw512        n=34 inst=17  A=626.047 B=626.001  delta -0.007% (se 0.013%)  per-25-tests -0.07 pts  wins 10/34 losses 11
k_fin25        n=15 inst=5  A=134.854 B=134.803  delta -0.037% (se 0.015%)  per-25-tests -0.25 pts  wins 6/15 losses 9
k_fin40        n=15 inst=5  A=134.856 B=134.896  delta +0.030% (se 0.018%)  per-25-tests +0.20 pts  wins 11/15 losses 4

```
to10 = beam to limit-.1 (FBSECORD 9, FBTO .1). finb = finishing local-beam stop margin (rest goes to subset DP). bw = finishing beam width. k_* = corrFam t13 + 4 siblings (retune/inst/k13_*, gen_m4 from mirror2/3 t13/t13b), 3 seeds: FINSEC 4.0 (SA phase ends at .95 judge-s instead of 1.55; more local-beam passes) +0.03 % 11/15.

### Round 2 (sparse: t10,t23 + fam/inst s10_1-4,s23_1-4; clustered: t06,t19 + c06_1-3,g19_1-3,g06_1-4; seeds 1,2) + round-3 extras
```
s_tail20       n=20 inst=10  A=371.731 B=371.669  delta -0.017% (se 0.091%)  per-25-tests -0.15 pts  wins 9/20 losses 11
s_tail70       n=20 inst=10  A=371.722 B=371.548  delta -0.047% (se 0.126%)  per-25-tests -0.43 pts  wins 9/20 losses 11
s_spr2         n=20 inst=10  A=371.357 B=371.303  delta -0.014% (se 0.091%)  per-25-tests -0.13 pts  wins 11/20 losses 9
s_ht35         n=20 inst=10  A=370.815 B=370.875  delta +0.016% (se 0.083%)  per-25-tests +0.15 pts  wins 7/20 losses 13
s_ht70         n=20 inst=10  A=371.523 B=369.718  delta -0.486% (se 0.125%)  per-25-tests -4.51 pts  wins 4/20 losses 16
s_hb96         n=20 inst=10  A=371.957 B=369.805  delta -0.578% (se 0.106%)  per-25-tests -5.38 pts  wins 2/20 losses 18
s_hb160        n=20 inst=10  A=371.675 B=371.035  delta -0.172% (se 0.072%)  per-25-tests -1.60 pts  wins 7/20 losses 13
s_ag4          n=20 inst=10  A=371.993 B=371.015  delta -0.263% (se 0.116%)  per-25-tests -2.45 pts  wins 6/20 losses 14
s_ag16         n=20 inst=10  A=371.664 B=371.564  delta -0.027% (se 0.110%)  per-25-tests -0.25 pts  wins 10/20 losses 10
s_asr35        n=20 inst=10  A=371.311 B=371.458  delta +0.040% (se 0.122%)  per-25-tests +0.37 pts  wins 10/20 losses 10
s_asr70        n=20 inst=10  A=371.769 B=371.290  delta -0.129% (se 0.114%)  per-25-tests -1.20 pts  wins 10/20 losses 10
c_t0_10        n=24 inst=12  A=475.315 B=474.901  delta -0.087% (se 0.060%)  per-25-tests -0.86 pts  wins 9/24 losses 15
c_t0_22        n=24 inst=12  A=475.506 B=474.571  delta -0.197% (se 0.059%)  per-25-tests -1.95 pts  wins 6/24 losses 18
c_t1_4         n=24 inst=12  A=474.779 B=474.493  delta -0.060% (se 0.071%)  per-25-tests -0.60 pts  wins 11/24 losses 13
c_t1_9         n=24 inst=12  A=475.228 B=474.035  delta -0.251% (se 0.081%)  per-25-tests -2.48 pts  wins 7/24 losses 17
c_pg20         n=24 inst=12  A=475.354 B=475.326  delta -0.006% (se 0.064%)  per-25-tests -0.06 pts  wins 13/24 losses 11
c_pg40         n=24 inst=12  A=475.022 B=475.305  delta +0.060% (se 0.066%)  per-25-tests +0.59 pts  wins 13/24 losses 11
c_pm20         n=24 inst=12  A=474.734 B=475.459  delta +0.153% (se 0.053%)  per-25-tests +1.51 pts  wins 15/24 losses 9
c_pm40         n=24 inst=12  A=475.402 B=474.671  delta -0.154% (se 0.055%)  per-25-tests -1.52 pts  wins 7/24 losses 17
c_lm3          n=24 inst=12  A=475.047 B=475.176  delta +0.027% (se 0.071%)  per-25-tests +0.27 pts  wins 13/24 losses 11
c_lm6          n=24 inst=12  A=474.918 B=475.448  delta +0.112% (se 0.055%)  per-25-tests +1.10 pts  wins 18/24 losses 6
o_to20         n=34 inst=17  A=625.867 B=625.909  delta +0.007% (se 0.014%)  per-25-tests +0.06 pts  wins 12/34 losses 9
k_fc90         n=15 inst=5  A=134.845 B=134.886  delta +0.031% (se 0.016%)  per-25-tests +0.21 pts  wins 9/15 losses 6
k_fc97         n=15 inst=5  A=134.855 B=134.324  delta -0.394% (se 0.027%)  per-25-tests -2.65 pts  wins 0/15 losses 15
o_tail25b      n=34 inst=17  A=625.948 B=626.017  delta +0.011% (se 0.010%)  per-25-tests +0.10 pts  wins 10/34 losses 9
o_combo        n=51 inst=17  A=625.884 B=625.855  delta -0.005% (se 0.007%)  per-25-tests -0.04 pts  wins 17/51 losses 18
```
Sparse: defaults are the optimum (HB 128, HT .5, AG 8, 1 round, tail); sensitivity large (HB 96 -0.58 %). Clustered hbLS: weak-link macro share CPM .2 (+0.15 %) and max segment LM 6 (+0.11 %) favoured at judge compute; T0/T1 optimal. Ordinary: tail25 does not replicate on seeds 3,4 (+0.011 %), combo (tail+HG .45+AG 4) -0.005 % over 3 seeds -> ordinary converged, keep defaults. corrFam FINCAP .9 / FINSEC 4.0: +0.03 % on 1 official-test family -> too small to release.

### Round 4 (clustered follow-up, same 12 tuning instances, seeds 1,2)
```
c_pm10         n=24 inst=12  A=475.336 B=475.281  delta -0.012% (se 0.062%)  per-25-tests -0.11 pts  wins 9/24 losses 15
c_pm15         n=24 inst=12  A=475.297 B=474.974  delta -0.068% (se 0.048%)  per-25-tests -0.67 pts  wins 11/24 losses 13
c_lm8          n=24 inst=12  A=475.151 B=475.082  delta -0.014% (se 0.066%)  per-25-tests -0.14 pts  wins 8/24 losses 16
c_pm20lm6      n=24 inst=12  A=475.400 B=475.266  delta -0.028% (se 0.053%)  per-25-tests -0.28 pts  wins 11/24 losses 13
c_pm15lm6      n=24 inst=12  A=474.844 B=475.004  delta +0.034% (se 0.055%)  per-25-tests +0.33 pts  wins 15/24 losses 9
c_pm20lm6pg4   n=24 inst=12  A=475.320 B=475.234  delta -0.018% (se 0.062%)  per-25-tests -0.18 pts  wins 12/24 losses 12
c_dm80         n=24 inst=12  A=475.045 B=474.667  delta -0.079% (se 0.052%)  per-25-tests -0.79 pts  wins 9/24 losses 15
c_dm160        n=24 inst=12  A=475.284 B=475.522  delta +0.050% (se 0.043%)  per-25-tests +0.49 pts  wins 14/24 losses 10
```
Round-2 clustered 'winners' do not replicate: CPM .15 -0.07, .10 -0.01, CPM .2+LM 6 -0.03 %. Batch-to-batch noise on this set is ~0.05-0.1 % (se .05); with ~40 configs tested, one 3-sigma hit is expected by chance. Confirmation with seeds 3-6 queued (q5).

### Round 5: confirmations and holdout
```
c_pm20c        n=48 inst=12  A=475.273 B=475.100  delta -0.036% (se 0.050%)  per-25-tests -0.36 pts  wins 20/48 losses 28
c_lm6c         n=48 inst=12  A=475.164 B=475.036  delta -0.027% (se 0.050%)  per-25-tests -0.27 pts  wins 23/48 losses 25
c_dm160c       n=48 inst=12  A=474.854 B=474.712  delta -0.030% (se 0.031%)  per-25-tests -0.30 pts  wins 20/48 losses 28
h_tail25       n=92 inst=46  A=1666.262 B=1666.226  delta -0.002% (se 0.011%)  per-25-tests -0.02 pts  wins 30/92 losses 36
c_pm20,c_pm20c n=72 inst=12  A=475.093 B=475.219  delta +0.027% (se 0.039%)  per-25-tests +0.26 pts  wins 35/72 losses 37
c_lm6,c_lm6c   n=72 inst=12  A=475.082 B=475.173  delta +0.019% (se 0.040%)  per-25-tests +0.19 pts  wins 41/72 losses 31
c_dm160,c_dm160c n=72 inst=12  A=474.997 B=474.982  delta -0.003% (se 0.028%)  per-25-tests -0.03 pts  wins 34/72 losses 38
o_tail25,o_tail25b n=68 inst=17  A=625.837 B=625.991  delta +0.025% (se 0.010%)  per-25-tests +0.23 pts  wins 27/68 losses 17
emu_s185       n=50 inst=25  A=918.834 B=918.515  delta -0.035% (se 0.030%)  per-25-tests -0.32 pts  wins 16/50 losses 21
```
- Clustered candidates fail on fresh seeds 3-6 (all -0.03 %); pooled 6 seeds +0.02..0.03 % (se .04) = noise.
- Ordinary tail25 (FBSECORD 4.5): +0.025 % on mirror7 over 4 seeds (se .010) but -0.002 % (se .011, 30/36 wins/losses) on the
  46-instance ordinary holdout (retune/inst d*/m* + win/inst) -> tuning-set artefact. Not released.
- Emulation check: v14SC with ROUTE_SECONDS=1.85 vs clock-scaled limit 4.75 on mirror7 (2 seeds): -0.035 % total (se .03);
  t06 -.16, t10 -.19, t23 +.08, rest within +-.04. So the 1.85 s stand-in was fine for totals; clock scaling is still the faithful mode.

## Conclusion
v14SC's parameters are already at the optimum for judge-equivalent compute: 55 knob settings over every phase
(ordinary 2-round beam: tail/rounds/round split/lookahead weight/auction weight+period/band/assignment steering/width
factors/finishing beam+DP; sparse: tail/rounds/HT/HB/auction period/ASR; clustered hbLS: T0/T1/guided share/macro share/
segment length/insertion range; corrFam: SA/beam split) -> nothing beats the defaults outside noise and nothing passes
holdout. Sharp optima confirmed at the defaults: ordinary HM 4 (2: -0.10 %), 2 rounds (1: -0.065 %); sparse HB 128 (96: -0.58 %,
160: -0.17 %), HT .5 (.7: -0.49 %), AG 8 (4: -0.26 %); clustered T0 15 (22: -0.20 %), T1 6 (9: -0.25 %).
No release built: every candidate's expected official gain is 0 +- 0.1.
