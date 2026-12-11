// <Topic title> — modern C++20 implementation
//
// Handbook page : docs/<NN-module>/<topic>.md
// Primary source: <BOOK> Ch. <n> §<x.y>, pp. <a>–<b>
//
// Build & test  : g++ -std=c++20 -Wall -Wextra -Werror -fsanitize=address,undefined
//                     src/cpp/<module>/<name>.cpp -o /tmp/t && /tmp/t
//
// Conventions (every C++ file in the handbook follows them):
//   - One standalone file, standard library only.
//   - RAII: no naked new/delete; ownership is expressed with values, std::vector,
//     std::unique_ptr. Copy/move behaviour is either defaulted or deliberately written.
//   - Templates + concepts for generic code; std::span / iterators for views.
//   - Prefer the STL where the book's structure exists there, and say so in the page;
//     implement by hand when the point of the topic is the implementation.
//   - main() is the test harness: normal cases AND edge cases, non-zero exit on failure.
//
// This template is compiled in CI so it always stays valid. The example below
// (a generic stack on top of std::vector) only shows the structure.
#include <concepts>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <source_location>
#include <string>
#include <utility>
#include <vector>

namespace {

// ---------- test helper ------------------------------------------------------
int g_failures = 0;
void check(bool ok, const char* expr,
           std::source_location loc = std::source_location::current()) {
    if (!ok) {
        std::cerr << loc.file_name() << ':' << loc.line() << ": CHECK failed: " << expr << '\n';
        ++g_failures;
    }
}
#define CHECK(cond) check(static_cast<bool>(cond), #cond)

// ---------- data structure ---------------------------------------------------
template <std::movable T>
class Stack {
public:
    void push(T value) { items_.push_back(std::move(value)); }

    // Empty stack -> std::nullopt instead of undefined behaviour.
    [[nodiscard]] std::optional<T> pop() {
        if (items_.empty()) return std::nullopt;
        T top = std::move(items_.back());
        items_.pop_back();
        return top;
    }

    [[nodiscard]] std::size_t size() const noexcept { return items_.size(); }
    [[nodiscard]] bool empty() const noexcept { return items_.empty(); }

private:
    std::vector<T> items_;
};

// ---------- tests ------------------------------------------------------------
void test_empty() {
    Stack<int> s;
    CHECK(s.empty());
    CHECK(!s.pop().has_value());  // edge case: pop from empty
}

void test_lifo_and_growth() {
    Stack<int> s;
    for (int i = 0; i < 1000; ++i) s.push(i);
    CHECK(s.size() == 1000);
    for (int i = 999; i >= 0; --i) CHECK(s.pop() == i);
    CHECK(s.empty());
}

void test_move_only_and_strings() {
    Stack<std::string> s;
    s.push(std::string(64, 'x'));  // heap-allocated string: exercises moves under ASan
    auto top = s.pop();
    CHECK(top && top->size() == 64);
}

}  // namespace

int main() {
    test_empty();
    test_lifo_and_growth();
    test_move_only_and_strings();
    if (g_failures) {
        std::cerr << g_failures << " check(s) failed\n";
        return EXIT_FAILURE;
    }
    std::cout << "all tests passed\n";
    return EXIT_SUCCESS;
}
