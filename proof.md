# The Knapowski–Turán density conjecture is false, given the Lean proof of Dirichlet GRH

This note combines two results:

- a theorem of J. Kaczorowski (1992), proved under the Generalized Riemann Hypothesis (GRH) for
  the Dirichlet L-functions modulo q;
- L. Alpöge's Lean-checked proof of GRH for all Dirichlet L-functions (announced 20 November 2026,
  not yet refereed).

Neither is ours. What this note does is check that the hypothesis of the first is exactly what
the second proves, and write the short deduction out. The conclusion is only as strong as
Alpöge's proof: it is unconditional if and only if that proof is correct.

## 0. Notation

- For q ≥ 1 and (a, q) = 1, π(x; q, a) is the number of primes p ≤ x with p ≡ a (mod q). It is
  constant on each interval [m, m+1).
- For a set S of positive integers, S(X) = #{m ∈ S : m ≤ X}. Its lower and upper densities are
  liminf S(X)/X and limsup S(X)/X as X → ∞. S has natural density δ if both equal δ.
- A = {m ≥ 1 : π(m; 4, 3) > π(m; 4, 1)}, the set where primes 4k+3 are strictly ahead.

## 1. The conjecture

S. Knapowski and P. Turán, *Comparative prime-number theory. I. Introduction*, Acta Math. Acad.
Sci. Hungar. 13 (1962), 299–314, printed page 302 (read from a scan of the journal page):

> As told, LITTLEWOOD showed that the function in (1.4) changes infinitely often its sign but
> Chebishev's assertion (1.2) may be correct. One feels that Chebyshev's vague formulation could
> also be interpreted so as
>
> (2.4) lim_{Y→+∞} N(Y)/Y = 0
>
> where N(Y) denotes the number of the integer m ≦ Y with the property
>
> (2.5) π(m, 4, 1) ≧ π(m, 4, 3).

So the conjecture says that the set {m : π(m;4,1) ≥ π(m;4,3)} has natural density 0, i.e. that A
has natural density 1. Granville and Martin (*Prime number races*, arXiv:math/0408319, printed
page 4) state it in words: "As X → ∞, the percentage of integers x ≤ X for which there are more
primes of the form 4n + 3 up to x than of the form 4n + 1 goes to 100%."

Ties do not matter below: we show that even the *strict* set {m : π(m;4,1) > π(m;4,3)} has
positive lower density.

## 2. The two inputs

### 2.1 GRH for Dirichlet L-functions (Alpöge, Lean)

The repository https://github.com/lsernau/grh-lean (commit `72fead10`, Lean v4.35.0) proves
`theorem LFunction_eq_zero_re : DirichletLZerosOnLine` (file `grh/Challenge.lean`), where, from
`grh/src/Statements.lean`:

```lean
def DirichletLZerosOnLine : Prop :=
  ∀ (N : ℕ) [NeZero N] (χ : DirichletCharacter ℂ N) (s : ℂ),
    0 < s.re → s.re < 1 → DirichletCharacter.LFunction χ s = 0 → s.re = 1 / 2
```

