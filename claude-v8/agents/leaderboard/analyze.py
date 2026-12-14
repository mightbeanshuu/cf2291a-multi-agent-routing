import json, collections, statistics as st, sys
D = sys.argv[1] if len(sys.argv) > 1 else 'data'
subs = json.load(open(f'{D}/all_subs.json'))
rows = json.load(open(f'{D}/standings.json'))['result']['rows']
contest_start = 1796727600
best = {r['party']['members'][0]['handle']: r['points'] for r in rows}
rank = {r['party']['members'][0]['handle']: r['rank'] for r in rows}
by = collections.defaultdict(list)
for s in subs:
    by[s['author']['members'][0]['handle']].append(s)
for h in by: by[h].sort(key=lambda s: s['creationTimeSeconds'])
OURS = {401608640, 401598951, 401594756}
ours = [h for h in by if any(s['id'] in OURS for s in by[h])]

def scored(h): return [s for s in by[h] if s.get('points', 0) > 0]
top = sorted(best, key=lambda h: -best[h])
def bestsub(h):
    sc = scored(h)
    return max(sc, key=lambda s: s['points']) if sc else None
