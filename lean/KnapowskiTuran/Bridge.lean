import Mathlib

/-!
# Hypothesis bridge for the Knapowski–Turán argument

This file checks one thing: the analytic hypotheses used in `proof.md` are special cases of the
statement `DirichletLZerosOnLine` that L. Alpöge's Lean development proves
(theorem `LFunction_eq_zero_re`, file `grh/Challenge.lean` of
https://github.com/lsernau/grh-lean, commit 72fead102f663d5c7a407964a13dc0cf9d977207).

Nothing about prime races is formalized here, and the GRH proof itself is not imported: the
statement is copied below and taken as a hypothesis `h`. See `NOTICE.md` for the two copied
snippets and their licence (Apache-2.0).
-/

namespace KnapowskiTuran

/-- Copied verbatim from lsernau/grh-lean, `grh/src/Statements.lean`
(commit 72fead102f663d5c7a407964a13dc0cf9d977207, Apache-2.0). -/
def DirichletLZerosOnLine : Prop :=
  ∀ (N : ℕ) [NeZero N] (χ : DirichletCharacter ℂ N) (s : ℂ),
    0 < s.re → s.re < 1 → DirichletCharacter.LFunction χ s = 0 → s.re = 1 / 2

/-- GRH for the Dirichlet L-functions modulo `q`, the hypothesis of Kaczorowski's Theorem 1
(Astérisque 209 (1992)): every zero of every `L(s, χ)`, `χ` mod `q`, in the open critical strip
lies on `Re s = 1/2`. -/
def GRHmod (q : ℕ) [NeZero q] : Prop :=
  ∀ (χ : DirichletCharacter ℂ q) (s : ℂ),
    0 < s.re → s.re < 1 → DirichletCharacter.LFunction χ s = 0 → s.re = 1 / 2

/-- The Lean GRH statement gives GRH modulo every `q`. -/
theorem grhMod_of_zerosOnLine (h : DirichletLZerosOnLine) (q : ℕ) [NeZero q] : GRHmod q :=
  fun χ s h0 h1 hz => h q χ s h0 h1 hz

/-- The hypothesis `hGRH` of `knapowski_turan_natural_density_false` in
google-deepmind/formal-conjectures (`FormalConjectures/Wikipedia/ChebyshevBias.lean`,
commit f9b3868d5ca994a7bf95039bcec05338c0c21e2f, Apache-2.0), copied verbatim, follows from
`DirichletLZerosOnLine`. -/
theorem fc_hGRH_of_zerosOnLine (h : DirichletLZerosOnLine) :
    ∀ s : ℂ, 0 < s.re → s.re < 1 →
      DirichletCharacter.LFunction (ZMod.χ₄.ringHomComp (Int.castRingHom ℂ)) s = 0 →
      s.re = 1 / 2 :=
  fun s h0 h1 hz => h 4 _ s h0 h1 hz

end KnapowskiTuran

#print axioms KnapowskiTuran.grhMod_of_zerosOnLine
#print axioms KnapowskiTuran.fc_hGRH_of_zerosOnLine
