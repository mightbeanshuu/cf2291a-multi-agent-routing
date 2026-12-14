// Hungarian (min-cost assignment, e-maxx) on (n+1)x(n+1): node n = dummy (start/end). Returns reduced max-weights.
// Input Wm (n*n, maximise). Output Wr[u*n+v] = Wm - pu[u] - pv[v] (<= 0, approx). Also returns potentials.
void apDuals(const vector<double>& Wm, vector<double>& pu, vector<double>& pv){
    int N=n+1; const double INF=1e18;
    auto cost=[&](int i,int j)->double{ if(i==j) return 1e9; if(i==n||j==n) return 0.0; return -Wm[(size_t)i*n+j]; };
    vector<double> u(N+1,0), v(N+1,0), minv(N+1); vector<int> p(N+1,0), way(N+1,0); vector<char> used(N+1);
    for(int i=1;i<=N;i++){
        p[0]=i; int j0=0; fill(minv.begin(),minv.end(),INF); fill(used.begin(),used.end(),0);
        do{ used[j0]=1; int i0=p[j0], j1=0; double delta=INF;
            for(int j=1;j<=N;j++) if(!used[j]){ double cur=cost(i0-1,j-1)-u[i0]-v[j]; if(cur<minv[j]){ minv[j]=cur; way[j]=j0; } if(minv[j]<delta){ delta=minv[j]; j1=j; } }
            for(int j=0;j<=N;j++) if(used[j]){ u[p[j]]+=delta; v[j]-=delta; } else minv[j]-=delta;
            j0=j1; } while(p[j0]!=0);
        do{ int j1=way[j0]; p[j0]=p[j1]; j0=j1; } while(j0);
    }
    // min form: cost(i,j) >= u_i + v_j. max form: Wm <= -u_i - v_j
    pu.assign(n,0); pv.assign(n,0); for(int i=0;i<n;i++){ pu[i]=-u[i+1]; pv[i]=-v[i+1]; }
}
