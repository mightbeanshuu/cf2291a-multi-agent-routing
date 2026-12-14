from pathlib import Path
import subprocess, sys
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
base=(ROOT/'claude-v8/compact/c5.cpp').read_text()
for name,header in [('base',None),('both','backup-fast.h'),('incoming','backup-in.h')]:
    s=base if header is None else (HERE/header).read_text()+base[base.index('typedef unsigned long long ull;'):]
    s=s.replace('auto elapsed=[&](){double wall=', 'const double clockScale=getenv("ROUTE_CLOCK")?atof(getenv("ROUTE_CLOCK")):1;\nauto elapsed=[&](){double wall=')
    s=s.replace('return max(processCpuSeconds()-cpu0,wall*limit/wallCap);','return clockScale*max(processCpuSeconds()-cpu0,wall*limit/wallCap);')
    if header:
        side=3 if name=='both' else 1
        s=s.replace('int main(){',f'int main(){{fbBackup=getenv("DB_WEIGHT")?atof(getenv("DB_WEIGHT")):.25;fbBackupSide={side};')
    src=HERE/f'full-{name}-raw.cpp'
    src.write_text(s)
    target=HERE/f'full-{name}.cpp'
    subprocess.run([sys.executable,str(ROOT/'claude-v8/speed/r4/build_sc.py'),str(src),str(target),'c922-'+name],check=True)
    subprocess.run(['clang++','-std=c++17','-O2',str(target),'-o',str(HERE/f'full-{name}')],check=True)
