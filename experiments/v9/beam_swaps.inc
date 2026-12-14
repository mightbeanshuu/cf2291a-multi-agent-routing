      // Swaps cross fixed-position barriers without displacing middle agents.
      // This neighborhood is absent from the order-preserving relocation beam.
      ll middleO=0,middleP=0;array<uint64_t,8> cross{};
      int front=order[k];cross[front/64]|=1ULL<<(front%64);
      int swapRange=getenv("ROUTE_SWAP_RANGE")?atoi(getenv("ROUTE_SWAP_RANGE")):48;
      swapRange=clamp(swapRange,0,128);
      for(int dist=1;dist<swapRange&&step+dist<n;dist++){
       int j=k+(backward?-dist:dist),a=order[j];
       bool ok=l[a]<=k&&k<=r[a]&&l[front]<=j&&j<=r[front];
       if(ok&&m){
        const auto& needA=backward?successorBits[a]:predecessorBits[a];
        const auto& needFront=backward?predecessorBits[front]:successorBits[front];
        for(int w=0;w<(n+63)/64;w++){
         uint64_t all=cross[w]|(w==a/64?1ULL<<(a%64):0);
         if((needA[w]&cross[w])||(needFront[w]&all)){ok=false;break;}
        }
       }
       if(ok){
        int lo=min(k,j),hi=max(k,j),left=order[lo],right=order[hi];
        Eval z=state.e;
        z.c+=(o[right]-o[left])*middleP+(pin[left]-pin[right])*middleO+o[right]*pin[left]-o[left]*pin[right];
        if(z.c<=B){
         int indices[4]={lo-1,lo,hi-1,hi};int previous=-2;
         auto newNode=[&](int t){return t==lo?right:t==hi?left:node(t);};
         for(int t:indices){if(t==previous||t<0||t>=n-1)continue;previous=t;
          z.g+=s(newNode(t),newNode(t+1))-s(node(t),node(t+1));
          z.e+=rr(newNode(t),newNode(t+1))-rr(node(t),node(t+1));
         }
         uint64_t hash=(state.hash-nodeHash[front]+(nodeHash[front]-nodeHash[a])*power[dist])*invBase;
         uint64_t key=hash^(nodeHash[a]*base);
         double merit=alpha*z.g-LAMR*.002*z.e-LAMC*double(z.c)/B;
         int bucket=int((key^(key>>32))&uint64_t(tableSize-1));
         while(proposalIndex[bucket]>=0&&proposalKey[bucket]!=key)bucket=(bucket+1)&(tableSize-1);
         int index=proposalIndex[bucket];
         if(index<0){proposalIndex[bucket]=int(proposals.size());proposalKey[bucket]=key;proposals.push_back({parent,j,0,z,merit,hash,key});}
         else if(merit>proposals[index].merit)proposals[index]={parent,j,0,z,merit,hash,key};
         trials++;legal++;beamTrials++;
        }
       }
       middleO+=o[a];middleP+=pin[a];cross[a/64]|=1ULL<<(a%64);
      }
