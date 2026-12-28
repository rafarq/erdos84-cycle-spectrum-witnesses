// Exact counts of distinct difference sets for A = S u T, S in [0,k) with 0 in S, T in [m/2,m).
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <unordered_set>
#include <cmath>
using namespace std;
int main(int argc,char**argv){
    int m=argc>1?atoi(argv[1]):32, kmax=argc>2?atoi(argv[2]):6, h=m/2;
    for(int k=1;k<=kmax && k<=h;k++){
        unordered_set<uint64_t> S;
        uint64_t nS=1ULL<<(k-1), nT=1ULL<<h;
        for(uint64_t s=0;s<nS;s++){
            uint64_t Sm=(s<<1)|1ULL;
            for(uint64_t t=0;t<nT;t++){
                uint64_t A=Sm|(t<<h), D=0, bits=A;
                while(bits){ int a=__builtin_ctzll(bits); bits&=bits-1; D|=A>>a; }
                S.insert(D&~1ULL);
            }
        }
        printf("%d %d %llu %.6f\n", m, k, (unsigned long long)S.size(), log2((double)S.size())-m/2.0);
        fflush(stdout);
    }
    return 0;
}
