/*
 * 00.1 Mathematical toolkit — pure C17 implementation
 *
 * Handbook page : docs/00-foundations/math-toolkit.md
 * Primary source: Weiss, DSAA in C++ 4e, Ch. 1 §1.2 "Mathematics Review", pp. 2–8
 * Also          : CLRS 3e §3.2 (pp. 53–61), Appendix A (pp. 1145–1157), §31.6 (pp. 954–957)
 *
 * Build & test  : gcc -std=c17 -Wall -Wextra -Werror -fsanitize=address,undefined \
 *                     src/c/foundations/math_toolkit.c -o /tmp/t -lm && /tmp/t
 *
 * The formulas from the math review, turned into code that is exact on integers:
 *   - floor/ceil of lg n and of a/b without floating point
 *   - a mod n that is never negative (C's % is not the math "mod" for negatives)
 *   - modular exponentiation by repeated squaring, O(lg b) multiplications
 *   - closed forms for arithmetic, square and geometric sums, with overflow detection
 *   - harmonic numbers, the iterated logarithm lg*, Fibonacci via the golden ratio
 * main() checks every closed form against a brute-force loop, plus the edge cases.
 */
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/* ---------- test helper -------------------------------------------------- */
static int g_failures = 0;
#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, \
                    #cond);                                                  \
            ++g_failures;                                                    \
        }                                                                    \
    } while (0)

/* ---------- logarithms on integers --------------------------------------- */

/* floor(lg n) for n >= 1: the index of the highest set bit. Returns -1 for n == 0,
 * where the logarithm is undefined. O(lg n) loop, no floating point. */
static int ilog2_floor(uint64_t n) {
    if (n == 0) return -1;
    int k = 0;
    while (n >>= 1) ++k;
    return k;
}

/* ceil(lg n) for n >= 1: the number of halvings needed to get down to 1. */
static int ilog2_ceil(uint64_t n) {
    if (n == 0) return -1;
    int f = ilog2_floor(n);
    return ((n & (n - 1)) == 0) ? f : f + 1; /* exact power of two? */
}

/* ---------- floors, ceilings and mod ------------------------------------- */

/* ceil(a / b) for b > 0. The textbook form (a + b - 1) / b overflows when a is
 * close to UINT64_MAX; quotient + "was there a remainder" never does. */
static uint64_t ceil_div(uint64_t a, uint64_t b) {
    return a / b + (a % b != 0);
}

/* Mathematical a mod n for n > 0: always in [0, n), i.e. a - n*floor(a/n).
 * C's % truncates toward zero, so -7 % 3 == -1 while -7 mod 3 == 2. */
static int64_t mod_floor(int64_t a, int64_t n) {
    int64_t r = a % n;
    return (r < 0) ? r + n : r;
}

/* ---------- modular exponentiation (repeated squaring) ------------------- */

/* (a * b) mod m without overflow for any 64-bit m.
 * If m fits in 32 bits the product of two residues fits in 64 bits; otherwise use
 * "double and add" (multiplication by repeated doubling), O(lg b) steps. */
static uint64_t mul_mod(uint64_t a, uint64_t b, uint64_t m) {
    a %= m;
    b %= m;
    if (m <= UINT32_MAX) return (a * b) % m;
    uint64_t result = 0;
    while (b > 0) {
        if (b & 1) {
            result = (result >= m - a) ? result - (m - a) : result + a; /* (result + a) mod m */
        }
        a = (a >= m - a) ? a - (m - a) : a + a; /* (2a) mod m */
        b >>= 1;
    }
    return result;
}

/* a^b mod m for m >= 1, scanning the bits of b from least significant up.
 * Invariant: result * base^e == a^b (mod m), where e is the part of b not yet
 * processed. Each iteration halves e, so the loop runs floor(lg b) + 1 times. */
static uint64_t pow_mod(uint64_t a, uint64_t b, uint64_t m) {
    if (m == 1) return 0;
    uint64_t result = 1, base = a % m;
    while (b > 0) {
        if (b & 1) result = mul_mod(result, base, m);
        base = mul_mod(base, base, m);
        b >>= 1;
    }
    return result;
}

/* ---------- checked arithmetic -------------------------------------------- */

static bool add_u64(uint64_t a, uint64_t b, uint64_t *out) {
    if (a > UINT64_MAX - b) return false;
    *out = a + b;
    return true;
}

static bool mul_u64(uint64_t a, uint64_t b, uint64_t *out) {
    if (a != 0 && b > UINT64_MAX / a) return false;
    *out = a * b;
    return true;
}

/* ---------- closed-form sums ---------------------------------------------- */

