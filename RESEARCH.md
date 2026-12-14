# Research and algorithm decisions

Research date: 8 December 2026. Sources are saved under `.firecrawl/`. This document distinguishes external methods from the algebra and adaptations developed for this problem.

## What the sources contribute

1. [Official challenge announcement](https://codeforces.com/blog/entry/159049): establishes the current challenge and the need to balance collaboration, cost, and risk under dependencies and position constraints. The statement supplied by the user remains the specification for our judge. No hidden test generators or official benchmark inputs were obtained.
2. [Roberto Montemanni, The Sequential Ordering Problem, IDSIA](https://www.idsia.ch/~roberto/SOP.pdf): defines a directed Hamiltonian path with precedence constraints and surveys constructive and local search methods. Its SOP-3-exchange material replaces three edges without reversing paths. That is the basis for the block exchange neighborhood implemented here. It does not address this challenge's cumulative token cost or position windows; those checks and deltas were derived separately.
3. [CP-Algorithms: Simulated Annealing](https://cp-algorithms.com/num_methods/simulated_annealing.html): describes probabilistic acceptance of worse candidates and cooling. Our implementation uses this principle with repeated cooling cycles and a saved feasible incumbent. Its general method does not imply a guarantee of feasibility or optimality for this contest.

Searches also covered scheduling with release times and deadlines. Generic real-time EDF articles are not sufficient evidence for the precedence/window constructor used here; its specific justification follows below.

## Exact objective and cost decomposition (our derivation)

Write `w[i]=pin[i]` and `o[i]=O[i]`. Then

`Cost = L0*sum(w) + sum(pout[i]*o[i]) + sum(i before j) o[i]*w[j]`.

Only the last sum changes with order. For two adjacent agents `a,b`, exchanging them changes cost by `o[b]*w[a]-o[a]*w[b]`. Therefore, without ordering constraints, sorting by ascending `o[i]/w[i]` minimizes total cost, by the adjacent-exchange argument. We compare cross products rather than floating-point ratios in C++. Zero-output agents naturally go first. This is a useful feasible-budget anchor on unconstrained instances; it does not maximize the overall contest score.

For `Q+G>0`, the score ranking is exactly the ranking of

`log(Q+G) - Cost/B - 0.002*E`.

The collaboration term is nonlinear. A fixed edge weight is useful to propose moves, but the final acceptance decision uses the actual objective. Zero quality and `U=0` are handled separately. Cost and budget comparisons use 64-bit integers.

## Constructing a schedule before enforcing budget

First tighten intervals on the DAG:

- In topological order, set `l[v] >= l[u]+1` for every edge `u -> v`.
- In reverse topological order, set `r[u] <= r[v]-1`.

Every originally feasible precedence schedule already satisfies these tightened bounds. For the tightened interval-only problem, schedule the released job with smallest deadline at each integer position. The usual exchange argument for equal unit-length jobs shows this EDF rule finds a feasible interval assignment whenever one exists: if a feasible completion starts with another released job, exchange it with the EDF job at its later slot. The later deadline permits the displaced job there, and both release bounds are satisfied.

EDF also respects precedence here. If `v` were selected with an unscheduled predecessor `u`, then `l[u]<l[v]` means `u` is released, and `r[u]<r[v]` means it has higher EDF priority, a contradiction. Thus the constructor satisfies intervals and precedence. **This does not establish the budget bound.** Budget feasibility remains a search problem for constrained instances.

## Implemented search

- Exact enumeration for `N<=10`, with precedence, window, and partial-cost pruning; a wall-clock guard stops enumeration if necessary. Telemetry only reports `exact=true` if enumeration finished.
- EDF with the cost-minimizing ratio as a deadline tie-break.
- Multiple nearest-neighbor starts on instances without precedence or restrictive windows. Different starts trade edge quality, risk, and pairwise cost pressure.
- If no budget-feasible order is known, anneal total cost while preserving intervals and precedence.
- Once an order satisfies the budget, save it and optimize the log-score with a hard budget filter.
- Mix single-agent relocation, pair swaps, and adjacent-block exchange. Candidate-directed proposals favor high collaboration and low risk.
- Reheat periodically from the incumbent; always output the best feasible order discovered.

For moving `a` to the right across block `X`, the cost delta is

`pin[a]*sum(O[X]) - O[a]*sum(pin[X])`.

For exchanging adjacent blocks `A B -> B A`, it is

`sum(O[B])*sum(pin[A]) - sum(O[A])*sum(pin[B])`.

No agent outside the affected range changes its input-token count. The block move only changes three boundary transitions. Direct precedence edges suffice for move validation because relative order changes only across the exchanged sets. Window checks cover every displaced agent.

## What the measurements mean

The benchmark suite is synthetic, with explicitly saved feasible witness permutations. Families include unrestricted random instances, almost-minimum-cost budgets, narrow windows, denser DAGs, a planted high-quality path, risk-focused matrices, and fixed chains. These are our test designs, not the contest's undisclosed generator families. Reports include independent validity, score, elapsed process time, and search telemetry. Aggregate synthetic scores measure local progress only and cannot predict contest rank.

Correctness checks compare the C++ result against Python enumeration on 24 independent seven-agent cases, exercise the output validator, and run AddressSanitizer/UndefinedBehaviorSanitizer with full move-delta recomputation. A passing suite does not prove that the heuristic will find a budget-feasible order on every legal constrained input. If it fails, the fallback output is marked invalid by telemetry and scores zero; there is no concealed validity guarantee.

## Next experiments that can change the result

1. Completed: the user supplied the official scorer archive; 51 historical/invalid-output checks agree with our independent judge. New benchmarks use both.
2. Use actual Codeforces per-test feedback to identify weak cases. No submission has been made from this workspace.
3. Add stronger budget construction and repair if constrained tight-budget cases fail.
4. Explore larger block exchanges or bounded exact optimization inside short windows when edge quality plateaus.
5. Run multiple seeds and reserve untouched synthetic cases for evaluating parameter changes. Do not tune exclusively to the visible preliminary score.

## Local score upper bound (9 December)

`score_bound.cpp` is an independent diagnostic, not part of the submitted solver. It uses two relaxations. For token cost, add the constant request/output terms and a lower bound for each unordered agent pair: use the forced orientation if the transitive precedence closure orders the pair, otherwise the smaller of the two products. Every valid permutation pays at least this sum.

For adjacency quality/risk, choose positive A0 (the current Q+G, or 1) and use log(x) <= log(A0)+(x-A0)/A0. Maximize the resulting edge reward S/A0 - 0.002 R by a directed assignment with one dummy node. A path becomes a cycle through the dummy; allowing additional cycles enlarges the feasible set. Exclude self edges, precedence-reversing edges, edges with a forced intermediate node, and edges whose endpoint windows cannot be consecutive. Every valid path remains in the relaxation. Combining its maximum reward with the cost lower bound gives an upper bound on log-score. Also cap by 100*exp(-cost_lower_bound/B). The gap is a bound on remaining improvement, not an attainable target.

`make check-bound` enumerates all permutations of 12 seven-agent instances to verify the cost lower bound and score upper bound against exact optima, then checks both one-agent quality conventions. All 38 assertions passed.

## Feasible-completion beam (v5 candidate)

The finishing search stores complete feasible permutations, not just unverified prefixes. It fixes a prefix or suffix one position at a time by moving one of the next 12–24 remaining agents into that position. The remaining agents keep their relative order. Each move checks the crossed precedence edges and affected position windows, computes the exact integer token-cost delta and changed adjacency terms, and enforces the budget.

A beam of 32 states retains alternatives that can combine multiple moves. States with the same selected set and frontier endpoint are merged using a 64-bit hash; a collision can reduce search coverage but cannot make a stored permutation infeasible. Ranking uses a fixed first-order approximation of log quality for a pass. Only improvements in the true complete-route score update the incumbent. Forward and backward passes alternate. The finisher is heuristic, not an exact optimizer.

`tail_probe.py` compiles test-only instrumented copies and starts every finisher from the same saved valid route. The sources in the result directory show the warm-start injection; the submitted source does not read warm-start files. This experiment separates finishing gains from time-dependent variation in the preceding annealing search.
