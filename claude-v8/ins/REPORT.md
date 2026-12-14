# Insertion start (12 Dec, agent report saved by main session) — locally NEGATIVE; releases/v14i1 built as official probe
ins.h: insertion builder (any gap, exact linearised delta W[a][x]+W[x][b]-W[a][b] - lam/B*(pin_x*O_before+O_x*pin_after), orders regret-2/3, narrow-window,
Smith, cheapest, random; multi-start lam); exact partial-route window feasibility (precedence + placed-chain DAG, window propagation, unit-job EDF; learned edges).
Construction only vs beam: t01 -10 %, t15 -14 %, clu t06 -15 %, sparse t30 -25 %, t10 -24 %.
End to end 4.75 s (insertion start + v14s4 annealer/polish), % vs v14s4: t01 -1.5..-1.7, t10 -2.8..-3.5, t15 -2.3..-3.0, sparse t30 -2.4..-3.2, clu t06 -0.1..+0.35;
clu1 4x4 seeds: default-start SA +0.057 %, ins01f1 +0.013 %, ins01f06 -0.044 % (noise). Overlap with v14s4 routes 31-50 % (different basins, not better).
v14i1 = v14s4 but on pathFam (mirror7 #6/#19, clu1) skip the beam: regret-2/3 insertion start .6 s + SA/polish (reserve 1.2 s). Local 4 seeds: t06 -0.92 %, t19 -0.42 %,
clu1 -0.04 % -> predicted official ~ -0.5. 65169 bytes; valid on all benchmarks; CPU 4.71 s. Files: claude-v8/ins/ (ins.h, v14x.cpp, job.sh, summ.py, rel/mk.py, out/).

## Rebuild after official CE (12 Dec)
Cause: identifier `IN` (and `OU`) — <windows.h> on the judge (_WIN32 branch) defines IN/OUT as empty macros. Renamed Ia/Ob.
New releases/v14i1 (65368 B) and v14i1b (65400 B), built by rel/mk3.py + rel/insmin4.h; line structure kept; 8 dead duplicate #ifndef blocks removed, 5 env knobs via ORENV/OFENV, stderr-only counters removed.
Check method: sed 's/^#ifdef _WIN32/#if 1/' + clang -fsyntax-only -I scratchpad/fakewin (fake windows.h with IN OUT OPTIONAL near far small interface min max ...).
mirror7 4 seeds: t06 new 40.147 / old 40.180 / v14s4 40.551; t19 40.223 / 40.113 / 40.283. Prediction -0.4..-0.5 official.
