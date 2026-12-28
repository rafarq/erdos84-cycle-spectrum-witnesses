// Gain in bits over 2^(m/2) from A = S u T, S subset [0,k) with 0 in S, T subset [m/2,m); larger m.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <unordered_set>
#include <cmath>
using namespace std;
int main(int argc,char**argv){
    int m = argc>1?atoi(argv[1]):32;
    int kmax = argc>2?atoi(argv[2]):4;
    int h=m/2;
    printf("m=%-3d",m);
    for(int k=1;k<=kmax;k++){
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
        printf("  k=%d gain=%.3f", k, log2((double)S.size())-m/2.0);
    }
    printf("\n");
    return 0;
}
