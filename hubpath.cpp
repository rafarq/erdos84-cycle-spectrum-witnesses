// Count distinct cycle spectra of hub-over-path graphs directly from the graphs.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <unordered_set>
using namespace std;
static int n; static uint32_t adj[24]; static uint64_t cur;
static void dfs(int s,int v,uint32_t seen,int len){
    uint32_t nb=adj[v];
    while(nb){ int u=__builtin_ctz(nb); nb&=nb-1u;
        if(u==s){ if(len>=3) cur|=1ULL<<len; }
        else if(u>s && !((seen>>u)&1u)) dfs(s,u,seen|(1u<<u),len+1); }
}
int main(int argc,char**argv){
    for(int P=2; P<=(argc>1?atoi(argv[1]):14); P++){
        n=P+1; unordered_set<uint64_t> S;
        for(uint64_t A=0; A<(1ULL<<P); A++){
            for(int i=0;i<n;i++) adj[i]=0;
            for(int i=1;i<P;i++){ adj[i]|=1u<<(i+1); adj[i+1]|=1u<<i; }
            for(int j=0;j<P;j++) if(A>>j&1){ int v=j+1; adj[0]|=1u<<v; adj[v]|=1u; }
            cur=0; for(int s=0;s<n;s++) dfs(s,s,1u<<s,1);
            S.insert(cur);
        }
        printf("P=%2d n=%2d marked_sets=%llu distinct_spectra=%zu  2^(n/2)=%.1f ratio=%.3f\n",
               P,n,(unsigned long long)(1ULL<<P),S.size(),(double)(1ULL<<(n/2)),S.size()/(double)(1ULL<<(n/2)));
        fflush(stdout);
    }
    return 0;
}
