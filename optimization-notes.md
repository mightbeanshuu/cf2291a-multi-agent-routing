# Optimization notes

The implemented algorithm and its justification are now documented in [RESEARCH.md](RESEARCH.md).

The original speculative constructor notes have been superseded: after tightening releases and deadlines along DAG edges, unit-job EDF supplies an order satisfying precedence and position intervals. The budget still requires a separate feasibility search.

For a relocation or swap, positions outside the affected range retain their original input-token counts. Constant-time edge-boundary formulas and integer pair-cost deltas are used where possible.

See `results/verification.json` for independent oracle and sanitizer checks, and the versioned report files under `results/` for measured performance.


## Revised v6: move short groups inside the beam (10 December)

A single-agent relocation breaks both incident collaboration links. Moving an existing consecutive group of two or three agents preserves its internal links, allowing the beam to cross a different set of intermediate routes. Each step still fixes exactly one endpoint; the other moved agents remain available at later steps. Forward and backward passes use symmetric implementations.

For adjacent blocks A and B, exchanging A,B into B,A changes token cost by
`sum(O_B) * sum(pin_A) - sum(O_A) * sum(pin_B)`. All internal costs and edges stay unchanged; only the three boundary edges change. We check each moved agent's destination interval, the crossed agents' available positional slack, and direct precedence edges between the two blocks using bitsets. This is sufficient because relative orders inside each block and outside the exchanged interval are unchanged. Hard budget checks remain mandatory for each beam state.

Previously the remaining order was determined by the chosen set of agents. Moving groups invalidates that assumption: it can reorder agents that are not fixed yet. The revised beam therefore hashes the ordered remaining sequence, plus the most recently fixed endpoint. The sequence fingerprint is a polynomial modulo 2^64 with an odd base, so removing the fixed endpoint and rotating its companion agents can be updated using the base's multiplicative inverse. Unsigned arithmetic supplies the intended modular operations. LOCAL_CHECK recomputes the whole remaining-sequence hash after every retained transition and independently checks the complete route. Hash collisions can reduce search coverage but do not authorize invalid output.

A six-case full-budget comparison preferred groups of up to three agents. Ranking diversification after stalled passes was positive alone but slightly worse when combined with group moves; it was not included. Final code is frozen before the new holdout run. Like the earlier beam, this is a bounded heuristic with a linearized ranking and exact actual-score incumbent selection, not a proof of optimality or of a 900-point official result.


## V7 score-bound experiment

At the start of a beam pass, let A = Q + G0 >= 1 and alpha = 1/A. Concavity gives log(Q+G) <= log(A) + alpha*(G-G0). Thus the already-computed linear beam merit, alpha*G - C/B - 0.002*E, plus log(A)-alpha*G0 is an upper bound on the true log objective. If that upper bound is below the incumbent objective, the full exponential score comparison can be skipped. A numerical margin is retained, and the optimization is bypassed when A < 1. LOCAL_CHECK verifies that no skipped state would have improved the incumbent. This changes score-evaluation work, not hard constraint validation.


## V7 frozen design and local evidence

V7 retains 512 beam alternatives in compact 16-bit order arrays and permits groups of four agents. It keeps the original 12–24-position range for N < 400 and uses range36 for N >= 400. This size rule was selected from tuning results before examining the fresh v7 holdouts. The total wall-clock search allowance remains 4.45 seconds, with the same budget-repair allowance before a feasible incumbent is found.

Distant best-edge candidates, a 1024-state beam, a partition-based selector, and a 3.1-second finishing reserve were tested but not selected. These screening results are saved rather than treated as final validation. Final promotion depends on repeated fresh-case comparisons, sanitizer/reference checks and exact-budget stress cases.

The paired report analyzer now decomposes log-score change into log((Q+G_new)/(Q+G_old)), -(C_new-C_old)/B, and -0.002*(E_new-E_old), checking that they sum to the measured log-score ratio. This makes later optimization decisions traceable to gain, cost and risk changes rather than aggregate score alone.
