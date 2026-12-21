from pathlib import Path
import sys,subprocess
name=sys.argv[1]
s=Path('stack/stackr.cpp').read_text()
def sub(a,b,count=1):
 global s
 assert s.count(a)==count,(s.count(a),a)
 s=s.replace(a,b)
def before(a,b):sub(a,b+a)
def after(a,b):sub(a,a+b)
for opt in sys.argv[2:]:exec(Path('contour/'+opt+'.py').read_text())
d=Path('contour')/name
src=d.with_suffix('.cpp')
src.write_text(s)
subprocess.run(['clang++','-O2','-std=c++20','-w',str(src),'-o',str(d)],check=True)
