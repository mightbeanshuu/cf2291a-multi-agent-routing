# Blind solver log (claude-v8/blind)

All scores: mirror7 tests, ROUTE_CLOCK=2.55 unless stated "fixed-work" (B_WFIX beam width, deterministic).
Champion reference = claude-v8/frag/bin/k1clk seed 1 (numbers only). Champion mirror total 918.443.

## b1 (first cut)
- Smith-rank regret beam: cost = minC(Smith) + sum of inverted-pair regrets; regret is counted
  exactly when it becomes inevitable (crossing inversions placed/unplaced), so beam score = G - rho*E - kappa*reg is an exact
  lower-bound-based evaluation. Candidates: first K unplaced in Smith order. SA with or-opt/swap.
- Result: ~1.5-4% below champion on 6 probe tests. SA adds almost nothing.

## b2
- Relabel agents by Smith rank (bitsets in rank space), candidates = Smith front K0 + top-C1 NN (by w=S-rho*R) of last,
  deadline-tightness check, open-addressing dedupe on (set,last), time-adaptive width (cap 20000).
- Assignment-problem (Hungarian) potentials as reduced costs in beam: small gain (+0.3%).
- kappa multiplier 2 (over-weight cost in beam) = +0.7% (beam under-estimates future regret / horizon effect). 3 is worse.
- Width scaling (fixed-work, 6 probes): W300 214.2, W1000 215.1, W3000 216.2, W10000 216.7 (champ 219.9): log-linear, small.
- SA from narrow beam with 1e8 iters freezes far below beam (9.851 vs 9.881 on t01): landscape rugged for or-opt.
- Window re-opt (beam over fixed 16-32 element window): beam output is already window-optimal (5/3000 improve).
- Reverse-direction beam (O<->p swap, S/R transposed): similar total, per-test +-1%.
- Full 25 (KM2): 905.902 vs champ 918.443 (-1.4%). Worst: t23 -6.0%, t10 -3.9% (sparse), t06 -3.2%, t19 -2.1% (clustered).
- NOTE: earlier sweeps written as `for cfg in "a b"; do set -- $cfg` ran under zsh (no word splitting) -> 2nd/3rd params were
  empty. Invalid: K0/C1/pot sweep, SA temperature sweeps (T1=0 => hill climbing), L1/L2/D sweep (gL2=0 => div by zero = the
  "Bus error" crashes). Redone below with bash.

## Diagnosis: endgame stranding (the key finding)
- w (=S-rho*R) by position decile of beam output: t23 [72.7 72.3 74.4 72.2 73.4 69.9 72.6 74.2 65.7 45.0]; the last
  10-20% of the path collapses. Same on a pure-ATSP version of t23 (O=p=const): beam 35880 vs AP bound 38331 (6.4% gap),
  SA 37667 - beam is a poor ATSP solver purely because of the tail: nodes whose good predecessors/successors were consumed
  are left for the end.
- Local displacement is cheap: moving one element 10 Smith ranks costs only 0.2-0.8 w-units (t01/t10/t23), so the problem is
  "ATSP inside a wide band", not "near-Smith order".

## Fix: availability lookahead penalty (B_PK, B_PEN)
- For every node x keep its top-K (K=6) in-edges and out-edges by REDUCED cost rc = u_y + v_x - w'(y,x) (AP duals).
- Beam state carries Pin = sum over unplaced x of the rc of x's best still-AVAILABLE predecessor (unplaced or = last) and
  Pout = same for successors (unplaced targets). Updated incrementally: placing a after l only changes nodes whose lists
  contain l (in side) or a (out side): O(K^2) per child. Selection key = score - pen*(Pin+Pout)/2.
- Pure ATSP t23: 35880 -> 38135 (0.5% from AP bound, better than SA). Tail decile 47 -> 82.
- With cost-aware duals (pot mode 3: w' = w - alpha*kappa*regret-estimate(i,j), regret estimate = pair regret for backward
  edges, sum over skipped ranks of min(cost before i, cost after j) for forward edges) the gain is much larger:
  fixed-work W=3000 8 probes: baseline 290.77; pot1+pen1 291.83; pot3 a1 pen1 294.10; pot3 a0.5 pen1 294.51; pot3 a1 pen2 295.20
  (champion 296.89).

## Final config (solver-blind.cpp == b2.cpp defaults)
pot mode 3 (alpha 1), availability penalty K=6 pen=2, kappa x2, K0=16 Smith-front + C1=12 NN candidates, beam 88% of
post-narrow time (adaptive width, cap 20000), then window re-opt (beam over 16-32 element windows) 50% of rest, SA rest.
Adaptive time split: a 24-window WLNS probe on the narrow-beam solution; if >=50% of windows improve (only t13 low-synergy
and t12 trigger), beam gets 45% and window re-opt 90% of the rest (t13: -0.96% -> -0.35%).

mirror7 ROUTE_CLOCK=2.55: seed1 912.698, seed2 913.119 (champion 918.443, -0.6%).
Family mean vs champion (2 seeds): dense -0.53%, windowed -0.73%, precedence -0.41%, clustered -0.92%, sparse -1.35%,
low-synergy -0.35%, small 0.00%. Extras (seed 1): fam/inst -1.59%, retune/inst -0.89%. Beats champion on no family.
Progress: b1 ~-2.5% -> b2 kappa x2 905.9 -> + availability penalty + cost-aware duals 913.
