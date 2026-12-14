# calibration log (raw notes; summarised in REPORT.md)
H0 old mirror t01..t25 (random labels, U S/R): delta corr 0.432, level |log ratio| 9.7%, EDF feasible on 2/25 (official 17/25).
H1 labels = planted cost order c (Smith+noise, B=cost(c)*1.03): EDF levels match probe1 within ~10% on all feasible tests.
H2 per-test eps (0 for EDF-infeasible), hw .2/.1/.03 by window group, S mix: delta corr -0.559, levels ~8% low (ratio .92).
  #10/#23 path random: v8f3 -6%/-2.5% (wrong sign). tight tests show S top tail too thin.
S-dist on tight tests (#4,#17): unif ratio .99-.998; mix .94-.96; bimod .96. #12/#25 (m/n=10) too high 1.07-1.13 in all.
path_order=c on SP: #23 v8f3 +13.7%, #10 -0.3%. snoise: -0.5/-2.8%.
bimodR (compatible pairs p=.15 S~U[80,100] R~U[0,.6]; else S~U[0,70] R~U[0,.95]) tight #4/#17 ratio .98-.99; matches f75/f25/Rhi/Rlo.
local edges espan .02 for m/n=10 (#12,#25): ratio .92/.88 (global edges 1.10). v8f3==v6 there (fully constrained).
18% tests window half-width: hw .2 -> ratio .92-.95; hw .5 -> .98-.99; hw 1.0 -> 1.00-1.02 (U family). => windows WIDE in 18% tests.
  P6/SP with path rand still low (.85-.91) and v8f3 negative on #10/#23 for every hw.
H3 (rewrite): independent RNG streams; eps auto-calibrated so EDF score == probe1 (EDF=0 -> EDF C/B 1.01); eps capped to the decoded
  slack bucket (+0.024); bimodR S; hw .7 (18%) .1 (46%) .03 (71%). Full suite: delta corr -0.618 (dominated by #10/#23 wrong sign),
  level |log ratio| 6.8%; 71% tests (#3,#7,#9,#16,#22) 0.85-0.90 low; #12/#25 1.08-1.11 high.
path=c ruled out for #19: EDF would be 27.4 vs probe1 14.33.
SP (#10/#23) path-order search, 2 inst x 2 seeds, v8f3-v6 delta% (#10,#23) [official +4.6,+3.5]:
  rand -6/-2.5..-7; snoise -.5/-2.8; func (random successor) -2.4/-2.1 (fS50 .53 too low); rho1.1 -2.3/-.5; rho1.25 -4/-2.9;
  path=c eps~0 (hw .1/.2/.35): -8/+3.8, -7.4/+1.5, -6.6/+3.3 (v8f3 finds exact full path on #23 only; full path at C/B=1 caps ~31.6)
  path=c eps .05 lab=c -3.6/+4.3; lab=rand +1.3/-1.8; eps .08 lab=c +1.5/+4.7; eps .08 lab=rand +3.6/+4.4 (levels .997/1.012)  <== adopted
  lab=rand also explains probe1 EDF=0 on #10/#23 (random index order costs ~1.78 C_smith > B) while eps .08 would make EDF feasible with lab=c.
  #19 cannot be path=c (EDF would be 27 vs 14.33) and needs lab=c (EDF feasible) => P6 uses path=rho (Smith+noise, cost 1.25 C_smith).
H4: hw='auto' = widest window grid value (.7..02) for which the probe1 EDF outcome is reproducible; eps auto (feasible: smallest eps hitting
  target; infeasible: largest eps still over budget); SP path=c lab=rand eps=.08; P6 rho 1.25; N band75 (.96 U[25,75)+.04 U[0,25)).
  Full suite 1 seed: delta corr 0.826; totals v6 878.77 (off 881.08), v8f3 886.43 (off 886.73); level |log ratio| 4.13%.
  Level misses: #3 1.075, #7 1.125, #12 1.108, #25 1.083 (too loose); #8 .897, #18 .93, #5 .95, #6 .947 (too tight).
Edge locality for m/n>0 tests: global pairs -> #12/#25 1.08-1.11 too loose; espan .05 -> .82-.87; espan .4 -> .96-1.09; espan .2 -> #5 1.037 #12 1.015 #18 1.005 #25 .994  <== adopted (.2)
#3 window width: hw .7 1.075, .25 1.086, .1 1.004 (adopted), .05 .939.  #7 hw .12 -> 1.003 (auto .7: 1.125).  #8 hw .08 -> .975 (auto .02: .897).
#6 prho 1.15 -> 1.013 (1.25: .947).
FINAL-1 (benchmarks/mirror2, 2 instances/test, solver seed 1): v8f3-v6 delta corr 0.880; v8f25 0.688; c13 0.378; level corr .989, |log ratio| 1.92%.
  totals local/official: v6 873.4/881.1, c13 877.9/882.4, v8f25 879.7/884.3, v8f3 878.9/886.7. #21 .897 -> hw .08 for #21.
Official replicate ceiling: corr(v8f3-v6, v8f25-v6c)=.795, corr(v8f3-v6c, v8f25-v6)=.511, sd(v6c-v6)=.66%/test.
FINAL (after #21 hw .08), 2 instances x solver seeds 1,2:  delta corr v8f3 0.870 | v8f25 0.671 | c13 0.328 ; level corr .995, |log ratio| 1.70%, max 3.2%
  totals local/official: v6 874.05/881.08, c13 878.43/882.41, v8f25 881.10/884.34, v8f3 880.40/886.73
  seed 2 alone: v8f3 .736, v8f25 .556, c13 .155.  #10/#23 local deltas: c13 +1.7/+2.3, v8f25 +3.9/+5.2, v8f3 +3.6/+4.4.
  NOTE: REPORT.md write was blocked by the agent harness (subagents may not write report .md files); report returned as text.
