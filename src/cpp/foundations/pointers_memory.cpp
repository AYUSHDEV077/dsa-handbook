// 00.2 Pointers, structs, dynamic memory & multidimensional arrays — modern C++20
//
// Handbook page : docs/00-foundations/pointers-memory.md
// Primary source: Horowitz, Sahni & Anderson-Freed, Fundamentals of Data Structures in C,
//                 Ch. 4 §4.1 "Pointers", pp. 135–139
// Also          : Weiss 4e §1.5.1 (pointers, new/delete, leaks) pp. 21–23,
//                 §1.5.7 (C-style arrays and strings) pp. 35–36;
//                 CLRS 3e §10.3 (implementing pointers and objects) pp. 241–246;
//                 HSF §2.2 (structs/unions) pp. 53–59, §2.5 (multidimensional arrays) pp. 78–80
//
// Build & test  : g++ -std=c++20 -Wall -Wextra -Werror -fsanitize=address,undefined
//                     src/cpp/foundations/pointers_memory.cpp -o /tmp/t && /tmp/t
//
// The C version manages every byte by hand. Here the same ideas are expressed so that
// the compiler and the library do the bookkeeping:
//   raw pointer + size        -> std::span            (bounds travel with the pointer)
//   malloc/free               -> std::unique_ptr / containers (RAII: freed on every path)
//   tagged union              -> std::variant + std::visit (the tag cannot get out of sync)
//   row-major double*         -> Matrix<T> over std::vector<T>, with checked at()
//   CLRS index-based pool     -> NodePool<T> with a free-list stack
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <memory>
#include <numbers>
#include <source_location>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

namespace dsa {

// ========== 1. pointers and spans ==============================================
inline long sum_ints(std::span<const int> a) {  // the size is part of the argument
    long s = 0;
    for (int x : a) s += x;
    return s;
}

// ========== 2. struct layout, checked at compile time ===========================
struct Padded {
    char c;
    double d;
    char e;
};
struct Reordered {
    double d;
    char c;
    char e;
};
static_assert(std::is_standard_layout_v<Padded>);  // offsetof is only defined for these
static_assert(offsetof(Padded, d) % alignof(double) == 0);
static_assert(sizeof(Padded) % alignof(Padded) == 0);
static_assert(sizeof(Reordered) <= sizeof(Padded));

struct Person {
    std::string name;
    int age = 0;
    float salary = 0;
    bool operator==(const Person&) const = default;  // C++20: member-wise equality for free
};

// ========== 3. tagged union -> std::variant =====================================
struct Circle { double r; };
struct Rect { double w, h; };
struct Triangle { double a, b, c; };
using Shape = std::variant<Circle, Rect, Triangle>;

template <class... Fs>
struct overloaded : Fs... { using Fs::operator()...; };

inline double shape_area(const Shape& s) {
    return std::visit(
        overloaded{
            [](const Circle& c) { return c.r < 0 ? -1.0 : std::numbers::pi * c.r * c.r; },
            [](const Rect& r) { return (r.w < 0 || r.h < 0) ? -1.0 : r.w * r.h; },
            [](const Triangle& t) {
                if (t.a <= 0 || t.b <= 0 || t.c <= 0 || t.a + t.b <= t.c || t.a + t.c <= t.b ||
                    t.b + t.c <= t.a)
                    return -1.0;
                double p = (t.a + t.b + t.c) / 2, q = p * (p - t.a) * (p - t.b) * (p - t.c), r = q;
                for (int it = 0; it < 60 && r > 0; ++it) r = 0.5 * (r + q / r);  // Newton sqrt
                return r;
            }},
        s);  // forgetting an alternative is a compile error, not a silent bug
}

// ========== 4. owning linked chain with unique_ptr ==============================
// Each node owns the next. Destroying the head frees the whole chain automatically,
// but the default destructor would recurse once per node and can overflow the stack
// on a long list, so ~Chain unlinks iteratively.
struct Node {
    int value;
    std::unique_ptr<Node> next;
    static inline long live = 0;  // instrumentation for the tests
    explicit Node(int v) : value(v) { ++live; }
    ~Node() { --live; }
    Node(const Node&) = delete;
    Node& operator=(const Node&) = delete;
};

class Chain {
public:
    Chain() = default;
    Chain(Chain&&) noexcept = default;
    Chain& operator=(Chain&&) noexcept = default;
    ~Chain() { clear(); }

