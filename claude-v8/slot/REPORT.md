# slot: per-state lookahead array (n shorts copied per child) — 13 Dec 2026, session b9223c85 — NOT a bottleneck
Separate copy: slot/p_base.cpp = probe.py(m7/m7_unshort.cpp, W=2500) (same body as judge probe spd_m7).
- Copy volume at W=2500 (p_cnt): t10 461,746 copies / 150M shorts (300 MB); t01 271k / 49M; t15 428k / 115M. About 40 % of survivors copy; the rest inherit the parent's array ("own").
- Cost-doubling test (p_dbl: every copy done twice, orders byte-identical): t10 1.64/1.67 -> 1.68/1.68 s user (+1.5-2.5 %), t01 0.60/0.58 -> 0.61/0.61, t15 1.13/1.15 -> 1.16/1.16. So the copy costs ~2 % of beam time locally.
- Profile (macOS sample, t10, 1 s): fbGen 279 samples (~33 %), fbFull 129 (~15 %), fastBeam body 154, fbUpd 103 (~12 %), memmove 6 (<1 %).
- fbFull = full O(n) lookahead rebuild of EVERY state every fbAG=8 layers when auction prices refresh (sparse/clustered: fbAuction 1.0). It is the largest single item that is redundant in principle.
=> Lightening the slot can save at most ~2 % (maybe ~5 % on the judge). Not worth a release.
   Score per compute (official half-time probe -1.1): +15 % speed ~ +0.2 points total at best.

## Width curve and portfolio (mirror9, fixed-width one-round probes pw*/pg*)
- Width, one round: W150 923.68 (16 MB), W600 926.81 (19 MB), W2500 928.69 (38 MB) vs full champion 928.25. Saturated: 16x width = +0.54 %.
- Portfolio with linearisation-point diversity (GMUL), port.txt:
  - W2500 single: 928.81 (20.9 s CPU)
  - best of 2 x W1250: 928.46 (-0.04 %, 33 s)
  - best of 4 x W600: 928.08 (-0.08 %, 57 s)
  - Gains only on clustered t06/t19 (which the release solves with its annealer). DEAD.
