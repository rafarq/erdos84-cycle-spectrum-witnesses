# A bounded-cost restriction on edge-replacement tilings for Erdős Problem 84

## Statement

Fix a finite catalogue of Elias Botsford's two-terminal tiles. Start with a triangle, distinguish one edge, and replace the distinguished edge successively by catalogue tiles. Each tile other than the last must be continuing. A tile of width r and cost j adds 2r+j vertices. Assume every cost-zero tile has identical sets X of odd-cycle labels and Q of even-path offsets. For each fixed integer J≥0, the graphs formed using total cost at most J, with at most n vertices, realize at most

**C·64^(1+bJ)·2^(n/2)**

distinct cycle spectra. Here C depends on the catalogue, and any b satisfying |X△Q|≤bj for each tile suffices; take b to be a nonnegative integer. For both catalogues accompanying Botsford's September and November 2026 papers, b=2 works. The positions of nonzero-cost tiles, the number of zero-cost tiles, and the total width are unrestricted. For n≥3, the two ordinary tiles alone give at least 2^floor((n−3)/2) spectra on at most n vertices, by the optional odd label at every step. Thus the order 2^(n/2) is sharp for each fixed budget, for these two catalogues.

This does not upper-bound f(n) for all graphs and does not answer the divergence question of Erdős and Faudree. In particular the dependence on J is exponential and cannot be used to sum over all costs with the cost penalty in Botsford's lower bound. The restriction here is to edge-replacement tilings, not to the separate decorated-hub construction.

## 1. Exact transfer of long cycle lengths

The tile convention is that the only odd terminal path length is 2r+1, the internal odd cycle lengths are 2x+1 for x∈X⊆[1,r], and the even terminal path lengths are 2(r+1−q) for q∈Q. A continuing tile has a continuation edge whose deletion makes the tile bipartite, with its terminals having equal colours and the continuation endpoints having equal colours. A distinguished edge in the current graph has the analogous property: its deletion makes the graph bipartite with the edge endpoints receiving equal colours. Replacing such an edge by a continuing tile preserves this property for the continuation edge, by matching the bipartition colours at the two identified terminals.

With a distinguished edge, every odd cycle uses it and no even cycle does. The old graph minus that edge has terminal path lengths 2y for its current odd cycle labels y. A cycle in the replacement that meets both pieces uses one simple terminal path in each. This is because they meet only at the terminals and a simple cycle that uses both pieces must pass through, not revisit, both terminals. Thus the new odd labels are the previous labels shifted by r together with X. The new even cycles are the existing even cycles, the internal even cycles of the tile and those of lengths 2(y+r+1−q). These are Botsford's edge-replacement identities, restated here to fix every index.

In a whole tiling, let p_i be the sum of widths of tiles inserted **after** tile i and put m=1+Σ_i r_i. The graph has 2m+1+Σ_i j_i vertices and its final odd labels are

    Y = {m} ∪ ⋃_i (p_i + X_i) ⊆ [1,m].

A label present before insertion i shifts by r_i+p_i on its way to the final graph. Exactly the final labels y>p_i+r_i were already present before that insertion: label m comes from the initial triangle, while each tile contributes in its own disjoint interval [p_i+1,p_i+r_i]. Even lengths, once present, are not lost at a subsequent replacement, because no even cycle uses a distinguished edge. Consequently the crossing even lengths from tile i are exactly

    2(y−p_i−q+1),   y∈Y, y>p_i+r_i, q∈Q_i.

Let Z=⋃_i(p_i+Q_i). There is a fixed B≥0 with Z⊆[−B,∞), and we can choose a fixed integer D≥1 large enough that D≥r_i−q for every catalogue entry q∈Q_i and all internal even cycle lengths of catalogue tiles are ≤2D. For every integer d>D we now have the exact equivalence

    2(d+1) is a cycle length  ⟺  d ∈ Y−Z.

Indeed writing d=y−(p_i+q)>D forces y>p_i+r_i, so a representation of the right side already satisfies the time-of-creation restriction. In the other direction a long even cycle cannot be an internal even cycle of any of the tiles or of the triangle and so comes from the displayed crossing lengths.

Finally, |Y△Z|≤1+Σ_i |X_i△Q_i|≤1+bJ: the initial label m costs at most one edit, and the symmetric difference of unions is contained in the union of the individual symmetric differences. This comparison is still valid if the last tile is final-only.

## 2. Counting cross-difference sets after s edits

