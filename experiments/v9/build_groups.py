from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
s=(ROOT/'solver-v9-legal.cpp').read_text()
marker='       }\n      }\n     }\n     int keep=min(width,int(proposals.size()));'
assert s.count(marker)==1
s=s.replace(marker,'       }\n      }\n'+(ROOT/'experiments/v9/beam_groups.inc').read_text()+'\n     }\n     int keep=min(width,int(proposals.size()));')
s=s.replace('double deadline=limit-min(.12,limit*.08);int pass=0;', '''double deadline=limit-min(.12,limit*.08);int pass=0;
   int exchangeRange=getenv("ROUTE_SWAP_RANGE")?atoi(getenv("ROUTE_SWAP_RANGE")):32;
   exchangeRange=clamp(exchangeRange,0,128);if(sparseGain)exchangeRange=0;''')
s=s.replace('while(tableSize<2*width*horizon*maxBlock)', 'while(tableSize<2*width*(horizon*maxBlock+2*exchangeRange))')
s=s.replace('int range=getenv("ROUTE_SWAP_RANGE")?atoi(getenv("ROUTE_SWAP_RANGE")):32;\n      range=clamp(range,0,128);if(sparseGain)range=0;', 'int range=exchangeRange;')
s=s.replace('if(j>k)rotate(state.order.begin()+k,', '''if(len<0){for(int t=0;t< -len;t++)swap(state.order[k+(backward?-t:t)],state.order[j+(backward?-t:t)]);}
      else if(j>k)rotate(state.order.begin()+k,''')
s=s.replace('if(j<k)rotate(state.order.begin()+j-len+1,', 'if(len>0&&j<k)rotate(state.order.begin()+j-len+1,')
(ROOT/'solver-v9-groups2.cpp').write_text(s)
print('Built solver-v9-groups2.cpp')
