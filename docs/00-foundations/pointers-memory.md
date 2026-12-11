# 00.2 Pointers, structs, dynamic memory & multidimensional arrays

!!! abstract "In one sentence"
    Every linked structure in this handbook is built from three things: addresses (pointers), records that group fields (structs), and memory requested at run time (the heap). Knowing exactly how they behave in memory is what separates a correct C implementation from one that leaks or crashes.

## Sources & Book References { .sources }

| | Book | Chapter / Section | Pages | Open |
|---|---|---|---|---|
| ⭐ | Horowitz, Sahni & Anderson-Freed, *Fundamentals of Data Structures in C* | Ch. 4 *Lists*, §4.1 Pointers (incl. §4.1.1–4.1.2) | pp. 135–139 | [PDF p. 151]({{HSF_URL}}#page=151) |
| | Horowitz, Sahni & Anderson-Freed | Ch. 2 *Arrays and Structures*, §2.1 (array addressing) and §2.2 Structures and Unions | pp. 49–59 | [PDF p. 65]({{HSF_URL}}#page=65) |
| | Horowitz, Sahni & Anderson-Freed | Ch. 2, §2.5 Representation of Multidimensional Arrays | pp. 78–80 | [PDF p. 94]({{HSF_URL}}#page=94) |
| | Cormen et al., *Introduction to Algorithms*, 3rd ed. | Ch. 10 *Elementary Data Structures*, §10.3 Implementing pointers and objects | pp. 241–246 | [PDF p. 262]({{CLRS_URL}}#page=262) |
| | Weiss, *Data Structures and Algorithm Analysis in C++*, 4th ed. | Ch. 1, §1.5.1 Pointers | pp. 21–23 | [PDF p. 40]({{WEISS_URL}}#page=40) |
| | Weiss | Ch. 1, §1.5.7 C-style Arrays and Strings | pp. 35–36 | [PDF p. 54]({{WEISS_URL}}#page=54) |
| | Karumanchi, *Data Structures and Algorithms Made Easy*, 5th ed. | Ch. 1, §1.1–1.2 Variables and Data Types | pp. 15–17 | [PDF p. 15]({{DSAME_URL}}#page=15) |

Horowitz–Sahni–Anderson-Freed (HSF) is the C reference and the primary source, though it dates from 1993 and some of its statements need correcting for modern C (see the warning box below). Weiss covers the same ground from the C++ side. CLRS §10.3 shows that "pointer" is an idea rather than a language feature: you can build linked structures out of plain arrays and indices.

## Core intuition & mental model

### Memory is a long array of bytes, and a pointer is an index into it

A pointer variable stores the address where another object lives ([Weiss §1.5.1, p. 21]({{WEISS_URL}}#page=40)). Two operators connect the two worlds: `&x` gives the address of `x`, and `*p` gives the object that `p` points to ([HSF §4.1, pp. 136–137]({{HSF_URL}}#page=152)). Writing `*pi = 10` stores 10 into the object `pi` points to, not into the pointer itself.

Pointers exist for data structures because of one cost. In a *sequential* representation, element \(i+1\) sits a fixed distance after element \(i\), so inserting into the middle means shifting everything after it. In a *linked* representation each element carries the address of the next, so elements can live anywhere and insertion only rewrites a couple of links ([HSF §4.1, pp. 135–136]({{HSF_URL}}#page=151); [Weiss p. 21]({{WEISS_URL}}#page=40)).

```mermaid
graph LR
    subgraph Sequential ["Sequential: fixed distance apart"]
        A0[bat] --- A1[cat] --- A2[sat] --- A3[vat]
    end
    subgraph Linked ["Linked: each node stores the next address"]
        L0[bat] --> L1[cat] --> L2[sat] --> L3[vat] --> N((NULL))
    end
```

### Arrays and pointer arithmetic

An array's elements are consecutive in memory, starting at the base address \(\alpha\). Element `list[i]` lives at \(\alpha + i \cdot \texttt{sizeof(int)}\), and C applies the element-size factor automatically. So `list + i` already means "\(i\) elements further", and `list[i]` is defined as `*(list + i)` ([HSF §2.1, p. 51]({{HSF_URL}}#page=67)). Two consequences matter constantly:

- **A function receiving an array receives only a pointer.** The size is lost and must be passed separately ([HSF p. 51]({{HSF_URL}}#page=67); [Weiss §1.5.7, p. 36]({{WEISS_URL}}#page=55)). In C++, `std::span` packages the pointer and the length together.
- **Pointer arithmetic counts elements.** `&a[4] - &a[1] == 3`, whatever the element type.

### Structs: records with holes

A `struct` groups fields of different types, accessed with `.` (or `->` through a pointer) ([HSF §2.2.1, pp. 53–54]({{HSF_URL}}#page=69); [Weiss p. 22]({{WEISS_URL}}#page=41)). Fields are stored in declaration order, but the compiler inserts **padding** so that each field is properly aligned ([HSF §2.2.3, p. 57]({{HSF_URL}}#page=73)). On a typical 64-bit system:

```text
struct Padded { char c; double d; char e; };          sizeof == 24
offset  0    1 ......... 7   8 ................ 15   16   17 ........ 23
       [c ][ 7 bytes pad   ][        d          ][ e ][ 7 bytes pad   ]

struct Reordered { double d; char c; char e; };       sizeof == 16
offset  0 ................ 7   8    9   10 ..... 15
       [        d          ][ c ][ e ][ 6 bytes pad ]
```

Ordering fields from largest to smallest alignment shrinks the struct. Every node of a linked structure pays this cost, so it adds up. The test harness checks the portable facts (aligned offsets, a size that is a multiple of the alignment, and that reordering never makes the struct bigger) instead of hard-coding 24 and 16.

Structs can be copied with `=` (ANSI C and later), but they cannot be compared with `==`. HSF writes a field-by-field equality function (Program 2.3) for this reason ([HSF pp. 54–55]({{HSF_URL}}#page=70)). C++20 gives you that function for free with `bool operator==(const Person&) const = default;`.

A **union** overlays its members in the same storage, so only one is meaningful at a time. HSF pairs it with an enum *tag* that records which member is live, and points out that C never checks whether you read the right one ([HSF §2.2.2, pp. 56–57]({{HSF_URL}}#page=72)). That pattern is a **tagged union**, and `std::variant` is its type-safe C++ replacement: reading the wrong alternative throws instead of silently misreading bytes.

A **self-referential struct** contains a pointer to its own type. It is the building block of every linked list and tree ([HSF §2.2.4, pp. 57–58]({{HSF_URL}}#page=73)).

### The heap: memory with a manual lifetime

Local variables disappear when their function returns. When you do not know at compile time how much memory you need, you ask the heap for it at run time with `malloc` and give it back with `free`. After `free`, using that memory is an error ([HSF §4.1.2, p. 138]({{HSF_URL}}#page=154)). C++ uses `new` and `delete`, and has no garbage collector. Memory that is never deleted is a **memory leak** ([Weiss §1.5.1, p. 22]({{WEISS_URL}}#page=41)). Weiss's practical rule: do not use `new` at all when an ordinary local variable would do. Modern C++ goes one step further: hold every heap object in an owner (`std::unique_ptr`, `std::vector`, `std::string`) that frees it automatically. This is **RAII** (resource acquisition is initialization).

| Term | Meaning | Typical cause |
|---|---|---|
| **Memory leak** | Heap memory that nothing points to any more, so it can never be freed | overwriting the only pointer; an early `return` that skips `free` |
| **Dangling pointer** | A pointer to memory that has been freed or has gone out of scope | using `p` after `free(p)`; returning `&local`; `std::vector` reallocating under a saved pointer |
| **Double free** | Calling `free` twice on the same block | two "owners" of one pointer |
| **Uninitialized pointer** | A pointer that was never given a value | `int *p; *p = 1;` ([Weiss p. 22]({{WEISS_URL}}#page=41)) |

### Multidimensional arrays are one-dimensional underneath

C stores `A[u0][u1]` in **row-major order**: all of row 0, then all of row 1, and so on. Element \((i, j)\) is at offset \(i \cdot u_1 + j\). For \(n\) dimensions the offset generalizes to

\[
\text{offset}(i_0, \dots, i_{n-1}) = \sum_{j=0}^{n-1} i_j\, a_j, \qquad a_{n-1} = 1,\quad a_j = u_{j+1}\, a_{j+1},
\]

([HSF §2.5, pp. 78–80]({{HSF_URL}}#page=94)). The code evaluates the same sum Horner-style, `off = off * u_j + i_j`, which needs one multiplication and one addition per dimension. The test compares it against the compiler's own layout of a native `int[3][4][5]`.

When a 2-D array's size is only known at run time, there are two common layouts:

```mermaid
graph LR
    subgraph Contiguous ["Contiguous: 1 allocation"]
        D["data → a00 a01 a02 a03 | a10 a11 a12 a13 | a20 …"]
    end
    subgraph Jagged ["Jagged: rows + 1 allocations"]
        R["rows[]"] --> R0["row 0 → a00 a01 a02 a03"]
        R --> R1["row 1 → a10 a11 a12 a13"]
        R --> R2["row 2 → a20 a21 a22 a23"]
    end
```

The contiguous layout is faster, because there is one block and an access is a multiply-add. It also has only one thing to free. The jagged layout allows rows of different lengths (useful for adjacency lists later), but every failure path during construction must free the rows that were already allocated. The C file tests exactly that by forcing each of the \(\text{rows}+1\) allocations to fail in turn and checking that nothing leaks.

### Pointers without pointers: CLRS's object pool

CLRS shows how to build linked structures in a language with no pointer type. Keep one array per field (`key`, `next`, `prev`), and let a "pointer" be an index shared by all three arrays. This is the *multiple-array representation* ([CLRS §10.3, pp. 241–242]({{CLRS_URL}}#page=262)). Unused slots are chained into a **free list** that behaves like a stack: ALLOCATE-OBJECT pops a slot and FREE-OBJECT pushes it back, each in \(O(1)\) time ([CLRS pp. 243–244]({{CLRS_URL}}#page=264)). Several lists can even share one free list ([CLRS Figure 10.8, p. 245]({{CLRS_URL}}#page=266)).

This is more than a historical curiosity. Index-based pools are common in high-performance C and C++. A whole structure is one or three allocations instead of one per node. Indices survive when the arrays are copied or moved, which raw pointers into a `std::vector` do not. Nodes are packed together, which helps the cache. Both files implement the pool and rebuild CLRS's example list 9 → 16 → 4 → 1.

!!! warning "Where the books show their age"
    HSF was written for 1993 compilers, and a few statements on these pages no longer match ISO C:

    - **Pointer arithmetic is limited.** HSF says C allows addition, subtraction, multiplication and division on pointers ([p. 137]({{HSF_URL}}#page=153)). Standard C allows only adding or subtracting an integer, subtracting two pointers into the same array, and comparing pointers into the same object. Multiplying or dividing pointers does not compile. To treat an address as a number, convert it to `uintptr_t`.
    - **"Dangling reference" vs "leak".** HSF calls storage that has lost every pointer to it a "dangling reference" ([p. 139]({{HSF_URL}}#page=155)). Today that is called a **memory leak**, which is Weiss's term ([p. 22]({{WEISS_URL}}#page=41)). A *dangling* pointer is the opposite problem: a pointer that outlives its memory.
    - **Casting `malloc` is unnecessary in C.** HSF writes `pi = (int *) malloc(sizeof(int))` ([p. 138]({{HSF_URL}}#page=154)). Since ANSI C, `void *` converts implicitly. The cast adds nothing, and on old compilers it could hide a missing `#include <stdlib.h>`. Write `pi = malloc(sizeof *pi)`, which stays correct if the type of `pi` changes. In C++ the cast is required, but C++ code should not call `malloc` anyway.
    - **The self-referential example needs `struct`.** HSF's `typedef struct list { char data; list *link; };` refers to `list` before the typedef exists ([p. 57]({{HSF_URL}}#page=73)). In C the member must be declared `struct list *link;`. The code shows the correct form.
    - **An array is not a pointer.** Weiss describes a C array as "actually a pointer" ([p. 36]({{WEISS_URL}}#page=55)). That is a useful model for function arguments, where arrays decay to pointers. But `sizeof` an array gives the whole array, and an array cannot be reassigned.

## Time & space complexity

| Operation | Time | Space / notes |
|---|---|---|
| `&x`, `*p`, `p + i`, `a[i]`, `p->field` | \(O(1)\) | address arithmetic is a multiply-add |
| Element access in an \(n\)-D array | \(O(n)\) multiply-adds for \(n\) dimensions | HSF: with the constants \(a_j\) precomputed, an address takes \(n-1\) more multiplications ([p. 80]({{HSF_URL}}#page=96)) |
| Contiguous matrix create / destroy | 1 allocation + \(\Theta(rc)\) to zero | \(rc\) elements, no per-row overhead |
| Jagged matrix create / destroy | \(r + 1\) allocations + \(\Theta(rc)\) | \(r\) extra pointers, plus allocator bookkeeping for each row |
| Pool ALLOCATE / FREE | \(O(1)\) | three arrays of capacity \(m\); [CLRS p. 244]({{CLRS_URL}}#page=265) |
| Pool `list_insert` (at head) / `list_delete` (given index) | \(O(1)\) | |
| Pool `list_search` | \(O(n)\) | walks the list |
| `str_dup(s)` | \(\Theta(\lvert s \rvert)\) | \(\lvert s \rvert + 1\) bytes, including `'\0'` |
| `sizeof(struct)` | compile time | \(\ge\) sum of member sizes, rounded up to the struct's alignment |

**Why the pool operations are \(O(1)\).** The free list is a stack threaded through `next[]`, with its top in `free_head`. Allocation reads `free_head` and replaces it with `next[free_head]`. Freeing writes the old top into `next[x]` and sets `free_head = x`. Each is a fixed number of array reads and writes, independent of the capacity \(m\) and of the list length \(n\) ([CLRS ALLOCATE-OBJECT and FREE-OBJECT, p. 244]({{CLRS_URL}}#page=265)). The `prev[]` entries of free slots never need resetting, because no one follows `prev` from a free slot (that is [CLRS Ex. 10.3-3, p. 245]({{CLRS_URL}}#page=266)).

**Why the row-major formula needs one multiply-add per dimension.** Expanding \(((i_0 u_1 + i_1) u_2 + i_2) \cdots\) gives back \(\sum_j i_j a_j\) with \(a_j = \prod_{k>j} u_k\), the same products HSF derives one dimension at a time ([HSF p. 79]({{HSF_URL}}#page=95)). So the Horner form does \(n\) multiplications and \(n\) additions and needs no table of constants.

## Edge cases & common pitfalls

=== "C"

    - **Always check `malloc`.** It returns `NULL` when memory runs out, and the next dereference crashes. Every allocating function here reports failure to its caller.
    - **Free on every exit path.** The jagged-matrix constructor frees rows \(0..i-1\) when row \(i\) fails. The tests inject a failure at every allocation, and the sanitized build runs LeakSanitizer, so a missing `free` fails CI.
    - **`realloc` failure keeps the old block.** `p = realloc(p, n)` loses the only pointer to the old block when `realloc` returns `NULL`, which is a leak. Assign the result to a temporary first (see `templates/topic.c`).
    - **Size arithmetic overflows silently.** `rows * cols * sizeof(double)` can wrap around to a small number, `malloc` succeeds, and later writes go out of bounds. `matrix_create` checks `rows > SIZE_MAX / cols` before multiplying.
    - **`malloc(0)` may return `NULL` or a unique pointer**, depending on the implementation. Treat zero-size requests explicitly. Here a \(0 \times n\) matrix owns no storage, and `matrix_at` refuses every index.
    - **Strings need room for `'\0'`.** `strcpy` assumes the destination is big enough. When it isn't, it writes past the end, and Weiss notes the bug is often a missing byte for the terminator ([Weiss §1.5.7, p. 36]({{WEISS_URL}}#page=55)). `str_copy_bounded` always terminates and reports truncation.
    - **Never compare structs with `memcmp`.** Padding bytes, and bytes after a string's `'\0'`, hold unspecified values. Compare field by field.
    - **Read the union member the tag names.** C will happily let you read `u.rect` from a circle ([HSF p. 57]({{HSF_URL}}#page=73)). Put every access in a `switch` on the tag.
    - **Out-of-range pointers are undefined even if never dereferenced.** You may form a pointer one past the end of an array, but not before its start. That rules out the classic "array with bounds −10..10" trick of pointing to `a - 10` (see practice problem 2).
    - **Integer sizes vary.** `int` may be 2 or 4 bytes, depending on the compiler ([Karumanchi §1.2, p. 16]({{DSAME_URL}}#page=16)). Use `size_t` for sizes and indices, and `<stdint.h>` types when the width matters.
    - **After `free(p)`, set `p = NULL`.** HSF recommends keeping pointers `NULL` when they do not point at an object ([p. 137]({{HSF_URL}}#page=153)). A later mistake then becomes an immediate crash instead of silent corruption.

=== "C++"

    - **Pointer and iterator invalidation.** Growing a `std::vector` (via `push_back` or `reserve`) may move its buffer, so every saved `T*`, `T&` and iterator into it becomes dangling. Re-fetch after any operation that can reallocate. The `NodePool` stores indices for exactly this reason.
    - **`std::string_view` and `std::span` do not own anything.** A view into a `std::string` dangles as soon as the string reallocates or is destroyed. Never return a view of a local.
    - **Recursive destruction of long chains.** A list built from `std::unique_ptr<Node> next` frees itself, but the default destructor recurses once per node and can overflow the stack on a long list. `Chain::clear()` unlinks iteratively, and the test destroys 200,000 nodes safely.
    - **Prefer the Rule of Zero.** `Matrix` stores its data in a `std::vector`, so copying, moving and destruction are all correct without writing any of the Big-Five. Write them only when a class directly owns a raw resource (topic 00.3).
    - **`new[]` pairs with `delete[]`.** Mixing `new[]` with `delete` is undefined ([Weiss §1.5.7, p. 36]({{WEISS_URL}}#page=55)). Better: use `std::vector` or `std::unique_ptr<T[]>` and never write `delete` at all.
    - **`offsetof` is only defined for standard-layout types.** The `static_assert(std::is_standard_layout_v<Padded>)` documents that assumption.
    - **`std::get<T>` on the wrong alternative throws `std::bad_variant_access`.** Use `std::get_if` or `std::visit` when the alternative is not known.

## Implementation

=== "C"

    ```c linenums="1"
    --8<-- "src/c/foundations/pointers_memory.c"
    ```

=== "C++"

    ```cpp linenums="1"
    --8<-- "src/cpp/foundations/pointers_memory.cpp"
    ```

??? example "Run it"

    ```bash
    scripts/run_tests.sh src/c/foundations/pointers_memory.c src/cpp/foundations/pointers_memory.cpp
    ```

The C harness routes every allocation through `xmalloc`/`xfree`. They count live blocks, and they can make the \(k\)-th allocation fail on purpose, which is the only practical way to test error paths. If you delete the rollback loop in `jagged_create`, both the harness and LeakSanitizer report the leak.

## Practice problems

1. Modify the `Person` struct so it stores different information depending on marital status (single, married, widowed, divorced), using an enum tag and a union. Then write the C++ version with `std::variant`. — [HSF §2.2 Ex. 2, p. 58]({{HSF_URL}}#page=74)
2. Create an array whose subscripts run from −10 to 10. HSF suggests pointer arithmetic, but pointing before the array's first element is undefined behaviour in modern C, so store an offset and index with `data[i - lo]` instead. Extend it to a 2-D array with both subscripts in −10..10. — [HSF §2.5 Ex. 1–2, p. 80]({{HSF_URL}}#page=96)
3. Derive the addressing formula for **column-major** order. Then write `colmajor_offset` and test it against a transposed traversal. — [HSF §2.5 Ex. 3, p. 80]({{HSF_URL}}#page=96)
4. Write ALLOCATE-OBJECT and FREE-OBJECT for the **single-array** representation, where each object is a contiguous run of three slots. — [CLRS Ex. 10.3-2, p. 245]({{CLRS_URL}}#page=266)
5. Keep the pool *compact*: allocated objects always occupy indices \(0..n-1\). *Hint:* the free list becomes an array-based stack, and freeing moves the last object into the hole. — [CLRS Ex. 10.3-4, p. 245]({{CLRS_URL}}#page=266)
6. Implement a doubly linked list that stores a single field `np = next XOR prev` per node. In C this means converting pointers to `uintptr_t` and back. — [CLRS Ex. 10.2-8, p. 241]({{CLRS_URL}}#page=262) (revisited in topic 02.5)
7. Add a `resize` operation and a zero-argument constructor to `Matrix`, and decide what happens to existing elements. — [Weiss Ex. 1.16, p. 48]({{WEISS_URL}}#page=67)
8. *Debugging drill:* in a copy of `pointers_memory.c`, (a) remove the rollback loop in `jagged_create`, (b) read `p.key[x]` after `list_delete(&p, x)`, and (c) write `matrix_at(&m, 3, 0)[0] = 1`. Predict which tool, if any, catches each bug (the harness, AddressSanitizer, UBSan or LeakSanitizer), then run them under `scripts/run_tests.sh`.

## Further reading

- HSF §4.2 onwards uses these tools to build singly linked lists ([p. 139]({{HSF_URL}}#page=155)), continued in module [02 · Linear Data Structures](../02-linear/index.md).
- Weiss §1.5.2–1.5.6 (lvalues, references, move semantics and the Big-Five) is the C++ follow-up, covered in topic 00.3 ([Weiss p. 23]({{WEISS_URL}}#page=42)).
