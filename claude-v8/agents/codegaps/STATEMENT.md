# Codeforces 2291 A: Multi-Agent Collaboration Routing (full statement transcription)

Contest: ICPC 2026 Online Challenge 2 powered by Huawei (contest 2291, problem A).
Sources: `codeforces-page.json` (scraped 8 Dec 2026, 11:47 UTC) and the live page
https://codeforces.com/contest/2291/problem/A, re-read on 10 Dec 2026 (TeX source pulled from the MathJax
`<script type="math/tex">` nodes). Official scorer: `files/local_scorer.cpp` (from `problem-a-local_scorer.zip`, binary `bin/local_scorer`).

- Time limit per test: **5 seconds**
- Memory limit per test: **256 megabytes**
- Input: standard input. Output: standard output.

## About "The problem statement has recently been changed"

This banner does **not** show that the server changed anything. In the live HTML the banner
(`div.diff-notifier`) is `display:none`. Page JavaScript shows it only when the statement text stored in
the visitor's `localStorage` differs from the current text. "View the changes" then POSTs both texts to
`/data/diff`. Scrapers do not run JavaScript, so the hidden div appears in every scrape. The diff cannot be
fetched without that browser's stored copy.

Comparing the 8 Dec saved statement with the live 10 Dec statement (an in-order diff of prose words, plus
a manual check of every constraint, formula and example) found **no differences**. `claude-v8/FINDINGS.md`
reached the same result independently. No change since 8 Dec is detectable. An earlier edit (before 8 Dec),
if there was one, cannot be recovered from the public page.

---

This is an optimization problem. Any valid execution order is accepted. Approximate solutions are expected,
and no proof of optimality is required.

### Background
openJiuwen is a large language model (LLM) agent platform. It can combine several specialized agents, such
as planners, retrievers, coders, reasoners, reviewers and judges. For one user request, the platform must
execute every available agent exactly once. Different execution orders change the information flow, token
cost, collaboration gain and risk. Choose an execution order that maximizes the score while satisfying all
constraints.

### Problem description
There are $N$ agents, indexed from $1$ to $N$. For each agent $i$, the input gives its capability score $Q_i$,
output length $O_i$, input-token price $p_i^{\mathrm{in}}$ and output-token price $p_i^{\mathrm{out}}$.

An execution order is a permutation $\pi=(\pi_1,\pi_2,\ldots,\pi_N)$, where $\pi_k$ is the agent executed at
position $k$. Let $\mathrm{pos}(i)$ denote the unique position of agent $i$ in this permutation.

For each ordered pair of distinct agents $(i,j)$, $S_{i,j}$ is the collaboration gain and $R_{i,j}$ is the
error-propagation risk when agent $j$ is executed **immediately after** agent $i$. Only consecutive agents in
$\pi$ contribute these values.

The execution order is evaluated as follows.

- **Token propagation.** The original request contains $L_0$ tokens. The agent at position $k$ receives the
  original request and the outputs of all earlier agents:
  $$T_k = L_0 + \sum_{h=1}^{k-1} O_{\pi_h}.$$
- **Token cost.** Executing agent $\pi_k$ costs
  $$\mathrm{Cost}_k = p^{\mathrm{in}}_{\pi_k} T_k + p^{\mathrm{out}}_{\pi_k} O_{\pi_k}.$$
  The total token cost is $\mathrm{Cost}=\sum_{k=1}^{N}\mathrm{Cost}_k$.
- **Precedence constraints.** Each given constraint $u\to v$ requires $\mathrm{pos}(u) < \mathrm{pos}(v)$.
- **Position intervals.** Every agent $i$ has an allowed interval $[l_i,r_i]$ and must satisfy
  $l_i\le\mathrm{pos}(i)\le r_i$.
- **Token-cost budget.** A valid execution order must satisfy $\mathrm{Cost}\le B$.

Every agent must appear exactly once. An output that violates the permutation, precedence, position-interval or
budget requirement is invalid.

### Input
The input contains one problem instance.

The first line contains three integers $N$, $L_0$ and $B$ ($1 \le N \le 500$, $1 \le L_0 \le 200000$,
$1 \le B \le 10^{15}$): the number of agents, the original request length and the token-cost budget.

The next $N$ lines describe agents $1,2,\ldots,N$. The $i$-th line contains $Q_i$, $O_i$,
$p_i^{\mathrm{in}}$ and $p_i^{\mathrm{out}}$:

