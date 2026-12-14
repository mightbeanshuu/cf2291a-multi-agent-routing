#!/usr/bin/env python3
"""Reproduce v7's disjoint holdout inputs; never overwrite existing cases."""
import json
import random
from benchmark import ROOT, generate, write, cost
from local_judge import judge

folder = ROOT / 'benchmarks/v7-final-holdout'
folder.mkdir(exist_ok=True)
configs = [(450, 'risk-conflict'), (500, 'risk'), (400, 'low-gain'), (480, 'random'),
           (420, 'windows'), (300, 'dense'), (340, 'clusters'), (175, 'tight')]
rows = []
for index, (n, family) in enumerate(configs):
    seed = 20261210350 + index
    base_family = 'random' if family in ('clusters', 'risk-conflict', 'low-gain', 'zero-output') else family
    d, witness = generate(n, base_family, seed)
    rng = random.Random(seed + 1000)
    if family == 'clusters':
        for u in range(n):
            for v in range(n):
                if u != v:
                    d['S'][u][v] = (rng.randrange(75000, 100001) if u // 25 == v // 25
                                    else rng.randrange(20001)) / 1000
    if family == 'low-gain':
        d['S'] = [[0 if u == v else rng.randrange(5001) / 1000 for v in range(n)] for u in range(n)]
    if family == 'risk-conflict':
        for u in range(n):
            for v in range(n):
                if u != v:
                    d['R'][u][v] = rng.randrange(1001) / 1000
                    d['S'][u][v] = round(55 + 35 * d['R'][u][v] + rng.randrange(10001) / 1000, 3)
    if n == 420:
        d['agents'] = [(q, 0 if u % 3 == 0 else o, pi, po)
                       for u, (q, o, pi, po) in enumerate(d['agents'])]
        d['B'] = int(cost(d, witness) * 1.05)
    if family == 'zero-output':
        d['agents'] = [(q, 0, pi, po) for q, o, pi, po in d['agents']]
        d['B'] = cost(d, witness)
    path = folder / f'{n:03}-{family}.in'
    assert not path.exists(), f'Refusing to overwrite {path}'
    write(d, path)
    text = ' '.join(str(u + 1) for u in witness) + '\n'
    path.with_suffix('.witness').write_text(text)
    assert judge(d, text)['valid']
    rows.append(dict(path=str(path.relative_to(ROOT)), seed=seed, n=n, family=family))
(folder / 'manifest.json').write_text(json.dumps(rows, indent=2))
