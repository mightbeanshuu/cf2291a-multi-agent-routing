# Block/chain-space annealing (12 Dec, agent report saved by main session) — NEGATIVE, nothing promoted
bsa.cpp: blocks = runs of strong links; exact O(1) cost via prefix sums; moves: guided block move behind top-K pred / before top-K succ, composite-ratio
reinsertion within +-D, compound merge; Metropolis in S-points. Polish test = v14s4 @3.75 s + bsa 1.0 s vs v14s4 @4.75 s (37 cases x 2 seeds):
| set | v14s4 3.75 | v14s4 4.75 | +block polA | polB | polA vs 3.75 |
| mirror7 | 1836.719 | 1837.093 | 1836.784 | 1836.722 | +0.004 % |
| sparse5 | 595.950 | 595.182 | 595.950 | 595.950 | +0.000 % |
| clu1 | 296.533 | 297.298 | 296.551 | 296.533 | +0.006 % |
polA improved 4/74 orders (+0.083 pts total). All other settings (quantiles .05-.8, TOPB 3, K12 D500, T0 2-40): exactly 0.
Why: <0.1 % of proposals within 3 S-points of neutral. Guided merges cost +480..+940 S-pts regret (partners sit at random Smith distance);
ratio reinsertion loses -139..-208 S-pts of links (3 strong junctions broken). v14s4 orders: mean S/link 84 (mirror7) 87 (sparse) 75 (clu);
top-1 successor taken 12/23/22 %, top-6 48/72/67 %; regret/B over pure Smith .017/.052/.036.
From scratch block SA: -3.3..-12 % vs v14s4 (worse than permutation SA): gluing on link strength misplaces chains for cost.
Conclusion: no improving / near-neutral whole-chain move exists around v14s4's orders; chain space does not explain the leaders' +0.9 %.
Files: bsa.cpp, runbase.sh, polish.sh, summ.py, fs.sh, res/polA.txt, res/polB.txt, out/.
