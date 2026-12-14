import sys
src=open(sys.argv[1]).read().split('\n')
out=[]
for line in src:
    s=line.strip()
    if s.startswith('#'):
        out.append(line); continue
    depth_par=0; cur=''; i=0; ind=0
    res=[]
    n=len(line)
    instr=None
    while i<n:
        c=line[i]
        if instr:
            cur+=c
            if c=='\\': cur+=line[i+1]; i+=2; continue
            if c==instr: instr=None
            i+=1; continue
        if c in '"\'':
            instr=c; cur+=c; i+=1; continue
        if c=='/' and i+1<n and line[i+1]=='/':
            cur+=line[i:]; break
        if c=='(': depth_par+=1
        if c==')': depth_par-=1
        cur+=c
        if depth_par==0 and c in ';{}':
            res.append(cur); cur=''
        i+=1
    if cur.strip(): res.append(cur)
    out.extend(r.strip() for r in res if r.strip())
# simple indentation
ind=0; fin=[]
for r in out:
    if r.startswith('#'): fin.append(r); continue
    if r.startswith('}'): ind=max(0,ind-1)
    fin.append('  '*ind+r)
    ind+=r.count('{')-r.count('}') + (1 if r.startswith('}') else 0)
    ind=max(ind,0)
open(sys.argv[2],'w').write('\n'.join(fin)+'\n')
