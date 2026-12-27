# Erdős #84: the hub–path reformulation and what the exact data say about it

Erdős Problem 84 asks about two things. Let f(n) be the number of distinct sets of cycle lengths realizable by a finite simple graph on n vertices. Verstraëte proved f(n)=o(2^n); the surviving question is whether f(n)/2^(n/2) → ∞ (Erdős–Faudree). The first clause is settled, the second is open.

This note does not prove anything about that question. It records three things: the exact reduction of one classical construction family to a finite counting problem, the exact values of that count that I recomputed and cross-checked, and a careful reading of the growth of the resulting ratio. The reduction itself is not mine; it is the standard analysis of Faudree's construction and is stated, for example, in the [working report on problem 84](https://erdosproblemaday.com/report/84) and on Davis's [difference-set page](https://itsdavis.com/solved-conjectures/results/botsford-cycle-spectra/differences/). The exact data below were recomputed from scratch, and the growth reading is the part that is new here.

## 1. The reduction

Let P_m be the path on vertices 0,…,m−1. Add one hub h joined to exactly the vertices of A ⊆ {0,…,m−1}, and call the result G_A. Deleting h leaves a tree, so every cycle of G_A uses h; a simple cycle uses exactly two hub edges, at a,b ∈ A, and between them the unique path in P_m. Its length is 1+|a−b|+1. Hence

    C(G_A) = { |a−b| + 2 : a,b ∈ A, a ≠ b } = Δ(A) + 2,

where Δ(A) is the set of positive differences of A. The map A ↦ C(G_A) is not injective, but it induces a bijection between the set of spectra of hub–path graphs on m+1 vertices and the set of positive difference sets of subsets of an m-element interval.

Write d(m) for the number of distinct sets Δ(A) over A ⊆ {0,…,m−1}. Then f(m+1) ≥ d(m), and

    f(n) ≥ d(n−1).

Consequently an unbounded-factor lower bound d(m) ≥ 2^(m/2)·ω(1) would settle the second clause of #84 affirmatively, while a uniform bound d(m) ≤ C·2^(m/2) would close this route without deciding the problem. So the second clause has a natural route that runs through a finite counting problem; it is one route among others, not the only one.

The closest published work of the same kind counts a different object: Alon, Granville and Ubis, [The number of sumsets in a finite field](https://web.math.princeton.edu/~nalon/PDFS/sumfp7.pdf), show that there are exactly 2^(p/2+o(p)) distinct sumsets A+B in F_p with both summands large, and 2^(p/3+o(p)) for A+A by Green and Ruzsa. Those are sumsets in a group with restricted summand sizes, not difference sets of subsets of an interval, and they do not settle anything here; they are the nearest published instance of the same counting question.

## 2. Exact values

I recomputed d(m) by exhaustive subset enumeration for m ≤ 24, using a bit-parallel difference-set computation (one shift-or per element of A), with 0 fixed in A by translation invariance. The values agree with OEIS [A067247](https://oeis.org/A067247), whose terms I quote only as an external data comparison; a separate Python implementation agreed up to m=12. A second program verified the spectrum identity of Section 1 directly by enumerating simple cycles of every hub–path graph for m ≤ 14 and counting distinct spectra, which reproduced the same values.

    m      1    2    3    4     5     6     7     8     9     10
    d(m)   1    2    4    6    10    16    25    39    63     99

    m     11    12    13    14     15     16     17     18     19      20
    d(m)  158   253   402   639   1021  1633  2617  4153  6633  10460

    m     21     22     23     24      25      26      27      28
    d(m)  16598 26146 41409 64733  102006  159165  249698  387515

    m      29      30      31       32       33
    d(m)  604769  933531 1451882  2232319  3451823

(m ≤ 24 recomputed here; 25 ≤ m ≤ 33 from the OEIS entry.)

## 3. What the data say about the ratio

    m     d(m)/2^(m/2)     log2 d(m)/m     E(m) = log2 d(m) − m/2
    8          2.438          0.6607              1.29
    12         3.953          0.6652              1.98
    16         6.379          0.6671              2.67
    19         9.161          0.6682              3.20
    24        15.804          0.6659              3.98
    28        23.652          0.6630              4.56
    33        37.244          0.6581              5.22

Three observations.

First, the ratio d(m)/2^(m/2) is 37.24 at m=33 and has been growing steadily. The step ratios d(m)/d(m−1) for m = 17,…,33 run 1.603, 1.587, 1.597, 1.577, 1.587, 1.575, 1.584, 1.563, 1.576, 1.560, 1.569, 1.552, 1.561, 1.544, 1.555, 1.538, 1.546: they decrease overall but alternate with the parity of m, because the increments E(m) − E(m−1) are larger at odd m. So d(m) grows like λ^m with λ near 1.55 at the top of the computed range, well above √2 ≈ 1.414.

Second, that step ratio is drifting down. Equivalently the increments E(m) − E(m−1) of the excess over m/2 are falling: 0.179 at m=12, 0.177 at m=16, 0.145 at m=24, 0.129 at m=33. A declining step ratio is automatic for any subexponential factor, so it rules out d(m) = 2^(cm) with c > 1/2 but discriminates nothing between 2^(m/2)·poly(m) and 2^(m/2)·2^(m^β) with β < 1. The discriminating statistic is how the increments fall. Under a 1/m law the increment at m=33 would be 0.065, not 0.129. Fitting a power law to the increments gives an exponent between roughly 0.3 and 0.5 depending on which window of m is used, and any exponent below 1 would mean the increments sum to infinity, that is, an unbounded ratio. The fit is crude, it depends on the window, and the tail it is fitted to is short, so this is a hint and not evidence.

Third, none of this separates the two readings. The exact values through m=33 are compatible with d(m) = Θ(2^(m/2)) with a large constant and a slowly decaying transient, and equally with d(m)/2^(m/2) growing without bound. What can be said is that no stabilization is visible at m=33 and that the ratio is already 37 times 2^(m/2); what cannot be said is which way the sequence will go. Any extrapolated constant or growth rate would be an artifact of the chosen window.

## 4. Relation to the claimed Θ(2^(m/2)) theorem

A self-published note by Davis states d(m) = Θ(2^(m/2)) ([Differences](https://itsdavis.com/solved-conjectures/results/botsford-cycle-spectra/differences/)), with the lower bound from zero plus an arbitrary subset of the upper half of the interval, and the upper bound from a stability argument for normalized difference sets. Its own review record states that these proofs have not had independent mathematical review ([review record](https://itsdavis.com/solved-conjectures/results/botsford-cycle-spectra/review/)). The exact data above do not contradict that claim. They do show that its constant must be at least 37.24 and that no stabilization is visible by m=33. Anyone relying on that claimed theorem for #84 should know that the constant is not small and that the numerical range does not yet exhibit the claimed rate.

A bounded ratio would close the hub–path route; it would not answer the second clause of #84 negatively, since other constructions remain. An unbounded ratio would settle that clause affirmatively. The two possibilities are therefore not symmetric in their consequences, and the data do not choose between them.

## 5. Length-two jumps, and what they do not show

A width-two layered strip has two vertices per level with edges inside a level and between consecutive levels. I extended the enumerator to allow edges between levels i and i+2 as well, and enumerated exhaustively for small numbers of levels:

- m=3 levels, all jumps present: 11 distinct spectra, the same 11 as the plain strip family on 6 vertices. Jumps add nothing there.
- m=4 levels, both jump interfaces, all 16,777,216 labelled graphs: 40 distinct spectra against 33 for the plain strip family. Five of the seven new spectra are not realized by any plain strip graph even on 10 vertices: {5,6,7}, {4,5,6,7}, {5,6,8}, {3,5,6,7,8}, {4,5,6,7,8}.
- m=5 levels with a single jump interface, 2,000,000 sampled graphs out of 33,554,432: 115 distinct spectra against 86 for the plain strip family, with 29 of them outside the 10-vertex strip spectra and 25 outside the sampled 12-vertex strip spectra.

Two things must be said precisely, because an earlier draft of this note got them wrong.

Plain strips already leave the single-hub class. The strip reduction sends a strip to a common-hub union of hub–path graphs, not to a single hub–path graph, and that is a real enlargement: of the 33 spectra of 4-level strips, eight are not spectra of any single hub–path graph on at most 8 vertices. The example {5,6} is a plain 10-vertex strip spectrum, and it is not a single-hub spectrum at any width: Δ(A) = {3,4} would need |A| ≥ 3, since two distinct differences need three elements, but then the largest difference is the sum of the other two and exceeds 4. So {5,6} is a common-hub union spectrum (it is Δ({0,3}) ∪ Δ({0,4}), shifted by two) that no single hub produces.

The jumps do take the family outside the plain-strip class, and that is the content of the three bullets. But they do not establish an escape from the class of common-hub unions: each of the five spectra above is itself such a union, since every one of its lengths minus two is a single positive difference, so it is the union of the corresponding two-element difference sets. The counting argument for unions of interval difference sets is the one covered by the block theorem, whose own status is that of an unreviewed proof. Nothing here gives an improvement over 2^(n/2); the jump family is recorded because it shows the strip skeleton has more reach than the plain reduction, and because it supplies a concrete test case for any future claim that a family escapes the interval-difference barrier.

## 6. What would settle the question

Two concrete targets.

- A construction with d(m) ≥ 2^(m/2)·ω(1), ideally with an explicit decoding of the extra factor. Since D(A) ⊇ A (after normalizing min A = 0), realizability of a candidate difference set D is the question whether some A ⊆ {0} ∪ D has Δ(A) = D, i.e. whether D contains a clique of its own difference graph covering all of D. That characterization is the natural starting point for a counting argument in either direction.
- An upper bound d(m) ≤ C·2^(m/2) with an explicit C, or an exact asymptotic constant. The data at m=33 require C ≥ 37.24, so any such proof must accommodate a large constant.

Extending the exact computation past m=33 needs a method better than enumerating 2^m subsets; a transfer over the possible difference patterns, or a canonical-form enumeration of the realizable D, is the obvious route.

## Reproduction

- `diffsets.cpp` recomputes d(m) by exhaustive subset enumeration (m ≤ 24 in seconds).
- `hubpath.cpp` verifies C(G_A) = Δ(A)+2 and the identity of the two counts by direct cycle enumeration (m ≤ 14).
- `strip_jumps.cpp` enumerates cycle spectra of width-two layered graphs with optional length-two jumps, exhaustively or by uniform sampling.