Status: compiled and kernel-replayed, with the three standard axioms only, and checked
independently by several Lean kernels (see M. Rubinstein's status page,
https://www.math.uwaterloo.ca/~mrubinst/alpoge_claude_grh/). No human has read the proof through
and it has not been refereed.

**Lemma 1.** `DirichletLZerosOnLine` implies, for every modulus q ≥ 1: every zero of every
Dirichlet L-function L(s, χ), χ mod q, with 0 < Re s < 1 has Re s = 1/2.

*Proof.* Take N = q and any χ mod q, principal or not, primitive or not.
- Mathlib's `DirichletCharacter.LFunction χ` is the analytic continuation to ℂ \ {1} of the
  series Σ χ(n) n^{−s}, Re s > 1. Analytic continuation on the connected set ℂ \ {1} is unique, so
  it is the classical L(s, χ) there. The point s = 1 lies outside the open strip.
- For imprimitive χ induced by χ*, L(s, χ) = L(s, χ*) ∏_{p | q} (1 − χ*(p) p^{−s}). The extra
  factors vanish only on Re s = 0, so it makes no difference whether "the zeros of L(s, χ)" means
  those of L(s, χ) or of L(s, χ*).

The instantiation N = q is checked by Lean in [`lean/KnapowskiTuran/Bridge.lean`](lean/KnapowskiTuran/Bridge.lean)
(`grhMod_of_zerosOnLine`). The identification of Mathlib's function with the classical one is
argued in prose above. ∎

### 2.2 Kaczorowski's theorem (1992)

J. Kaczorowski, *The boundary values of generalized Dirichlet series and a problem of
Chebyshev*, Astérisque 209 (1992), 227–235, open access at
http://www.numdam.org/item?id=AST_1992__209__227_0. On printed page 228 he quotes Knapowski and
Turán's general question with N_{a,b}(Y) = the number of integers m ≤ Y with
π(m, q, a) ≥ π(m, q, b), and then states:

> THEOREM 1. Suppose a and q are positive integers satisfying (a, q) = 1, a ≢ 1 (mod q) and let
> the Generalized Riemann Hypothesis (G.R.H.) be true for Dirichlet L-series (mod q). Then there
> exist two constants 0 < c₁ < c₂ < 1 such that the inequalities
>
> c₁Y ≤ N_{a,1}(Y) ≤ c₂Y
>
> hold for all sufficiently large Y.
>
> This shows that the Knapowski-Turán conjecture (1.1) is false at least when we accept the G.R.H.

On printed page 230, Corollary 2 (same hypotheses) gives, for every u > 0, constants
c₁ = c₁(u, q) > 0 and d₁ = d₁(u, q) > 0 such that for all sufficiently large Y

> (1.14) #{Y ≤ m ≤ c₁Y : π(m, q, a) − π(m, q, 1) > u√m/(log m)} ≥ d₁Y,
>
> (1.15) #{Y ≤ m ≤ c₁Y : π(m, q, a) − π(m, q, 1) < −u√m/(log m)} ≥ d₁Y.

To avoid a clash with Theorem 1's constants we write c = c₁(1, q) and d = d₁(1, q) below.

The only hypothesis is GRH for the Dirichlet L-functions modulo q. No linear independence of
zeros (LI), simplicity of zeros or non-vanishing at s = 1/2 is assumed; the multiplicity of a
possible zero at 1/2 appears as a term in his auxiliary functions (1.9) and F_a on page 230.

The same conclusions, with the same single hypothesis, are reported by three surveys that discuss
Kaczorowski's companion paper *A contribution to the Shanks–Rényi race problem*, Quart. J. Math.
Oxford (2) 44 (1993), 451–458, Theorem 1 (which we could not open):
K. Ford and S. Konyagin, arXiv:1910.08983, Theorem 4.1 ("assume ERH_k");
G. Martin and J. Scarfy, arXiv:1202.3408, Theorems 7.2–7.3 ("under GRH … for Dirichlet
L-functions mod k");
K. Ford, S. Konyagin and Y. Lamzouri, arXiv:1204.6715, §1 ("a conditional result of Kaczorowski
on GRH").

## 3. Deduction

**Theorem 2.** Assume `DirichletLZerosOnLine`. Let q ≥ 3 and let a be coprime to q with
a ≢ 1 (mod q). Then both
P_{1,a} = {m : π(m;q,1) > π(m;q,a)} and P_{a,1} = {m : π(m;q,a) > π(m;q,1)}
have positive lower density. In particular neither has upper density 1.

*Proof.* By Lemma 1, GRH holds for the Dirichlet L-functions mod q, so Kaczorowski's Theorem 1
and Corollary 2 apply.
- P_{1,a} is the complement of the set counted by N_{a,1}, so P_{1,a}(Y) = Y − N_{a,1}(Y) ≥
  (1 − c₂)Y for all large Y, and c₂ < 1.
- Take u = 1 in (1.14). For large X put Y = X/c. Every m counted in (1.14) satisfies m ≤ X and
  π(m;q,a) − π(m;q,1) > √m/log m > 0, so it lies in P_{a,1}. Hence P_{a,1}(X) ≥ dY = (d/c)X.
- The two sets are disjoint, so each has upper density at most 1 minus the lower density of the
  other, which is < 1. ∎

**Corollary 3 (the Knapowski–Turán conjecture is false).** Assume `DirichletLZerosOnLine`. Then,
with N(Y) as in (2.4)–(2.5), liminf N(Y)/Y > 0. Equivalently, the upper density of
A = {m : π(m;4,3) > π(m;4,1)} is less than 1, so A does not have natural density 1.

*Proof.* Theorem 2 with q = 4, a = 3: the set P_{1,3} = {m : π(m;4,1) > π(m;4,3)} has
lower density δ > 0. It is contained in the set counted by N(Y), so liminf N(Y)/Y ≥ δ, which
contradicts (2.4). Since A is disjoint from P_{1,3}, A(X) ≤ X − P_{1,3}(X), so the upper density
of A is at most 1 − δ. ∎

**Real x instead of integers.** If the conjecture is read for real x ≤ X with Lebesgue measure, as
some authors do, nothing changes: each π(x; q, a) is constant on [m, m+1), so the measure of a set
defined by these inequalities on [1, X] differs from the integer count by at most 1.

## 4. What this does not give

- It does not show that A has no natural density (lower density < upper density).
  Granville–Martin (printed page 21) say the proportion "does not tend to any limit as X → ∞, but
  instead fluctuates", crediting Kaczorowski and Sarnak, and other sources cite Kaczorowski,
  *On the distribution of primes (mod 4)*, Analysis 15 (1995), 159–171, for it. We did not open
  that paper and claim nothing from it.
- It says nothing about logarithmic density. Rubinstein and Sarnak's value δ(4; 3, 1) ≈ 0.9959
  needs the linear independence hypothesis LI, which the Lean proof does not cover.
- For races between two classes a, b both ≢ 1 (mod q), e.g. 3 against 5 mod 8, Kaczorowski's
  theorem says nothing and nothing is claimed.

## 5. Relation to the formal-conjectures statement

google-deepmind/formal-conjectures (commit `f9b3868d`, 23 Nov 2026,
`FormalConjectures/Wikipedia/ChebyshevBias.lean`) states the conditional result:

```lean
theorem knapowski_turan_natural_density_false
    (hGRH : ∀ s : ℂ, 0 < s.re → s.re < 1 →
      DirichletCharacter.LFunction (ZMod.χ₄.ringHomComp (Int.castRingHom ℂ)) s = 0 →
      s.re = 1 / 2) :
    ¬ chebyshevModFourLeadSet.HasDensity 1 := by
  sorry
```

Here `chebyshevModFourLeadSet` is {n : ℕ | n.primeCountingMod 4 1 < n.primeCountingMod 4 3},
which is the set A, and `HasDensity 1` is natural density 1. The hypothesis is GRH for the single
character χ₄. `fc_hGRH_of_zerosOnLine` in [`lean/KnapowskiTuran/Bridge.lean`](lean/KnapowskiTuran/Bridge.lean)
checks that it follows from `DirichletLZerosOnLine`. So once someone formalizes Kaczorowski's
theorem (the `sorry`), `knapowski_turan_natural_density_false (fc_hGRH_of_zerosOnLine
LFunction_eq_zero_re)` is an unconditional Lean proof, relative to the grh-lean development.
Kaczorowski's theorem itself is not formalized anywhere we know of.

## 6. What is trusted

- Alpöge's Lean proof of `DirichletLZerosOnLine` (machine-checked; not refereed, not yet read
  through by a human).
- Kaczorowski's Theorem 1 and Corollary 2 (Astérisque 1992; refereed, published, and read by us in
  the original).
- Mathlib's definition of `DirichletCharacter.LFunction` as the classical L-function (§2.1).
- Everything else above is a few lines of elementary counting.
