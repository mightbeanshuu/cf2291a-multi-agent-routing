# construct (18 Dec, agent report saved by main session) — "better construction" hypothesis: NOT supported
- Refs: 16x-width answers (8-31 s) gain dense +0.03..+1.0 %, sparse +0.5..+1.4 % over 1x.
- Ghost test: with 16x answer H forced alive at 1x width, beam returns H on 18/18 copies -> 1x key already prefers H.
- H dropped only at near-ties (dense 3-44 levels, sparse 33-70), ranked 1.2-1.5x width, key ~1e-4 below cut (vs ~2.5e-3 one strong link). Paths diverge at depth 0-9; share 29-72 % links.
- Key errors have no consistent sign (10+/8- links-lookahead; future cost mixed). 16x gain split (log units +0.086): quality +0.056, risk +0.022, cost +0.008; no common pattern.
- Equal width (17 dense, null +0.027 se .017; x2 width +0.098): reweighting cost weight/lookahead/steering/Gest all noise. Learned 12-feature correction: held-out ordering 82.0->83.7 %, loses at equal width (-0.056, -0.023). At 8x width removing biases hurts.
- Equal time: Gest x0.9 dense +0.020 (.023) then -0.013 (.014); sparse +0.041 (.119); cost weight 1.15 -0.012 (.041). No winner, no release.
- Conclusion: a perfect "64x in one run" construction would land at our converged ~912, not 915. Leaders must reach answers beyond our beam family's convergence on large dense/sparse/clustered tests: the search must change, not the ranking key.
Files: NOTES.txt, fw_results.txt, results.txt, ref/, logs/, patch.py, ana.py, prof.py, fit.py.
