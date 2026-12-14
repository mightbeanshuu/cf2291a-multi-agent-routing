# prec — precedence-family search (13 Dec 2026)
Scope: tests 5 8 12 18 21 25 (mirror7) + holdouts retune/inst/m*.in; champion frag/bin/k1clk @ ROUTE_CLOCK 2.55, seeds 1,2.
Tools: run.py TAG BIN [seeds] (2 procs, res_TAG.txt, orders out/TAG), cmp.py A B (paired %), best.py TAGS (best-known per instance),
rev.py (reversed instance: transpose S/R, reverse DAG, mirror windows, O'=pin, pin'=O, constant folded into pout'), a1.py/a2.py (order analysis).

## Structure (a1.py/a2.py on champion orders)
- t05 n390 m1560 depth 42; t18 n445 m1780; t12 n390 m3900 depth 80. 94-95 % of edges agree with Smith.
- Ready agents per step (preds placed, window open): t05 12.3, t18 14.3, t12 7.1. Ready agents beyond the 128-unplaced Smith window: 0.2 / 0.5 / 0.0 per step.
  Chosen agent's index among unplaced (Smith): mean 6-9, max 38-58. => the candidate window already contains essentially the whole frontier. Idea 1 (frontier beam) has nothing to add.
- Smith cost/B .9615 (t05), .948 (t18), .985 (t12); champion .969/.957/.987. Budget not binding (wall=false), regret ~.008 B ~ 0.8 % of score max.
- Links: S mean 40, 10 % of pairs >= 90; champion avg link S 85.5 (t05), 84.9 (t18), 80.6 (t12), 91.3 (t08). Myopic best ready successor 94 / 94 / 90 / 93.5.

## Exp 1: reversed-direction champion (rev.py, same binary, output reversed) — REV
- paired vs K1: -0.006 % (se .017, 13/36). Same level.
- t12, m12_1, m12_2, m25_1 give the IDENTICAL score forward and backward (and across seeds) -> two independent searches meet at the same order value: likely optimal.
## Exp 2: 2.55x compute (CLK 1.0) forward F1x / reversed R1x: +0.047 % / +0.044 %.
- Best-known per instance over K1+REV+F1x+R1x (6 runs) vs champion mean: +0.071 % family mean (max m18_1 +0.34, m05_1 +0.26; 6 instances +0.000).
  => the kill bar (+0.15 %) is above the best value ANY of our runs has found on this family.

## Exp 3: EXACT DP (dp.cpp) over (downset,last) on the tangent objective (linearized at the champion's G; log concave => tangent optimum
   bounds the true optimum, so "DP tangent == champion tangent" PROVES the champion order globally optimal; budget only restricts further).
- Downsets per layer (ds.py): t12 peak 45k (m=10n) vs t05 > 458k already at layer 14 (m=4n).
- t12: EXACT, peak 345k states, 7 s local: DP optimum == champion order (diff 0). PROVEN OPTIMAL.
- t25 diff 1.6e-5 (+0.0016 % score), m12_1 0 (optimal), m12_2 6.6e-6, m25_1 1.6e-6, m25_2 1.26e-4 (+0.013 %).
  => the m=10n half of the family (t12 t25 m12_* m25_*, 6/18 kill-test instances) has <= 0.013 % room. Proven.
- The q-route / AP "room" (~7-8 % on precedence) is a relaxation artefact: those bounds ignore the dynamic ready-set constraint (qroute LOG: "repair ignores precedence").

## Exp 4: more compute, both directions (CLK 0.2 = ~25x judge compute, seed 1, 12 mid-density instances m=2n/4n)
- F5x +0.091 % (se .031), R5x +0.071 % vs K1. Best-known over all 8 runs/instance (K1,REV,F1x,R1x,F5x,R5x): family mean +0.080 %
  (t05 +.115, t18 +.099, m18_1 +.336, m05_1 +.261, m05_2 +.195, m18_2 +.166, m21_1 +.135; rest <= .05).
## Exp 5: CORRIDOR DP (cdp.cpp) = exact DP over all orders whose prefix set at every depth differs from the incumbent's by <= D agents
   (contains every single-agent relocation, every block move of size <= D, and any combination of them; DAG + windows exact), iterated.
- D=1: champion optimal on t05 (0 gain). D=2 (peak 86k states, ~10 s): 12 mid-density champion orders -> +0.008 % (se .005);
  max m18_1 +0.049 %, t18 +0.028 %, t05 +0.019 %; 8/12 exactly 0. Champion orders are corridor-2 optimal. Precedence-aware LS (idea 3) DEAD.
- D=3 with cap 400k (not exact; 1 GB RAM, 100 s) pruned the incumbent -> uninformative; exact D=3 is out of reach.
## Exp 6: forward/reverse portfolio value: max(F,R) at FULL time each vs F = +0.028 % -> at half time each it is negative. DEAD.
## Budget: C/B of champion orders .81 (m=2n), .955-.969 (m=4n), .987-.992 (m=10n); exact-DP unconstrained optima are all feasible
   -> B never binds; cost/feasibility interaction (idea 2) has nothing to fix. Exact DP confirms the beam's cost model is right (it finds the optimum).

## VERDICT: NO candidate reaches the kill bar; no releases/v14P1 built.
- m=10n half (t12 t25 m12_* m25_*): champion PROVEN optimal or within 0.013 % (exact DP + tangent bound).
- m=2n/4n half: champion orders are corridor-2 optimal (+0.008 %), and the best value found by ANY run (8 runs/instance incl. ~25x judge
  compute, both search directions) is only +0.080 % family mean (+0.12 % on the 12 mid-density instances). The +0.15 % bar would require
  beating 25x-compute runs of the champion at 1x compute.
- The "7-8 % room on precedence" from q-route/AP bounds is a relaxation artefact (they drop the ready-set/precedence dynamics);
  on t12 that bound would claim ~6 S/link while the true gap is exactly 0.
- Re-directing effort: the precedence family is closed. Remaining room per the bounds is sparse (~5 %) / windowed.
Files kept: LOG.md run.py cmp.py best.py rev.py inst.py a1.py a2.py ds.py dp.cpp cdp.cpp cdprun.sh res_*.txt (outputs + reversed instances deleted).
