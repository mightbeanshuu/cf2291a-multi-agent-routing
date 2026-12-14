import re
from minify import minify
REPS=[(r'\bfor\(int ','Xf','for(int'),(r'\bvector<','Xv','vector'),(r'\bdouble\b','Xd','double'),(r'\(size_t\)','Xz','(size_t)'),(r'\bcontinue;','Xk','continue;'),(r'\bconst\b','Xc','const'),(r'\breturn\b','Xr','return'),(r'\buint64_t\b','Xu','uint64_t'),
 (r'\b__restrict\b','Xa','__restrict'),(r'\blong long\b','Xl','long long'),(r'\bbegin\b','Xb','begin'),(r'\bpush_back\b','Xp','push_back'),(r'\bfloat\b','Xg','float'),(r'\bbreak;','Xq','break;'),(r'\bstatic\b','Xs','static'),(r'\buint8_t\b','Xy','uint8_t'),(r'\bsize_t\b','Xt','size_t'),(r'\bauto\b','Xw','auto'),(r'\bbool\b','Xo','bool'),(r'\belapsed\b','Xe','elapsed')]
def compress(src):
    lines=src.split('\n')
    last=max(i for i,x in enumerate(lines) if x.startswith('#include') or x.startswith('#endif'))
    head='\n'.join(lines[:last+1]);body='\n'.join(lines[last+1:])
    for _,name,_ in REPS: assert not re.search(r'\b'+name+r'\b',src),name
    parts=re.split(r'("(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\')',body)
    out=[]
    for i,pt in enumerate(parts):
        if i%2==1: out.append(pt);continue
        segs=pt.split('\n');res=[]
        for sg in segs:
            if sg.startswith('#'): res.append(sg);continue
            for pat,name,_ in REPS: sg=re.sub(pat,' '+name+(' <' if pat.endswith('<') else ' '),sg)
            res.append(sg)
        out.append('\n'.join(res))
    defs='\n'.join('#define %s %s'%(name,val) for _,name,val in REPS)
    return minify(head+'\n'+defs+'\n'+''.join(out))
