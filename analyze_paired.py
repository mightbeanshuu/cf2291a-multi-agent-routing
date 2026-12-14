#!/usr/bin/env python3
"""Summarize matched runs without mixing scores from unmatched seeds."""
import argparse
import json
import math
import statistics
from pathlib import Path

p = argparse.ArgumentParser()
p.add_argument('tag')
a = p.parse_args()
root = Path(__file__).resolve().parent
folder = root / 'results' / a.tag
manifest = json.loads((folder / 'manifest.json').read_text())
rows = json.loads((folder / 'report.json').read_text())
baseline, candidate = [c['name'] for c in manifest['configs']]
paired = {}
for row in rows:
    paired.setdefault((row['case'], row['seed']), {})[row['config']] = row
cases = {}
for (case, seed), pair in paired.items():
    if baseline not in pair or candidate not in pair:
        continue
    sample = {
        'seed': seed,
        'gain': pair[candidate]['official_score'] - pair[baseline]['official_score'],
        'valid': pair[candidate]['valid'] and pair[baseline]['valid'],
    }
    before, after = pair[baseline].get('metrics'), pair[candidate].get('metrics')
    if before and after and before['valid'] and after['valid'] and before['score'] > 0 and after['score'] > 0:
        qb, qa = before['Q'] + before['G'], after['Q'] + after['G']
        terms = dict(quality=math.log(qa / qb) if qb > 0 and qa > 0 else 0.0,
                     cost=-(after['cost'] - before['cost']) / before['budget'],
                     risk=-0.002 * (after['E'] - before['E']))
        assert abs(sum(terms.values()) - math.log(after['score'] / before['score'])) < 1e-8
        sample['log_score_contributions'] = terms
    cases.setdefault(case, []).append(sample)
details = []
for case, samples in cases.items():
    gains = [s['gain'] for s in samples]
    details.append(dict(case=case, mean_gain=statistics.mean(gains),
                        min_gain=min(gains), max_gain=max(gains), samples=samples))
details.sort(key=lambda x: x['mean_gain'])
timing = {}
for config in (baseline, candidate):
    selected = [r for r in rows if r['config'] == config]
    timing[config] = dict(runs=len(selected), valid=sum(r['valid'] for r in selected),
                          median_wall=statistics.median(r['wall'] for r in selected),
                          max_wall=max(r['wall'] for r in selected),
                          max_internal=max(r['telemetry']['seconds'] for r in selected))
result = dict(baseline=baseline, candidate=candidate, complete_pairs=sum(len(s) for s in cases.values()),
              timing=timing, cases=details)
(folder / 'analysis.json').write_text(json.dumps(result, indent=2) + '\n')
print(json.dumps(result, indent=2))
