// Gain in bits over 2^(m/2) from A = S u T, S subset [0,k) with 0 in S, T subset [m/2,m).
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <unordered_set>
#include <cmath>
using namespace std;
int main(int argc,char**argv){
    int kmax = argc>1?atoi(argv[1]):8;
    printf("m      ");
    for(int k=1;k<=kmax;k++) printf("k=%-7d",k);
    printf("\n");
    for(int m=12;m<=32;m+=4){
        int h=m/2;
        printf("m=%-4d ",m);
        for(int k=1;k<=kmax;k++){
            if(k>h){ printf("   --    "); continue; }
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
            printf("%9.2f", log2((double)S.size())-m/2.0);
        }
        printf("\n"); fflush(stdout);
    }
    return 0;
}
