from pathlib import Path
r=Path(__file__).resolve().parent
for name in ['current-baseline','smooth-full']:
 s=(r/(name+'.cpp')).read_text();needle='const double cpu0=processCpuSeconds(),wallCap=limit*1.4;'
 assert s.count(needle)==1;s=s.replace(needle,needle+'const double cpuScale=getenv("ROUTE_CPU_SCALE")?atof(getenv("ROUTE_CPU_SCALE")):2.59;')
 needle='return max(processCpuSeconds()-cpu0,wall*limit/wallCap);';assert s.count(needle)==1;s=s.replace(needle,'return cpuScale*max(processCpuSeconds()-cpu0,wall*limit/wallCap);')
 (r/(name+'-scaled.cpp')).write_text(s)
p=r/'full_compare.py';s=p.read_text().replace("ap.add_argument('--candidate',default='smooth-full');","ap.add_argument('--baseline',default='current-baseline');ap.add_argument('--candidate',default='smooth-full');").replace("names=['current-baseline',args.candidate]", "names=[args.baseline,args.candidate]");p.write_text(s)
