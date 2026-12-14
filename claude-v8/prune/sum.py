import sys,collections
d=collections.defaultdict(dict)
for fn in sys.argv[1:]:
  for l in open(fn):
    c,i,w,v=l.split();d[c][i]=float(v)
fam=lambda i:'C' if i.startswith(('Cc','Cg7','Cm')) else 'S' if i.startswith(('Ss','Sm')) else 'O' if i.startswith('Om') else None
base=next(iter(d))
for c in d:
  out=[]
  for F in 'CSO':
    ks=[i for i in d[c] if fam(i)==F and i in d[base]]
    if ks:
      s=sum(d[c][i] for i in ks);b=sum(d[base][i] for i in ks);w=sum(1 for i in ks if d[c][i]>d[base][i]+1e-9)
      out.append(f'{F}[{len(ks)}] {s:8.3f} ({100*(s-b)/b:+.2f}%, wins {w}/{len(ks)})')
  print(f'{c:22s} '+'  '.join(out))
