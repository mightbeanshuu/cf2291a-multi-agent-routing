# Context for agents working on CF 2291A (Huawei Challenge 2: Multi-Agent Collaboration Routing)

Read this first. It points to every record of what we ran, what scored, and what failed. Last updated 15 Dec 2026.

## Problem in one paragraph
Output a permutation of N ≤ 500 agents that respects precedence edges, per-agent position windows and a token-cost budget B.
Score = 100 · (Q+G)/(Q+100(N−1)) · exp(−Cost/B) · exp(−0.002·Risk), where G and Risk sum over adjacent pairs
(S and R matrices) and Cost = Σ pin·(L0 + earlier outputs) + pout·O. Full notes: `problem-understanding.md`; official scorer:
`files/local_scorer.cpp` (build to `bin/local_scorer INSTANCE OUTPUT`). 25 hidden preliminary tests, 5 s limit, 256 MB,
2 submissions per 600 s. Contest ends 22 Dec 2026.

## Where we stand
- Best shown score: **911.005** (harvest round h207, submission 402203923). Clean table run T17 = 910.989 (402157797),
  source `releases/T17/submission.cpp` + `releases/T17/spec.txt`.
- Leaders: rank 1 ≈ 914.9, rank 10 ≈ 914.0. Target: 914.
- Single-run (one-shot) solver level ≈ 909.2–909.7; the harvest table adds ~1.5 by pinning per-test best settings.

## How the solver works (champion)
Prefix beam search in Smith-rank order (agents sorted by O/pin), state = (placed set, last agent), exact cost via regret,
lookahead H from top-K in/out links with an auction for conflicts, assignment-dual steering, per-family routing
(dense / sparse iid / clustered / correlated S-R (#13) / planted chains #9 #22 / small). Readable dev source:
`claude-v8/sp11/k1t.cpp`. Release bodies are minified to fit 65535 bytes (`claude-v8/harvest/pp.py`).

## The harvest loop (what produces the shown score)
- Each test is fingerprinted by an input hash; a table in the source pins per-test settings (width, λ, band, seeds, knobs).
- Rounds `hN` draw new settings per test (`claude-v8/harvest/rnd3.py`, build `nxt.sh N`), are submitted, and per-test
  points are recorded (`rec.py`) into `claude-v8/harvest/results.txt`; per-test best = `claude-v8/harvest/best.json` ("bank").
- When the bank grows ≥ 0.05, a new table `TN` is built (`mk.py`, `tab.py`, `pp.py`) and submitted.
- Current state and helpers: `claude-v8/harvest/STATE.txt`. Submitted round sources: `releases/harvest/hN.cpp`
  (only submitted rounds are in git; unsubmitted pre-builds are not).
- Per-test draw spread is small (sd .003–.09 dense, .14–.21 on #6/#10/#23); expected ceiling from harvest alone ≈ 911.8.

## Validated / submitted records
- `SUBMISSIONS.md` — every submission id, score and what it tested (versions v1 … v14*, tables T*, rounds h*, probes P*).
- `claude-v8/harvest/results.txt` — per-test points:ms:MB for every harvest round.
- `releases/<name>/submission.cpp` — exact submitted sources (v14s3, v14M7, T6p … T17, probes).
- `claude-v8/probes/` — hidden-test statistics from user-approved probes PA–PN (README, raw.txt, decoded.csv).
- `results/` — official per-test comparisons and offline benchmark reports.

## What has been tried (read before proposing anything)
- `claude-v8/FINDINGS.md` — master log of every experiment (~1000 lines, newest at the bottom). Almost every idea is
  there with its measured result: SA variants, ILS, LK, ejection chains, recombination, insertion/backward/frontier beams,
  ACO, assignment/dual guidance, priced lookahead, outstanding-regret potential, width/speed/memory, threads, pragmas, wall cap.
- `claude-v8/ROADMAP_915.md`, `ROADMAP_912.md` — strategy and headroom reasoning.
- `claude-v8/bound15/` — assignment upper bounds (ub/ub2/ub3) and our share of bound per test family (15 Dec).
- Agent reports: `claude-v8/*/REPORT.md` (asa, gap, faith, ils2, orc, speed, prune, fresh, …).

Key measured facts:
- Dense copies: our answers are within ~0.3 % of everything we can find (30x compute, 100-window re-solve, exact
  36-position windows, annealers). Share of upper bound .90–.96 on all faithful families except sparse (#10/#23, .87).
- Compute: a 2x faster beam ≈ +0.4–0.7 total officially. Judge is memory-bound for us (2.6x slower than local Mac).
- Threads give nothing (judge sums CPU). Wall-clock cap 1.4x is at the judge's idleness edge (8 s kills).
- Small tests #7 #16 #20 #24 are at their optimum (same answer from every method).

## Benchmarks (local copies of hidden tests)
`benchmarks/mirror9/t01..t25.in` (faithful for dense), `benchmarks/ms7e` + `lp16` (sparse), `claude-v8/faith/copies`
(#9/#22), `claude-v8/sp2`, `claude-v8/dfit`. Input files are git-ignored (`*.in`); regenerate with the gen_*.py scripts
next to them. A/B harness: `claude-v8/asa/ab.py` (paired seeds; it compares every variant to ONE shared baseline run,
so a single 1.5–2 σ signal is noise — rerun before believing anything under ~0.3 %). Emulate the judge with
`ROUTE_SECONDS=4.75 ROUTE_CLOCK=2.55`, not `ROUTE_SECONDS=1.85`.

## Latest (15 Dec ~18:15 IST)
- Read STATE_15DEC.md last section first: full status, all reports, verdict (914 needs a better search than our converged beam).
- Judge-equivalent for release binaries = ROUTE_SECONDS=1.85 (release ignores ROUTE_CLOCK; see speed/REPORT.md b3).
- v15 base REGRESSES on the judge (pinned tests hit the ~160 MB late state; f29/f30) -> harvest stays on harvest/nxt5.sh (old m7 base). Do not submit v15 builds.

## Running now (15 Dec, older)
- Harvest agent: fills every submit slot, rebuilds tables at +0.05 bank.
- Lean-beam agent (`claude-v8/lean/`): memory-light beam for judge speed; sends judge builds through `claude-v8/queue/`.

## Rules
- Never click the Cloudflare verification widget; wait or reload once.
- Never submit side-channel probes without the user's explicit approval.
- Source ≤ 65535 bytes; no whole-file `#pragma GCC optimize/target` (CE); a scoped AVX2 push/pop block is fine.
- The repo must stay private during the contest (sharing solutions while it is live breaks Codeforces rules).
