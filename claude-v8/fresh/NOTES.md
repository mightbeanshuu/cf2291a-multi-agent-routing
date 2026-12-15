
# s2 agent (15 Dec, sparse/clustered fresh ideas) — work dir fresh/s2/
- Harness: s2/common.h (instance, eval, Hungarian), s2/sa.h = clean re-implementation of champion hbLS (byte-identical results
  to the extracted original s2/hbls.inc at fixed iterations, SA_ITERS env), s2/sam.cpp driver, s2/runp.sh (4-parallel seeds).
- NOTE: clu6/t17 ignores ROUTE_CLOCK (strings: only ROUTE_SECONDS/NOLS/SEED) -> judge-equivalent baseline = ROUTE_SECONDS=1.85.
- Machine load 100-150 at times today -> compare at fixed iterations (SA) or paired same-time runs.
- Structure (t10 sparse): displacement cost ~0.0017 d^2 S-units per agent (d=50 -> 4.3, d=100 -> 16); champion link value
  S-78R = 73.6/link, regret 4.2 S/agent. Assignment restricted to Smith-rank band +-D: D50 64.0, D75 70.6, D100 74.4, D150 78.7,
  full 85.0 -> champion sits at the band-100 assignment level; the 'bound slack' is mostly links needing rank jumps >100.
  t06 clustered (kr=124): D50 71.5, D75 77.2, D100 80.0, full 89.9; champion 74.9/link, regret 4.8 S/agent.
- Idea 1 (clustered SA moves, fixed 8M iters, 4 copies x 6 seeds): neighbour-list heat-bath insertion PNL .15/.35, guided swap
  PSW .05/.15, final quench QF .1: all within +-.05 (noise, se ~.035/copy). The annealer is insensitive to its move mix.
- Idea 1b (beam 2.3 s -> warm SA 4M iters, T0 15/8/5/3): = cold SA 8M (t06 40.67 vs 40.62, c19a 39.89 vs 39.92) at more time;
  beam orders are SA local optima at T<=5. Not a win.
- Idea 2 (clustered SA cost-weight annealing kap x M0 -> 1 over 70 % of the run, 8M iters): M0 1.5 +0.03 %, 2.5 +0.02 %, 0.7 +0.01 % (noise).
  Equal-CPU knob checks (clock() budget 1.85 s): PG .5/.7, DM 60/200, PM .5 all within noise. DM 30 -> 1.44x iterations, same quality.
- Idea 3 (block or-opt polish: cut at links W<thr 30/50/65, move 1-3 consecutive blocks anywhere, exact objective) on SA outputs:
  0 improving moves (c06a). SA outputs are block-local optima.
- SA headroom: 80M iters (10x) t06 40.80/40.76 (8M 40.62), c06a 39.24/39.27 (8M 38.94) -> +0.4/+0.8 %; long-run gain is mostly
  REGRET (c06a regret/B .0356 -> .0296), links almost unchanged.
- Idea 4 (sparse tail depletion: last decile link value 63 vs 75 mid): re-solve the tail with the champion binary on a
  sub-instance (anchor + pool, Q' = Q+G_prefix, L0' = L0+prefix O) adding NX agents pulled from earlier positions
  (cheapest removal / best links into the tail). t10: control (tail 130, no exchange) 38.060 vs 38.036; NX 30 37.70, NX 60 37.45,
  link-guided NX 10 37.85, NX 20 37.71; t23 NX 10 36.81 vs 36.88. Set exchange into the tail LOSES -> depletion is not a
  fixable set-composition problem (tools: s2/tailx.py, s2/rebuild.py).
- Idea 5 (exact prefix-cut recombination, s2/rc.cpp: blocks between positions where ALL parents have the same prefix SET, DP over
  block x parent with exact junction links): 4 SA runs (4M iters) on t06 / c06a share NO cut (1 block) -> nothing to recombine.
  Pairwise shared links between SA runs only .30-.39 (all four .13-.15): many distinct near-equal optima.
- Idea 6 (multilevel / backbone freezing inside the SA: freeze a random 50-70 % of current links in the middle of the run,
  moves snap to block boundaries; refreeze every 10-20 % or once), 8M iters, 6 seeds x 4 copies: -0.3..-1.1 % (c06a 38.50-38.71
  vs 38.94; t06 40.31-40.47 vs 40.62). DEAD.
- Idea 7 (warm hbLS from champion SPARSE outputs, 8M iters, T0/T1 = 1/.3, 3/1, 8/3): t10 +0.000, t23 +0.000/+0.03 %. The
  champion's sparse order is a local optimum of the whole hbLS neighbourhood (rank band 120 lists, scan +-120).
- Shell gotcha: the Bash tool runs zsh, `env $v` with v="A=1 B=2" does NOT split (use ${=v}); my first multi-var runs
  (warm-start T1, freeze) were redone.
- Champion judge-equivalent (ROUTE_SECONDS=1.85) on the 6 copies: t10 37.643, t23 36.648, e10 36.902, e23 35.711, t06 40.720,
  t19 40.399 (at 4.75 s: 38.036 / 36.883 / 37.356 / 35.937 / 40.746 / 40.452).
VERDICT: no method beats the champion on sparse or clustered at judge-equivalent compute. Sparse: champion = band-100 assignment
level, a local optimum of every neighbourhood tried incl. tail set exchange; clustered: the annealer is flat in every knob/move
mix tested and only iterations help (10x = +0.4..0.8 %, mostly regret).
