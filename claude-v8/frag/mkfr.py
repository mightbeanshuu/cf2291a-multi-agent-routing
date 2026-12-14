#!/usr/bin/env python3
# mkfr.py ORDER FRAC SEED OUT : randomly contract FRAC of the order's adjacent links into fragments of length <= 4
import sys, random
order = open(sys.argv[1]).read().split(); frac = float(sys.argv[2]); rng = random.Random(int(sys.argv[3]))
n = len(order); links = list(range(n - 1)); rng.shuffle(links)
want = int(round(frac * (n - 1))); on = [False] * (n - 1); got = 0
def runlen(i):  # length of run containing link i if switched on
    a = i
    while a > 0 and on[a - 1]: a -= 1
    b = i
    while b < n - 2 and on[b + 1]: b += 1
    return b - a + 2
for i in links:
    if got >= want: break
    on[i] = True
    if runlen(i) > 4: on[i] = False
    else: got += 1
frs = []; cur = [order[0]]
for i in range(n - 1):
    if on[i]: cur.append(order[i + 1])
    else:
        if len(cur) > 1: frs.append(cur)
        cur = [order[i + 1]]
if len(cur) > 1: frs.append(cur)
open(sys.argv[4], 'w').write(''.join(' '.join(f) + '\n' for f in frs))
print(n, want, got, len(frs), sum(len(f) for f in frs))