Fix integers m≥1, B≥0, D≥1 and s≥0. All intervals and differences in this lemma use integer positions. Consider all Y⊆[1,m]∩ℤ containing m and arbitrary finite Z⊆[−B,∞)∩ℤ with |Y△Z|≤s. We will count the distinct pairs (Y, (Y−Z)∩(D,∞)), not the choices for Z itself.

The basic use of disjoint pairs and exponential tails for missing random differences is due to [Martin and O'Bryant](https://arxiv.org/abs/math/0608131), Section 2, Lemmas 9–11 and Proposition 12. Here we need differences with more than s representations to withstand edits, followed by a weighted count of possible prefixes.

Sample Y uniformly from the 2^(m−1) subsets containing m. For 1≤d≤m let t=m−d. There are t pairs (u,u+d) in [1,m]. The pairs form chains (edges of a disjoint union of paths), so there is a matching of size at least t/2; choose one using only m and d. Let L_d be the number of all t pairs whose two endpoints lie in Y. The matching gives independent successes of probability 1/4 per edge, except that an edge through the fixed member m has success probability 1/2. Therefore, putting a=√(7/8),

    Pr(L_d≤s) ≤ 2^s (7/8)^(t/2) = 2^s a^t.

For example, let M count successes in the matching. The event L_d≤s implies M≤s, and Markov's inequality for 2^(−M) yields the displayed bound. If L_d>s, at least one of the distinct lower endpoints from those L_d pairs still belongs to Z, so d∈Y−Z for every allowed Z.

For the fixed Y define R to be the largest m−d over 1≤d≤m with L_d≤s, or zero if none exists. For z≥1 the union bound gives

    Pr(R≥z) ≤ 2^s a^z/(1−a).

Every difference d>0 whose membership may depend on Z is then determined by Z∩[−B,R]. For 1≤d≤m with L_d≤s, any witnessing lower endpoint q equals y−d≤m−d≤R. The other d≤m are already forced. For d>m a witnessing q is negative, so again it lies in the indicated interval. Since at most s positions of this prefix differ from Y, the number of possible prefixes is bounded by

    Σ_{i=0}^s binom(B+R+1,i) ≤ 32^s·(33/32)^(B+R+1).

The binomial bound follows by weighting the expansion of (1+1/32)^(B+R+1); the coefficient at i≤s is weighted by at least 32^(−s). For h=33/32 we have ah<1. The tail-sum identity for h^R and the preceding probability bound give E[h^R]≤C₀·2^s for an absolute C₀, uniformly in m. Averaging the prefix bound and multiplying by 2^(m−1) now bounds the number of distinct pairs by C_B·64^s·2^(m−1), with C_B independent of m,s,D.

## 3. Apply the count to the tilings

For a given m, the odd lengths are determined by Y, and all even lengths other than the fixed D short-length slots d=1,…,D are determined by the pair counted above. Their remaining choices multiply the bound by at most 2^D. Use s=⌊1+bJ⌋ and sum the resulting geometric bound over 1≤m≤floor((n−1)/2). The sum of the factors 2^(m−1) is at most 2^(n/2), so the overall constant C absorbs the short-bit factor 2^D, the prefix constant C_B and any absolute factor from rounding or summing. This proves the result. For its lower bound when n≥3, the ordinary tiles of width one and cost zero contribute X={} or X={1}; their arbitrary sequence gives all subsets of the m−1 noninitial odd labels. The zero-tile case is the triangle itself. This argument uses only their odd labels, so even cycles cannot cause a collision.

## Reproduction and sources

- Elias Botsford, [A lower bound for the number of cycle spectra of graphs](https://zenodo.org/records/22966207), Sections 4–6 for the transfer identity and construction.
- Elias Botsford, [Decorated hub graphs and the number of cycle spectra of graphs](https://zenodo.org/records/24356011), Section 3 for the larger catalogue. Both tile lists are included in the November [supplement](https://zenodo.org/records/24356011/files/supplement.zip?download=1), pinned by SHA-256 in `check_tilings.py`. That script independently recomputes the interfaces and checks b=2, then checks applicable high-length formulas against direct cycle traversal on short concatenations. It does not supply the counting proof.
- [Davis, issue 820](https://github.com/1337isnot1337/solved-conjectures/issues/820) reports a structural upper bound for zero-extra-vertex tiles. [Davis, decorated-boundary result](https://itsdavis.com/solved-conjectures/results/botsford-cycle-spectra/boundary/) concerns the different decorated-hub family and does not use the tile calculation above. Their work is not used as a premise here.

AI assisted with the proof, implementation, cross-checks and write-up. The argument above is analytic except when identifying which explicit catalogues satisfy its hypotheses.
