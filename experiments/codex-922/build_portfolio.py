from pathlib import Path
import subprocess,sys
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
base=(ROOT/'claude-v8/compact/c5.cpp').read_text()
s=(HERE/'backup-packed.h').read_text()
a=base.index('static void fbFull(');b=base.index('template<class TU>',a)
original=base[a:b].replace('static void fbFull(','static void fbFullBase(').replace('static void fbUpd(','static void fbUpdBase(')
s=s.replace('static inline double bm(',original+'\nstatic inline double bm(',1)
s=s.replace('const int iw=(int)(fbBackup*1024+.5);const long long v=(long long)a*(1024-iw)+(long long)b*iw;\n    return v>=0?(int)((v+512)/1024):-(int)((-v+512)/1024);','const int v=3*a+b;return v>=0?(v+2)/4:-((-v+2)/4);')
s=s.replace('static void fbFull(const FBX&X,const uint64_t*__restrict pl,int minRank,short*__restrict G,double*d){','static void fbFull(const FBX&X,const uint64_t*__restrict pl,int minRank,short*__restrict G,double*d){if(fbBackup==0){fbFullBase(X,pl,minRank,G,d);return;}')
s=s.replace('static void fbUpd(const FBX&X,const uint64_t*__restrict pl,int t,short*__restrict G,double*d,bool outgoing){','static void fbUpd(const FBX&X,const uint64_t*__restrict pl,int t,short*__restrict G,double*d,bool outgoing){if(fbBackup==0){fbUpdBase(X,pl,t,G,d,outgoing);return;}')
s=s.replace('const bool inc=useH&&hardH&&fbInc;', 'const int NS=fbBackup>0?3*n:n;\nconst bool inc=useH&&hardH&&fbInc;')
s=s.replace('xF.resize((size_t)6*W*n);','xF.resize((size_t)2*W*NS);')
s=s.replace('z*3*n','z*NS').replace('z0*3*n','z0*NS')
s=s.replace('memcpy(lo+n,xF.data()+z0*NS+n,2*n*sizeof(short));','if(fbBackup>0)memcpy(lo+n,xF.data()+z0*NS+n,2*n*sizeof(short));')
s=s.replace('std::vector<short>check(3*X.n);','std::vector<short>check(3*X.n);')
s+='\n'+base[base.index('typedef unsigned long long ull;'):]
s=s.replace('int main(){','int main(){fbBackup=0;')
s=s.replace('auto elapsed=[&](){double wall=', 'const double clockScale=getenv("ROUTE_CLOCK")?atof(getenv("ROUTE_CLOCK")):1;\nauto elapsed=[&](){double wall=')
s=s.replace('return max(processCpuSeconds()-cpu0,wall*limit/wallCap);','return clockScale*max(processCpuSeconds()-cpu0,wall*limit/wallCap);')
s=s.replace('fbRd=rd;const double tr0=', 'fbBackup=(!spIid&&rd>0)?.25:0;fbRd=rd;const double tr0=')
src=HERE/'full-portfolio-raw.cpp';src.write_text(s)
target=HERE/'full-portfolio.cpp'
subprocess.run([sys.executable,str(ROOT/'claude-v8/speed/r4/build_sc.py'),str(src),str(target),'c922-portfolio'],check=True)
subprocess.run(['clang++','-std=c++17','-O2',str(target),'-o',str(HERE/'full-portfolio')],check=True)
(HERE/'backup-portfolio.h').write_text(s[:s.index('typedef unsigned long long ull;')])
(HERE/'backup-portfolio.cpp').write_text((HERE/'backup.cpp').read_text().replace('backup.h','backup-portfolio.h'))
