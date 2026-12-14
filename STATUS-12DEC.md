# CF 2291A — status as of 12 Dec 2026 (chasing 915)

## Scores
- Best official (shown on standings): **907.859** (v14Lb, 401839077). Target 915 → gap ~7.1.
- Full submission log: `SUBMISSIONS.md`. Per-test official scores of every logged run: `results/official-ab-dec11/pertest.txt`.
- All findings, chronological, including every dead end: `claude-v8/FINDINGS.md`.

## Key facts learned
1. **Judge is ~2.5x slower than this Mac** (probe 401855001; data `claude-v8/judgespeed/`). Local judge-equivalent budget = `ROUTE_SECONDS=1.85`, not 4.75. All earlier tuning was at ~2.5x judge compute.
   - Check: v14Lb mirror7 1.85 s = 918.09 vs 4.75 s = 919.70 (+1.6), matches official half-time −1.89.
2. Official compute sensitivity: half time −1.89, quarter time −5.22 → our method's asymptote ≈ 910.
3. Per-test max over all 31 official runs = 909.08 → no per-test mix of our builds reaches 915.
4. Leaders reach 914 at 6–7 MB memory (we use ~160 MB) → lean local search, not a beam (`claude-v8/agents/leaderboard/REPORT2.md`).
5. Never use `#pragma GCC optimize/target` (compile error on judge). windows.h is included: avoid IN, OUT, OPTIONAL, near, far, small, interface, min/max macros.

## Dead ends (details in FINDINGS.md and each folder's REPORT.md)
beam speed (round 1 1.2x → +0.1..0.2; round 2 ≤2.5 %: `claude-v8/speed`, `claude-v8/speed2`), rollout reranking (`claude-v8/roll`),
insertion beam (`claude-v8/ib`), forced-inversion precharge (`claude-v8/fx`), forced LS on all tests (879.7), pragmas (CE),
block SA, depth-8 k-opt, assignment cycle covers, prune, wide, win, ins, simple, asgn, bat2 — see each REPORT.md.

## Builds (releases/)
v14Lb (907.859 best), v14Ca (907.762/907.591), v14SC (907.837), v14Sa (907.681), v14fa (906.838), probes probeW600/probeW2000.

## Running now
- `claude-v8/retune/` — re-tune champion parameters at judge-equivalent 1.85 s → releases/v14J*.
- `claude-v8/lsx/` — lean exact-delta local search vs beam at 1.85 s → releases/v14X*.

## Tools (copied from the temporary scratchpad so a reboot can't lose them)
`claude-v8/tools/`: fakewin/windows.h (Windows-identifier check), mkt.sh (time-limit variants), poll.sh, recv.py, val1.sh, cycle.sh, analysis scripts.
Windows check: `sed 's/^#ifdef _WIN32/#if 1/' FILE > claude-v8/tools/fakewin/t.cpp && clang++ -std=c++2b -fsyntax-only -I claude-v8/tools/fakewin claude-v8/tools/fakewin/t.cpp` → 0 errors.

## Model consults
`claude-v8/agents/consult9/`, `claude-v8/agents/consult10/` (ChatGPT + Gemini answers; all proposals mapped to already-dead experiments).
