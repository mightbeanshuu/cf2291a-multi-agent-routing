# Assignment-guided construction (asgn agent, 12 Dec) — saved by main session
Result: dual-guided beam = v14s4 within noise; thread slicing = different basin but -2..-4 %. Nothing passes +0.3 %.
- v14s4 vs itself (same seed, concurrent run): 50-51 % adjacent-pair overlap on unsaturated cases, 100 % on saturated/small (t02 t05 t07 t08 t09 t12 t20 t24 t25). Overlap <60 % is NOT a new-basin signal.
- Full sets 4.75 s, 2 seeds, vs concurrent v14s4: sums stored 2729.573, base 2730.155, R.25 2731.923, R.5 2733.008.
  mirror7 R.5 +0.090/+0.052 %; sparse5 +0.351/-0.014 %; clu1 +0.234/+0.134 % (noise base-vs-stored up to 0.52 % per family).
- Kill set: arc bonus 20/50 -> -0.8/-1.7/-0.9 %; thread slicing + SA -> -1.7..-2.0 mirror, -2.6..-4.1 sparse, ±0.3 clu; a2 config -2.1 / -2.7..-3.6 / ~0.
- Lagrangian kappa scan t15: construction alone 21-33.6 vs beam 44.2 (assignment threads are interleaved sawtooth chains; restoring Smith cost cuts ~half the links).
- Why: reduced value in a prefix beam = potential (old FB_DUAL) + link reweighting, both measured neutral before.
- Builds (not submitted): releases/v14a1 (64213 B, dual-guided beam mix .5 cap 100 kappa 1 rounds 0,1; local ~+0.1 % noise);
  releases/v14a2 (65509 B, thread-slicing start k30 b32 Sidney blocks EDF repair, no beam; expect clear loss).
- Code: v14a.cpp (env hooks ROUTE_ASK/ASBAND/ASM/ASB/ASR/ASCAP/AST/ASTM/ASTB/ASDIAG), h.py, build.py, compact.py; res/full1, kill1-3.

## Variants v14a3-6 (12 Dec ~06:20), local mirror7 t10 4 seeds 4.75 s (res/t10x4.txt)
v14s4 37.704 | v14a1 37.821 (+0.31 %) | v14a3 mix 1.0 37.762 (+0.15) | v14a4 cap 200 38.011 (+0.81, beats v14s4 on all 4 seeds) | v14a5 all calls 37.866 (+0.43) | v14a6 kappa 2 37.836 (+0.35). Sizes 64221-64225 B, all checks pass.
