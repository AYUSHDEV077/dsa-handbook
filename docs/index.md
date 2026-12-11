# DSA in C & C++ Handbook

Data structures and algorithms explained once and implemented twice: in **pure C** with explicit structs, pointers and `malloc`/`free`, and in **modern C++20** with the STL, RAII and templates.

Every explanation is written from scratch by combining six textbooks, and every claim points back to the exact chapter, section and page it came from.

<div class="grid cards" markdown>

-   :material-book-open-page-variant: **Read a topic**

    Start at [00 · Foundations](00-foundations/index.md) or jump to any module in the sidebar. Each module page lists its topics and how far along they are.

-   :material-code-tags: **C and C++, side by side**

    Every code block has a **C** and a **C++** tab. Pick one and the whole site switches with you.

-   :material-bookshelf: **Check the source**

    Each page opens with a *Sources & Book References* table. With the PDFs on your machine, every citation opens the book at the right page. See [Sources & books](sources.md).

-   :material-check-decagram: **Code that is tested**

    The listings on each page are pulled straight from `src/`, and CI compiles them with `-Wall -Wextra -Werror` under AddressSanitizer and UndefinedBehaviorSanitizer before the site is published.

</div>

## What each topic page contains

1. **Sources & Book References**: a table of every book, chapter and page range used.
2. **Core intuition and a mental model**: the idea in plain words, with a diagram where it helps.
3. **Time and space complexity**: the bounds and the argument behind them, cited to the proofs in the books.
4. **Edge cases and pitfalls**: memory leaks and undefined behaviour in C; iterator invalidation and ownership mistakes in C++.
5. **Implementations**: tabbed C and C++ listings, each a standalone program with its own test harness.
6. **Practice problems**: exercises chosen from the books, with page references.

## Modules

| # | Module | What it covers |
|---|---|---|
| 00 | [Foundations](00-foundations/index.md) | Math toolkit, pointers and memory, C++ essentials, generics, recursion, bit tricks |
| 01 | [Algorithm Analysis](01-analysis/index.md) | Asymptotics, running-time analysis, recurrences, amortized and probabilistic analysis |
| 02 | [Linear Structures](02-linear/index.md) | Dynamic arrays, linked lists, stacks, queues, deques and their applications |
| 03 | [Searching & Sorting](03-sorting/index.md) | Binary search, elementary sorts through quicksort, lower bounds, linear-time sorts, selection |
| 04 | [Hashing](04-hashing/index.md) | Chaining, open addressing, universal and cuckoo hashing, extendible hashing, Bloom filters |
| 05 | [Trees](05-trees/index.md) | Traversals, BSTs, AVL, splay, red-black, B-trees, treaps, augmented and segment trees |
| 06 | [Heaps](06-heaps/index.md) | Binary heaps, heapsort, leftist and skew heaps, binomial, Fibonacci and pairing heaps |
| 07 | [Disjoint Sets](07-disjoint-sets/index.md) | Union–find with union by rank and path compression |
| 08 | [Graph Fundamentals](08-graphs/index.md) | Representations, BFS, DFS, topological sort, SCCs, articulation points |
| 09 | [Weighted Graphs](09-weighted-graphs/index.md) | Shortest paths, MSTs, critical paths, maximum flow and matching |
| 10 | [Design Paradigms](10-paradigms/index.md) | Greedy, divide and conquer, backtracking, randomized algorithms, skip lists |
| 11 | [Dynamic Programming](11-dp/index.md) | From memoization through LCS, knapsack, optimal BSTs and DP on trees |
| 12 | [Strings](12-strings/index.md) | Naive matching, Rabin–Karp, KMP, Boyer–Moore, tries, suffix arrays |
| 13 | [Advanced Structures](13-advanced/index.md) | k-d trees, van Emde Boas trees, convex hull, number theory |
| 14 | [Intractability](14-intractability/index.md) | NP-completeness, approximation and fixed-parameter algorithms |

!!! note "Original writing, cited sources"
    The handbook does not reproduce the textbooks. It summarizes and compares their ideas in new words, and links to the original pages so you can read the authors' own treatment.
