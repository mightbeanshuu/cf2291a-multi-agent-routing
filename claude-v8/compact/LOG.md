# compact agent log (12 Dec 2026) — shrink beam memory traffic so it fits judge caches
Base = base.cpp = speed/r4/w16.cpp (beam of releases/v14SC; build_sc(base.cpp) == v14SC byte-identical after line 1).
Tools: harness.py (= speed/harness.py + "FS score" per beam call), mk.sh SRC W -> bin/SRC_W (FIXW, -O2 -ffp-contract=off),
cmp.py BASEBIN NEWBIN [-d set] [-r reps] [tests] (concurrent pairs; FBT ratio, per-call score deltas pooled, RSS, hash identity),
mkprobe.py SRC NAME desc (judge probe like probeW2000s), chk.sh FILE (size / pragmas / fakewin).
Patch chain: p1..p5 (base -> c1 -> ... -> c5).

## Footprint facts (n=450)
- St 168 B. Lookahead slot per state: qi n B + q1 n B + lo 4n B + 2 doubles = 6n+16 = 2716 B; pool 2W slots; 42 % of children memcpy (n-minRank)*6 B.
- Candidate record 24 B (FBPr 16 + pm double 8), ~100 candidates per state per layer = 2.4 KB written + 0.8 KB re-read per state-layer.
- Kernel span: 50 % of parents scan >=256 ranks past minRank on sparse (D2=200); 40 % of kept children at 128-255 past minRank
  -> a window-limited slot saves little; compact the representation instead.

## Steps
- p1 (c1): candidate = double value + uint32 (parent<<9|t); regret recomputed exactly (integer) for kept children. 24 -> 12 B. Identical hashes. ~+1 % local.
- p2 (c2): slot = one float per rank G = hV[x][qi] + lo + auc; qi/q1 dropped (first-unplaced index recomputed by scanning the 12-entry rows vs pl).
  6n+16 -> 4n+16 B; no memcpy at all for the layer before an auction recompute. Identical hashes at W=3000 (4/4), differs at W=8000 (float order).
- p3 (c3): G as int16 with scale q = bound/30000 (bound per auction = max_x max|hV row| + |auc| + sum over in-neighbours y of y's out-value range),
  all terms pre-quantised -> integer-exact incremental maintenance (checked against a fresh float recompute every parent: 0 mismatches). 2n+16 B.
- NOTE single beam calls are chaotic: changing the quantisation step (1e-8 .. 1e-6) moves single t10 beams by +-1 %. Quality = mean over many calls.
- p4 (c4): candidate value float relative to a per-layer offset (cur[0] base) -> 8 B per candidate.
- p5 (c5): size: env tuning knobs stripped (defaults unchanged, ROUTE_SECONDS/SEED kept), unused FBX fields. Hashes == c4.
- c5 vs base, W=8000 (t10 t03 t14 t18): x1.075 local beam time, RSS 131->76, 109->69, 96->60, 107->64 MB.
- c5 vs base, mirror7 W=2000 (68 beam calls): mean d +0.010 % +- 0.013 (SE); local beam time x0.988 (everything fits in M-series caches; scans cost ALU).
- probe: releases/probeC1/submission.cpp (c5, FIXW 2000, 64522 B). release: releases/v14K1/submission.cpp (build_sc(c5), 64119 B, winerr 0, minify OK).
- JUDGE probeC1 (401861872): 1.136x median / 1.161x by sum vs probeW2000s (w16), 1.50x vs v14a1 (judge_C1.txt). Local W=2000 was 0.99x -> gain is all memory.
  judge/local CPU ratio per test: C1 1.71 median vs w16 2.11 (pure ALU probe 1.41) -> remaining memory headroom ~1.2x.
- v14K1 = build_sc(c5): 64119 B, winerr 0, minify OK, valid 24/24. OFFICIAL 908.626 (401862149), new best (+0.77 over v14Lb 907.859).
  Full run 4.75 s peak RSS v14SC -> v14K1: t10 183 -> 112 MB, t03 153 -> 87, t15 157 -> 92.
- DEAD p6 per-parent top-K cap (K=24) via nth_element on ~100 keys per parent: x0.64 local (branch mispredicts > kernel cost). Kept-child stats:
  parents with >16 selected candidates 0.5 % (pre-dedup), >32 0.1 %.
- Tree stats (W=3000): live beam tree 3.3-4.0 edges per leaf below the trunk (trunk 50-145 layers) -> tree-diff needs ~3.5 apply+undo per leaf-layer.
- p7 (c7): kernel stores each candidate branchlessly, advances only if value >= threshold estimated from the first 1/16 parents of the layer
  (3x keep fraction; off when fraction > .5); exact fallback regenerates the layer. Written 10-20 % of candidates (t18 67 %, t12 100 %), regen 0-3 % layers.
  (First version with cross-layer threshold: regen 10 % of layers, 25-98 % written -> replaced.)
  Quality vs c5 mirror7 W=2000: -0.030 +- 0.033 %; vs base W=4000: -0.017 +- 0.024 %. Local 0.975x vs c5.
  JUDGE probeC2 (401863319): C1/C2 = 1.00 median, 0.991 by sum -> candidate writes are not the judge bottleneck. DEAD; v14K2 not kept.
- Verdict: memory axis done (C1 captured it). Remaining lever = instructions per candidate / lookahead update.