/* 1 + 2 + ... + n = n(n+1)/2. Divide the even factor first so the intermediate
 * product cannot overflow when the final answer fits. Returns false on overflow. */
static bool sum_arithmetic(uint64_t n, uint64_t *out) {
    uint64_t a = n, b = n + 1; /* n + 1 wraps only for n == UINT64_MAX; caught below */
    if (n == UINT64_MAX) return false;
    if (a % 2 == 0) a /= 2; else b /= 2;
    return mul_u64(a, b, out);
}

/* 1^2 + 2^2 + ... + n^2 = n(n+1)(2n+1)/6. Exactly one of n, n+1 is even and exactly
 * one of n, n+1, 2n+1 is divisible by 3, so we cancel the 2 and the 3 before
 * multiplying. */
static bool sum_squares(uint64_t n, uint64_t *out) {
    if (n > (UINT64_MAX - 1) / 2) return false;
    uint64_t f[3] = {n, n + 1, 2 * n + 1};
    if (f[0] % 2 == 0) f[0] /= 2; else f[1] /= 2;
    for (int i = 0; i < 3; ++i) {
        if (f[i] % 3 == 0) { f[i] /= 3; break; }
    }
    uint64_t t;
    return mul_u64(f[0], f[1], &t) && mul_u64(t, f[2], out);
}

/* x^0 + x^1 + ... + x^n for integer x >= 2: (x^(n+1) - 1) / (x - 1).
 * Computed by Horner's rule s = s*x + 1, which needs no division and reports
 * overflow exactly when the true sum exceeds UINT64_MAX. */
static bool sum_geometric(uint64_t x, uint64_t n, uint64_t *out) {
    uint64_t s = 1;
    for (uint64_t i = 0; i < n; ++i) {
        if (!mul_u64(s, x, &s) || !add_u64(s, 1, &s)) return false;
    }
    *out = s;
    return true;
}

/* ---------- harmonic numbers, lg*, Fibonacci ------------------------------ */

/* H_n = 1 + 1/2 + ... + 1/n, summed smallest-first to reduce rounding error. */
static double harmonic(uint64_t n) {
    double h = 0.0;
    for (uint64_t k = n; k >= 1; --k) h += 1.0 / (double)k;
    return h;
}

/* lg* n = min { i >= 0 : lg^(i) n <= 1 }: how many times lg must be applied. */
static int lg_star(double n) {
    int i = 0;
    while (n > 1.0) {
        n = log2(n);
        ++i;
    }
    return i;
}

/* F_0 = 0, F_1 = 1, F_i = F_{i-1} + F_{i-2} (CLRS convention). Exact up to F_93. */
static uint64_t fib(unsigned i) {
    uint64_t a = 0, b = 1;
    for (unsigned k = 0; k < i; ++k) {
        uint64_t t = a + b;
        a = b;
        b = t;
    }
    return a;
}

/* F_i = round(phi^i / sqrt 5). Exact in double precision only while the result
 * stays well below 2^53, so the tests stop at i = 70. */
static uint64_t fib_binet(unsigned i) {
    const double phi = (1.0 + sqrt(5.0)) / 2.0;
    return (uint64_t)llround(pow(phi, (double)i) / sqrt(5.0));
}

/* ---------- tests --------------------------------------------------------- */

static void test_logs(void) {
    CHECK(ilog2_floor(0) == -1 && ilog2_ceil(0) == -1); /* lg 0 is undefined */
    CHECK(ilog2_floor(1) == 0 && ilog2_ceil(1) == 0);
    CHECK(ilog2_floor(1024) == 10 && ilog2_ceil(1024) == 10);
    CHECK(ilog2_floor(1048576) == 20);
    CHECK(ilog2_floor(1025) == 10 && ilog2_ceil(1025) == 11);
    CHECK(ilog2_floor(UINT64_MAX) == 63 && ilog2_ceil(UINT64_MAX) == 64);
    for (uint64_t n = 1; n <= 5000; ++n) {
        int f = ilog2_floor(n), c = ilog2_ceil(n);
        /* defining property: 2^f <= n < 2^(f+1) and 2^(c-1) < n <= 2^c */
        CHECK((1ULL << f) <= n && n < (1ULL << (f + 1)));
        CHECK(n <= (1ULL << c) && (c == 0 || (1ULL << (c - 1)) < n));
    }
    /* change of base: log_A B = log_C B / log_C A */
    CHECK(fabs(log(1000.0) / log(10.0) - 3.0) < 1e-12);
    /* lg(AB) = lg A + lg B and lg(A^B) = B lg A */
    CHECK(fabs(log2(48.0) - (log2(6.0) + log2(8.0))) < 1e-12);
    CHECK(fabs(log2(pow(3.0, 7.0)) - 7.0 * log2(3.0)) < 1e-12);
}

