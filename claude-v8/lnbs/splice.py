#!/usr/bin/env python3
"""splice.py ORDER MAPFILE SUBOUT NEWORDER"""
import sys
od=[int(x)-1 for x in open(sys.argv[1]).read().split()];mp=[int(x) for x in open(sys.argv[2]).read().split()]
ids,lo,hi=mp[:-2],mp[-2],mp[-1];so=[int(x)-1 for x in open(sys.argv[3]).read().split()]
od[lo:hi+1]=[ids[i] for i in so];open(sys.argv[4],'w').write(' '.join(str(v+1) for v in od)+'\n')
