# indep: unanchored from-scratch solver (17 Dec 2026, agent run, saved by main session)
Verdict: does NOT beat the champion on any family at equal CPU (1.85 s judge-equivalent, 1.4x wall cap, mean wall 1.95 s both).
Design v5 (indep_v5.cpp): Smith list scheduling + EDF check + Balas-Simonetti DP (K=9); time-axis beam (512-bit set + last, exact Smith + inversion regret,
candidates = first 8 unplaced Smith + top-24 successors of last, EDF urgency, budget-dual retry, static consumed-potential); heat-bath SA on blocks <=8,
destinations +-150, exact O(1) prefix-sum delta, Gumbel-max; end polish = exhaustive block swaps + BS-DP.
Numbers (mean diff vs champion): main list seeds 1-3: clustered(8) -0.28 % (3/8 ahead, noise), dense(25) -1.46 % (0/25, t20 tie), sparse(4) -4.41 %;
all 37 paired -1.52 % (se .25). Clustered list seeds 1-5: 21 copies -0.50 % (0/21); t06 -1.55, t19 -0.33; all 23 paired -0.57 % (se .09).
Worst t23 -5.0, t10 -3.6, t03 -2.6, t15 -2.6. Earlier +0.11 % clustered (3 seeds, 8 inst) was noise (t=-5.3 on 21 copies, 5 seeds).
Trap: v2/v3 started their wall clock late (ran 2.1-2.4 s) and a slow istreambuf reader cost 0.45 s; only v5 is fair.
Findings: champion outputs (seed 1 of t01 t05 t06 t10 t12 t17 t22) are exact local optima for BS-DP K=10/13 and exhaustive block swaps (any length/distance).
SA alone landscape-limited: 20 s on t17/t01 = 33.18/48.39 < champion 1.85 s 33.57/48.85; loses mostly on RISK (t17 E 40.9 vs 32.8, ~1.6 %).
Beam is myopic: elite solution takes Smith inversions early (charged immediately) -> its prefixes pruned even with +40 S bonus on elite edges.
Nothing: ruin-recreate LNS, long random block swaps, 4-edge block exchange, reversal on clustered, beam recombination, wider windows, floater-agent hypothesis.
Overlap: every component already in FINDINGS (BS-DP l54/151, fast wide beam l232, duals, best-partner lookahead l283, heat-bath l589, reversal l144/190,
segment swaps l304, beam-LNS l332/635, recombination l457/650). Independent confirmation: the gap is which basin the search lands in.
Caveat: an early grep showed a chunk of the champion's minified source (fastBeam, hbLS); not read further.
Files: indep_v2..v5.cpp, NOTES.txt (28 experiments), results/ (champ*.tsv, v5*.tsv, cmp_v5*.txt), bench.sh cmp.py sweep.sh. INDEP_POLISH=<file>, INDEP_BLS=1.
