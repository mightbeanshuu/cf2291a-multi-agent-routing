# aco: Beam-ACO kill test (saved by main session 13 Dec) — DEAD, no release
17 settings x 24 pairs (6 mirror7 + 6 holdouts, clock 2.55, vs k1clk). Control +0.035 (se .035). Best K4 P5 T2 WI0 -0.013 (se .057); K8 -0.21; final-wide-beam variants -0.03..-0.09.
Mechanism: splitting budget into narrow beams costs ~0.17 %; pheromone recovers ~0.07, Gumbel sampling ~0.10; pheromone locks onto current best links after 2-3 rounds (identical orders), = what the wide beam already does. 4x time same picture.
Files aco/: mkaco.py, a1.cpp knobs ACO_K/P/T/WI/FIN/PF, run.py, curve.py, res/, summary.txt, LOG.md.
