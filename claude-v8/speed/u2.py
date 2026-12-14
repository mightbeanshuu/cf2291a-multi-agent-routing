# allocate the per-call beam buffers without zero-filling (W is the controller's 3x capacity; most of it is never touched)
import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('#include <vector>\nusing namespace std;','#include <vector>\n#include <memory>\nusing namespace std;')
rep('vector<int> hp((size_t)n*W);vector<short> ha((size_t)n*W);','unique_ptr<int[]> hp(new int[(size_t)n*W]);unique_ptr<short[]> ha(new short[(size_t)n*W]);')
rep('vector<Pr> props;vector<double> pm;props.resize((size_t)W*min(n,D2+8));pm.resize((size_t)W*min(n,D2+8));','size_t pcap=(size_t)W*min(n,D2+8);unique_ptr<Pr[]> props(new Pr[pcap]);unique_ptr<double[]> pm(new double[pcap]);')
rep('if(np+n>props.size()){props.resize(2*(np+n));pm.resize(2*(np+n));}Pr*PP=props.data();double*PM=pm.data();','if(np+n>pcap){pcap=2*(np+n);Pr*a=new Pr[pcap];double*b=new double[pcap];memcpy(a,props.get(),np*sizeof(Pr));memcpy(b,pm.get(),np*8);props.reset(a);pm.reset(b);}Pr*PP=props.get();double*PM=pm.get();')
rep('vector<uint8_t> xB,yB;vector<float> xF,yF;vector<double> xD,yD;','unique_ptr<uint8_t[]> xB,yB;unique_ptr<float[]> xF,yF;unique_ptr<double[]> xD,yD;')
rep('if(inc){xB.resize((size_t)W*AB);yB.resize((size_t)W*AB);xF.resize((size_t)W*n);yF.resize((size_t)W*n);xD.resize((size_t)W*2);yD.resize((size_t)W*2);}','if(inc){xB.reset(new uint8_t[(size_t)W*AB]);yB.reset(new uint8_t[(size_t)W*AB]);xF.reset(new float[(size_t)W*n]);yF.reset(new float[(size_t)W*n]);xD.reset(new double[(size_t)W*2]);yD.reset(new double[(size_t)W*2]);}')
for v in ['xB','xF','yB','yF','xD','yD']:
    s=s.replace(v+'.data()',v+'.get()')
open(sys.argv[2],'w').write(s)
