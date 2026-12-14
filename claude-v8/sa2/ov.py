import sys
def links(f):
    p=open(f).read().split(); return set(zip(p,p[1:]))
a=links(sys.argv[1])
for f in sys.argv[2:]:
    b=links(f); print('%s shares %.1f%%' % (f, 100*len(a&b)/len(a)))
