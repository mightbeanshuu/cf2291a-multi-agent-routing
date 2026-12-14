#!/usr/bin/env python3
"""Parse official per-test scores from results/official-*/protocol.txt (all formats)."""
import re, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
def parse(path):
    txt = Path(path).read_text(); d = {}
    for m in re.finditer(r'#(\d+):\s*OK[^\n]*?points\s+([\d.]+)', txt): d[int(m.group(1))] = float(m.group(2))
    if not d:
        for m in re.finditer(r'#(\d+)\s+([\d.]+)', txt): d[int(m.group(1))] = float(m.group(2))
    if not d:
        for m in re.finditer(r'(?:^|\|)\s*(\d+)\s+(\d+)\s+([\d.]+)', txt, re.M): d[int(m.group(1))] = float(m.group(3))
    return d
def load(name): return parse(ROOT/f'results/{name}/protocol.txt')
if __name__ == '__main__':
    names = sys.argv[1:] or ['official-v6','official-v6c','official-diagA-cost1.3','official-v8f-2.5','official-v8f-3.0']
    ds = [load(n) for n in names]
    print('test ' + ' '.join(f'{n[9:]:>10}' for n in names))
    for t in range(1, 26): print(f'{t:4} ' + ' '.join(f'{d.get(t, float("nan")):10.3f}' for d in ds))
    print('tot  ' + ' '.join(f'{sum(d.values()):10.3f}' for d in ds))
