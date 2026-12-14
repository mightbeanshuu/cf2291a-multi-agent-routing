# prec: precedence family (saved by main session 13 Dec) — CLOSED, no release
Exact layer DP over (placed set, last) with objective linearised at champion G (upper bound by concavity): m=10n tests t12, m12_1 champion EXACTLY optimal; t25, m12_2, m25_1 within .002 %; m25_2 .013 %.
Frontier: champion window already contains ~all ready agents (outside window 0.2/0.5/0 per step). Corridor DP D=2 around champion: +0.008 %. Best of 8 runs incl. ~25x compute fwd+reversed: +0.08 % family mean.
Budget never binds (cost/B .81 / .96 / .99). The q-route/AP 7-8 % "room" is a relaxation artefact (ignores ready-set dynamics).
Tools prec/: dp.cpp (exact DP proof), cdp.cpp (corridor DP), rev.py (exact reversed instance), run.py, best.py, LOG.md.
