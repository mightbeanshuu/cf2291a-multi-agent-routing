# ub: provable ceiling (Theorem 10, inversion-charged assignment bound) — 13 Dec 2026, session b9223c85
mirror9 sum: champion 928.25, bound 990.65 (x1.067). Solved-instance slack: t24 x1.040, t20 x1.054, t07 x1.081 (champion identical over seeds 1-3 and at 10x time).
Per-test ratios in m9_ub3.txt (MODE=3); m9_ub0/1/2 = weaker bounds. small_opt.txt = optimality check on small tests.
Reading:
- A valid ceiling for the official score is ~909 x 1.067 ~ 970. Removing at least the 4 % slack seen on solved instances gives ~933 as an OPTIMISTIC ceiling. 950 is above it.
- Leader 914.9 = +0.65 %.
- Real headroom (excess over slack, corroborated by compute scaling: 4x width t10 +0.86 %, t23 +0.56 %, t06 +0.43 %) is in the sparse and clustered families.
