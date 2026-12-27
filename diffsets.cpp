// Count distinct positive-difference sets of subsets of {0,...,P-1} (WLOG 0 in A).
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <unordered_set>
#include <vector>
#include <cmath>
using namespace std;

int main(int argc, char** argv) {
    int Pmax = argc > 1 ? atoi(argv[1]) : 24;
    for (int P = 1; P <= Pmax; P++) {
        uint64_t nsub = 1ULL << (P - 1);           // subsets of {1,...,P-1} adjoined to 0
        unordered_set<uint64_t> S;
        S.reserve(1 << 16);
        for (uint64_t t = 0; t < nsub; t++) {
            uint64_t A = (t << 1) | 1ULL;          // bit i = element i in A
            uint64_t D = 0;
            uint64_t bits = A;
            while (bits) { int a = __builtin_ctzll(bits); bits &= bits - 1; D |= A >> a; }
            S.insert(D & ~1ULL);
        }
        double half = pow(2.0, P / 2.0);
        printf("P=%2d subsets=%llu distinct_diff_sets=%zu  /2^(P/2)=%.4f\n",
               P, (unsigned long long)nsub, S.size(), S.size() / half);
        fflush(stdout);
    }
    return 0;
}
