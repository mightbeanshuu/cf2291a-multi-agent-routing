# conv_pd: planted #9/#22 + dense at equal time (17 Dec 2026, agent run, saved by main session)
Verdict: NO equal-time win on planted or dense; nothing to port.
E1 lazy inversion charge (pd.cpp, LZB knob; exact shaping, D folded into val, +16 B/state), dev judge emu 4.75/2.55, 3 paired reps,
dense 13 copies (allf f01 f02 f04 f05 f08 f11 f12 f14 f18 f21 f25 + mirror9 t03 t15), planted 6 (a09_2/3/4, a22_2/3/4):
  LZB .15 dense -0.056 (.018) 3/13, planted +0.028 (.060) 4/6; .35 -0.144 (.038) 1/13, -0.179 (.072) 1/6; -0.3 -0.011 (.026) 6/13, -0.066 (.025) 0/6. DEAD (matches FINDINGS l769 DEBTK).
E2 planted on the tournament hbLS (rel_ls.cpp ROUTE_LS=1), 10 copies x 6 reps, SECS=1.85: -0.89 % (.34) 0/10. DEAD.
E3 diagnosis (reld.cpp PDDIAG=1): every dense/planted copy = one beam round, cost weight 1.3, eff. width 3900-6500 (f25 tight budget: 0.35 s of 1.57 s on
  cost-weight probes, then 2 rounds W1776). Post-beam LS adds 0..+0.02 %. Judge beam ends 4.5 of 4.75 s; reclaiming reserve ~+5 % width ~+0.01 % -> not built.
Not run (dead on the record): planted chain contraction (FINDINGS 525, 642, 879, 990; speed only ~+0.015 %); dense ranking knobs flat (688, 728, 733-734, 1054);
  backward beam second run +0.06 % (382); MITM join dead (803).
Bottom line: dense/planted headroom exists only with 10-30x compute in the beam's own space; beam speed is the only lever.
Files: NOTES.txt, pd.cpp, rel.cpp, rel_ls.cpp, reld.cpp, ab.py, results.txt, famsplit.py, sets.sh, bin/.
