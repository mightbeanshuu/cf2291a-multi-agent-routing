# fragment contraction oracle kill test (saved by main session 12 Dec) — DEAD
f1.cpp = c5 beam + ROUTE_FRAG (fragments forced together; lookahead sees first/last member; AP steering forbids fragment-breaking links; member windows [l_A+t, r_A+t]).
Oracle fragments from the champion's own orders (ROUTE_CLOCK=2.55), 20 %/35 % of links, 3 seeds, t10 t23 t01 t14 t03 t17:
20 %: mean -0.192 %, max +0.081 %; 35 %: mean -0.038 %, max +0.005 % (21/36 runs reproduce the source order). Fresh champion runs average +0.092 % over the source orders.
Contraction confines the beam near the source order; +15 % width buys nothing. Non-oracle selection can only be worse. Files claude-v8/frag/ (LOG.md, res.txt, mkfrag.py, f1.cpp, mkfr.py, run.py).
