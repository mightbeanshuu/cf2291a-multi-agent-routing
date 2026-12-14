import sys
# rec.py PLANTED OUT : share of planted adjacent pairs present in OUT, mean |pos diff|
a=list(map(int,open(sys.argv[1]).read().split()));b=list(map(int,open(sys.argv[2]).read().split()))
pa=set(zip(a,a[1:]));pb=set(zip(b,b[1:]));pos={x:i for i,x in enumerate(b)}
print('links %.3f posdiff %.1f'%(len(pa&pb)/len(pa),sum(abs(pos[x]-i) for i,x in enumerate(a))/len(a)))
