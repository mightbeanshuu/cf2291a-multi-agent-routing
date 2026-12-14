      // Exchange equal-length separated groups, preserving links inside them.
      // Middle positions stay fixed, so tight windows do not block this move.
      ll crossedO=0,crossedP=0;array<uint64_t,8> crossed{};
      int range=getenv("ROUTE_SWAP_RANGE")?atoi(getenv("ROUTE_SWAP_RANGE")):32;
      range=clamp(range,0,128);if(sparseGain)range=0;
      for(int dist=1;dist<range&&step+dist<n;dist++){
       int before=k+(backward?1-dist:dist-1),bnode=order[before];
       crossedO+=o[bnode];crossedP+=pin[bnode];crossed[bnode/64]|=1ULL<<(bnode%64);
       int j=k+(backward?-dist:dist);ll of=0,pf=0,oa=0,pa=0;
       uint64_t change=0;array<uint64_t,8> frontBits{},chosenBits{};
       for(int length=1;length<=2&&length<=dist&&step+dist+length<=n;length++){
        int offset=length-1,fp=k+(backward?-offset:offset),ap=j+(backward?-offset:offset);
        int f=order[fp],a=order[ap];
        of+=o[f];pf+=pin[f];oa+=o[a];pa+=pin[a];
        frontBits[f/64]|=1ULL<<(f%64);chosenBits[a/64]|=1ULL<<(a%64);
        change+=(nodeHash[a]-nodeHash[f])*(power[offset]-power[dist+offset]);
        bool ok=true;
        for(int t=0;t<length;t++){
         int x=k+(backward?-t:t),y=j+(backward?-t:t),u=order[x],v=order[y];
         if(y<l[u]||y>r[u]||x<l[v]||x>r[v]){ok=false;break;}
         if(m){const auto& reqChosen=backward?successorBits[v]:predecessorBits[v];
          const auto& reqFront=backward?predecessorBits[u]:successorBits[u];
          for(int w=0;w<(n+63)/64;w++){
           if((reqChosen[w]&crossed[w])||
              (reqFront[w]&((crossed[w]&~frontBits[w])|chosenBits[w]))){ok=false;break;}
          }
         }
        }
        if(!ok)continue;
        ll middleO=crossedO-of,middleP=crossedP-pf;
        ll oleft=backward?oa:of,pleft=backward?pa:pf;
        ll oright=backward?of:oa,pright=backward?pf:pa;
        Eval z=state.e;z.c+=(oright-oleft)*middleP+(pleft-pright)*middleO+oright*pleft-oleft*pright;
        if(z.c>B)continue;
        int lo=backward?j-length+1:k,hi=backward?k-length+1:j;
        auto newNode=[&](int t){return t>=lo&&t<lo+length?node(t+hi-lo):t>=hi&&t<hi+length?node(t-hi+lo):node(t);};
        int indices[4]={lo-1,lo+length-1,hi-1,hi+length-1},previous=-2;
        for(int t:indices){if(t==previous||t<0||t>=n-1)continue;previous=t;
         z.g+=s(newNode(t),newNode(t+1))-s(node(t),node(t+1));
         z.e+=rr(newNode(t),newNode(t+1))-rr(node(t),node(t+1));
        }
        uint64_t hash=(state.hash+change-nodeHash[order[j]])*invBase;
        uint64_t key=hash^(nodeHash[order[j]]*base);
        double merit=alpha*z.g-LAMR*.002*z.e-LAMC*double(z.c)/B;
        int bucket=int((key^(key>>32))&uint64_t(tableSize-1));
        while(proposalIndex[bucket]>=0&&proposalKey[bucket]!=key)bucket=(bucket+1)&(tableSize-1);
        int index=proposalIndex[bucket];
        if(index<0){proposalIndex[bucket]=int(proposals.size());proposalKey[bucket]=key;proposals.push_back({parent,j,-length,z,merit,hash,key});}
        else if(merit>proposals[index].merit)proposals[index]={parent,j,-length,z,merit,hash,key};
        trials++;legal++;beamTrials++;
       }
      }
