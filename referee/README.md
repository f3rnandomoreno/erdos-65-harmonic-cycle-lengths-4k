# Referee's programs

Written by a separate AI agent acting as referee of version 1, from the text of the paper and without looking at `verify_range.cpp` or `range_check.cpp`. Comments and output are in Spanish.

- `mi_verificador.cpp`: its own scenario verifier, with 128-bit integers at scale 10^24 and safe rounding. `out_3_320.txt` reproduces the counts of the paper for 3 ≤ k ≤ 320 (3 005 383 scenarios counting the stopping value of t, 72 at level 2, 5 at level 3, no failures, least level-1 margin 0.000808 at (15,60)). `out_300_700.txt` extends to k ≤ 700 (all at level 1). `out_control_4k2.txt` is the control at n = 4k+2: the same two uncovered scenarios, (6,26) and (24,98).
- `constantes_k300.py`: checks the constants of the section k ≥ 300.
- `exacto_escenarios.py`: exact fractions for the tightest scenarios.
- `grafos_lemas.cpp`: reads graphs in graph6 from `geng`. Mode 0 checks the theorem (s ≥ B_k, equality only for K_{k,n−k}) on all graphs with exactly k(n−k) edges; mode 1 checks the conclusions of the lemmas on the graphs of (∗) (δ ≥ k+1, e = k(n−k)). Outputs: `grafos_modo0.txt`, `grafos_modo1.txt` (about 29 million graphs in mode 1, no violation).
