from pathlib import Path
HERE=Path(__file__).resolve().parent
source=(HERE/'retro-full.cpp').read_text()
source=source.replace('atoi(getenv("ROUTE_RETRO")):4;', 'atoi(getenv("ROUTE_RETRO")):(spIid?0:-2);')
(HERE/'retro-gated.cpp').write_text(source)
for name,s in [('baseline',(HERE.parent/'codex-918/current-baseline.cpp').read_text()),('retro-gated',source)]:
    (HERE/(name+'.cpp')).write_text(s)
    old='const double cpu0=processCpuSeconds(),wallCap=limit*1.4;'
    assert s.count(old)==1
    s=s.replace(old,old+'const double cpuScale=getenv("ROUTE_CPU_SCALE")?atof(getenv("ROUTE_CPU_SCALE")):2.59;')
    old='return max(processCpuSeconds()-cpu0,wall*limit/wallCap);'
    assert s.count(old)==1
    s=s.replace(old,'return cpuScale*max(processCpuSeconds()-cpu0,wall*limit/wallCap);')
    (HERE/(name+'-scaled.cpp')).write_text(s)
runner=(HERE.parent/'codex-918/full_compare.py').read_text()
runner=runner.replace("default='current-baseline'","default='baseline-scaled'")
runner=runner.replace("default='smooth-full'","default='retro-gated-scaled'")
runner=runner.replace("'c918-'","'c919-'").replace('experiments/codex-918','experiments/codex-919')
(HERE/'full_compare.py').write_text(runner)
