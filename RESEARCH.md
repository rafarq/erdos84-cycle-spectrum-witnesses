# Erdős #84: cycle spectra of finite simple graphs

## Status
Let f(n) be the number of distinct sets of lengths of simple cycles of graphs on n vertices. The exact two requests are f(n)=o(2^n) and f(n)/2^(n/2) -> infinity. Verstraëte proved the first; Nenadov sharpened it. The second remains open in the literature checked. The six new finite witness bounds are below; the asymptotic assertion is still unresolved.

## Sources checked
- https://www.erdosproblems.com/84 and https://www.erdosproblems.com/forum/thread/84 (canonical statement and discussions).
- https://erdosproblemaday.com/problem/84 and https://erdosproblemaday.com/report/84 (status, independently logged finite enumeration; report predates later developments).
- https://github.com/teorth/erdosproblems (community database. Its open label does not say that the first half is unresolved).
- https://mathweb.ucsd.edu/~jverstra/numcyc.pdf (first part); https://arxiv.org/abs/2501.09904 (sharper upper bound).
- https://uu.diva-portal.org/smash/get/diva2:2077189/FULLTEXT01.pdf (Dunås, June 2026; interval-difference approach).
- https://zenodo.org/records/22966207 (Botsford, Sep 2026, constant 19.61); https://zenodo.org/records/24356011/files/erdos_bound_paper.pdf (Botsford, Nov 2026, constant 37.18, computer-assisted).
- https://itsdavis.com/solved-conjectures/results/botsford-cycle-spectra/ and https://github.com/1337isnot1337/solved-conjectures/issues/820 (December 2026 proposed proofs of upper bounds on interval differences, single-hub block unions, a specific two-hub family, and weighted decorated boundaries; no independent review; does not solve general #84; initial post also mentions zero-cost continuing tile rigidity).
- https://arxiv.org/abs/2611.39523 concerns a different problem (distinct lengths within one graph rather than counting different sets of lengths).
- Candidate #506 excluded because https://arxiv.org/html/2608.19844 claims all orders and https://arxiv.org/abs/2610.18918 supplies independent shorter proofs for most orders; #151 has several ongoing partial efforts.

## Work in progress
1. Ordinary single-hub and separate-block coding are not promising: dense short lengths from a large block mask smaller blocks. Davis's December proposed results sharpen this observation quantitatively.
2. Gap/cluster construction: two hubs joined by an edge, with one hub attached to an early anchor and optional positions near the end of a long gap; the second attached to an arbitrary later cluster. Gap g=t+2k+O(1) and cluster length t can give t+k readable bits on n=2(t+k)+O(1) vertices. Short alternate cross paths avoid the k length band just below the main marker band. However for each split the graphs with separated neighbor sets have exactly the spectra of a single hub on a path with a one-position insertion between the sets: same-hub lengths shift by 2, across-hub lengths by 3. Varying the split cannot be assumed to multiply the count. Need a feature unavailable to interval-difference sets.
3. Looking at two hubs with controlled overlap. A unique inversion of adjacent positions gives two-segment cycles, but these can be redundant, and positive-width inversions can produce alternative long cycles that mask free bits. Next: derive exact spectra and model overlap computationally; investigate whether subcritical entropy loss can be confined to an endpoint, or whether an alternative skeleton is needed.

## 2026-12-27: witness certificates for orders 19–24
The live OEIS entry has exact values 11,273 and 21,342 at orders 17 and 18, credited to Juan Rusakiewicz Serna; an older indexed copy cut off at 16. Upstream proof and data: https://github.com/jrusakie/erdos84-cycle-sets/tree/89c56565b718caa00890b8b071676b1b73431200. The reported order-18 search took over 80,000 aggregate seconds in its Program A stats, so no claim to exhaust larger orders is made. No published order-19+ counts surfaced in the checked sources.

Direct extension from both pinned order-18 witness families then from one witness per mask yields 39,516 / 72,897 / 135,980 / 255,276 / 478,333 / 897,689 distinct exact spectra for n=19..24. Every graph was independently checked by subset DP. These are lower bounds only. The ratio at 24 (roughly 219.2) is a finite datum, not a bound for arbitrary n. The first trial at n=19 gave 39,365 (degree at most 3 plus edge subdivision), then 39,421 (degree up to 5), then 39,516 (limited vertex splits). A first split implementation looped because it consumed the loop subset; corrected, then re-executed and verified the full chain. Generator, verifier, certificate hashes and exact recurrence are documented in README.md.

Next concrete steps: continue the asymptotic branch by searching for a fixed local extension that admits more than two reliably decodable choices per two extra vertices. The finite extension counts alone do not give such an extension or disprove its existence.

## Adversarial checks and a bounded-cost theorem
An independent review reproduced through order 24 with all six matching digests and used its own direct cycle traversal to certify every mask. The bounded-cost theorem in TILING.md was reviewed separately, including an independent check of the prefix reduction, and corrected to make the integer domain, zero-tile boundary, and earlier probabilistic technique explicit. For Bernoulli random difference sets see the original https://arxiv.org/abs/math/0608131. The new restriction proved here handles an arbitrary total tiling width and charged tile positions with fixed total cost. The constants grow with the cost; no uniform estimate over all costs or general graphs follows. This is the current obstruction on the tiling route.
