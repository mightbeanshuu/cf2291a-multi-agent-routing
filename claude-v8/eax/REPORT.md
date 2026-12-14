# eax: full directed EAX memetic GA (Gemini consult12) — KILL (saved by main session)
Dense mean at ROUTE_CLOCK 2.55: champion 46.51; GA own seeds 44.55 (-4.2 %); GA seeded from fb.h noisy beams 45.91 (-1.28 %), never > best seed +0.07 %. 2x time and P up to 300: no change. Window-free t01nw: GA plateaus 48.99 even at 16x time vs champion 49.18-49.27 at 1x.
Why it stalls: directed AB-cycles ~ln(#diff nodes) = one giant cycle + few tiny ones (4.5-7.7/pair); children lose on COST (Smith inversions from moving segments ~30 positions), links ~0; improving-child rate -> 0 by gen 25-75; not diversity collapse; windows kill 85 % of children; edge supply fine (246/276 champion edges present in initial pop).
Note: "dense" tests have 20-23 % windowed agents (M=0).
Files eax/: LOG.md, eax.cpp, fb.h, cfg.sh, cov.py, inst/*nw.in, out/ traces, res_*.txt.
