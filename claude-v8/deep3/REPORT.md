# deep3/ — rollout (pilot) ranking inside the release beam (17 Dec 2026)

Base: basin/big.cpp (T17 release beam, BIGSEC/BIGW caps). Judge-equivalent run = ROUTE_SECONDS=1.85 BIGW=12000 BIGSEC=4.5.
Tools: mk.py + patches.py (named patches on basin/big.cpp), comp.sh (2x-time completion of a dumped state on the suffix
instance, deep2/cmpl/bigc, FSPAR=1 for sparse), rwc.sh (fixed-width-W completion, bin/rw = bigc + env RW), sel.py, cor.py.

## 1. Greedy rollout vs expensive completion (patch dumproll, bin/dr; RCK = checkpoint depth fraction)
Greedy rollout = width-1 continuation with the beam's own candidate generator, key, lookahead (fbFull at the checkpoint,
fbUpd per step), deadline check; value = true linearised objective (unsteered W0 links - cost/B). Cost per rolled state:
0.57 ms (sparse n 450 from depth 200), 0.31 ms (dense f12 n 390 from depth 175) = about 1/3 of what the main beam spends
per state over the same levels.
50 states per instance (top 20 by key, top 15 by rollout, 15 random), each completed twice by a 2x-time release beam (comp.sh).
| inst | depth | W | completion spread | state sd (seed noise) | corr(key, compl) | corr(greedy rollout, compl) | corr(key, rollout) all W |
|---|---|---|---|---|---|---|---|
| gs10a (sparse) | 200/450 | 808 | 1.59 % | 0.35 % (0.19 %) | +0.08 | +0.23 | +0.04 |
| f12 (dense, tight) | 175/390 | 3745 | 0.78 % | | +0.18 | -0.04 | +0.02 |
Group means (gs10a / f12): top-key 20 34.61 / 31.33, top-rollout 15 34.63 / 31.31, random 15 34.60 / 31.32. Best completion
gs10a 34.90 came from key rank 649 (seed 1) and rank 2 (seed 2-mean); f12 best 31.43 = key rank 1.
Greedy rollouts score far below beam answers (gs10a 29.9-30.9 vs 34.0) and carry ~no ranking information on dense.
