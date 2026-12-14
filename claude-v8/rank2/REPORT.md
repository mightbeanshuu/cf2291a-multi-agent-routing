# rank2 agent (14 Dec 2026, ~15:40): sparse speed + beam ranking — NOTHING TO PORT
- Premise fix: ROUTE_SECONDS=8 does NOT extend the beam on this binary (FBSEC cap 4.5 s); 8 s vs 4.7 s = -0.23 % sparse. Splitting sparse beam time into k rounds: -0.18/-0.37/-0.31 % (width matters).
- Profile t10_e1: fbGen 46 % (181M proposals, ~12 cycles each), auction+fbFull 18 %, expansion 21 %, selection 10 %, dedupe 2 %.
- Exact speedups (thrgen2 threshold gen, ubbreak upper-bound exit, branchless emit): bit-identical, none faster.
- Knobs at 4.7 s sparse: AG=16 +0.015/+0.048; D2=150 pooled ~+0.05 (ns); D2 scan: 200 optimal; WMAX 16k/20k flat; far-strong-link emission negative.
- Ranking: per-last caps, late lookahead x1.5, reserve slots, auction weight, HK lists: all within noise or negative; lookahead x2/x1.4 = -0.43/-0.28 % sparse.
- Only positive: dense WMAX=24000 ~+0.028 % pooled, but 214 MB peak at n=500 (not recommended).
- Beam is chaotic: tie-order change alone moves a fixed-width run by 1.4 % (= what harvest exploits).
Files: champ_fmt.cpp, patches.py, mk.py, ab.py, results.txt, *.log
