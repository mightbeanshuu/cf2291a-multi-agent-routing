#!/usr/bin/env python3
"""Reproduce revised v6's disjoint holdout inputs; never overwrite existing cases."""
import json
import random
from benchmark import ROOT, generate, write, cost
from local_judge import judge

folder = ROOT / 'benchmarks/v6-revised-holdout'
folder.mkdir(exist_ok=True)
configs = [(160, 'windows'), (225, 'dense'), (320, 'random'), (450, 'windows'),
           (500, 'low-gain'), (330, 'clusters'), (125, 'tight'), (280, 'risk-conflict')]
rows = []
for index, (n, family) in enumerate(configs):
    seed = 20261210100 + index
    base_family = 'random' if family in ('clusters', 'risk-conflict', 'low-gain') else family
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
    if n == 450:
        d['agents'] = [(q, 0 if u % 3 == 0 else o, pi, po)
                       for u, (q, o, pi, po) in enumerate(d['agents'])]
        d['B'] = int(cost(d, witness) * 1.05)
    path = folder / f'{n:03}-{family}.in'
    assert not path.exists(), f'Refusing to overwrite {path}'
    write(d, path)
    text = ' '.join(str(u + 1) for u in witness) + '\n'
    path.with_suffix('.witness').write_text(text)
    assert judge(d, text)['valid']
    rows.append(dict(path=str(path.relative_to(ROOT)), seed=seed, n=n, family=family))
(folder / 'manifest.json').write_text(json.dumps(rows, indent=2))