    void push_front(int v) {
        auto n = std::make_unique<Node>(v);  // no naked new
        n->next = std::move(head_);
        head_ = std::move(n);
    }
    void clear() noexcept {
        while (head_) head_ = std::move(head_->next);  // frees one node per step, no recursion
    }
    [[nodiscard]] std::vector<int> values() const {
        std::vector<int> out;
        for (const Node* p = head_.get(); p; p = p->next.get()) out.push_back(p->value);
        return out;
    }

private:
    std::unique_ptr<Node> head_;
};

// ========== 5. row-major matrix ===================================================
template <class T>
class Matrix {
public:
    Matrix(std::size_t rows, std::size_t cols) : rows_(rows), cols_(cols) {
        if (cols != 0 && rows > std::numeric_limits<std::size_t>::max() / cols)
            throw std::length_error("Matrix: rows * cols overflows size_t");
        data_.resize(rows * cols);  // vector checks max_size() and throws if too large
    }
    T& operator()(std::size_t i, std::size_t j) noexcept { return data_[i * cols_ + j]; }  // unchecked
    T& at(std::size_t i, std::size_t j) {                                              // checked
        if (i >= rows_ || j >= cols_) throw std::out_of_range("Matrix::at");
        return data_[i * cols_ + j];
    }
    std::span<T> row(std::size_t i) { return std::span<T>(data_).subspan(i * cols_, cols_); }
    [[nodiscard]] std::size_t rows() const noexcept { return rows_; }
    [[nodiscard]] std::size_t cols() const noexcept { return cols_; }
    [[nodiscard]] std::span<const T> raw() const noexcept { return data_; }

private:
    std::size_t rows_, cols_;
    std::vector<T> data_;  // Rule of Zero: copy, move and destroy are all correct by default
};

template <std::size_t N>
constexpr std::size_t rowmajor_offset(const std::array<std::size_t, N>& dims,
                                      const std::array<std::size_t, N>& idx) {
    std::size_t off = 0;
    for (std::size_t j = 0; j < N; ++j) {
        if (idx[j] >= dims[j]) throw std::out_of_range("rowmajor_offset");
        off = off * dims[j] + idx[j];
    }
    return off;
}
static_assert(rowmajor_offset<3>({3, 4, 5}, {2, 3, 4}) == 59);  // the last element of 3x4x5

// ========== 6. CLRS §10.3: index-based object pool ===============================
// "Pointers" are indices into parallel vectors; free slots form a stack threaded
// through next_. Indices stay valid when the vectors move or the pool is copied,
// which raw pointers into a std::vector would not.
template <class T>
class NodePool {
public:
    static constexpr std::size_t nil = std::numeric_limits<std::size_t>::max();

    explicit NodePool(std::size_t capacity) : key_(capacity), next_(capacity), prev_(capacity, nil) {
        for (std::size_t i = 0; i < capacity; ++i) next_[i] = (i + 1 < capacity) ? i + 1 : nil;
        free_ = capacity ? 0 : nil;
    }
    bool push_front(T key) {
        if (free_ == nil) return false;  // out of space
        std::size_t x = free_;
        free_ = next_[x];  // ALLOCATE-OBJECT
        key_[x] = std::move(key);
        next_[x] = head_;
        prev_[x] = nil;
        if (head_ != nil) prev_[head_] = x;
        head_ = x;
        ++size_;
        return true;
    }
    [[nodiscard]] std::size_t find(const T& key) const {
        std::size_t x = head_;
        while (x != nil && !(key_[x] == key)) x = next_[x];
        return x;
    }
    void erase(std::size_t x) {
        if (prev_[x] != nil) next_[prev_[x]] = next_[x];
        else head_ = next_[x];
        if (next_[x] != nil) prev_[next_[x]] = prev_[x];
        next_[x] = free_;  // FREE-OBJECT
        free_ = x;
        --size_;
    }
    [[nodiscard]] std::vector<T> values() const {
        std::vector<T> out;
        for (std::size_t x = head_; x != nil; x = next_[x]) out.push_back(key_[x]);
        return out;
    }
    [[nodiscard]] std::size_t head() const noexcept { return head_; }
    [[nodiscard]] std::size_t size() const noexcept { return size_; }

private:
    std::vector<T> key_;
    std::vector<std::size_t> next_, prev_;
    std::size_t free_ = nil, head_ = nil, size_ = 0;
};

}  // namespace dsa

