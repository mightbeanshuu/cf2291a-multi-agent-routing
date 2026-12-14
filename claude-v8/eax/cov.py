import sys
pop=[list(map(int,l.split())) for l in open(sys.argv[1]) if l.strip()]
def edges(p): return set(zip([0]+p,p+[0]))
U=set();
for p in pop: U|=edges(p)
for f in sys.argv[2:]:
    q=list(map(int,open(f).read().split()))
    e=edges(q); print(f, "edges in pop union: %d/%d"%(len(e&U),len(e)), "best seed common: %d"%max(len(e&edges(p)) for p in pop))
