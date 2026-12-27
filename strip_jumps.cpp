// Enumerate cycle spectra of width-two layered graphs with optional length-two jumps.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <unordered_set>
#include <algorithm>
using namespace std;

static int n, E;
static int eu[80], ev[80];
static uint32_t adj[16];
static uint64_t cur;

static void dfs(int s, int v, uint32_t seen, int len) {
    uint32_t nb = adj[v];
    while (nb) {
        int u = __builtin_ctz(nb);
        nb &= nb - 1u;
        if (u == s) { if (len >= 3) cur |= 1ULL << len; }
        else if (u > s && !((seen >> u) & 1u)) dfs(s, u, seen | (1u << u), len + 1);
    }
}

static uint64_t spectrum_of(uint64_t mask) {
    for (int i = 0; i < n; i++) adj[i] = 0;
    for (int e = 0; e < E; e++) if ((mask >> e) & 1ULL) { adj[eu[e]] |= 1u << ev[e]; adj[ev[e]] |= 1u << eu[e]; }
    cur = 0;
    for (int s = 0; s < n; s++) dfs(s, s, 1u << s, 1);
    return cur;
}

int main(int argc, char** argv) {
    if (argc < 5) { fprintf(stderr, "usage: %s m jumpspec(-|i,j,..) mode(all|N) outfile\n", argv[0]); return 1; }
    int m = atoi(argv[1]);
    n = 2 * m;
    vector<pair<int,int>> ed;
    for (int i = 0; i < m; i++) ed.push_back({2*i, 2*i+1});
    for (int i = 0; i + 1 < m; i++) for (int x = 0; x < 2; x++) for (int y = 0; y < 2; y++) ed.push_back({2*i+x, 2*i+2+y});
    if (strcmp(argv[2], "-") != 0) {
        char buf[256]; strncpy(buf, argv[2], 255); buf[255] = 0;
        for (char* p = strtok(buf, ","); p; p = strtok(nullptr, ",")) {
            int i = atoi(p);
            if (i + 2 >= m) { fprintf(stderr, "jump interface %d out of range for m=%d\n", i, m); return 1; }
            for (int x = 0; x < 2; x++) for (int y = 0; y < 2; y++) ed.push_back({2*i+x, 2*i+4+y});
        }
    }
    E = (int)ed.size();
    for (int e = 0; e < E; e++) { eu[e] = ed[e].first; ev[e] = ed[e].second; }
    if (E > 30) { fprintf(stderr, "too many edges: %d\n", E); return 1; }
    uint64_t total = 1ULL << E;
    bool all = strcmp(argv[3], "all") == 0;
    uint64_t lim = all ? total : strtoull(argv[3], nullptr, 10);
    if (lim > total) lim = total;
    unordered_set<uint64_t> S;
    S.reserve(4096);
    uint64_t seed = 0x9E3779B97F4A7C15ULL;
    for (uint64_t k = 0; k < lim; k++) {
        uint64_t mask;
        if (all) mask = k;
        else { seed ^= seed << 13; seed ^= seed >> 7; seed ^= seed << 17; mask = seed % total; }
        S.insert(spectrum_of(mask));
    }
    printf("m=%d n=%d edges=%d jumps=%s masks=%llu distinct=%zu ratio_to_2^%d=%.4f\n",
           m, n, E, argv[2], (unsigned long long)lim, S.size(), n/2, S.size() / (double)(1ULL << (n/2)));
    vector<uint64_t> v(S.begin(), S.end());
    sort(v.begin(), v.end());
    FILE* f = fopen(argv[4], "w");
    for (uint64_t x : v) fprintf(f, "%llx\n", (unsigned long long)x);
    fclose(f);
    return 0;
}