- $Q_i$ is a real number ($0 \le Q_i \le 100$), the capability score;
- $O_i$ is an integer ($0 \le O_i \le 50000$), the output length;
- $p_i^{\mathrm{in}}$ is an integer ($1 \le p_i^{\mathrm{in}} \le 10000$), the cost per input token;
- $p_i^{\mathrm{out}}$ is an integer ($1 \le p_i^{\mathrm{out}} \le 10000$), the cost per output token.

The next $N$ lines contain the collaboration matrix $S$. The $i$-th line contains $S_{i,1},\ldots,S_{i,N}$
($0\le S_{i,j}\le100$). It is guaranteed that $S_{i,i}=0$.

The next $N$ lines contain the risk matrix $R$. The $i$-th line contains $R_{i,1},\ldots,R_{i,N}$
($0\le R_{i,j}\le1$). It is guaranteed that $R_{i,i}=0$. Both matrices are directed and need not be symmetric.

**Real-number format.** Every real number in the input, including every $Q_i$, $S_{i,j}$ and $R_{i,j}$, follows
this exact format:

- one to three digits before an optional decimal point;
- if the decimal point is present, one to three digits after it.

There is no leading sign or exponent. So `0`, `12.5` and `100.000` are valid tokens, while `.5`, `5.`, `+5`,
`1e-3`, `NaN` and `inf` are not. The numerical value must also lie in its stated range.

The next line contains an integer $M$ ($0\le M\le5000$), the number of precedence constraints. Each of the next
$M$ lines contains two integers $u$ and $v$ ($1\le u,v\le N$, $u\ne v$), representing the constraint $u\to v$:
agent $u$ must execute before agent $v$. The precedence graph is acyclic, and all directed edges are distinct.

The final $N$ lines contain the position intervals. The $i$-th line contains two integers $l_i$ and $r_i$
($1\le l_i\le r_i\le N$): agent $i$ must execute at a position in $[l_i,r_i]$.

Input tokens are separated by ASCII whitespace (spaces, tabs or line breaks). Parsers must not rely on the
displayed line breaks. At the maximum size the two matrices contain $500000$ real-valued entries, so buffered
input is recommended. **It is guaranteed that at least one execution order satisfies all precedence constraints,
all position intervals and the token-cost budget.**

### Output
Print exactly $N$ conventional decimal integers $\pi_1,\ldots,\pi_N$, separated by spaces or line breaks, where
$\pi_k$ is the agent executed at position $k$. Every integer from $1$ to $N$ must appear exactly once, and the
resulting order must satisfy every constraint from the statement.

Leading zeros are permitted, but each identifier token must contain at most 10 digits and no sign. Output tokens
may be separated by ASCII whitespace. Do not print the score or any other information.

The goal is a valid execution order with as large a score as possible. The problem materials include
`files/local_scorer.cpp`. Compile it with `g++ -O2 -std=c++17 files/local_scorer.cpp -o local_scorer` and run
`./local_scorer INSTANCE OUTPUT`. The output does not have to match the sample output or a jury solution.

### Scoring
For a valid execution order $\pi$ define

- $Q=\sum_{i=1}^{N}Q_i$;
- $G=\sum_{k=1}^{N-1}S_{\pi_k,\pi_{k+1}}$;
- $E=\sum_{k=1}^{N-1}R_{\pi_k,\pi_{k+1}}$;
- $\mathrm{Cost}=\sum_{k=1}^{N}\left(p_{\pi_k}^{\mathrm{in}}T_k+p_{\pi_k}^{\mathrm{out}}O_{\pi_k}\right)$.

Only consecutive pairs contribute to $G$ and $E$. Every agent appears exactly once, so $Q$ is constant. The
order affects $G$, $E$ and $\mathrm{Cost}$.

Let
$$U = Q + 100(N-1).$$
Every collaboration gain is at most $100$, so $U$ is an upper bound on $Q+G$. If $U>0$, the test contributes
$$\mathrm{Points} = 100\cdot\frac{Q+G}{U}\cdot e^{-\mathrm{Cost}/B}\cdot e^{-0.002E}.$$

So every valid output scores in $[0,100]$, computed directly from the instance and the submitted order. It is
not normalized against a jury solution. If $U=0$ (equivalently, $N=1$ and $Q_1=0$), the quality factor is
defined to be $1$. An order with $\mathrm{Cost}=B$ receives a cost factor of $e^{-1}$, not zero.

The cumulative risk $E$ grows with route length. On the largest tests the risk factor can be as small as
$e^{-0.002\cdot 499}\approx e^{-1}$, so risk can matter as much as collaboration gain and token cost. The
final tests include controlled families in which each of these three order-dependent terms matters. An invalid
output, including an order with $\mathrm{Cost}>B$, receives $0$ points for that test. Per-test points are
recorded to ten digits after the decimal point.

