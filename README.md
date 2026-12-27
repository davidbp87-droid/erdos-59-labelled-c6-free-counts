# Erdős Problem #59 — labelled C6-free counts, n<=8

#59 asks whether the number of labelled G-free graphs on n vertices
is at most 2^{(1+o(1))ex(n;G)}; the answer is no already for G=C6
(Morris–Saxton), and the weaker 2^{O(ex(n;G))} question for cyclic G
remains open in general. This package is only an exact finite
enumeration; no priority claim.

Claim. Let N_6(n) be the number of labelled graphs on vertex set
[n] containing no (not necessarily induced) copy of C6 as a
subgraph. Then

  n       1  2  3  4   5     6      7        8
  N_6(n)  1  2  8  64  1024  22690  601864   18919640

(n<=5 is 2^{n choose 2}.) Only the count is claimed.

Two independent enumerators agree on all n<=8:
(A) edge branch-and-bound over the 6-edge cycle hypergraph, with
    forced-exclusion propagation and component decomposition;
(B) vertex-by-vertex extension, rejecting a new vertex whose
    neighbourhood creates a C6 through it.
A pure-Python brute force over all graphs checks n<=6, and negative
controls check that a graph containing C6 is rejected and that a
tampered count is detected.

Prior work / novelty check (2026-12-26): Dec-2026 Zenodo deposits
on #59 (e.g. doi 10.5281/zenodo.24732891, 24765379, 24765419,
1–3 Dec 2026) prove counting/extremal reductions for glued graphs;
they do not tabulate N_6(n). Erdős Problem a Day board (2026-12-26)
lists #59 DISPROVED (the (1+o(1)) form) with no finite-count
submission located. OEIS searches by description and by terms
1,2,8,64,1024,22690,601864,18919640 (including b-files returned,
e.g. A077838/A228626, which do not match) located no sequence for
labelled C6-free graphs; absence of a located source is not a
priority claim, and small labelled counts may well be known.

## Reviewer note (Erdős Problem a Day review, 2026-12-27, submission og1w6e: VERIFIED)

The reviewer's independent count agrees on all eight terms. The
reviewer suggests that extending the count to n = 9 or 10 up to
isomorphism (with automorphism weights) would be a reasonable OEIS
submission; no such extension or OEIS submission is claimed here.
Still finite/partial, no prize.
