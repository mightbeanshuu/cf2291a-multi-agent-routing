from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
s=(ROOT/'solver-v9-legal.cpp').read_text()
marker='       }\n      }\n     }\n     int keep=min(width,int(proposals.size()));'
assert s.count(marker)==1
s=s.replace(marker,'       }\n      }\n'+(ROOT/'experiments/v9/beam_swaps.inc').read_text()+'\n     }\n     int keep=min(width,int(proposals.size()));')
s=s.replace('while(tableSize<2*width*horizon*maxBlock)', 'while(tableSize<2*width*(horizon*maxBlock+128))')
s=s.replace('if(j>k)rotate(state.order.begin()+k,', 'if(len==0)swap(state.order[k],state.order[j]);\n      else if(j>k)rotate(state.order.begin()+k,')
s=s.replace('if(j<k)rotate(state.order.begin()+j-len+1,', 'if(len>0&&j<k)rotate(state.order.begin()+j-len+1,')
(ROOT/'solver-v9-swaps.cpp').write_text(s)
print('Built solver-v9-swaps.cpp')