static void test_floor_ceil_mod(void) {
    CHECK(ceil_div(0, 7) == 0);
    CHECK(ceil_div(14, 7) == 2 && ceil_div(15, 7) == 3);
    CHECK(ceil_div(UINT64_MAX, 2) == (UINT64_MAX / 2) + 1); /* no overflow */
    for (uint64_t n = 0; n <= 200; ++n) {
        CHECK(ceil_div(n, 2) + n / 2 == n);                   /* ceil(n/2) + floor(n/2) = n */
        for (uint64_t a = 1; a <= 6; ++a)
            for (uint64_t b = 1; b <= 6; ++b) {
                CHECK(ceil_div(ceil_div(n, a), b) == ceil_div(n, a * b)); /* nested ceilings */
                CHECK((n / a) / b == n / (a * b));                      /* nested floors */
            }
    }
    CHECK(-7 % 3 == -1);             /* C truncates toward zero... */
    CHECK(mod_floor(-7, 3) == 2);    /* ...the math definition does not */
    CHECK(mod_floor(7, 3) == 1 && mod_floor(0, 5) == 0 && mod_floor(-15, 5) == 0);
    for (int64_t a = -50; a <= 50; ++a) {
        int64_t r = mod_floor(a, 7);
        CHECK(0 <= r && r < 7 && (a - r) % 7 == 0);
    }
    CHECK(mod_floor(81, 10) == mod_floor(61, 10)); /* 81 ≡ 61 ≡ 1 (mod 10) */
}

static void test_pow_mod(void) {
    CHECK(pow_mod(2, 100, 5) == 1);       /* 2^100 mod 5 (Weiss Ex. 1.10) */
    CHECK(pow_mod(7, 560, 561) == 1);     /* CLRS Figure 31.4 */
    CHECK(pow_mod(5, 0, 13) == 1);        /* a^0 = 1 */
    CHECK(pow_mod(0, 0, 13) == 1);        /* convention 0^0 = 1 */
    CHECK(pow_mod(0, 5, 13) == 0);
    CHECK(pow_mod(123, 456, 1) == 0);     /* everything is 0 mod 1 */
    for (uint64_t a = 0; a < 20; ++a)     /* brute force on small inputs */
        for (uint64_t b = 0; b < 20; ++b) {
            uint64_t naive = 1 % 97;
            for (uint64_t k = 0; k < b; ++k) naive = naive * a % 97;
            CHECK(pow_mod(a, b, 97) == naive);
        }
    /* Fermat: p prime, 0 < a < p  =>  a^(p-1) ≡ 1 and a^(p-2) is the inverse of a */
    const uint64_t p = 1000000007ULL;
    for (uint64_t a = 1; a < 200; ++a) {
        CHECK(pow_mod(a, p - 1, p) == 1);
        CHECK(mul_mod(a, pow_mod(a, p - 2, p), p) == 1);
    }
    /* a modulus above 2^32 exercises the overflow-free mul_mod path */
    const uint64_t big = 0xFFFFFFFFFFFFFFC5ULL; /* 2^64 - 59, the largest 64-bit prime */
    CHECK(mul_mod(big - 1, big - 1, big) == 1); /* (-1)(-1) = 1 */
    CHECK(pow_mod(3, big - 1, big) == 1);
    /* every inverse mod a small prime exists and is unique (Weiss §1.2.4) */
    for (uint64_t a = 1; a < 11; ++a) {
        int count = 0;
        for (uint64_t x = 1; x < 11; ++x) count += (a * x % 11 == 1);
        CHECK(count == 1);
    }
}

