# Submission — Erdős Problem #59 (finite partial advance)

- Submitter: David Balsa <davidbp87@gmail.com>
- Date: 2026-12-26
- Publication consent: yes
- AI disclosure: prepared with AI assistance (Muse (Meta) Spark 1.3).
  David Balsa authorized this work and did not personally check the
  mathematics. Not peer reviewed.

Exact labelled C6-free graph counts N_6(n)=1,2,8,64,1024,22690,601864,18919640 for n=1..8 (C6 as a not-necessarily-induced subgraph). #59's (1+o(1)) form was already disproved for C6 by Morris–Saxton; this is only the finite enumeration.

Claim, prior work and novelty check: see README.md.
Verification: `./run.sh` (two independent C enumerators, Python brute force n<=6, negative controls).
This is a finite partial advance only; it does not solve Erdős
Problem #59 and no prize eligibility is claimed.

Repository: https://github.com/davidbp87-droid/erdos-59-labelled-c6-free-counts
