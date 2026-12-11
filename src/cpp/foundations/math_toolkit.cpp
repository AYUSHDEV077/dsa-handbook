// 00.1 Mathematical toolkit — modern C++20 implementation
//
// Handbook page : docs/00-foundations/math-toolkit.md
// Primary source: Weiss, DSAA in C++ 4e, Ch. 1 §1.2 "Mathematics Review", pp. 2–8
// Also          : CLRS 3e §3.2 (pp. 53–61), Appendix A (pp. 1145–1157), §31.6 (pp. 954–957)
//
// Build & test  : g++ -std=c++20 -Wall -Wextra -Werror -fsanitize=address,undefined
//                     src/cpp/foundations/math_toolkit.cpp -o /tmp/t && /tmp/t
//
// Same toolkit as the C version, written the C++20 way:
//   - everything integral is constexpr, so many identities are proved by the compiler
//     with static_assert before the program ever runs;
//   - <bit> gives std::bit_width / std::has_single_bit (floor and ceil of lg in O(1));
//   - <numbers> gives std::numbers::phi, pi, e, egamma;
//   - overflow-checked results are std::optional instead of an out-parameter + bool.
#include <bit>
#include <cmath>
#include <concepts>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <numbers>
#include <optional>
#include <source_location>

namespace dsa {

using u64 = std::uint64_t;
using i64 = std::int64_t;

// ---------- logarithms on integers -------------------------------------------
// floor(lg n) = index of the highest set bit; std::nullopt for n == 0 (undefined).
template <std::unsigned_integral T>
constexpr std::optional<int> ilog2_floor(T n) noexcept {
    if (n == 0) return std::nullopt;
    return static_cast<int>(std::bit_width(n)) - 1;
}

template <std::unsigned_integral T>
constexpr std::optional<int> ilog2_ceil(T n) noexcept {
    if (n == 0) return std::nullopt;
    return std::has_single_bit(n) ? *ilog2_floor(n) : *ilog2_floor(n) + 1;
}

// ---------- floors, ceilings and mod -----------------------------------------
template <std::unsigned_integral T>
constexpr T ceil_div(T a, T b) noexcept { return a / b + (a % b != 0); }  // b > 0

// a mod n in [0, n) for n > 0. Built-in % truncates toward zero for negatives.
template <std::signed_integral T>
constexpr T mod_floor(T a, T n) noexcept {
    T r = a % n;
    return r < 0 ? r + n : r;
}

// ---------- modular exponentiation --------------------------------------------
constexpr u64 mul_mod(u64 a, u64 b, u64 m) noexcept {
    a %= m;
    b %= m;
    if (m <= std::numeric_limits<std::uint32_t>::max()) return a * b % m;  // fits in 64 bits
    u64 result = 0;
    for (; b > 0; b >>= 1) {  // double-and-add: never forms a value >= 2m
        if (b & 1) result = (result >= m - a) ? result - (m - a) : result + a;
        a = (a >= m - a) ? a - (m - a) : a + a;
    }
    return result;
}

// a^b mod m, floor(lg b) + 1 loop iterations (repeated squaring).
constexpr u64 pow_mod(u64 a, u64 b, u64 m) noexcept {
    if (m == 1) return 0;
    u64 result = 1, base = a % m;
    for (; b > 0; b >>= 1) {
        if (b & 1) result = mul_mod(result, base, m);
        base = mul_mod(base, base, m);
    }
    return result;
}

// ---------- checked arithmetic and closed-form sums ---------------------------
constexpr std::optional<u64> checked_mul(u64 a, u64 b) noexcept {
    if (a != 0 && b > std::numeric_limits<u64>::max() / a) return std::nullopt;
    return a * b;
}

// 1 + ... + n = n(n+1)/2, dividing the even factor first.
constexpr std::optional<u64> sum_arithmetic(u64 n) noexcept {
    if (n == std::numeric_limits<u64>::max()) return std::nullopt;
    u64 a = n, b = n + 1;
    (a % 2 == 0 ? a : b) /= 2;
    return checked_mul(a, b);
}

// 1^2 + ... + n^2 = n(n+1)(2n+1)/6, cancelling the 2 and the 3 before multiplying.
constexpr std::optional<u64> sum_squares(u64 n) noexcept {
    if (n > (std::numeric_limits<u64>::max() - 1) / 2) return std::nullopt;
    u64 f[3] = {n, n + 1, 2 * n + 1};
    (f[0] % 2 == 0 ? f[0] : f[1]) /= 2;
    for (u64& x : f)
        if (x % 3 == 0) { x /= 3; break; }
    auto t = checked_mul(f[0], f[1]);
    return t ? checked_mul(*t, f[2]) : std::nullopt;
}

// x^0 + ... + x^n via Horner's rule s = s*x + 1 (no division, exact overflow test).
constexpr std::optional<u64> sum_geometric(u64 x, u64 n) noexcept {
    u64 s = 1;
    for (u64 i = 0; i < n; ++i) {
        auto t = checked_mul(s, x);
        if (!t || *t == std::numeric_limits<u64>::max()) return std::nullopt;
        s = *t + 1;
    }
    return s;
}

// ---------- harmonic numbers, lg*, Fibonacci -----------------------------------
inline double harmonic(u64 n) {
    double h = 0.0;
    for (u64 k = n; k >= 1; --k) h += 1.0 / static_cast<double>(k);  // small terms first
    return h;
}

inline int lg_star(double n) {
    int i = 0;
    for (; n > 1.0; ++i) n = std::log2(n);
    return i;
}

constexpr u64 fib(unsigned i) noexcept {  // F_0 = 0, F_1 = 1; exact up to F_93
    u64 a = 0, b = 1;
    for (unsigned k = 0; k < i; ++k) {
        u64 t = a + b;
        a = b;
        b = t;
    }
    return a;
}

inline u64 fib_binet(unsigned i) {  // round(phi^i / sqrt 5), exact for i <= 70 in double
    return static_cast<u64>(std::llround(std::pow(std::numbers::phi, i) / std::sqrt(5.0)));
}

// ---------- compile-time proofs ------------------------------------------------
// If any of these identities were wrong the program would not compile.
static_assert(ilog2_floor(1024u) == 10 && ilog2_ceil(1025u) == 11);
static_assert(!ilog2_floor(0u).has_value());
static_assert(ilog2_ceil(std::numeric_limits<u64>::max()) == 64);
static_assert(ceil_div<u64>(15, 7) == 3 && ceil_div<u64>(14, 7) == 2);
static_assert(mod_floor<i64>(-7, 3) == 2 && -7 % 3 == -1);
static_assert(pow_mod(2, 100, 5) == 1);    // Weiss Ex. 1.10
static_assert(pow_mod(7, 560, 561) == 1);  // CLRS Figure 31.4
static_assert(*sum_arithmetic(100) == 5050);
static_assert(*sum_squares(10) == 385);
static_assert(*sum_geometric(2, 63) == std::numeric_limits<u64>::max());
static_assert(!sum_geometric(2, 64).has_value());
static_assert(fib(93) == 12200160415121876738ULL);

constexpr bool closed_forms_match_loops(u64 limit) {
    u64 s = 0, sq = 0;
    for (u64 n = 1; n <= limit; ++n) {
        s += n;
        sq += n * n;
        if (*sum_arithmetic(n) != s || *sum_squares(n) != sq) return false;
    }
    return true;
}
static_assert(closed_forms_match_loops(500));  // evaluated by the compiler

}  // namespace dsa

