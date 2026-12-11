# Using this handbook

## Reading citations

Citations look like this: **[CLRS Ch. 12 §12.3, p. 294]**. The text shows the **printed** page number from the book. The link opens the PDF at the matching **PDF** page, which differs because of front matter (for CLRS, PDF page = printed page + 21). The offsets for all six books are on the [Sources](sources.md) page.

Each topic page begins with a table like this:

| Book | Chapter / Section | Pages | Link |
|---|---|---|---|
| CLRS | Ch. 12 *Binary Search Trees*, §12.1–12.3 | pp. 286–298 | [open](sources.md#book-clrs) |

The topic's **primary** source is the one its explanation follows most closely. It is marked ⭐.

## Opening the books at the right page

The PDFs are not published with the site. To make citation links open your own copies:

1. Put the six PDFs in `local-books/` at the repository root, using these names:

    | File | Book |
    |---|---|
    | `local-books/CLRS.pdf` | Cormen, Leiserson, Rivest, Stein, *Introduction to Algorithms*, 3rd ed. |
    | `local-books/KT.pdf` | Kleinberg, Tardos, *Algorithm Design* |
    | `local-books/WEISS.pdf` | Weiss, *Data Structures and Algorithm Analysis in C++*, 4th ed. |
    | `local-books/HSF.pdf` | Horowitz, Sahni, Anderson-Freed, *Fundamentals of Data Structures in C* |
    | `local-books/MR.pdf` | Miller, Ranum, *Problem Solving with Algorithms and Data Structures* |
    | `local-books/DSAME.pdf` | Karumanchi, *Data Structures and Algorithms Made Easy*, 5th ed. |

2. Run `python scripts/check_books.py`. It confirms that each file is the edition the page numbers were measured on.
3. Run `mkdocs serve` and open <http://127.0.0.1:8000>. Citation links now open the PDF in your browser's viewer at the cited page.

`local-books/` is listed in `.gitignore`, so the PDFs are never committed. On the public site, citation links lead to the book's entry on the Sources page instead.

## Compiling the code yourself

Every program is a single file with a `main()` that tests the implementation, including its edge cases. It exits with a non-zero status if any check fails.

=== "C"

    ```bash
    gcc -std=c17 -Wall -Wextra -Werror -fsanitize=address,undefined \
        src/c/sorting/merge_sort.c -o merge_sort -lm
    ./merge_sort
    ```

=== "C++"

    ```bash
    g++ -std=c++20 -Wall -Wextra -Werror -fsanitize=address,undefined \
        src/cpp/sorting/merge_sort.cpp -o merge_sort
    ./merge_sort
    ```

To build and test everything the way CI does, run `scripts/run_tests.sh`. Set `SANITIZE=0 OPT=-O2` to reproduce the optimised build, which catches warnings that only appear when the compiler does more analysis.

## Code conventions

**C (C17)**

- Ownership is explicit. Everything that allocates has a matching `*_destroy` or `free`, and its comment says that it allocates.
- Allocation failure is reported to the caller, never ignored. `realloc` never overwrites the only pointer to the old block.
- Sizes and indices use `size_t`. Empty input, a single element and duplicates are always tested.
- Error paths return a status instead of reading invalid memory: no `pop` from an empty stack and no dereferencing `NULL`.

**C++ (C++20)**

- RAII throughout: there is no naked `new` or `delete`. Ownership lives in values, `std::vector` and `std::unique_ptr`.
- Generic code uses templates constrained with concepts. Views use iterators or `std::span`.
- When the STL already provides the structure (for example `std::priority_queue` or `std::map`), the page says so and compares the hand-written version with it.
- Possibly-empty results return `std::optional` rather than undefined behaviour.

## Status markers

| Marker | Meaning |
|---|---|
| ✅ Done | Written, both programs pass CI, sources indexed |
| 🚧 Draft | The page exists but is not finished |
| ⏳ Planned | Listed in the syllabus; not written yet |
| ★ | Optional topic, scheduled after the core track |
