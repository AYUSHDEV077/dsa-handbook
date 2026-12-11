# «NN.k» «Topic title»

<!--
Phase 3 template. Copy to docs/«NN-module»/«topic».md and replace every «...» placeholder.
Citation link format: [CLRS Ch. 12 §12.3, p. 294]({{CLRS_URL}}#page=315)
  - Text shows the PRINTED page; the link uses the PDF page (= printed + offset in books.json).
  - Each fact taken from a book gets an inline citation; explanations are written fresh.
Run before ticking the topic in PIPELINE.md:
  scripts/run_tests.sh src/c/«module»/«name».c src/cpp/«module»/«name».cpp
  python scripts/gen_sources.py && mkdocs build --strict
-->

!!! abstract "In one sentence"
    «What this structure or algorithm does and why you would pick it.»

## Sources & Book References { .sources }

| | Book | Chapter / Section | Pages | Open |
|---|---|---|---|---|
| ⭐ | «Weiss, *DSAA in C++* 4e» | «Ch. 4 *Trees*, §4.3 Binary Search Trees» | «pp. 132–144» | [PDF p. 151]({{WEISS_URL}}#page=151) |
| | «CLRS 3e» | «Ch. 12, §12.1–12.3» | «pp. 286–299» | [PDF p. 307]({{CLRS_URL}}#page=307) |

## Core intuition & mental model

«The idea in plain words. One picture beats a paragraph: use a mermaid diagram or a small ASCII sketch.»

```mermaid
graph TD
    A[root] --> B[left subtree: smaller keys]
    A --> C[right subtree: larger keys]
```

«Where the books differ in approach or emphasis, say so and cite both.»

## Time & space complexity

| Operation | Best | Average | Worst | Space |
|---|---|---|---|---|
| «op» | \(O(1)\) | \(O(\log n)\) | \(O(n)\) | \(O(1)\) |

«Proof sketch in your own words, e.g. the recurrence and how it is solved:»

\[
T(n) = 2T(n/2) + \Theta(n) \implies T(n) = \Theta(n \log n)
\]

«Cite where the full proof is: [CLRS Ch. 4 §4.5, p. 94]({{CLRS_URL}}#page=115).»

## Edge cases & common pitfalls

=== "C"

    - **Memory:** «who owns what; leak on an early return; double free; realloc without a temporary.»
    - **Undefined behaviour:** «empty input, NULL pointers, signed overflow in `(lo + hi) / 2`, out-of-bounds.»

=== "C++"

    - **Iterator / reference invalidation:** «which operations invalidate what.»
    - **Ownership & lifetime:** «dangling references, moved-from objects, copy vs move cost.»

## Implementation

=== "C"

    ```c linenums="1"
    --8<-- "src/c/«module»/«name».c"
    ```

=== "C++"

    ```cpp linenums="1"
    --8<-- "src/cpp/«module»/«name».cpp"
    ```

??? example "Run it"

    ```bash
    scripts/run_tests.sh src/c/«module»/«name».c src/cpp/«module»/«name».cpp
    ```

## Practice problems

1. «Problem summary in your own words.» — [Weiss Ch. 4 Exercise 4.x, p. 183]({{WEISS_URL}}#page=202)
2. «...» — [CLRS Problem 12-2, p. 304]({{CLRS_URL}}#page=325)
3. «Interview-style» — [Karumanchi §6.11 Problem-N, p. 300]({{DSAME_URL}}#page=300)

## Further reading

- «Optional pointers to the rest of the cited chapters.»
