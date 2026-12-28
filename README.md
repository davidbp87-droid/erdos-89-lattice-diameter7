# Erdős Problem #89 — exact diameter-≤7 triangular-lattice table (finite partial)

**Signed:** David Balsa <davidbp87@gmail.com>
**Publication consent:** yes.
**AI disclosure:** This package was produced by Muse (Meta) Spark 1.3.
David authorised it and did not personally check the mathematics.
It is **not peer reviewed**.

## Bottom line

This is a **finite partial result only**. It is not a complete solution
of Erdős Problem #89, not an emerald/diamond, and not prize-eligible.
The asymptotic distinct-distances problem ($500 prize: every $n$ planar
points determine $\gg n/\sqrt{\log n}$ distinct distances) is untouched;
December-2026 complete claims for it by others (Liam Price / GPT-6.3
Astra, Hexagon 2612.03581, 17–18 Dec 2026) are neither reproduced nor
relied on here.

## Exact claim

Let $L$ be the triangular lattice with nearest-neighbour distance 1,
in axial coordinates $(a,b)\in\mathbb Z^2$ with squared distance
$d^2=(a-a')^2+(a-a')(b-b')+(b-b')^2$.
For $10\le m\le 20$ let $f(m)$ be the largest size of a subset
$X\subset L$ with

- diameter at most $7$ (every squared distance $\le 49$), and
- at most $m$ distinct distances.

Then

| m | 10 | 11 | 12 | 13 | 14 | 15 | 16 | 17 | 18 | 19 | 20 |
|---|----|----|----|----|----|----|----|----|----|----|----|
| f(m) | 24 | 27 | 27 | 31 | 34 | 37 | 37 | 42 | 45 | 48 | 49 |

In particular, a triangular-lattice set with at most 12 distances and
28 points (one more than the best known construction, $g(12)\ge27$)
must have diameter $>7$; likewise a 38-point 16-distance lattice set,
a 49-point 19-distance lattice set, etc., must have diameter $>7$.
This does **not** prove $g(m)=f(m)$ for the unrestricted planar
function $g$: larger-diameter or non-lattice sets are not excluded.

## Why the computation proves it

The squared distances occurring in $L$ up to 49 are exactly the 20
values
$1,3,4,7,9,12,13,16,19,21,25,27,28,31,36,37,39,43,48,49$
(next value 52).
If $X\subset L$ has diameter $\le7$ and at most $m$ distinct
distances, its squared-distance set is contained in some palette $P$
of exactly $m$ of these 20 values. Translating one point of $X$ to the
origin, $X$ becomes a clique containing the origin in the graph
$G_P$ whose vertices are $\{0\}\cup\{x\in L:|x|^2\in P\}$ and whose
edges join pairs at squared distance in $P$. Conversely every such
clique is a lattice set of diameter $\le7$ with at most $m$ distances.

`sweep.c` exhausts all $\binom{20}{m}$ palettes for each
$m=10,\dots,20$ (616,666 palettes in total) and, for each palette,
runs an exact Tomita-style MCQ maximum-clique branch-and-bound
(greedy colouring bound), seeded with the origin in the clique,
testing for a clique of size $f(m)+1$. None exists in any palette
(`results.log`: every row `found=0`). Sharpness examples attaining
$f(m)$ are in `examples.json` (the $m=12$ example uses 11 distances
and the $m=16$ example uses 15; "at most $m$" is the claim).

## Verification

```
cc -O2 -o sweep sweep.c
sh run_sweep.sh          # full C sweep, m=10..20 (nice -n 10 inside)
python3 verify.py        # independent Python check (see below)
```

`verify.py` is an adversarial second implementation: from
`examples.json` and first principles it re-derives the 20 lattice
values, checks every sharpness example by exact integer arithmetic
(size, distinct squared distances $\le m$, diameter$^2\le49$), runs
negative controls (a moved point and a wrong size are rejected; the
first-12 palette has a 27-clique but no 28-clique), checks palette
counts $\binom{20}{m}$, and re-runs the whole palette sweep for
$m=13,\dots,20$ with an independent Python bitset MCQ implementation.
`python3 verify.py --full` re-runs all $m=10,\dots,20$ in Python;
that full second-implementation run passed before publication
(`verify-full.log`, PASS, all 616,666 palettes, found=0), as did a
clean-copy run of `verify.py` plus a spot row of the C sweep.

Heuristic searches for unrestricted record-beating lattice sets
(simulated annealing / iterated local search for, e.g., 97 points
with 36 distances, 110 with 41, 136 with 49) consistently stopped
exactly one distance above target, which motivated this exact
diameter-restricted table; those heuristics are not part of the proof.

## Novelty check (2026-12-28; negative search ≠ priority)

Checked before computation and again before publication:

- OEIS A186704 (minimum distinct distances, exact to $n=13$) and
  A131628 (max size of $k$-distance set, terms $1,3,5,7,9,12,13$ for
  $k=0,\dots,6$), including b-file and Links: no diameter-restricted
  table.
- Ahmed–Snevily, *Sparse distance sets in the triangular lattice*,
  Electron. J. Combin. 20(4) #P33 (2013): lower bounds $g(k)$ for
  $k\le50$ (e.g. $g(12)\ge27$, $g(16)\ge36$, $g(19)\ge48$,
  $g(20)\ge49$) from bladed hexagon constructions and exhaustive
  search in a rectangular lattice patch only — no diameter-$\le7$
  exact maxima.
- Bao–Yu, arXiv:2509.00880 (2025): largest $m$-distance lattice sets
  using the $m$ **smallest** distances, $7\le m\le34$ (e.g. 27 for
  $m=11,12$; 37 for $m=15,16$; 48 via hexagons for $m=19$). The
  present table allows **any** $m$ of the 20 values $\le49$, i.e. all
  diameter-$\le7$ sets, which is strictly more general.
- Amit (Hexagon 2610.00534, Oct–Dec 2026): $g(7)=16$ exactly, with
  classification; no $m\ge10$ diameter table.
- Erdős Problem a Day / teorth / December-2026 claims for #89: Price's
  complete asymptotic claim (above) and a verified lattice-disk
  missing-distances partial (Iban Ameztoy, 27 Dec 2026); neither
  contains this finite table.
- Zenodo/DataCite and web searches for diameter-restricted
  $m$-distance lattice maxima (2026-12-28): no matching table found.
  This is a negative search result, not a priority claim.

## Files

- `README.md` — this file.
- `sweep.c` — exact palette sweep (C, MCQ branch-and-bound).
- `run_sweep.sh` — runs the full table, checkpoint lines every
  20,000 palettes.
- `results.log` — recorded full run.
- `examples.json` — sharpness examples (axial coordinates).
- `extract_examples.py` — regenerates `examples.json` from `sweep`.
- `verify.py` — independent Python verifier + negative controls.
- `verify-full.log` — recorded full Python re-run (PASS).
- `SHA256SUMS` — hashes of the above.