// ========== tests =====================================================================
namespace {

int g_failures = 0;
void check(bool ok, const char* expr, std::source_location loc = std::source_location::current()) {
    if (!ok) {
        std::cerr << loc.file_name() << ':' << loc.line() << ": CHECK failed: " << expr << '\n';
        ++g_failures;
    }
}
#define CHECK(cond) check(static_cast<bool>(cond), #cond)

template <class F>
bool throws(F&& f) {
    try {
        f();
    } catch (const std::exception&) {
        return true;
    }
    return false;
}

using namespace dsa;

void test_pointers_and_spans() {
    int i = 0;
    int* pi = &i;
    *pi = 10;
    CHECK(i == 10);

    int a[5] = {0, 1, 2, 3, 4};
    for (std::size_t k = 0; k < 5; ++k) CHECK(a[k] == *(a + k) && &a[k] == a + k);
    CHECK(&a[4] - &a[1] == 3);
    CHECK(sum_ints(a) == 10);                       // span deduces the length 5 from the array
    CHECK(sum_ints(std::span<const int>(a).subspan(1, 2)) == 3);
    CHECK(sum_ints({}) == 0);

    std::vector<int> v{1, 2, 3};
    int* first = v.data();
    CHECK(*first == 1);
    v.reserve(v.capacity() + 100);  // may move the buffer: `first` must not be used after this
    first = v.data();               // re-fetch instead of using the dangling pointer
    CHECK(*first == 1);
}

void test_structs_and_variants() {
    Person a{"james", 10, 35000.0f};
    Person b = a;
    CHECK(a == b);
    b.age = 11;
    CHECK(a != b);

    CHECK(shape_area(Circle{1.0}) > 3.14159 && shape_area(Circle{1.0}) < 3.1416);
    CHECK(shape_area(Rect{3, 4}) == 12.0);
    CHECK(std::abs(shape_area(Triangle{3, 4, 5}) - 6.0) < 1e-9);
    CHECK(shape_area(Triangle{1, 2, 3}) == -1.0);
    Shape s = Rect{1, 1};
    CHECK(std::holds_alternative<Rect>(s) && !std::get_if<Circle>(&s));  // safe access by type
    CHECK(throws([&] { (void)std::get<Circle>(s); }));                   // wrong member: exception
}

void test_unique_ptr_chain() {
    CHECK(Node::live == 0);
    {
        Chain c;
        for (int k = 0; k < 3; ++k) c.push_front(k);
        CHECK(c.values() == std::vector<int>({2, 1, 0}));
        CHECK(Node::live == 3);
        Chain moved = std::move(c);  // ownership transfer, nothing copied
        CHECK(moved.values().size() == 3 && c.values().empty());
    }
    CHECK(Node::live == 0);  // every node freed when the scope ended

    {
        Chain longc;  // deep enough that a recursive destructor could exhaust the stack
        for (int k = 0; k < 200'000; ++k) longc.push_front(k);
        CHECK(Node::live == 200'000);
    }
    CHECK(Node::live == 0);

    auto p = std::make_unique<int>(1024);
    int* observer = p.get();  // non-owning view; fine while p is alive
    CHECK(*observer == 1024);
    p.reset();                // frees; observer is now dangling, so it must not be used
    CHECK(p == nullptr);
}

void test_matrix() {
    Matrix<double> m(3, 4);
    m(2, 3) = 7.5;
    CHECK(m.raw()[2 * 4 + 3] == 7.5);
    CHECK(m.row(2)[3] == 7.5 && m.row(2).size() == 4);
    CHECK(throws([&] { m.at(3, 0) = 1; }));
    CHECK(throws([&] { m.at(0, 4) = 1; }));
    Matrix<double> empty(0, 5);
    CHECK(empty.raw().empty() && throws([&] { empty.at(0, 0); }));
    CHECK(throws([] { Matrix<double> h(std::numeric_limits<std::size_t>::max() / 2, 3); }));

    Matrix<int> copy(2, 2);
    copy(0, 0) = 1;
    Matrix<int> other = copy;  // deep copy via vector
    other(0, 0) = 2;
    CHECK(copy(0, 0) == 1);

    int native[3][4][5];
    for (std::size_t a = 0; a < 3; ++a)
        for (std::size_t b = 0; b < 4; ++b)
            for (std::size_t c = 0; c < 5; ++c) {
                auto bytes = static_cast<std::size_t>(reinterpret_cast<char*>(&native[a][b][c]) -
                                                      reinterpret_cast<char*>(native));
                CHECK(rowmajor_offset<3>({3, 4, 5}, {a, b, c}) == bytes / sizeof(int));
            }
    CHECK(throws([] { (void)rowmajor_offset<3>({3, 4, 5}, {0, 4, 0}); }));
}

void test_node_pool() {
    NodePool<int> p(4);
    for (int k : {1, 4, 16, 9}) CHECK(p.push_front(k));
    CHECK(!p.push_front(25));  // out of space
    CHECK(p.values() == std::vector<int>({9, 16, 4, 1}));
    std::size_t x = p.find(16);
    CHECK(x != NodePool<int>::nil && p.find(99) == NodePool<int>::nil);
    p.erase(x);
    CHECK(p.push_front(25) && p.find(25) == x);  // LIFO reuse of the freed slot
    NodePool<int> snapshot = p;                  // indices stay meaningful in the copy
    p.erase(p.head());
    CHECK(p.values() == std::vector<int>({9, 4, 1}));
    CHECK(snapshot.values() == std::vector<int>({25, 9, 4, 1}));

    NodePool<std::string> z(0);
    CHECK(!z.push_front("x") && z.size() == 0);
}

void test_strings() {
    std::string s = "pointer";
    std::string_view head = std::string_view(s).substr(0, 3);  // a view: no copy, no ownership
    CHECK(head == "poi");
    s += std::string(100, '!');  // may reallocate: `head` could now dangle, so rebuild it
    head = std::string_view(s).substr(0, 3);
    CHECK(head == "poi");
    CHECK(std::string().empty() && std::string("abc").size() == 3);  // size known, no '\0' scan
}

}  // namespace

int main() {
    test_pointers_and_spans();
    test_structs_and_variants();
    test_unique_ptr_chain();
    test_matrix();
    test_node_pool();
    test_strings();
    if (g_failures) {
        std::cerr << g_failures << " check(s) failed\n";
        return EXIT_FAILURE;
    }
    std::cout << "all tests passed\n";
    return EXIT_SUCCESS;
}
