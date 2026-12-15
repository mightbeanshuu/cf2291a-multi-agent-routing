import sys
mp=open(sys.argv[1]).read().split('\n'); pre=[int(x) for x in mp[0].split()]; sub=[int(x) for x in mp[1].split()]
so=[int(x)-1 for x in open(sys.argv[2]).read().split()]
print(' '.join(str(u+1) for u in pre+[sub[j] for j in so]))