static void test_sums(void) {
    uint64_t s, brute;
    CHECK(sum_arithmetic(0, &s) && s == 0);
    CHECK(sum_squares(0, &s) && s == 0);
    brute = 0;
    uint64_t brute_sq = 0;
    for (uint64_t n = 1; n <= 2000; ++n) {
        brute += n;
        brute_sq += n * n;
        CHECK(sum_arithmetic(n, &s) && s == brute);
        CHECK(sum_squares(n, &s) && s == brute_sq);
    }
    /* largest n whose triangular number fits: n(n+1)/2 <= 2^64 - 1 */
    CHECK(sum_arithmetic(6074000999ULL, &s));
    CHECK(!sum_arithmetic(6074001000ULL, &s));
    CHECK(!sum_arithmetic(UINT64_MAX, &s));
    CHECK(!sum_squares(UINT64_MAX / 2, &s));

    /* geometric: 1 + 2 + ... + 2^n = 2^(n+1) - 1 */
    for (uint64_t n = 0; n <= 62; ++n) CHECK(sum_geometric(2, n, &s) && s == (1ULL << (n + 1)) - 1);
    CHECK(sum_geometric(2, 63, &s) && s == UINT64_MAX); /* exactly fits */
    CHECK(!sum_geometric(2, 64, &s));                   /* 2^65 - 1 does not */
    CHECK(sum_geometric(3, 4, &s) && s == 121);         /* (3^5 - 1)/2 */
    CHECK(sum_geometric(10, 0, &s) && s == 1);          /* empty power sum */

    /* infinite geometric series with 0 < A < 1 converges to 1/(1-A) */
    double partial = 0.0, term = 1.0;
    for (int i = 0; i < 200; ++i) { partial += term; term *= 0.25; }
    CHECK(fabs(partial - 4.0 / 3.0) < 1e-12);
    /* sum i/2^i = 2 */
    partial = 0.0;
    for (int i = 1; i < 200; ++i) partial += i / pow(2.0, i);
    CHECK(fabs(partial - 2.0) < 1e-12);
    /* telescoping: sum_{k=1}^{n-1} 1/(k(k+1)) = 1 - 1/n */
    for (int n = 2; n <= 100; ++n) {
        double t = 0.0;
        for (int k = 1; k < n; ++k) t += 1.0 / ((double)k * (k + 1));
        CHECK(fabs(t - (1.0 - 1.0 / n)) < 1e-12);
    }
}

static void test_harmonic_and_growth(void) {
    CHECK(harmonic(0) == 0.0);
    CHECK(harmonic(1) == 1.0);
    for (uint64_t n = 1; n <= 100000; n = n * 3 + 1) {
        double h = harmonic(n);
        CHECK(log((double)n + 1.0) <= h + 1e-12);   /* lower bound by integration */
        CHECK(h <= log((double)n) + 1.0 + 1e-12);   /* upper bound by integration */
        CHECK(h <= ilog2_floor(n) + 1 + 1e-12);     /* bound by splitting into lg n + 1 blocks */
    }
    double gap = harmonic(1000000) - log(1000000.0); /* tends to Euler's gamma */
    CHECK(fabs(gap - 0.5772156649) < 1e-5);

    CHECK(lg_star(1.0) == 0 && lg_star(2.0) == 1 && lg_star(4.0) == 2);
    CHECK(lg_star(16.0) == 3 && lg_star(65536.0) == 4);
    CHECK(lg_star(1e300) == 5); /* any n we will ever meet has lg* n <= 5 */

    /* n! is sandwiched by Stirling with alpha in (1/(12n+1), 1/(12n)) */
    const double pi = 3.14159265358979323846, e = 2.71828182845904523536; /* M_PI is not ISO C */
    double fact = 1.0;
    for (int n = 1; n <= 30; ++n) {
        fact *= n;
        double base = sqrt(2.0 * pi * n) * pow(n / e, n);
        CHECK(base * exp(1.0 / (12.0 * n + 1.0)) < fact * (1 + 1e-12));
        CHECK(fact < base * exp(1.0 / (12.0 * n)) * (1 + 1e-12));
    }
}

static void test_fibonacci(void) {
    CHECK(fib(0) == 0 && fib(1) == 1 && fib(2) == 1 && fib(10) == 55);
    CHECK(fib(93) == 12200160415121876738ULL); /* largest that fits in 64 bits */
    for (unsigned i = 0; i <= 70; ++i) CHECK(fib_binet(i) == fib(i));
    /* Weiss indexes from F_0 = 1, i.e. his F_i is CLRS's F_{i+1}. His claims: */
    for (unsigned i = 1; i <= 80; ++i) CHECK((double)fib(i + 1) < pow(5.0 / 3.0, i));
    CHECK(fib(11 + 1) == 144 && 144 > 11 * 11); /* counterexample to F_k <= k^2 */
    /* sum_{i=1}^{N-2} F_i = F_N - 2 in Weiss's indexing (Ex. 1.11a) */
    for (unsigned n = 3; n <= 60; ++n) {
        uint64_t s = 0;
        for (unsigned i = 1; i <= n - 2; ++i) s += fib(i + 1);
        CHECK(s == fib(n + 1) - 2);
    }
}

int main(void) {
    test_logs();
    test_floor_ceil_mod();
    test_pow_mod();
    test_sums();
    test_harmonic_and_growth();
    test_fibonacci();
    if (g_failures) {
        fprintf(stderr, "%d check(s) failed\n", g_failures);
        return EXIT_FAILURE;
    }
    puts("all tests passed");
    return EXIT_SUCCESS;
}
