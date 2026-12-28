// e(n): distinct difference sets of A subset [0,n] with min 0 and max n (diameter exactly n).
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <unordered_set>
#include <cmath>
using namespace std;
int main(int argc,char**argv){
    int nmax = argc>1?atoi(argv[1]):24;
    for(int n=1;n<=nmax;n++){
        unordered_set<uint64_t> S;
        uint64_t mid = 1ULL<<(n-1);           // interior subsets
        for(uint64_t t=0;t<mid;t++){
            uint64_t A = (t<<1) | 1ULL | (1ULL<<n);   // bits 0 and n set
            uint64_t D=0, bits=A;
            while(bits){ int a=__builtin_ctzll(bits); bits&=bits-1; D|=A>>a; }
            S.insert(D&~1ULL);
        }
        printf("n=%2d e(n)=%8zu  e(n)/2^(n/2)=%8.3f  log2 e(n)/n=%.4f\n", n, S.size(),
               S.size()/pow(2.0,n/2.0), log2((double)S.size())/n);
        fflush(stdout);
    }
    return 0;
}
