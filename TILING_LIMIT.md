# Bounded-cost tiling spectra have parity limits

An extension of [the bounded-cost upper bound](TILING.md) for the tiling approach to Erdős Problem 84. This note concerns only the fixed-catalogue, fixed-cost graph family defined there. It does not assert a limit or upper bound for the unrestricted function f(n).

## Main statement

Start from a triangle and use either of Botsford's two finite catalogues of two-terminal edge-replacement tiles. The budget J is a fixed nonnegative integer. Let F_J(m) denote the number of distinct spectra attained with total width m−1 and total extra cost at most J. Thus each such graph has 2m+1+j vertices for some j≤J, and largest odd cycle length 2m+1. Then

    F_J(m)/2^(m−1) = c_J + O_J(ρ^m)

for some ρ<1 and finite c_J≥1. The constants c_J are computable by explicit finite truncations with an exponentially decaying error bound. Consequently, if A_J(n) counts the spectra of these tilings on at most n vertices (still with total extra cost at most J), there are limits of A_J(n)/2^(n/2) along each parity class, also with exponentially small errors. They are

    n odd:  2^(−3/2) Σ_{l≥0} 2^(−l) c_min(J,2l),
    n even: 2^(−2)   Σ_{l≥0} 2^(−l) c_min(J,2l+1).

These are formulas for the two parity classes; we do not claim the values are unequal for every J. The statement also holds for any fixed finite catalogue with the two ordinary tiles and with **only** those two tiles at cost zero. In particular no zero-cost final-only tile is allowed. Tile widths and offsets are bounded because the catalogue is finite; the total width is unrestricted.

## Step 1: Saturation away from the upper boundary, including the short lengths

Use the odd label set Y⊆[1,m], with m∈Y, and the shifted even-offset set Z as in TILING.md. For a tile i, p_i is the sum of widths of tiles added after it; its odd labels belong to [p_i+1,p_i+r_i]. A tile with cost zero is ordinary: it contributes no labels or exactly the label q=p_i+1, and in the latter case it contributes the same even offset. Its crossing even lengths include 2(y−q+1) for all y∈Y with y>q, by the transfer formula. Let Rmax be the maximum catalogue tile width, and choose an integer b with |X△Q|≤bj for each tile (b=2 for either catalogue). Set

    s = max(Rmax·J, 1+bJ).

For a prospective difference 1≤d≤m, if more than s pairs (q,q+d) have both endpoints in Y, then at least one lower endpoint q lies outside all positive-cost tile intervals. Indeed there are at most J such tiles, with at most Rmax·J positions in their intervals, and a lower endpoint cannot be m. This q therefore comes from an ordinary tile with its offset present. It follows that every tiling with the prescribed Y and budget has an even cycle of length 2(d+1). This argument applies to all d, including those small enough to be internal lengths of some tiles.

With Y uniform subject to containing m, let R_s(Y) be the largest t=m−d with 1≤d≤m and at most s such pairs, or zero if none exists. As in TILING.md, by taking disjoint pairs from the chains at step d one obtains

    Pr(R_s≥z) ≤ 2^s a^z/(1−a)  for z≥1, a=√(7/8).

For fixed Y let N(Y) be the number of spectra actually attainable with these odd labels. The argument in TILING.md gives N(Y) ≤ C_J h^R_s(Y), with h=33/32: long even lengths that are not forced depend on the integer prefix Z∩[−B,R_s(Y)], at most s edits of the corresponding prefix of Y, and a fixed number of short even slots is allowed for free. Here B is a nonnegative integer bounding offsets below by −B. In this use of the earlier bound we allow the larger threshold s above, which can only increase R_s and the bound. In summary the total exceptional contribution is exponentially small: for every integer L≥1,

    E[N(Y)·1_{R_s≥L}] ≤ C'_J (a h)^L.

For the last inequality use discrete summation by parts of h^R_s on the event R_s≥L: the first term is h^L Pr(R_s≥L) and the remaining terms are bounded by Σ_{z>L}(h^z−h^(z−1)) Pr(R_s≥z). The explicit prefix bound is N(Y)≤2^D·32^s·h^(B+R_s(Y)+1), where D is as fixed in Step 2. Thus one may use C'_J=2^D·64^s·h^(B+1)·[1+(h−1)a/(1−ah)]/(1−a). In particular the bound is effective. This step controls the count of spectra in the exceptional family, not only the fraction of exceptional Y.

## Step 2: The high-even patterns are a finite fringe computation

Retain only the even lengths 2(d+1) for d>m−L. Write their indices as t=m−d so t<L. Since y≤m and every shifted offset is ≥−B, no index t<−B occurs. Let Z_L=Z∩[−B,L−1] and U={m−y:y∈Y}∩[0,L+B−1], with 0∈U. Let D be a fixed integer exceeding or equal to every r−q and half the maximum internal even cycle length, and at least 1. When m≥L+D the long-even equivalence in TILING.md shows that the retained pattern is exactly

    (Z_L + U) ∩ [−B,L−1].

