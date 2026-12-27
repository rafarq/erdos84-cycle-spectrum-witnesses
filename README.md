# Erdős Problem 84: finite lower bounds from explicit graph witnesses

Let f(n) count the distinct sets of lengths of simple cycles realized by finite simple undirected graphs on n vertices. The following are lower bounds, not exact values.

| Number of vertices | Distinct verified cycle sets | Of those, contain length n |
| ---: | ---: | ---: |
| 19 | 39,516 | 10,299 |
| 20 | 72,897 | 17,632 |
| 21 | 135,980 | 31,873 |
| 22 | 255,276 | 57,071 |
| 23 | 478,333 | 103,790 |
| 24 | 897,689 | 186,002 |

These certificates prove finite statements only. They do not prove the open assertion f(n)/2^(n/2) → ∞, do not rule out any realizable cycle set, and do not improve the published asymptotic bounds. The first assertion in [Erdős Problem 84](https://www.erdosproblems.com/84), f(n)=o(2^n), is due to [Verstraëte](https://mathweb.ucsd.edu/~jverstra/numcyc.pdf) and was strengthened by [Nenadov](https://arxiv.org/abs/2501.09904).

## Reproduce the certificates

Use GCC or Clang with C++17 (compiler bit-operation intrinsics are used), Bash, Git and GNU `sha256sum`:

```sh
bash reproduce.sh 24
```

Pass 19 to reproduce only the first row or 24 for all rows. The script downloads the pinned public seed data, checks its hashes, runs the search, independently checks every final witness, and checks the hashes of the resulting certificate files. Generated data are written under `results/`; the hashes are in `CERTIFICATES.sha256`. No solver or Python package is needed. The generator and verifier are separate executables and share no code. The full run took roughly three minutes in testing, excluding the first download, and the six raw certificates together occupy about 253 MiB.

To check the published certificate without downloading the seeds or rerunning the search, unpack `R24.txt.xz` and verify it. That file contains all retained witnesses from the earlier orders. Filtering by the order in column 2 recovers their certificate files byte for byte:

```sh
mkdir -p results
xz -dc R24.txt.xz > results/R24.txt
for n in 19 20 21 22 23; do
  awk -v n="$n" '$2 <= n' results/R24.txt > "results/R$n.txt"
done
sha256sum -c CERTIFICATES.sha256
c++ -std=c++17 -O3 -o verify verify.cpp
for n in 19 20 21 22 23 24; do ./verify "$n" "results/R$n.txt"; done
```

The text certificate has one row per claimed spectrum: decimal mask, graph order, then zero or more unordered `u-v` edges. Bit L of the mask stands for cycle length L. An order below n is valid by adjoining isolated vertices. The verifier rejects repeated masks and malformed simple graphs and recomputes the complete spectrum, including the absence of every unlisted length.

## Why the verification proves the bounds

For every vertex s, run a subset dynamic program over subsets W whose minimum is s. Its state at W is the set P(W) of last vertices of simple paths starting at s and using precisely W. For W={s}, P(W)={s}. If w is a neighbor of any vertex in P(W), w>s and w is not in W, insert w into P(W∪{w}). This recurrence is exact: every insertion gives a simple path by extending one edge, and every longer simple path arises by extending its prefix. Iterate in order of subset size. For |W|≥3, record length |W| exactly when P(W) contains a neighbor of s. Such a path closes into a simple cycle, and deleting the closing edge of any simple cycle gives such a path rooted at its minimum. A graph that has already shown all possible cycle lengths needs no further search. Thus one successful row certifies its exact mask; distinct masks give the stated lower bound. This argument does not need the generator to find every possible witness.

## How witnesses were found

The seeds are the two witness families at order 18 from [Juan Rusakiewicz Serna's computation](https://github.com/jrusakie/erdos84-cycle-sets/tree/89c56565b718caa00890b8b071676b1b73431200), also linked by [OEIS A399654](https://oeis.org/A399654). We keep old masks and iteratively construct graphs with one more vertex. The first order uses both seed families; higher orders use one retained witness per mask. The search is deterministic but incomplete.

- Add a new vertex with a small set T of existing neighbors. Cycles avoiding the new vertex are unchanged. Every cycle containing it is a simple path in the original graph between two distinct members of T, closed with two new edges, so its length is the path length plus two. The generator computes those path lengths by direct traversal and unions the results. At order 19 it uses up to five neighbors; later orders use two or three.
- Subdivide a single edge, or at order 19 split a vertex into two adjacent vertices and redistribute its neighbors. The generator directly enumerates cycle lengths for these moves. Some seeds and splits are omitted to keep the search small. No completeness is claimed.

The upstream data, including previously known masks that are carried forward unchanged, are credited to Rusakiewicz Serna and earlier contributors. The upstream MIT notice accompanies this work in `UPSTREAM-LICENSE.txt`. Prior context: [Dunås](https://uu.diva-portal.org/smash/get/diva2:2077189/FULLTEXT01.pdf), [Botsford's November 2026 asymptotic constant-factor lower bound](https://zenodo.org/records/24356011/files/erdos_bound_paper.pdf), and [Davis's December 2026 results for restricted construction families](https://itsdavis.com/solved-conjectures/results/botsford-cycle-spectra/), the last of which reports no independent mathematical review. AI assisted with the search, implementation and write-up. The table is output from explicit certificate checking, not an estimate.

## Additional checks and a separate partial result

`independent_audit.cpp` is the separate review program. Its simple-cycle traversal independently checked the entire set of witnesses in each of the six certificates. `test_verifier.py` tests valid and invalid inputs to `verify.cpp` using another method that enumerates cyclic vertex orders on small graphs. These are reproducible checks, not human peer review.

[TILING.md](TILING.md) proves a separate bound: for each fixed total budget J of extra vertices, the edge-replacement construction using Botsford's two-terminal tiles realizes Θ_J(2^(n/2)) spectra. It allows unbounded total width and arbitrary positions of the charged tiles. `check_tilings.py` checks the explicit catalogues and verifies examples directly; the upper-bound argument is analytic and does not apply to arbitrary graphs or growing budgets.
