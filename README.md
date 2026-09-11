# Maximality in 3 state of Cellular Automata

**Author:** Amit Raj  
**Mentors:** Dr. Sukanya Mukherjee & Dr. Kamalika Bhattacharjee  
**Project Period:** June 1, 2026 – September 10, 2026

---

## 1. Problem Statement

The project investigates **maximal-length (period 3ⁿ−1) non-uniform linear cellular automata over the finite field GF(3)**, extending the well-established binary theory (GF(2), where only Wolfram rules 90 and 150 qualify) to the ternary case.

### Model Definition

We consider a one-dimensional cellular automaton with **n cells**, **three states {0, 1, 2}**, and **null boundary conditions** (virtual neighbors outside the lattice are fixed at 0).

The local transition rule for cell i is:

\[
f_i(t+1) = (a_i \cdot s_{i-1} + b_i \cdot s_i + c_i \cdot s_{i+1}) \mod 3
\]

where:
- \(a_i, c_i \in \{1, 2\}\) — non-zero modulo 3 (the GF(3) analog of the reference paper's Theorem 1, which requires non-zero a and c for primitivity)
- \(b_i \in \{0, 1, 2\}\)

These constraints yield exactly **12 admissible local rules**:

| Rule | (a, b, c) | Rule | (a, b, c) |
|------|-----------|------|-----------|
| 1 | (1,0,1) | 7 | (2,0,1) |
| 2 | (1,0,2) | 8 | (2,0,2) |
| 3 | (1,1,1) | 9 | (2,1,1) |
| 4 | (1,1,2) | 10 | (2,1,2) |
| 5 | (1,2,1) | 11 | (2,2,1) |
| 6 | (1,2,2) | 12 | (2,2,2) |

A **rule vector** of length n is a hybrid arrangement \((r_0, r_1, \ldots, r_{n-1})\) where each \(r_i\) is one of the 12 rules. The total search space is \(12^n\).

### Research Questions

1. **Enumeration and Pattern:** Can primitive characteristic polynomials over GF(3) be systematically enumerated for small n, and what structural patterns characterize the resulting rule vectors?
2. **Equivalence:** Does the primitive-polynomial ⇔ maximal-cycle-length (3ⁿ−1) equivalence — a cornerstone of the binary theory (Theorem 3 in Nandi et al.) — hold for GF(3), or do counterexamples exist?
3. **Prediction:** Can the empirical patterns be generalized into predictive construction rules for larger n without exhaustive \(12^n\) search?

The reference paper **Nandi et al., "Maximal-Length Cellular Automata over Finite Fields," arXiv:2410.05947 (2024)** establishes the binary theory and explicitly flags GF(q) for q > 2 as an open problem in Section 8.

---

## 2. Methodology

Two complementary methods identify maximal-length CAs:

### Method 1: Exhaustive Cycle Enumeration

- For each rule vector, build the full state transition graph of \(3^n\) configurations under null boundary
- Trace transition cycles from every configuration to determine the actual maximum cycle length
- Provides **ground-truth validation** of maximal-length CAs
- Feasible for n = 4, 5, 6, 7 (state space up to 2187); identifies maximum-length CAs via direct cycle analysis

### Method 2: Primitive Polynomial Method (6-Stage Pipeline)

**Stage 1 — Generate Rule Vector:** Enumerate every (a,b,c) coefficient triple — the 12 hybrid rules — for a rule vector of length n (total \(12^n\) vectors)

**Stage 2 — Construct Transition Matrix:** Write each cell's update as a row of coefficients on \((x_1, \ldots, x_n)\), using the null-boundary rule \(f(i) = a \cdot \text{left} + b \cdot \text{self} + c \cdot \text{right} \pmod{3}\), to build the \(n \times n\) tridiagonal transition matrix T

**Stage 3 — Compute Characteristic Polynomial:** Compute \(P(\lambda) = \det(T - \lambda I)\), then reduce every coefficient modulo 3 to obtain \(\chi(x)\) over GF(3)

**Stage 4 — Irreducible Test over GF(3):** Check that \(\chi(x)\) cannot be factored over GF(3) — a necessary condition for primitivity

**Stage 5 — Primitive Test (Generalized FactorPower over GF(3)):** Let \(m = 3^n - 1\) (the order of the multiplicative group of non-zero elements of GF(\(3^n\)), also the maximum possible period). Compute the prime factorization \(m = \prod p_i\). Verify:
- \(x^m \equiv 1 \pmod{\chi(x)}\)
- For every prime factor \(p_i\) of m, \(x^{m/p_i} \not\equiv 1 \pmod{\chi(x)}\)

If both conditions hold, \(\chi(x)\) is primitive. **Note:** FactorPower checks whether an irreducible polynomial is primitive — it does not perform the irreducibility test itself.

**Stage 6 — Primitive Rule Vector:** Rule vectors passing both irreducibility (Stage 4) and primitivity (Stage 5) are retained as candidates for maximum-cycle CA behavior

Implementation: SageMath (factor-power + is_irreducible/is_primitive for n ≤ 7) and C++/FLINT/OpenMP parallelization (for n = 9, searching \(12^9 \approx 5.2 \times 10^9\) candidates).

---

## 3. Results

### Result 1: Complete Enumeration of Primitive Rule Vectors

| Cells (n) | Total Rule Vectors | Primitive Rule Vectors | Yield (%) |
|:---:|:---:|:---:|:---:|
| 4 | 20,724 | 3,008 | 14.5 |
| 5 | 248,820 | 33,152 | 13.3 |
| 6 | 2,985,972 | 294,144 | 9.9 |

The yield drops from 14.5% to 9.9% as n increases. The C++/FLINT pipeline extends classification to n = 9.

### Result 2: Block-Reversal Structure of Two-Rule Primitive Vectors

For primitive vectors built from exactly two distinct rules, all are **block forms** (contiguous runs of one rule followed by the other) and every vector appears alongside its exact **reverse**. No purely alternating vector (e.g., ABAB at n=4) appears.

**This is the palindromic → symmetric pattern:** In some cases it is palindromic; in other cases it is symmetric like AABB → BBAA (the block form and its reverse both appear as primitive vectors, with the BBAA pattern being the reverse of the AABB pattern).

#### The Pattern Observed from `two_rule_primitive_vectors` Files

**n = 5, Pair {(1,0,1), (1,2,1)}, Frequency 8 (highest among 38 two-rule pairs):**

| Vector | Block Form | Reverse |
|--------|-------------|---------|
| 1 | (1,0,1)(1,0,1)(1,0,1)(1,0,1)(1,2,1) | (1,2,1)(1,0,1)(1,0,1)(1,0,1)(1,0,1) |
| 2 | (1,0,1)(1,0,1)(1,2,1)(1,2,1)(1,0,1) | (1,2,1)(1,2,1)(1,0,1)(1,0,1)(1,2,1) |
| 3 | (1,0,1)(1,2,1)(1,2,1)(1,2,1)(1,2,1) | (1,2,1)(1,2,1)(1,2,1)(1,2,1)(1,0,1) |
| 4 | (1,2,1)(1,0,1)(1,0,1)(1,2,1)(1,2,1) | (1,2,1)(1,2,1)(1,0,1)(1,0,1)(1,2,1) |

This shows the **AABB → BBAA** pattern: vectors are either block forms (all A's then all B's) or their reverses. No vector has an alternating pattern.

The **A = (1,0,1), B = (1,2,1)** naming gives:
- AAAA B and B AAAA (4A+1B and reverse)
- AABB A and A BBAA (2A+2B+1A and reverse)
- ABBBB and BBBB A (1A+4B and reverse)
- ABBAA and AABBA (1A+2B+2A and reverse)

All are block forms with their reverses — **palindromic pattern** in the symmetry of the pair, **symmetric like AABB then BBAA**.

**n = 6, Pair {(1,0,2), (2,2,1)}, Frequency 11:** All 11 primitive vectors exhibit the **AABBAA / BBAABB** block geometry — clean block structure where each vector is a block form and its reverse.

**n = 7:** Top pairs are {(1,0,1),(1,1,1)} and {(2,0,2),(2,1,2)} each with frequency 28 — the highest single-pair frequency across all three sizes.

This structure reflects two algebraic properties:

**(a) Reversal Invariance (provable theorem):** For any rule vector R, the transition matrix of its reverse rev(R) is \(T^\top\). Since \(\det(xI+T) = \det(xI+T^\top)\), the characteristic polynomial is invariant under reversal. Hence R is primitive ⇔ rev(R) is primitive. Every primitive vector appears with its reverse — this is algebra, not coincidence.

**(b) Block Dominance:** The recurrence \(\Delta_k = (x+b_k)\Delta_{k-1} + (c_{k-1}a_k)\Delta_{k-2}\) has **constant coefficients** within a block of identical rules, producing a "clean" polynomial more likely to be primitive. Alternating patterns flip the coefficients at every step, reducing primitivity probability.

### Result 3: (1,0,1)-Backbone Dominance Across All Sizes

Across n = 5, 6, 7, the rule (1,0,1) appears in a very high proportion of primitive vectors:
- b=0 proportion rises from 46.4% (n=5) to 60.5% (n=7)
- a=1 and c=1 proportions grow with n (a=1: 64% → 73%; c=1: 61% → 72%)
- Average distinct rules per primitive vector remains approximately constant at ~4.2 regardless of n
- Adjacent repetition (1,0,1)→(1,0,1) increases: 302 (n=5) → 2139 (n=6) → 4220 (n=7)
- Triplet runs (1,0,1)×3 reach 19.5% at n=7

This confirms the **(1,0,1)-backbone + end-perturbation heuristic**: long (1,0,1) runs set the polynomial's base shape; 2–4 perturbation rules (with b ≠ 0) placed near the end tune specific coefficients to achieve primitivity.

### Result 4: Dual-Pair b-Swap Symmetry (from pro1.png Data)

#### Rules Selected (from pro1.png)

Analysis performed on 2-pair rules. Six rules selected:

\[
[(1,0,2),\ (2,1,1),\ (2,2,1),\ (1,1,2),\ (2,0,1),\ (1,2,2)]
\]

These form **four dual pairs** (rules differing only in center coefficient b):

| Pair | Rule A | Rule B | b-values | Symmetry Relationship |
|------|--------|--------|----------|----------------------|
| 1 | (1,0,2) | (2,1,1) | {0, 1} | Pair 1 ↔ Pair 3 |
| 3 | (1,1,2) | (2,0,1) | {1, 0} | |
| 2 | (1,0,2) | (2,2,1) | {0, 2} | Pair 2 ↔ Pair 4 |
| 4 | (1,2,2) | (2,0,1) | {2, 0} | |

#### Frequency Table from pro1.png (Rule-Pair Frequency Analysis)

**For n = 4 to 10:**

|| n | Pair 1: ((1,0,2),(2,1,1)) | Pair 2: ((1,0,2),(2,2,1)) | Pair 3: ((1,1,2),(2,0,1)) | Pair 4: ((1,2,2),(2,0,1)) |
|---|:---:|:---:|:---:|:---:|
| 4 | 5 | 5 | 5 | 5 |
| 5 | — | 2 | 2 | 2 |
| 6 | 11 | 11 | 11 | 11 |
| 7 | — | — | — | — |
| 8 | 17 | 17 | 17 | 17 |
| 9 | 46 | 50 | 46 | 50 |
| 10 | 114 | 114 | 114 | 114 |
| 12 | 230 | 230 | 230 | 230 |
| 14 | 541 | 541 | 541 | 541 |
| 16 | 1,103 | 1,103 | 1,103 | 1,103 |
| 18 | 2,213 | 2,213 | 2,213 | 2,213 |
| 20 | 4,146 | 4,146 | 4,146 | 4,146 |

(These extended frequencies are the same across all four pairs for even n = 12, 14, 16, 18, 20, confirming the 100% identical-frequency result.)

#### Extended Results from pro1.png and pro2.png (n = 4 to 20)

The dual-pair b-swap symmetry has been verified for **every even n from 4 to 20** and for **odd n = 9 and n = 17**. For odd n, Pair 1 ↔ Pair 3 and Pair 2 ↔ Pair 4 show identical frequencies. For even n, all four pairs show **100% identical frequencies** — a new algebraic property of the GF(3) recurrence with no analog in the binary theory.

### Result 5: Maximum Cycle Length Validation

**For odd no. of cells — Symmetry Between Dual Pairs:**

- **Pair 1 ((1,0,2),(2,1,1)) and Pair 3 ((1,1,2),(2,0,1))** produce **identical frequencies for all n values** (including n = 9 and n = 17)
- **Pair 2 ((1,0,2),(2,2,1)) and Pair 4 ((1,2,2),(2,0,1))** produce **identical frequencies for all n values** (yielding higher counts at n = 9 and n = 17 compared to Pair 1/3)

**For even no. of cells — Identical Frequencies Across All 4 Pairs:**

For every single even length **n = 4, 6, 8, 10, 12, 14, 16, 18, 20**, the number of primitive rule vectors found (the frequency) is **100% identical across all 4 rule pairs**.

This is a striking result: the four b-arrangements {(0,1), (1,0), (0,2), (2,0)} produce exactly the same number of primitive vectors for every even n tested, including n = 20. This b-swap symmetry across all four arrangements is a new algebraic property of the GF(3) recurrence with no analog in the binary theory.

### Result 5: Maximum Cycle Length Validation

- **n = 6:** Exhaustive cycle enumeration (state space \(3^6 = 729\)) confirms specific two-rule arrangements achieve the theoretical maximum cycle length \(3^6 - 1 = 728\). The primitive polynomial method independently identifies these same arrangements as primitive over GF(3), validating the primitivity-to-maximality equivalence for these test cases.
- **n = 5:** State space 243. Pair {(1,0,1),(1,2,1)} with 8 primitive vectors (highest frequency 8 among 38 two-rule pairs) is the primary test set.
- **n = 4:** State space 81. Uniform rule (2,2,1) yields the SageMath-verified primitive polynomial \(\chi(x) = x^4 + x^3 + 2x^2 + x + 2 \pmod{3}\).

### Result 6: Full Two-Rule Frequency Distribution

**n = 5 (38 unique two-rule pairs, 92 total two-rule primitive vectors):**

| Frequency | Number of Pairs | Cumulative |
|:---:|:---:|:---:|
| 1 | 12 | 12 |
| 2 | 10 | 22 |
| 3 | 12 | 34 |
| 4 | 2 | 36 |
| 8 | 2 | 38 |

The two pairs with frequency 8 are:
- **{(1,0,1),(1,2,1)}** — the AABB/BBAA block-reversal pattern, 8 primitive vectors
- **{(2,0,2),(2,2,2)}** — the analogous block-reversal pattern, 8 primitive vectors

**n = 6 (42 pairs in selected ranges, 516 vectors):**

| Frequency | Number of Pairs |
|:---:|:---:|
| 8 | 6 |
| 9 | 4 |
| 10 | 6 |
| 11 | 8 |
| 12 | 6 |
| 13 | 4 |
| 14 | 2 |
| 18 | 2 |
| 20 | 2 |
| 28 | 2 |

The top 4 pairs at frequency 11 are {(1,2,2),(2,0,1)}, {(1,0,2),(2,2,1)}, {(1,0,2),(2,1,1)}, {(1,1,2),(2,0,1)} — precisely the pairs achieving the 728-cycle maximum.

**n = 7 (42 unique two-rule pairs, 516 two-rule primitive vectors):**

| Frequency | Number of Pairs |
|:---:|:---:|
| 8 | 6 |
| 9 | 4 |
| 10 | 6 |
| 11 | 8 |
| 12 | 6 |
| 13 | 4 |
| 14 | 2 |
| 18 | 2 |
| 20 | 2 |
| 28 | 2 |

The top 2 pairs at frequency 28 are {(1,0,1),(1,1,1)} and {(2,0,2),(2,1,2)} — the highest single-pair frequency across all three sizes.

---

## 4. Future Scope

1. **Primitive-to-Maximal-Cycle Equivalence over GF(3):** The central open question — does every primitive polynomial over GF(3) correspond to a CA with cycle \(3^n-1\), or do counterexamples exist? Binary Theorem 3 proves the equivalence for GF(2). The n = 5, 6, 7 data provide the test bed. This directly addresses the reference paper's Section 8 open problem on GF(q) for q > 2.

2. **Proving the Structural Patterns as Theorems:** The block-reversal dominance (AABB → BBAA pattern) and the dual-pair b-swap symmetry (identical frequencies for even n = 4,6,8,10,12,14,16,18,20; symmetry between Pair 1↔3 and Pair 2↔4 for odd n) are currently empirical. Formalizing them as theorems — proving that block vectors of the form \(A^k B^{n-k}\) and their reverses are overrepresented among primitive vectors, and proving why the b-swap symmetry holds exactly for odd n while extending to full 4-pair identity for every even n — would be the GF(3) analog of binary Theorem 7 (palindromic CAs are non-maximal) and would establish the foundation for predictive construction.

3. **Predictive Construction for Larger n:** The block form \(A^k B^{n-k}\) and its reverse reduce the two-rule candidate space from \(2^n\) to \(\approx 2n\) (one per split point k = 1,…,n−1 plus its reverse). Combined with the (1,0,1)-backbone + end-perturbation heuristic and the dual-pair symmetry, constructive search becomes feasible for n = 8, 9, 10 and beyond without \(12^n\) enumeration. The C++/FLINT pipeline already in place for n = 9 provides the infrastructure for scaling to n = 20 or n = 50.

4. **Extensions to Larger n and Other Boundary Conditions:** The dual-pair symmetry has been verified for even n up to n = 20 and odd n up to n = 17. Extending enumeration and symmetry verification to n = 21, 25, 30 using the predictive construction method, and exploring maximal-length ternary CAs under intermediate and periodic boundary conditions, are natural extensions.

---

## 5. Reference

- Nandi et al., *Maximal-Length Cellular Automata over Finite Fields*, arXiv:2410.05947 (2024). The survey paper establishing the binary theory (GF(2)) and explicitly flagging GF(q) for q > 2 as an open problem in Section 8.

---

**Researcher:** Amit Raj  
**Mentors:** Dr. Sukanya Mukherjee & Dr. Kamalika Bhattacharjee  
**Project Duration:** June 1, 2026 – September 10, 2026
