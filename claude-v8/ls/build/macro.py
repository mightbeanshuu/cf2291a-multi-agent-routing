import re
from minify import minify
REPS=[(r'\bfor\(int ','Xf','for(int'),(r'\bvector<','Xv','vector'),(r'\bdouble\b','Xd','double'),(r'\(size_t\)','Xz','(size_t)'),(r'\bcontinue;','Xk','continue;'),(r'\bconst\b','Xc','const'),(r'\breturn\b','Xr','return'),(r'\buint64_t\b','Xu','uint64_t')]
def compress(src):
    lines=src.split('\n')
    last=max(i for i,x in enumerate(lines) if x.startswith('#include') or x.startswith('#endif'))
    head='\n'.join(lines[:last+1]);body='\n'.join(lines[last+1:])
    for _,name,_ in REPS: assert not re.search(r'\b'+name+r'\b',src),name
    # split body into string literals and code
    parts=re.split(r'("(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\')',body)
    out=[]
    for i,pt in enumerate(parts):
        if i%2==1: out.append(pt);continue
        # skip preprocessor lines inside code chunk
        segs=pt.split('\n');res=[]
        for sg in segs:
            if sg.startswith('#'): res.append(sg);continue
            for pat,name,_ in REPS: sg=re.sub(pat,' '+name+(' <' if pat.endswith('<') else ' '),sg)
            res.append(sg)
        out.append('\n'.join(res))
    defs='\n'.join('#define %s %s'%(name,val) for _,name,val in REPS)
    return minify(head+'\n'+defs+'\n'+''.join(out))
