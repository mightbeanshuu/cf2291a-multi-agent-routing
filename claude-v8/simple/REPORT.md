# Clean-room plain SA vs v14m (11 Dec ~23:00, agent report saved by main session)
Solver: claude-v8/simple/sa.cpp (22 KB, written only from the statement; exact objective log(Q+G)-C/B-.002E; one move primitive X M Y -> Y M X
covering Or-opt / swap / segment swap with O(1) cost delta; hard feasibility checked after Metropolis; top-8 succ/pred candidate lists by S - lambda R;
Smith start repaired by EDF; temperature 30 -> 3 S-points).
- mirror7 t01..t25 at 4.5 s CPU: SA 902.06 (seed 7: 900.13) vs v14m 917.79 -> -15.7 (-1.7 %). No test won; ties on t20, t24.
- Plateau (45 s): still below v14m on t01 (-0.35), t10 (-1.44), t12 (-0.16), t15 (-0.73). Low-T SA from v14m's own orders: 0 improvements in ~30M proposals.
- Biggest losses: sparse t10/t23 (-2.0..-2.8), wide-window ordinary t14/t15 (-1..-1.7), t01-t04/t17 (~-0.8). Near ties: n<=70 tests and clustered t06/t19.
- Cause: same G as v14m but more cost (cost/B t01 .619 vs .611, t10 .711 vs .674, t15 .718 vs .699): SA strands agents far from their Smith rank
  (mean |pos-rank| t10 55.6 vs 42.7, worst 437 vs 191); fixing one breaks two good links -> frozen at ~45 % of the run.
- Conclusion: a plain annealer does not explain the 1-6 MB leaders on our mirror; third clean-room annealer to land ~1.5-1.7 % below the beam.
Files: claude-v8/simple/ (sa.cpp, run scripts, out_* folders).
