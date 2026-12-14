# Chain-space SA (agent report, 14 Dec 2026): DEAD
Successor-function SA, decoded by Sidney/Smith composite-ratio sort of chains (chain.cpp, ~0.5 M moves/s).
Paired vs champion pf9/base on 13 copies (lpd10 x5, ms7e x4, lpc8 c06a/c19a, plant9 c09/c22) x seeds 1-2:
- cold 1.85 s: -17.0 % (se 3.7, n 26, 0 wins); cold 4.7 s: -11.5 % (se 1.2, n 26, 0 wins); dense -5.5..-8.3, windowed -7.5..-12.4, clustered -3.6..-10.7, chain -6.6..-7.2, sparse -18..-22 %.
- t15a 30 s: 41.00 vs beam 43.81 (position-space SA 43.1 at 60 s).
- polish from champion answer: +0.000 % (n 26; one copy +0.006 %). Beam answer is a strict local optimum for chain moves.
Why: 60-140 chains leave uncontrolled junction links (t15a risk 51 vs 30); merging to fix junctions makes mixed-ratio blocks (C/B .74 vs .70).
The beam answer on t15a = ~47 ratio blocks (median size 8). Details: results.txt, res.csv, ana.py.
