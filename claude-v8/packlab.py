import sys
from pathlib import Path
# usage: packlab.py NAME "A-variant" "B-variant" "C-variant" [TBASE]  -> releases/NAME/submission.cpp
name,a,b,c=sys.argv[1:5];tb=sys.argv[5] if len(sys.argv)>5 else '2.6';extra=sys.argv[6] if len(sys.argv)>6 else ''
root=Path(__file__).resolve().parent;src=(root/'lab.cpp').read_text();h=(root/'fb.h').read_text()
src=src.replace('#include "fb.h"',h)
head=f'// {name}: beam lab probe\n#define LAB_A {a}\n#define LAB_B {b}\n#define LAB_C {c}\n#define LAB_TBASE {tb}\n'+''.join('#define '+x.replace('=',' ')+'\n' for x in extra.split() if x)
out=root.parent/'releases'/name;out.mkdir(parents=True,exist_ok=True);(out/'submission.cpp').write_text(head+src);print(out/'submission.cpp')
