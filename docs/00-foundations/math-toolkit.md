# 00.1 Mathematical toolkit

!!! abstract "In one sentence"
    A small set of facts about exponents, logarithms, floors, sums and remainders, and the proof techniques behind them, is enough to analyze almost every algorithm in this handbook. This page states them and shows how to compute them exactly with integers.

## Sources & Book References { .sources }

| | Book | Chapter / Section | Pages | Open |
|---|---|---|---|---|
| ⭐ | Weiss, *Data Structures and Algorithm Analysis in C++*, 4th ed. | Ch. 1 *Programming: A General Overview*, §1.2 Mathematics Review | pp. 2–8 | [PDF p. 21]({{WEISS_URL}}#page=21) |
| | Cormen et al., *Introduction to Algorithms*, 3rd ed. | Ch. 3 *Growth of Functions*, §3.2 Standard notations and common functions | pp. 53–61 | [PDF p. 74]({{CLRS_URL}}#page=74) |
| | Cormen et al., *Introduction to Algorithms*, 3rd ed. | App. A *Summations*, §A.1–A.2 | pp. 1145–1157 | [PDF p. 1166]({{CLRS_URL}}#page=1166) |
| | Cormen et al., *Introduction to Algorithms*, 3rd ed. | Ch. 31 *Number-Theoretic Algorithms*, §31.6 Powers of an element (Fermat, repeated squaring) | pp. 954–957 | [PDF p. 975]({{CLRS_URL}}#page=975) |
| | Karumanchi, *Data Structures and Algorithms Made Easy*, 5th ed. | Ch. 1 *Introduction*, §1.21 Commonly used Logarithms and Summations | pp. 31–32 | [PDF p. 31]({{DSAME_URL}}#page=31) |

Weiss is the compact version: one section with the formulas and the three proof styles. CLRS §3.2 adds floors, ceilings, Stirling's approximation, the iterated logarithm and the golden ratio. Appendix A is the reference for manipulating and bounding sums. Karumanchi's §1.21 is a one-page cheat sheet of the same identities, useful for revision.

## Core intuition & mental model

Algorithm analysis keeps asking the same three questions, and each has its own tool.

| Question you are asking | Tool | Typical answer |
|---|---|---|
| "How many times can I halve (or double) this before I hit 1 (or n)?" | logarithms | \(\lg n\) |
| "A loop does \(f(i)\) work on iteration \(i\). What is the total?" | sums | \(\Theta(n^2)\), \(\Theta(n)\), \(\Theta(n \log n)\) |
| "Is this claim true for every \(n\)?" | induction, contradiction, counterexample | proof or a single failing case |

### Logarithms are "number of halvings"

\(\log_X B = A\) means exactly \(X^A = B\) ([Weiss Ch. 1 §1.2.2, p. 3]({{WEISS_URL}}#page=22)). In computer science the default base is 2, and the base barely matters asymptotically. The change-of-base rule

\[
\log_A B = \frac{\log_C B}{\log_C A}
\]

says that switching from one constant base to another only multiplies by a constant, which is why \(O(\log n)\) never names a base ([CLRS Ch. 3 §3.2, eq. 3.15, pp. 56–57]({{CLRS_URL}}#page=77)). Weiss proves the rule in three lines by writing every logarithm back as a power ([Weiss Theorem 1.1, p. 3]({{WEISS_URL}}#page=22)). The other identities you will use constantly are \(\lg AB = \lg A + \lg B\), \(\lg A^B = B \lg A\) and \(\lg X < X\) for all \(X > 0\) (same page).

On integers, \(\lfloor \lg n \rfloor\) is simply the position of the highest set bit. The code computes it with shifts, never with floating point (see the pitfalls below for why).

### Floors, ceilings and "mod"

\(\lfloor x \rfloor\) and \(\lceil x \rceil\) sandwich \(x\): \(x - 1 < \lfloor x \rfloor \le x \le \lceil x \rceil < x + 1\). For integers, \(\lceil n/2 \rceil + \lfloor n/2 \rfloor = n\), and nested divisions collapse: \(\lceil \lceil x/a \rceil / b \rceil = \lceil x/(ab) \rceil\) ([CLRS §3.2, eqs. 3.3–3.7, p. 54]({{CLRS_URL}}#page=75)). Those identities are why "split in half, recurse" algorithms can be analyzed as if \(n\) were a power of two.

The mathematical \(a \bmod n\) is \(a - n\lfloor a/n \rfloor\), which always lies in \([0, n)\) ([CLRS eqs. 3.8–3.9, p. 54]({{CLRS_URL}}#page=75)). C's `%` operator does **not** compute this for negative operands; see the pitfalls below.

Two numbers are congruent modulo \(N\), \(A \equiv B \pmod N\), when \(N\) divides \(A - B\). Congruence survives adding or multiplying both sides by the same number ([Weiss §1.2.4, p. 5]({{WEISS_URL}}#page=24)). When \(N\) is prime, every \(0 < a < N\) has a unique inverse \(x\) with \(ax \equiv 1\) ([Weiss p. 6]({{WEISS_URL}}#page=25)). Fermat's theorem, \(a^{p-1} \equiv 1 \pmod p\) for prime \(p\) and \(a \not\equiv 0\) ([CLRS Theorem 31.31, p. 954]({{CLRS_URL}}#page=975)), even tells you what that inverse is: \(a^{p-2}\). The C and C++ files check both facts.

### Sums: four closed forms cover most loops

| Sum | Closed form | Growth | Where |
|---|---|---|---|
| \(\sum_{i=1}^{n} i\) | \(\dfrac{n(n+1)}{2}\) | \(\Theta(n^2)\) | [CLRS eq. A.1, p. 1146]({{CLRS_URL}}#page=1167) |
| \(\sum_{i=1}^{n} i^2\) | \(\dfrac{n(n+1)(2n+1)}{6}\) | \(\Theta(n^3)\) | [CLRS eq. A.3, p. 1147]({{CLRS_URL}}#page=1168) |
| \(\sum_{i=0}^{n} x^i,\ x \ne 1\) | \(\dfrac{x^{n+1}-1}{x-1}\) | dominated by the last term when \(x>1\) | [CLRS eq. A.5, p. 1147]({{CLRS_URL}}#page=1168) |
| \(\sum_{i=0}^{\infty} x^i,\ \lvert x \rvert<1\) | \(\dfrac{1}{1-x}\) | a constant | [CLRS eq. A.6, p. 1147]({{CLRS_URL}}#page=1168) |
| \(H_n = \sum_{i=1}^{n} \frac{1}{i}\) | \(\ln n + O(1)\) | \(\Theta(\log n)\) | [CLRS eq. A.7, p. 1147]({{CLRS_URL}}#page=1168) |

A rule of thumb worth remembering: **a geometric series is a constant times its largest term**. So a loop doing \(1, 2, 4, \dots, n\) work in total does \(< 2n\), which is linear and not \(n \log n\). Weiss derives the infinite geometric sum with the "multiply by \(A\) and subtract" trick and uses the same idea to show \(\sum_{i \ge 1} i/2^i = 2\) ([Weiss §1.2.3, p. 4]({{WEISS_URL}}#page=23)). The gap \(H_n - \ln n\) tends to Euler's constant \(\gamma \approx 0.5772\) ([Weiss p. 5]({{WEISS_URL}}#page=24)), and the test harness checks that numerically.

### Growth-rate landmarks

From slowest to fastest, with the fact that separates each pair:

\[
1 \;\prec\; \lg^* n \;\prec\; \lg n \;\prec\; \lg^k n \;\prec\; n^\varepsilon \;\prec\; n \;\prec\; n \lg n \;\prec\; n^k \;\prec\; c^n \;\prec\; n! \;\prec\; n^n
\]

- Any polylogarithm loses to any polynomial: \(\lg^b n = o(n^a)\) for every constant \(a > 0\) ([CLRS p. 57]({{CLRS_URL}}#page=78)).
- Any polynomial loses to any exponential with base \(> 1\): \(n^b = o(a^n)\) ([CLRS eq. 3.10, p. 55]({{CLRS_URL}}#page=76)).
- \(\lg(n!) = \Theta(n \lg n)\), and \(n!\) lies strictly between \(2^n\) and \(n^n\) ([CLRS eq. 3.19, p. 58]({{CLRS_URL}}#page=79)). This is the number behind the \(\Omega(n \lg n)\) lower bound for comparison sorting in module 03.
- The iterated logarithm \(\lg^* n\) counts how many times you must apply \(\lg\) to reach 1. It is at most 5 for any input that fits in the physical universe ([CLRS pp. 58–59]({{CLRS_URL}}#page=79)). It appears in the analysis of union–find (module 07).
- Fibonacci numbers grow exponentially, like \(\phi^i\) with \(\phi = (1+\sqrt5)/2 \approx 1.618\). In fact \(F_i\) is exactly \(\phi^i/\sqrt5\) rounded to the nearest integer ([CLRS eqs. 3.22–3.25, pp. 59–60]({{CLRS_URL}}#page=80)).

### Three ways to prove things

1. **Induction.** Prove a base case, assume the claim up to \(k\), and prove it for \(k+1\). Weiss shows \(F_i < (5/3)^i\) and \(\sum i^2 = n(n+1)(2n+1)/6\) this way ([Weiss §1.2.5, pp. 6–7]({{WEISS_URL}}#page=25)). CLRS shows that induction can prove a *bound* without knowing the exact sum, for example \(\sum_{k=0}^{n} 3^k \le c\,3^n\) for \(c \ge 3/2\) ([CLRS §A.2, pp. 1149–1150]({{CLRS_URL}}#page=1170)).
2. **Counterexample.** One failing case kills a universal claim. \(F_k \le k^2\) is false because Weiss's \(F_{11} = 144 > 121\) ([Weiss p. 7]({{WEISS_URL}}#page=26)).
3. **Contradiction.** Assume the claim is false and derive something impossible. The classic example is that there are infinitely many primes ([Weiss pp. 7–8]({{WEISS_URL}}#page=26)).

!!! warning "Indexing conventions differ between books"
    Weiss starts Fibonacci at \(F_0 = 1, F_1 = 1\) ([p. 6]({{WEISS_URL}}#page=25)). CLRS uses \(F_0 = 0, F_1 = 1\) ([p. 59]({{CLRS_URL}}#page=80)). So Weiss's \(F_i\) is CLRS's \(F_{i+1}\). The code uses the CLRS convention and converts explicitly when it checks Weiss's claims.

## Time & space complexity

| Routine | Time | Space | Notes |
|---|---|---|---|
| `ilog2_floor`, `ilog2_ceil` (C loop) | \(\Theta(\lg n)\) | \(O(1)\) | one shift per bit |
| `ilog2_floor` (C++ `std::bit_width`) | \(O(1)\) | \(O(1)\) | a single count-leading-zeros instruction on most CPUs |
| `ceil_div`, `mod_floor` | \(O(1)\) | \(O(1)\) | |
| `pow_mod(a, b, m)`, \(m < 2^{32}\) | \(\Theta(\lg b)\) multiplications | \(O(1)\) | \(\lfloor \lg b \rfloor + 1\) iterations |
| `pow_mod(a, b, m)`, any 64-bit \(m\) | \(O(\lg b \cdot \lg m)\) | \(O(1)\) | each `mul_mod` is itself a double-and-add loop |
| `sum_arithmetic`, `sum_squares` | \(O(1)\) | \(O(1)\) | versus \(\Theta(n)\) for the loop they replace |
| `sum_geometric(x, n)` | \(\Theta(n)\) | \(O(1)\) | Horner's rule; exits early on overflow |
| `harmonic(n)` | \(\Theta(n)\) | \(O(1)\) | |
| `fib(i)` iterative / `fib_binet(i)` | \(\Theta(i)\) / \(O(1)\) | \(O(1)\) | Binet is exact only while \(F_i \ll 2^{53}\) |

**Why repeated squaring takes \(\Theta(\lg b)\) multiplications.** Write \(b\) in binary. The loop keeps the invariant

\[
\text{result} \cdot \text{base}^{e} \equiv a^{b} \pmod m,
\]

where \(e\) is the part of \(b\) not yet processed. Initially result \(=1\), base \(=a\) and \(e=b\). Each iteration multiplies result by base if the low bit of \(e\) is 1, squares base, and shifts \(e\) right by one. That keeps the invariant because \(\text{base}^{e} = \text{base}^{e \bmod 2} \cdot (\text{base}^2)^{\lfloor e/2 \rfloor}\). When \(e = 0\), result is the answer. \(e\) loses one bit per iteration, so there are exactly \(\lfloor \lg b \rfloor + 1\) iterations, each doing at most two modular multiplications. CLRS presents the most-significant-bit-first version, MODULAR-EXPONENTIATION, with the same idea and a two-part loop invariant ([CLRS §31.6, pp. 956–957]({{CLRS_URL}}#page=977)). Its worked example, \(7^{560} \bmod 561 = 1\) (Figure 31.4), is a test case in both files.

Here is the trace for \(3^{13} \bmod 7\), with \(13 = 1101_2\):

| Iteration | Bit of \(b\) | base \(= 3^{2^k} \bmod 7\) | result after |
|---|---|---|---|
| 0 | 1 | 3 | 3 |
| 1 | 0 | 2 | 3 |
| 2 | 1 | 4 | \(3 \cdot 4 \bmod 7 = 5\) |
| 3 | 1 | 2 | \(5 \cdot 2 \bmod 7 = 3\) |

**Why \(H_n = \Theta(\log n)\): two proofs.**

- *Splitting.* Group the terms into blocks \([1/2^i, 1/2^{i+1})\) for \(i = 0, 1, \dots, \lfloor \lg n \rfloor\). Block \(i\) has \(2^i\) terms, each at most \(1/2^i\), so each block sums to at most 1 and \(H_n \le \lfloor \lg n \rfloor + 1\) ([CLRS eq. A.10, pp. 1153–1154]({{CLRS_URL}}#page=1174)).
- *Integrals.* \(1/x\) is decreasing, so the sum is trapped between two integrals: \(\ln(n+1) \le H_n \le \ln n + 1\) ([CLRS eqs. A.12–A.14, pp. 1154–1156]({{CLRS_URL}}#page=1175)).

The C test checks all three bounds for \(n\) up to \(10^5\).

**Why \(\lg(n!) = \Theta(n \lg n)\).** Upper bound: every factor is at most \(n\), so \(n! \le n^n\) and \(\lg n! \le n \lg n\). Lower bound: the largest \(n/2\) factors are each at least \(n/2\), so \(n! \ge (n/2)^{n/2}\) and \(\lg n! \ge \tfrac n2 \lg \tfrac n2 = \Omega(n \lg n)\). Stirling's formula gives the precise constant, and the test checks its two-sided form \(\sqrt{2\pi n}\,(n/e)^n e^{1/(12n+1)} < n! < \sqrt{2\pi n}\,(n/e)^n e^{1/(12n)}\) ([CLRS eqs. 3.18–3.21, pp. 57–58]({{CLRS_URL}}#page=78)).

## Edge cases & common pitfalls

=== "C"

    - **`%` is not "mod".** C truncates division toward zero, so `-7 % 3 == -1`, but \(-7 \bmod 3 = 2\). Any hash function or circular-buffer index built on `%` with a possibly-negative left operand needs `mod_floor`.
    - **`(a + b - 1) / b` overflows.** The textbook ceiling trick ([CLRS eq. 3.6, p. 54]({{CLRS_URL}}#page=75)) is correct mathematically, but `a + b - 1` wraps around for `a` near `UINT64_MAX`. `a / b + (a % b != 0)` never overflows.
    - **Closed forms overflow before the answer does.** Computing `n * (n + 1) / 2` multiplies first. Dividing the even factor first keeps the intermediate value equal to the final answer, so overflow happens only when the answer itself does not fit. With signed `int`, overflow is undefined behaviour, not wrap-around. The sanitized build traps it.
    - **Shifts.** `1 << 40` shifts an `int` (undefined behaviour), so write `1ULL << 40`. Shifting a 64-bit value by 64 or more is also undefined, which is why `ilog2_ceil(UINT64_MAX) == 64` is only compared, never used as a shift count.
    - **Floating-point logarithms of integers.** `floor(log2(x))` is wrong near powers of two once `x` exceeds \(2^{53}\). `(double)((1ULL << 62) - 1)` rounds up to \(2^{62}\), giving 62 instead of 61. Even \(2^{53} - 1\), which converts to `double` exactly, has `log2` round to exactly `53.0` on IEEE-754 systems. Use bit operations for integer logarithms.
    - **`pow()` returns `double`.** `pow(3, 40)` is not exactly \(3^{40}\) as an integer. Use `pow_mod` or an integer loop.
    - **`M_PI` and `M_E` are not ISO C.** They come from POSIX, and `-std=c17` hides them. The file defines its own constants.
    - **Edge values:** \(\lg 0\) is undefined (the functions return \(-1\)), \(x \bmod 1 = 0\), \(a^0 = 1\) including \(0^0 = 1\) by convention ([CLRS p. 55]({{CLRS_URL}}#page=76)), and an empty sum is 0 ([CLRS p. 1145]({{CLRS_URL}}#page=1166)).

=== "C++"

    - **Integer promotion.** `std::uint16_t a = 65535; a * a` promotes both operands to (signed) `int`, and the product overflows `int`. That is undefined behaviour even though both operands are unsigned. Cast to a wide unsigned type before multiplying.
    - **`std::bit_width` and friends accept only unsigned types.** The C++ file constrains its templates with `std::unsigned_integral`, so `ilog2_floor(-5)` fails to compile instead of silently converting.
    - **`constexpr` turns undefined behaviour into compile errors.** Signed overflow or an out-of-range shift inside a `static_assert` is rejected by the compiler. The file proves the closed forms for \(n \le 500\) at compile time with `static_assert(closed_forms_match_loops(500))`.
    - **`std::optional` must be checked.** `*sum_arithmetic(n)` on an empty optional is undefined behaviour. The tests compare the optional directly (`sum_geometric(3, 4) == 121u`), which is safe.
    - **Use `<numbers>` constants.** `std::numbers::pi`, `e`, `phi` and `egamma` are exact to `double` precision, unlike a hand-typed `3.14159`.

**Proof pitfall: the hidden-constant bug.** Inductively "proving" \(\sum_{k=1}^{n} k = O(n)\) by writing \(O(n) + (n+1) = O(n+1)\) is wrong. The constant hidden in \(O\) grows at every step, so no single constant works for all \(n\) ([CLRS §A.2, p. 1150]({{CLRS_URL}}#page=1171)). When proving an asymptotic bound by induction, name the constant (\(\le c \cdot g(n)\)) and carry it through the proof.

**Series pitfall: a ratio below 1 is not enough.** In the harmonic series the ratio of consecutive terms, \(k/(k+1)\), is always below 1, yet the series diverges. To bound a series by a geometric one you need a ratio bounded by a fixed \(r < 1\) ([CLRS p. 1152]({{CLRS_URL}}#page=1173)).

## Implementation

=== "C"

    ```c linenums="1"
    --8<-- "src/c/foundations/math_toolkit.c"
    ```

=== "C++"

    ```cpp linenums="1"
    --8<-- "src/cpp/foundations/math_toolkit.cpp"
    ```

??? example "Run it"

    ```bash
    scripts/run_tests.sh src/c/foundations/math_toolkit.c src/cpp/foundations/math_toolkit.cpp
    ```

Every closed form is tested against a brute-force loop over a range of inputs, plus the exact overflow boundary. For example, the triangular number of \(6\,074\,000\,999\) is the largest one that fits in 64 bits. The C++ version repeats the important checks as `static_assert`s.

## Practice problems

1. Prove \(\log X < X\) for all \(X > 0\), and \(\log(A^B) = B \log A\). — [Weiss Ex. 1.7, p. 47]({{WEISS_URL}}#page=66)
2. Evaluate the infinite sums \(\sum 1/4^i\), \(\sum i/4^i\), \(\sum i^2/4^i\) and \(\sum i^N/4^i\). *Hint:* use the "multiply and subtract" trick from §1.2.3. — [Weiss Ex. 1.8, p. 47]({{WEISS_URL}}#page=66)
3. Estimate \(\sum_{i=\lfloor N/2 \rfloor}^{N} 1/i\). *Hint:* it is a difference of two harmonic numbers. — [Weiss Ex. 1.9, p. 47]({{WEISS_URL}}#page=66)
4. Compute \(2^{100} \bmod 5\) by hand, then check it with `pow_mod`. — [Weiss Ex. 1.10, p. 47]({{WEISS_URL}}#page=66)
5. Fibonacci identities: \(\sum_{i=1}^{N-2} F_i = F_N - 2\), \(F_N < \phi^N\), and a closed form for \(F_N\) (Weiss's indexing). — [Weiss Ex. 1.11, p. 47]({{WEISS_URL}}#page=66)
6. Prove \(\sum_{i=1}^{N} (2i-1) = N^2\) and \(\sum i^3 = (\sum i)^2\). — [Weiss Ex. 1.12, p. 47]({{WEISS_URL}}#page=66)
7. Prove \(\lg(n!) = \Theta(n \lg n)\), \(n! = \omega(2^n)\) and \(n! = o(n^n)\). — [CLRS Ex. 3.2-3, p. 60]({{CLRS_URL}}#page=81)
8. Prove by induction that \(F_i = (\phi^i - \hat\phi^i)/\sqrt5\). — [CLRS Ex. 3.2-7, p. 60]({{CLRS_URL}}#page=81)
9. For each pair in the table, decide whether \(A\) is \(O\), \(o\), \(\Omega\), \(\omega\) or \(\Theta\) of \(B\). — [CLRS Problem 3-2, p. 61]({{CLRS_URL}}#page=82)
10. Find a simple formula for \(\sum_{k=1}^{n} (2k-1)\), and show \(\sum_{k \ge 0} k^2 x^k = x(1+x)/(1-x)^3\). — [CLRS Ex. A.1-1 and A.1-3, p. 1149]({{CLRS_URL}}#page=1170)
11. Show \(\sum_{k=1}^{n} 1/k^2\) is bounded by a constant, and that \(H_n = \Omega(\lg n)\) by splitting the sum. — [CLRS Ex. A.2-1 and A.2-3, p. 1156]({{CLRS_URL}}#page=1177)
12. *Coding:* extend `pow_mod` to compute modular inverses for **non-prime** moduli. *Hint:* this needs the extended Euclidean algorithm, covered in topic 13.4. — [CLRS §31.2 EXTENDED-EUCLID, p. 937]({{CLRS_URL}}#page=958)

## Further reading

- The rest of CLRS Appendix A, Problem A-1 (tight bounds on \(\sum k^r\) and \(\sum \lg^s k\)) ([p. 1156]({{CLRS_URL}}#page=1177)).
- Module [01 · Algorithm Analysis](../01-analysis/index.md) builds directly on the growth-rate landmarks above, starting with 01.1 Asymptotic notation.
