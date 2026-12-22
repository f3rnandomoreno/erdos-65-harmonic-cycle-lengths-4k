# Erdős Problem 65 (ii) for all graphs with at most 4k+1 vertices

The second question of Erdős Problem 65 (Erdős, 1981) asks whether every graph with n ≥ 2k vertices and at least k(n−k) edges satisfies

  s(G) = Σ 1/ℓ ≥ 1/4 + 1/6 + … + 1/(2k) = s(K_{k,n−k}),

where the sum runs over the distinct cycle lengths ℓ of G.

**Theorem.** For every k ≥ 2 and 2k ≤ n ≤ 4k+1, every graph with n vertices and at least k(n−k) edges satisfies s(G) ≥ s(K_{k,n−k}). Equality holds only for K_{k,n−k}.

The proof is in [`paper.pdf`](paper.pdf), with its source in [`paper.tex`](paper.tex). It reduces to graphs with minimum degree at least k+1. Bipartite graphs are handled by a theorem of Jackson (1981). For non-bipartite graphs the proof collects cycle lengths forced by four sources:

- a theorem of Jackson;
- the arithmetic-progression theorem of Gao, Huo, Liu and Ma;
- the chords of a longest cycle;
- local arguments around one vertex.

It then shows that these lengths already have reciprocal sum above the bound. For k = 2 and k ≥ 300 this is done by hand. For 3 ≤ k ≤ 299 it is a finite computation over *scenarios*. A scenario is a list of forced lengths, not a graph, and there are 3 005 383 of them for k ≤ 320.

This extends the companion result for n ≤ 3k+1 ([erdos-65-harmonic-cycle-lengths](https://github.com/f3rnandomoreno/erdos-65-harmonic-cycle-lengths)). Unlike that result (for k ≥ 6), it does not use the Brandt–Faudree–Goddard theorem, whose proof appears only in a thesis.

## Reproduce

```sh
sh run_checks.sh        # about 15 seconds
```

The script compiles and runs two programs, written separately by different agents. They print identical counts and identical lists of the scenarios that need levels 2 and 3:

- [`verify_range.cpp`](verify_range.cpp);
- [`range_check.cpp`](range_check.cpp).

Expected last lines (also in `logs/`):

```
d=3..320, 2d+1<=n<=4d+1: scenarios=3005383, needing level 2=72, needing level 3=5, FAILURES=0, least level-1 margin=0.000808 at (d,n)=(15,60)
SUMMARY d=3..320 n<=4d+1 scenarios=3005383 level2=72 level3=5 FAILURES=0 least level-1 margin=0.000808 at (15,60)
```

A third implementation, [`verify_range.py`](verify_range.py), uses only the Python standard library and computes B_k in exact fractions. It agrees for k ≤ 60 (`logs/verify_range_py_3_60.txt`).

**Control.** Run one step beyond the theorem, at n ≤ 4k+2, both programs report the two scenarios that the method cannot cover, (k,n) = (6,26) and (24,98) (`logs/*control*`). These are limits of the method, not counterexamples.

## How this was produced

All the mathematics, code and text were produced by AI agents (Claude Opus, Anthropic, in Claude Code):

- one agent found the proof and wrote the first program;
- a second agent checked every lemma, read the cited theorems in their sources and wrote the second program without looking at the first;
- an independent referee agent then examined version 1 from scratch: it re-derived the lemmas, wrote its own scenario verifier from the text (identical counts, lists and margins), checked the lemmas on about 29 million graphs, found no error and asked for the corrections in version 2. Its programs and outputs are in [`referee/`](referee/);
- another agent, reading the submission as the site's reviewer would, re-derived the lemmas and the constants, wrote its own scenario checker with the same counts, and found no error.

The human author, Fernando Moreno Ruiz, chose to publish and submit the work and did not verify the mathematics by hand.

License: CC BY 4.0 for the text, MIT for the code.
