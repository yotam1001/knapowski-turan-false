# The Knapowski–Turán conjecture is false (given the Lean proof of GRH for Dirichlet L-functions)

> **Read this first.** This result is unconditional **only if Levent Alpöge's proof of GRH for
> Dirichlet L-functions is correct**. That proof is machine-checked in Lean but has not been
> refereed or read through by a human. The mathematics here is Kaczorowski's 1992 theorem plus
> Alpöge's proof. Neither is ours. We checked that they fit together, wrote a small Lean file that
> checks the hypotheses match, and computed the race to 10¹⁰ as an illustration.
>
> **We were not the first to write this down.** The
> [solved-conjectures](https://github.com/1337isnot1337/solved-conjectures) project recorded the
> same deduction on 20 November 2026, the day GRH was announced
> ([`research/rh-transfer/knapowski-turan.md`](https://github.com/1337isnot1337/solved-conjectures/blob/research/research/rh-transfer/knapowski-turan.md)
> on its `research` branch). Credit for stating it first is theirs.

## The conjecture

Chebyshev noticed in 1853 that primes of the form 4k+3 seem to outnumber primes of the form 4k+1.
Littlewood proved in 1914 that the lead changes hands infinitely often. In 1962 Knapowski and Turán
proposed that the lead of the 4k+3 primes still holds *almost always*
(Acta Math. Acad. Sci. Hungar. 13 (1962), p. 302):

> One feels that Chebyshev's vague formulation could also be interpreted so as
> lim N(Y)/Y = 0 as Y → +∞, where N(Y) denotes the number of the integer m ≦ Y with the property
> π(m, 4, 1) ≧ π(m, 4, 3).

In words (Granville–Martin, [*Prime number races*](https://arxiv.org/abs/math/0408319), p. 4):
"As X → ∞, the percentage of integers x ≤ X for which there are more primes of the form 4n + 3 up
to x than of the form 4n + 1 goes to 100%."

## The result

Write $\pi(x;q,a)$ for the number of primes $p \le x$ with $p \equiv a \pmod q$.

**Theorem.** Assume Alpöge's Lean theorem `LFunction_eq_zero_re` (GRH for all Dirichlet
L-functions). Then the set of integers $m$ with $\pi(m;4,1) > \pi(m;4,3)$ has positive lower
density. So the 4k+3 primes are **not** ahead for 100% of integers, and the Knapowski–Turán
conjecture is false.

More generally, for every modulus $q \ge 3$ and every $a \not\equiv 1 \pmod q$ coprime to $q$, both
$\lbrace m : \pi(m;q,1) > \pi(m;q,a)\rbrace$ and $\lbrace m : \pi(m;q,a) > \pi(m;q,1)\rbrace$ have
positive lower density, so neither has density 1.

**Proof in one paragraph.** J. Kaczorowski,
[*The boundary values of generalized Dirichlet series and a problem of Chebyshev*](http://www.numdam.org/item?id=AST_1992__209__227_0),
Astérisque 209 (1992), 227–235, Theorem 1: if GRH holds for the Dirichlet L-functions mod $q$ and
$a \not\equiv 1$, there are constants $0 < c_1 < c_2 < 1$ such that, for all large $Y$, the number
of integers $m \le Y$ with $\pi(m;q,a) \ge \pi(m;q,1)$ lies between $c_1 Y$ and $c_2 Y$.
He adds: "This shows that the Knapowski–Turán conjecture is false at least when we accept the
G.R.H." Alpöge's Lean theorem gives GRH for every modulus. With $q = 4$, $a = 3$, the 4k+1 primes
are strictly ahead for at least $(1 - c_2) Y$ of the integers $m \le Y$. The full argument, with
the exact quotations, is in [`proof.md`](proof.md).

**About the sources.** We read Kaczorowski's 1992 paper and Knapowski–Turán's 1962 paper in the
original. Kaczorowski's theorem assumes GRH mod $q$ and nothing else: no linear independence of
zeros, no simple zeros. Three surveys that report his companion paper (Quart. J. Math. Oxford 44
(1993), 451–458, Theorem 1, which is paywalled and which we did not open) state the same single
hypothesis: Ford–Konyagin [arXiv:1910.08983](https://arxiv.org/abs/1910.08983), Theorem 4.1;
Martin–Scarfy [arXiv:1202.3408](https://arxiv.org/abs/1202.3408), Theorems 7.2–7.3;
Ford–Konyagin–Lamzouri [arXiv:1204.6715](https://arxiv.org/abs/1204.6715), §1.

**About the GRH proof.** On 20 November 2026 Levent Alpöge (working with Claude) announced a Lean 4
proof of GRH for Dirichlet L-functions: [lsernau/grh-lean](https://github.com/lsernau/grh-lean);
status and independent kernel checks on
[M. Rubinstein's page](https://www.math.uwaterloo.ca/~mrubinst/alpoge_claude_grh/). It is
machine-checked with only the standard axioms. It is not yet refereed, and no human has read the
whole proof. If it fell, this result would go back to being conditional on GRH.

**What is not claimed.** That the proportion has no limit at all (that needs a further theorem we
did not check). Anything about logarithmic density: Rubinstein–Sarnak's famous 99.59% needs the
linear independence hypothesis, which is not proved. Races between two classes that are both
$\not\equiv 1 \pmod q$.

## The Lean bridge

[`lean/KnapowskiTuran/Bridge.lean`](lean/KnapowskiTuran/Bridge.lean) checks that the hypotheses
used above are special cases of the statement `DirichletLZerosOnLine` that grh-lean proves:

- `grhMod_of_zerosOnLine`: GRH for the Dirichlet L-functions mod $q$, for every $q$ (Kaczorowski's
  hypothesis);
- `fc_hGRH_of_zerosOnLine`: the exact hypothesis `hGRH` of
  `knapowski_turan_natural_density_false` in
  [google-deepmind/formal-conjectures](https://github.com/google-deepmind/formal-conjectures/blob/f9b3868d5ca994a7bf95039bcec05338c0c21e2f/FormalConjectures/Wikipedia/ChebyshevBias.lean),
  where the result is stated conditionally with proof `sorry`.

The two statements are copied verbatim (grh-lean commit `72fead10`, formal-conjectures commit
`f9b3868d`; both Apache-2.0, see [`lean/NOTICE.md`](lean/NOTICE.md)) rather than imported, so the
file builds against Mathlib alone. It does **not** formalize Kaczorowski's theorem; nobody has yet.
Once someone does, formal-conjectures' `sorry` plus this bridge plus grh-lean give a complete Lean
proof.

```
cd lean
lake exe cache get     # download Mathlib's build cache (Lean v4.36.0, Mathlib v4.36.0)
lake build
```

The build prints `[propext, Classical.choice, Quot.sound]` for both theorems.

## Numerical illustration (not part of the proof)

Let $d(n) = \pi(n;4,3) - \pi(n;4,1)$. [`race/race4.c`](race/race4.c) computes $d(n)$ for every
$n \le 10^{10}$ with a segmented sieve (about 10 seconds). The share of $n \le X$ where the **4k+1
primes lead** ($d(n) < 0$):

| X | share of n ≤ X with 4k+1 primes ahead |
|---|---|
| 10⁵ | 0.002% |
| 10⁶ | 0.34% |
| 10⁷ | 0.034% |
| 10⁸ | 0.031% |
| 10⁹ | 0.015% |
| 10¹⁰ | **0.72%** |

- The 4k+1 primes first take the lead at **n = 26861** (Leech, 1957).
- Up to 10¹⁰ their share peaks at **1.128%, at X = 6,403,150,198**.
- The deepest point is $d = -1374$, near $6.3 \cdot 10^9$. The lead changes hands in five clusters
  of negative stretches: near 26861, 6.2·10⁵, 1.23·10⁷, 9.5·10⁸ and 6.3–6.4·10⁹
  ([`data/regions_1e10.tsv`](data/regions_1e10.tsv); every one of the 3427 negative stretches is in
  [`data/race4_1e10.txt`](data/race4_1e10.txt)).

The numbers show a bad set that is small but does not shrink steadily. They cannot decide a density
question either way; the theorem does that.

Reproduce (Linux, macOS or WSL; gcc and Python 3 with numpy):

```
sh race/build.sh
./race/bin/race4 10000000000 > race4_1e10.txt      # compare with data/race4_1e10.txt
python race/regions.py race4_1e10.txt               # compare with data/regions_1e10.tsv
python race/check_numpy.py 100000000                # independent numpy check to 10^8
```

## Files

| Path | What |
|---|---|
| `proof.md` | The full argument with exact quotations from the sources |
| `lean/` | Lake project with the hypothesis bridge (Lean v4.36.0, Mathlib v4.36.0) |
| `race/race4.c` | Segmented sieve computing the race to N |
| `race/check_numpy.py` | Independent numpy cross-check |
| `race/regions.py` | Groups negative stretches into the clusters in `data/regions_1e10.tsv` |
| `data/` | Output of the run to 10¹⁰ |

## Credits

The theorem is J. Kaczorowski's (1992), made unconditional by L. Alpöge's Lean proof of GRH for
Dirichlet L-functions (2026). The deduction was first recorded publicly by the
[solved-conjectures](https://github.com/1337isnot1337/solved-conjectures) project on 20 November
2026; formal-conjectures states the conditional version in Lean.

This repository (the check that the two results fit, the Lean bridge and the numerics) is by Yotam
Moshe, Idan Gan Levi, Ohav Betito, Boaz Cohen and Shay Gez Akiva. Led by @yotam1001.

**Contributors:** @yotam1001 @idangnlv @ohaventura @BoazCohenJ @mrtea7300-netizen

The write-up, the Lean file and the code were produced with Claude (Anthropic) as an AI assistant.

Code: MIT License. The two Lean statements copied from grh-lean and formal-conjectures are
Apache-2.0 (see `lean/NOTICE.md`).