// ---------- runtime tests ----------------------------------------------------------
namespace {

int g_failures = 0;
void check(bool ok, const char* expr, std::source_location loc = std::source_location::current()) {
    if (!ok) {
        std::cerr << loc.file_name() << ':' << loc.line() << ": CHECK failed: " << expr << '\n';
        ++g_failures;
    }
}
#define CHECK(cond) check(static_cast<bool>(cond), #cond)

using namespace dsa;

void test_logs() {
    for (u64 n = 1; n <= 5000; ++n) {
        int f = *ilog2_floor(n), c = *ilog2_ceil(n);
        CHECK((u64{1} << f) <= n && n < (u64{1} << (f + 1)));
        CHECK(n <= (u64{1} << c) && (c == 0 || (u64{1} << (c - 1)) < n));
    }
    CHECK(std::abs(std::log(1000.0) / std::log(10.0) - 3.0) < 1e-12);  // change of base
}

void test_floor_ceil_mod() {
    constexpr u64 max = std::numeric_limits<u64>::max();
    CHECK(ceil_div(max, u64{2}) == max / 2 + 1);  // (a + b - 1) / b would overflow here
    for (u64 n = 0; n <= 200; ++n) {
        CHECK(ceil_div(n, u64{2}) + n / 2 == n);
        for (u64 a = 1; a <= 6; ++a)
            for (u64 b = 1; b <= 6; ++b) CHECK(ceil_div(ceil_div(n, a), b) == ceil_div(n, a * b));
    }
    for (i64 a = -50; a <= 50; ++a) {
        i64 r = mod_floor<i64>(a, 7);
        CHECK(0 <= r && r < 7 && (a - r) % 7 == 0);
    }
}

void test_pow_mod() {
    for (u64 a = 0; a < 20; ++a)
        for (u64 b = 0; b < 20; ++b) {
            u64 naive = 1;
            for (u64 k = 0; k < b; ++k) naive = naive * a % 97;
            CHECK(pow_mod(a, b, 97) == naive);
        }
    constexpr u64 p = 1'000'000'007;
    for (u64 a = 1; a < 200; ++a) CHECK(mul_mod(a, pow_mod(a, p - 2, p), p) == 1);  // Fermat inverse
    constexpr u64 big = 0xFFFF'FFFF'FFFF'FFC5;  // 2^64 - 59, prime
    CHECK(mul_mod(big - 1, big - 1, big) == 1);
    CHECK(pow_mod(3, big - 1, big) == 1);
    CHECK(pow_mod(123, 456, 1) == 0);
}

void test_sums() {
    CHECK(sum_arithmetic(6'074'000'999).has_value());
    CHECK(!sum_arithmetic(6'074'001'000).has_value());
    CHECK(!sum_squares(std::numeric_limits<u64>::max() / 2).has_value());
    CHECK(sum_arithmetic(0) == 0u && sum_squares(0) == 0u && sum_geometric(10, 0) == 1u);
    for (u64 n = 0; n <= 62; ++n) CHECK(sum_geometric(2, n) == (u64{1} << (n + 1)) - 1);
    CHECK(sum_geometric(3, 4) == 121u);

    double partial = 0.0;
    for (int i = 1; i < 200; ++i) partial += i / std::pow(2.0, i);
    CHECK(std::abs(partial - 2.0) < 1e-12);  // sum i/2^i = 2
}

void test_harmonic_and_growth() {
    CHECK(harmonic(0) == 0.0 && harmonic(1) == 1.0);
    for (u64 n = 1; n <= 100'000; n = n * 3 + 1) {
        double h = harmonic(n);
        CHECK(std::log(static_cast<double>(n) + 1.0) <= h + 1e-12);
        CHECK(h <= std::log(static_cast<double>(n)) + 1.0 + 1e-12);
    }
    CHECK(std::abs(harmonic(1'000'000) - std::log(1e6) - std::numbers::egamma) < 1e-5);
    CHECK(lg_star(2.0) == 1 && lg_star(16.0) == 3 && lg_star(65536.0) == 4 && lg_star(1e300) == 5);

    double fact = 1.0;
    for (int n = 1; n <= 30; ++n) {
        fact *= n;
        double base = std::sqrt(2.0 * std::numbers::pi * n) * std::pow(n / std::numbers::e, n);
        CHECK(base * std::exp(1.0 / (12.0 * n + 1.0)) < fact * (1 + 1e-12));
        CHECK(fact < base * std::exp(1.0 / (12.0 * n)) * (1 + 1e-12));
    }
}

void test_fibonacci() {
    for (unsigned i = 0; i <= 70; ++i) CHECK(fib_binet(i) == fib(i));
    for (unsigned i = 1; i <= 80; ++i) CHECK(static_cast<double>(fib(i + 1)) < std::pow(5.0 / 3.0, i));
    CHECK(fib(12) == 144 && 144 > 11 * 11);  // Weiss's counterexample, his F_11 = CLRS F_12
}

}  // namespace

int main() {
    test_logs();
    test_floor_ceil_mod();
    test_pow_mod();
    test_sums();
    test_harmonic_and_growth();
    test_fibonacci();
    if (g_failures) {
        std::cerr << g_failures << " check(s) failed\n";
        return EXIT_FAILURE;
    }
    std::cout << "all tests passed\n";
    return EXIT_SUCCESS;
}
