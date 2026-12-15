# sa2: from-scratch local search vs champion (saved by main session 12 Dec) — KILL RULE TRIGGERED, no release
Clocked (4.75, ROUTE_CLOCK 2.55), champion frag/bin/k1clk 2 seeds, tests t01 t14 t03 t17 t18 t10.
Baseline lean LS -1.57 %; best lsrF (guided move: link u->top-8 successor + best second cut over 60 positions, exact O(1)) -1.45 % (0/6 within 0.3 %);
parallel tempering -2.3..-3.6 %; ruin & recreate -2.3/-3.6 %; backbone locking = plain; in-cache clock 1.41 only +0.25 %; polish from champion +0.000 %.
GAP IS PATH QUALITY (S lower, R higher on every test), NOT COST (LS regret lower on 4/6).
~3/4 of the LS gap is inside short windows: window beam (../lns, 64-128 positions) lifts LS orders t01 48.31 -> 48.66-48.70, t03 35.12 -> 35.45-35.56; fixed point still ~0.25 % below champion.
Champion seeds share 60-73 % links; LS runs 35-43 %. Oracle: locking 30 % of champion links cuts LS drift -0.84 -> -0.30 %; 60 % keeps champion level.
Conclusion: leaders' +0.7 % most likely a better beam, not LS. Files: sa2/LOG.md, pt.h, rr.h, lsr.h, drv*.cpp, res.txt, champ.txt.
