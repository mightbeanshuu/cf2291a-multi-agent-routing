from pathlib import Path
import subprocess,sys
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
base=(ROOT/'claude-v8/compact/c5.cpp').read_text()
name=sys.argv[1]
s=(HERE/f'{name}.h').read_text()+base[base.index('typedef unsigned long long ull;'):]
s=s.replace('auto elapsed=[&](){double wall=', 'const double clockScale=getenv("ROUTE_CLOCK")?atof(getenv("ROUTE_CLOCK")):1;\nauto elapsed=[&](){double wall=')
s=s.replace('return max(processCpuSeconds()-cpu0,wall*limit/wallCap);','return clockScale*max(processCpuSeconds()-cpu0,wall*limit/wallCap);')
init={'schedule':'fbSchedule=getenv("DB_WEIGHT")?atoi(getenv("DB_WEIGHT")):2;',
      'combined':'fbSchedule=2;fbVulnerability=getenv("DB_WEIGHT")?atof(getenv("DB_WEIGHT")):.5;fbVMode=0;',
      'vulnerability':'fbVulnerability=getenv("DB_WEIGHT")?atof(getenv("DB_WEIGHT")):1;fbVMode=getenv("DB_MODE")?atoi(getenv("DB_MODE")):0;'}[name]
s=s.replace('int main(){','int main(){'+init)
src=HERE/f'full-{name}-raw.cpp';src.write_text(s)
target=HERE/f'full-{name}.cpp'
subprocess.run([sys.executable,str(ROOT/'claude-v8/speed/r4/build_sc.py'),str(src),str(target),'c922-'+name],check=True)
subprocess.run(['clang++','-std=c++17','-O2',str(target),'-o',str(HERE/f'full-{name}')],check=True)
