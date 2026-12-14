# tree-diff beam cost model (saved by main session 12 Dec) — NOT BUILT (predicted slower)
Per-phase timers on c5 at fixed width 3000 (ns per kept state, local): t01 615 (auction 59, gen 218, select 111, child build 227 of which fbUpd 107), t03 651, t10 1057, t14 681, t18 624.
One fbUpd = 99-116 ns even with data in L1 -> lookahead update is ALU/dependent-load bound, not memory. 53-60 % of children reuse parent slot; others copy 366-667 B.
Tree-diff model (3.5 tree edges per leaf at W=3000): 3.5 apply (~130 ns) + 3.5 undo (~30) ~ 560 ns; savings in gen (0.9x) / select (0.4x) -> t01 ~835 ns vs c5 615 (1.36x more work).
Judge: c5 1.71x slower than local, tree-diff ~1.41-1.5x (ALU) -> ~1180-1250 vs 1052 ns: SLOWER. Best case (cached list positions, fbUpd 70 ns) 1.19-1.26x faster, unproven.
Lead: fbUpd scan ~100 ns/child (~17 % of beam time); cheaper watcher checks (bitmask) is the one lever that helps c5 directly. Files: claude-v8/treediff/LOG.md, prof.py.
