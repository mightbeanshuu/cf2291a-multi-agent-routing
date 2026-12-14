# learn: learned state evaluation (saved by main session 12 Dec) — RELEASE v14Lw
Data: 1.6k labelled beam states (forced-prefix completions), 42 train / 19 holdout instances. Spearman(beam value, label) .34-.36; ridge on 45 features -> .47.
Dominant feature in all families: window urgency uinv = sum over unplaced x of 1/(rt[x]-d+1) (rt = tightened right bound, d = depth); coefficient stable -0.0025..-0.0027.
Beam value parts weighted vs label: value:cost:lookahead ~0.65:1.24:0.80 (cost under-weighted).
In-beam: fixed W2000 windowed set UC .0008 +0.208 %/call; judge budget UC .0007 + cost x1.3 +0.111 %; FRESH holdout 18 inst x 4 seeds +0.123 % +- .0175 (55/72); strongest on t04/t17-type (+0.21 %).
Gate: no precedence edges and >= 30 % windowed (fires mirror t03 t04 t07 t09 t16 t17 t20 t22). Precedence/dense: no gain.
Release releases/v14Lw/submission.cpp (64778 B, build_sc(learn/u2.cpp)). Expected +0.15..0.25 official pts.
Files learn/: LOG.md, mku2.py, mkdump.py, feat.py, fit.py, apfeat.cpp, jb.py, res_*.txt, inst/, bin/u2clk.
