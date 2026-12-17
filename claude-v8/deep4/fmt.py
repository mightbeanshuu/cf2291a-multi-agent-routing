#!/usr/bin/env python3
# fmt.py IN OUT : crude line splitter (newline after ; { } outside parens/strings), for perf source annotation only
import sys
out=[]
for line in open(sys.argv[1]):
    if line.lstrip().startswith('#'): out.append(line); continue
    depth=0;q=None;cur='';i=0
    while i<len(line):
        c=line[i];cur+=c
        if q:
            if c=='\\': cur+=line[i+1];i+=1
            elif c==q: q=None
        elif c in '"\'': q=c
        elif c=='(': depth+=1
        elif c==')': depth-=1
        elif depth==0 and c in ';{}': out.append(cur+'\n');cur=''
        i+=1
    if cur.strip(): out.append(cur if cur.endswith('\n') else cur+'\n')
open(sys.argv[2],'w').write(''.join(out))
