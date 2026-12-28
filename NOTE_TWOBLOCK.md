# What the two-block family buys over 2^(m/2): measurements

This is a short companion to the note on the hub–path reformulation of Erdős #84. It measures one specific question: does adding a small block of extra elements to the classical construction for distinct positive difference sets buy a factor that grows with m?

## Setup

Write d(m) for the number of distinct positive difference sets Δ(A) of subsets A of an interval of m integers. As recorded in the companion note, d(m) is the count that the hub–path construction reduces #84's second clause to, and it agrees with OEIS A067247.

The classical construction takes A = {0} ∪ T with T contained in the upper half of the interval. Its difference set determines T, because every element of T is a difference from 0 and every other difference is smaller than half the interval, so this family contributes exactly 2^(m/2) distinct difference sets for even m. That is where the 2^(m/2) of the problem comes from.

This note asks what happens when a second, lower block is added: A = S ∪ T with S ⊆ [0,k) containing 0 and T ⊆ [m/2, m), where 0 ≤ k ≤ m/2 and m is even. At k=1 this is the classical family. At k=m/2 it is all subsets, and the count is d(m) itself. Everything below is the exact number of distinct difference sets of this family, computed by exhaustive enumeration of all 2^(k−1)·2^(m/2) pairs (S,T); no sampling and no extrapolation. The quantity reported is the gain in bits over the classical count,

    g(m,k) = log2 #{ Δ(S ∪ T) } − m/2.

## The measurements

Gain in bits, by m and k, to three decimals from the exact counts:

    m       k=2     k=3     k=4     k=5     k=6     k=7     k=8     k=9
    16     0.629   1.155   1.640   2.024   2.299   2.550   2.673     -
    20     0.591   1.145   1.679   2.132   2.501   2.793   3.032     -
    24     0.539   1.087   1.642   2.119   2.557   2.931   3.230     -
    28     0.482   0.998   1.553   2.058   2.521   2.945   3.312     -
    32     0.425   0.897   1.432   1.940   2.429   2.867   3.276     -
    36     0.369   0.792   1.293   1.789   2.290   2.742   3.167   3.564
    40     0.316   0.688   1.147   1.620   2.115     -       -       -
    44     0.267   0.590   1.002   1.442   1.919     -       -       -
    48     0.224   0.498   0.862     -       -       -       -       -

Three features.

First, for every fixed k the gain decreases as m grows over the whole range where the row extends. For k ≥ 4 the row first rises to an interior maximum and then falls; for k=2 and k=3 the maximum sits at m=16, the edge of the table, so for those two the peak is not visible and only the decay is. Fitting a power law between m=32 and m=48 gives decay exponents 1.58, 1.45 and 1.25 for k=2,3,4, and 0.93 and 0.88 for k=5,6 over the shorter windows m=32 to 44 and m=36 to 44. The exponent is not stable in k, so there is no single clean law here, but the decay itself is unambiguous in every fixed-k row: a bounded block of extra elements gives no persistent advantage over 2^(m/2).

Second, taking k to grow with m does not produce growth at the sizes measured. The gains at k = ⌈log2 m⌉ are 1.640 (m=16), 2.132 (20), 2.119 (24), 2.058 (28), 1.940 (32), 2.290 (36), 2.115 (40), 1.919 (44); at k = ⌊√m⌋ they are 1.640, 1.679, 1.642, 2.058, 1.940, 2.290, 2.115, 1.919. The two regimes differ only at m=20 and m=24, where ⌈log2 m⌉ = 5 and ⌊√m⌋ = 4. Both stay near 2 bits without a trend: each increment of k adds about 0.35 bits and the decay within a band removes about as much.

Third, the gain at k = m/4 does keep growing, with decaying increments: 1.098 (m=12, k=3), 1.640 (16, 4), 2.132 (20, 5), 2.557 (24, 6), 2.945 (28, 7), 3.276 (32, 8), 3.564 (36, 9), with increments 0.542, 0.492, 0.425, 0.388, 0.331, 0.288 per four steps of m. Fitting those increments to a power law gives an exponent between 0.56 and 0.7 depending on the window, and any exponent below 1 would mean the increments sum to infinity; fitting them geometrically gives a limit near 5.8 bits, that is a ratio near 55. The two fits point in opposite directions, so this row does not choose between the readings either.

## What this suggests, and what it does not say

It does not decide whether d(m)/2^(m/2) is bounded. The gain g(m,k) is monotone in k, and d(m) is the diagonal member k = m/2 of this family. If the gain at k = m/2 converges as m grows, then d(m)/2^(m/2) is bounded, which is what a claimed Θ(2^(m/2)) theorem asserts, and the hub–path route does not settle #84. If the gain at k = m/2 diverges, then d(m)/2^(m/2) is unbounded and the second clause of #84 is true. The measurements in this note are at k = ⌈log2 m⌉, k = ⌊√m⌋ and k = m/4; none of them is at the diagonal, so none of them settles that question.

What the measurements do suggest is where the excess comes from: not from a bounded or logarithmically growing extra block, whose gain decays or plateaus, but from the regime where the block is proportional to m. Since d(m) is itself the k = m/2 member of the family, the observed growth of d(m)/2^(m/2) (37.24 at m=33) is a statement about the proportional regime alone.

## The diameter decomposition

Let e(n) be the number of distinct difference sets of sets of diameter exactly n, that is, with min 0 and max n. Every difference set with at least one element has a diameter, so

    d(m) = 1 + Σ_{n=1}^{m−1} e(n),

the 1 counting the empty difference set. This was checked against the independently computed values of d(m) at m=24 (64,733) and m=26 (159,165) and matches in both cases. It is also the quantity a per-diameter O(2^(n/2)) bound would control, and it can be computed exactly for n ≤ 26:

    e(n)/2^(n/2) = 1.000, 1.500, 2.328, 3.844, 5.994, 9.100, 11.051
    at n        = 4,     8,     12,    16,    20,    24,    26.

The increments of log2 e(n) − n/2 alternate with the parity of n around a mean of 0.147 per step, again without a clear decay. Two consequences follow. Any per-diameter bound of the shape O(2^(n/2)) needs a constant of at least 11 at n=26, and the full count needs at least 37 at m=33. And if those increments held at 0.147 without decaying, then e(n)/2^(n/2) would grow exponentially, hence so would d(m)/2^(m/2) (since d(m) ≥ e(m−1)), and the second clause of #84 would be true.

## Reproduction

- `twoblock4.cpp m kmax` prints the exact count and the gain for k = 1…kmax at one m.
- `twoblock2.cpp m` and `twoblock3.cpp m kmax` print the same quantities as a grid or a row.
- `diameter.cpp n` prints e(n) and its ratio to 2^(n/2) for n ≤ 26.

All are exhaustive enumerations. The largest run reported here is k=6 at m=44, which enumerates 32·2^22 pairs.
