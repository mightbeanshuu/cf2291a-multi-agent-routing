# twin: lean local search with twin-exchange moves (13 Dec 2026, agent of session b9223c85) — KILLED
Best LS (Smith+EDF start, cost multiplier 2.5->1, T 20->2 S-pts, 80 % sequential or-3opt + guided Or-opt + short XMY + random Or-opt; 5-8.5 MB, ~11M prop/s):
lp16 614.395 vs champion 632.922 (-2.93 %); mirror9 908.150 vs 928.253 (-2.17 %). Families: dense -1.4..-3.9 %, sparse -4.7..-5.7 %, clustered -1.0..-1.2 %; small t20 tie.
GAP DECOMPOSITION (lp16 mean): cost -0.05 %, G -1.41 %, E -1.63 %. Cost discipline FIXED (cost/B and |pos-rank| now equal the champion's) but link value S - mu R per link is worse
(s10a 65-69 vs 70.7) -> the LS hits a link-CHAINING limit the beam does not have. 15 s CPU still -2.24 %. Risk weight x1.5/x2.5 only trades G for E.
Twin exchange (Lemma 8) moves: -0.6 % vs Or-opt only (proposal cost); rank band hurt sparse. Warm start from champion: no improvement at T0<=10, melts at 30.
=> "leaders use pure LS" is NOT supported by our ability to build one; a 3-7 MB program may be a small beam. Do not continue this design.
Files: twin/ LOG.md twin.cpp run.sh one.sh champ1.sh decomp.py linkrank.py champ/ out/
