# fspec: family-specialised beam (saved by main session 12 Dec) — KILL RULE, no release
2x compute at judge budget (ROUTE_CLOCK 2.55 vs 1.275, paired 2 seeds, holdouts): sparse +0.291 % (se .072, 29/36), precedence +0.094 % (se .022), windowed +0.119 % (se .018).
=> even a free 2x speedup can't clear +0.15 % except on sparse.
Profile (W3000 local ns/state): t10 auction+full 160, gen 290, sel 116, child 233; t18: 91 % of scanned candidates fail preds; windowed: masks already filter.
Sparse strong-link candidate mask: width 1.16x, pooled +0.067 % (se .072). Precedence ready mask: identical output, 1.04-1.07x, -0.002 %. Width profile exp(-b k/n) on sparse holdouts: b=1 +0.015 %, b=2 -0.166 % -> dead (t10 +0.4 % was single-beam chaos).
Files fspec/: LOG.md, mk.py (knobs GS GF D2S PB PE GP), src/dev4.cpp, pair.py, q.sh, res/summary.txt.