### Testset and submission rules
- Each test is judged independently. An invalid output, time-limit exceeded, runtime error or memory-limit
  exceeded on one test scores $0$ for that test. Judging continues on the remaining tests.
- The contestant's total score is the sum of per-test points over the tests used by the contest phase.
- The **preliminary** testset has **25** tests. The **final** testset has **100** tests.
- Every preliminary test has **exactly four final siblings** with the same agent count and generator family, but
  fresh, disjoint seeds. The final testset therefore keeps the preliminary scenario weights and size distribution.
- **Only the last submission with a positive score (> 0 points) is used for system testing.** All other
  submissions are ignored. Submission selection, tie-breaking and rejudging otherwise follow the contest
  announcement and host configuration.

### Examples

Example 1 input:
```
4 10 150
20.0 4 1 2
18.0 2 3 1
25.0 6 2 1
15.0 1 1 1
0 3 15 2
8 0 7 1
4 5 0 12
1 1 1 0
0 0.08 0.04 0.10
0.03 0 0.06 0.09
0.07 0.05 0 0.02
0.10 0.10 0.10 0
2
1 3
3 4
1 3
1 2
2 3
4 4
```
Example 1 output:
```
2 1 3 4
```

Example 2 input:
```
3 1 302
1 100 1 1
0 0 100 1
0 0 100 1
0 0 0
0 0 0
0 0 0
0 0 0
0 0 0
0 0 0
0
1 3
1 3
1 3
```
Example 2 output:
```
2 3 1
```

### Notes
**Example 1.** The order is $2,1,3,4$. Positions satisfy every interval, and precedence $1\to3$ and $3\to4$ both
hold. Input-token counts are $10, 12, 16, 22$. The individual costs are:
- agent 2: $3\cdot10+1\cdot2=32$
- agent 1: $1\cdot12+2\cdot4=20$
- agent 3: $2\cdot16+1\cdot6=38$
- agent 4: $1\cdot22+1\cdot1=23$

So $\mathrm{Cost}=113\le150$. $Q=78$, $G=S_{2,1}+S_{1,3}+S_{3,4}=35$ and $E=R_{2,1}+R_{1,3}+R_{3,4}=0.09$.
$U=Q+100(N-1)=378$, so
$$\mathrm{Points}=100\cdot\frac{78+35}{378}\,e^{-113/150}\,e^{-0.002\cdot0.09}\approx 14.07149.$$

**Example 2.** Agents 2 and 3 must run before agent 1 to stay within budget. For $2,3,1$ the invocation costs are
$100, 100, 101$, total $301\le B=302$. If agent 1 is not last, its 100 output tokens push the cost over budget.
In the middle it costs $100+101+10100=10301>302$, and first is also over budget. The score is about $0.18363$.

---

## Official scorer behaviour (`files/local_scorer.cpp`), where it adds detail
- Reads N, L0, B as `int`/`long long`. Q, S, R as `long double` via `>>`. O, p_in, p_out as `long long`.
- Each output token: must be non-empty, at most 10 chars, digits only, value in [1, N] (lines 49–55). Checks
  duplicates and the **original** position interval per token (lines 58–59). Any extra token makes the output
  invalid (line 63). Precedence is checked after all tokens (line 64).
- Cost is accumulated in `long long` (line 70). Budget fails only when `cost > budget` (line 77), so Cost == B is valid.
- `upper == 0` sets quality = 1 (line 79). Points = `100*quality*exp(-cost/budget)*exp(-0.002*risk)` in long double.
- Maximum possible Cost: $T_k \le 2\cdot10^5 + 499\cdot 5\cdot10^4 \approx 2.5\cdot10^7$. Per step
  $\le 10^4\cdot2.5\cdot10^7 + 10^4\cdot5\cdot10^4 \approx 2.5\cdot10^{11}$. Total $\le 1.25\cdot10^{14}$, far below
  `long long` range.

## Official preliminary test structure (from our probes, `results/official-probes/decoded.md`)
All 25 tests have position windows (14–71% of agents windowed). 17/25 have M = 0. n ranges 25–475.
Budget slack B / C_smith(unconstrained) is about 1.0 on 7 tests and 1.05–1.7 on the rest. Mean S is about 40
on most tests, about 20 on #6/#19, and about 0 on #10/#23 (sparse, planted). Mean R is about 0.46, or about 0.07
on #8/#21.