All sets here have integer positions. In a representation, enumerate tiles backwards, from low labels to high labels, so each new tile starts at offset p equal to the accumulated width. Tiles with p≥L+B cannot contribute to Z_L, because their local offsets are ≥−B. Stop after the first tile bringing the accumulated width to at least L+B. The stopping width w satisfies L+B≤w≤H:=L+B−1+Rmax. The list obtained is a legal prefix of the reversed tiling: a final-only tile may appear only in its first position, if it appears at all. Conversely, any such prefix costing at most J and agreeing with Y on [1,w] can be extended at zero additional cost to width m−1 by ordinary tiles, realizing the rest of the prescribed Y. Thus Z_L ranges over a set depending only on Y∩[1,H], the catalogue, J and L. This is true even if the original graph used costly tiles outside the part defining Z_L.

For m≥max(H+L+B,L+D), these left bits and the right bits defining U are disjoint and uniformly independent (with the right anchor fixed). Define μ_{J,L} as the average number of distinct high-even patterns above, computed from all choices of these two fringes. Its value is exactly the average number of high-even patterns attainable for Y at any width m satisfying the threshold. To calculate it use all finitely many prefixes that stop as specified; do not count representations as distinct when they lead to the same output pattern.

## Step 3: Stabilization, error and order normalization

The full possible even spectra for fixed Y project onto the high-even patterns. If R_s(Y)<L, every omitted d≤m−L is present in every spectrum, by Step 1; this projection is then one-to-one. For sufficiently large m we therefore have

    0 ≤ F_J(m)/2^(m−1) − μ_{J,L} ≤ C'_J (a h)^L.

For L'<L, the patterns at cutoff L project onto those at cutoff L' at every sufficiently large m, so μ_{J,L} is nondecreasing in L. The same inequality at one m supporting any two given cutoffs proves their values are Cauchy, with error at most C'_J(ah)^L to their limit c_J. All odd label sets occur via the ordinary tiles, so the means and c_J are at least 1. Constants in the probability and prefix estimates are explicit, so a finite fringe computation and the geometric bound can approximate c_J with any specified absolute error. Choose L=⌊m/3⌋ for all sufficiently large m to obtain the asserted exponential rate (and enlarge the constant for smaller m). Neither finite experiments nor conjectured stability enter the proof.

For the final order count, m is recoverable from the largest odd length, so the width classes are disjoint. For n=2k+1 put m=k−l; its cost allowance is min(J,2l) and its normalized width weight is 2^(−3/2−l). For n=2k+2 the cost allowance is min(J,2l+1) and the weight is 2^(−2−l). Substitute the first limit into each sum. The finite number of cost allowances permits common error constants. If necessary take ρ>1/2; the sum of the width error terms is bounded by a constant times Σ_{l=0}^{k−1}2^(−l)ρ^(k−l)=O(ρ^k), and the missing infinite-series tail is O(2^(−k)). This proves convergence with exponential error along both parity classes.

## Reproduction and scope

`python3 -I tiling_limits.py supplement.zip` computes exact fringe counts for J=0,1,2 and L=1,2,3,4. For L=1,2 it checks the results at small widths against a separate recurrence that tracks the complete odd and even spectra. L=3,4 are exact fringe computations only. At J=0 the fringe means are 1. At J=1 both published catalogues give μ_{1,L}=3/2, 2, 41/16, 97/32 for L=1,2,3,4; these are finite-fringe values, not claims about the numerical value of c_1. `check_tilings.py` verifies the catalogue interfaces from the graphs. The pinned [supplement](https://zenodo.org/records/24356011/files/supplement.zip?download=1) contains both lists.

The "Counting records" section of [Botsford's earlier paper](https://zenodo.org/records/22966207) counts tile records at fixed small widths. The present result counts spectra from arbitrarily long sequences of tiles at fixed total cost. The probability estimate uses the missing-difference technique of [Martin and O'Bryant](https://arxiv.org/abs/math/0608131). In related work, Davis gives exponential convergence results by parity for [positive difference sets](https://itsdavis.com/solved-conjectures/results/botsford-cycle-spectra/asymptotics/) and [weighted boundary counts](https://itsdavis.com/solved-conjectures/results/botsford-cycle-spectra/boundary/). Those results concern different objects and are not used here.

For a fixed catalogue the explicit prefactor C'_J above grows as 64^O(J). One may substitute J=J(m) in the finite-width estimate, but this does not give a convergence statement uniform over growing budgets or a bound for all graphs.
