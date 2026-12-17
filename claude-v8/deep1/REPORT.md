# deep1 REPORT (saved by main session 17 Dec ~18:00 IST from the agent's hand-back; agent could not write .md)

Best variant: src/dfin.cpp (python3 mk.py src/dfin.cpp HW2 GATE GFIN; patches in patches.py; base speed/b3/v8k.cpp). Defaults baked in.
Change: word-wise candidate walk (popcount unplaced count, regret via prefix sums minus placed); first 16 Smith candidates as before;
beyond that inside the same 128-agent window only agents in the parent's top-16 (steered) link row; if < 8 eligible in window continue
past it. Plus fbAG 32, lookahead list length 8 (was 12), width-cap multiplier 2 (was 3). GATE: only non-sparse tests with n >= 340;
n < 340 and sparse = beam output identical to base (hash-checked). HK0=999 reproduces base hashes exactly.

Paired seeds, % vs base (se):
| family | VM g++-14, 12 seeds | Mac clang, 6 seeds |
| H f02 f05 f12 f18 f25 mt03 mt15 | +0.142 (.019) | +0.112 (.026) |
| X mirror9 mt02/05/12/17/18/25 (untuned) | -0.046 (.016) | -0.002 (.018) |
| C n_c06a n_t06 cl_f6_1 cl_f6_2 | -0.080 (.060) | -0.001 (.064) |
| O n_t13 n_a09_2 n_a22_2 | +0.023 (.026) | +0.041 (.041) |
| D (n<340), sparse | identical | identical |
Per H copy (VM): f25 +.50, mt15 +.15, f02 +.13, f18 +.12, mt03 +.08, f12 +.07, f05 -.06. Width vs base: H 1.52x, O 1.45x.
X loss = 3 converged copies (mt05/12/25) where base hits a slightly better fixed point (-.05..-.09, se .003); mask changes flip which copy loses.
Peak MB base/dfin: f18 87/93, mt03 99/84, f25 51/58, n_t10_e1 65/62 (cap mult 3 would reach 122 MB).
SIZE: short.py gives 69,582 B (v8k 66,748; T17 65,055) -> needs ~4.5 KB compaction (fbGen param macro -550, drop redundant zero-found fallback -450, hard-code constants -250, +1.5 KB elsewhere).
Dead: plain first-K=48 (H -0.37), window 96 (+0.04), HM=12 (+0.01), diversity selection (no room: 91-97 % survivors distinct). Hybrid on sparse -0.2..-0.35 -> gated.
Profile after (f18 W6000): generation 33 %, beam body 29 %, fbUpd 27 %, memcpy 7 %, fbFull 5 %.
Raw: ev2-ev7.txt (Mac), ev_vm1/2/3.txt (VM). Reproduce: ./ev.sh TAG X=0 dfin INST SEED (ROUTE_SECONDS=1.85 BIGW=12000 BIGSEC=4.5); python3 sum.py ev6.txt base dfin.
