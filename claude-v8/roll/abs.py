import sys,math
d=[]
for f in sys.argv[1:]:
    for l in open(f):
        w=l.split()
        if len(w)==3 and float(w[1])>0 and float(w[2])>0:d.append((w[0],100*(float(w[2])/float(w[1])-1)))
x=[v for _,v in d];n=len(x);m=sum(x)/n;se=(sum((v-m)**2 for v in x)/(n-1))**.5/n**.5
print('n %d  B vs A mean %+.3f %%  se %.3f  wins %d/%d'%(n,m,se,sum(v>0 for v in x),n))
print(' '.join('%s:%+.2f'%(a,v) for a,v in d))
