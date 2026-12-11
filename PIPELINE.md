# DSA in C & C++ Handbook — Pipeline Tracker

> **Single source of truth for progress.** To resume after a context reset: read *Phase status*, then *Next up*, then the first unchecked topic in the Core track.
> Machine-readable syllabus: [`syllabus.json`](syllabus.json) · Book registry: [`books.json`](books.json) · Generated reverse index: [`docs/sources.md`](docs/sources.md).

## Phase status

- [x] **Phase 1 — Book registry & master syllabus** (approved 2026-12-12)
- [x] **Phase 2 — Repository & GitHub Pages scaffolding** (built and verified 2026-12-12)
- [ ] **Phase 3 — Topic-by-topic synthesis** (in progress) — 2 / 105 topics done · Core 2 / 81 · Optional 0 / 24

**Next up:** Phase 3 → Core track → `00.3 C++ for DSA: classes, references, move semantics, the Big-Five & RAII` (wait for the user to name the topic).

## Phase 2 deliverables

- [x] `mkdocs.yml` — Material theme, tabbed C/C++ blocks synced across the page, MathJax via `pymdownx.arithmatex`, instant navigation + search, snippets that embed the tested source files
- [x] `hooks/books.py` — resolves `{{BOOKID_URL}}#page=N` to `local-books/<ID>.pdf#page=N` when the PDF exists, otherwise to `public_url` or the Sources page
- [x] `hooks/nav.py` — builds the sidebar from `syllabus.json`, listing only topic pages that exist, in syllabus order
- [x] `scripts/gen_sources.py` — regenerates `docs/sources.md` and every module `index.md` from `syllabus.json`, this file, and the citations actually present in the docs
- [x] `scripts/run_tests.sh` — compiles and runs every `.c` / `.cpp` under `src/` and `templates/` with the required warning flags (sanitizers on by default)
- [x] `scripts/check_books.py` — confirms each PDF in `local-books/` exists and has the page count recorded in `books.json`
- [x] `.github/workflows/test-code.yml` — compile-and-run matrix (sanitized debug build + `-O2` build)
- [x] `.github/workflows/deploy-pages.yml` — runs the tests, regenerates sources, `mkdocs build --strict`, deploys to GitHub Pages
- [x] `templates/topic.md`, `templates/topic.c`, `templates/topic.cpp` — skeletons every Phase 3 topic starts from (also compiled in CI)
- [x] `docs/index.md`, `docs/guide.md`, `docs/sources.md`, 15 module index pages, `docs/stylesheets/extra.css`, `docs/javascripts/mathjax.js`
- [x] `.gitignore` (includes `local-books/`), `requirements.txt` (pinned), `README.md`

## Phase 3 checklist (per topic)

1. Copy `templates/topic.md` → `docs/<NN-module>/<topic>.md`, `templates/topic.c` → `src/c/<module>/<name>.c`, `templates/topic.cpp` → `src/cpp/<module>/<name>.cpp`.
2. Read the ⭐ primary source pages first, then the rest; write the page; every claim taken from a book gets an inline citation.
3. `scripts/run_tests.sh src/c/<module>/<name>.c src/cpp/<module>/<name>.cpp` must pass (also without sanitizers: `SANITIZE=0 OPT=-O2`).
4. `python scripts/gen_sources.py` then `mkdocs build --strict` must pass.
5. Tick the topic's status boxes and the topic checkbox here, bump the counters in *Phase status*, set *Next up*, add a session-log row.

## Conventions

**Citation format.** `[CLRS Ch. 12 §12.3, p. 294]({{CLRS_URL}}#page=315)` — printed page in the text, PDF page in the link. `pdf_page = printed_page + pdf_page_offset` (see `books.json`).
Offsets were verified by checking all 1,048 numbered section headings across the six books against the text of their computed PDF page: 1,045 matched automatically and the remaining 3 (OCR wording differences in HSF and DSAME) were confirmed by hand.

**Page ranges.** A range runs from the page where the first section starts to the page where the next sibling section starts (sections usually end mid-page), or to the page before the next chapter.

**Definition of done for a topic:** the doc page has the Sources table, inline citations, intuition, complexity, pitfalls, tabbed code and practice problems · the C file passes `gcc -std=c17 -Wall -Wextra -Werror` (+ `-fsanitize=address,undefined`) and its `main()` assertions · the C++ file passes `g++ -std=c++20 -Wall -Wextra -Werror` (+ sanitizers) · `docs/sources.md` regenerated.

**Paths.** Docs `docs/<NN-module>/<topic>.md` · C `src/c/<module>/<name>.c` · C++ `src/cpp/<module>/<name>.cpp`. Topic IDs never change, even though optional topics are scheduled last.

**Legend.** ⭐ = primary source for the topic. ★ = optional topic (Optional track).

## Book registry

| ID | Book | Code in book | PDF offset | Local file | Notes |
|---|---|---|---|---|---|
| `CLRS` | *Introduction to Algorithms*, 3rd edition — Thomas H. Cormen, Charles E. Leiserson, Ronald L. Rivest, Clifford Stein (MIT Press, 2009) | Pseudocode | +21 | `local-books/CLRS.pdf` | Deepest proofs and analysis; reference for complexity math, graphs, DP, advanced structures. |
| `KT` | *Algorithm Design*, 1st edition — Jon Kleinberg, Éva Tardos (Pearson / Addison-Wesley, 2006) | Pseudocode | +26 | `local-books/KT.pdf` | Best intuition for greedy proofs, DP design, network flow, NP-completeness; many solved exercises. |
| `WEISS` | *Data Structures and Algorithm Analysis in C++*, 4th edition — Mark Allen Weiss (Pearson, 2014) | C++11 | +19 | `local-books/WEISS.pdf` | Primary reference for C++ idioms (Big-Five, templates, STL) and the widest coverage of heaps and trees. |
| `HSF` | *Fundamentals of Data Structures in C*, 1st edition — Ellis Horowitz, Sartaj Sahni, Susan Anderson-Freed (Computer Science Press (W. H. Freeman), 1993) | ANSI C | +16 | `local-books/HSF.pdf` | Primary reference for pure-C implementations (pointers, malloc/free, linked structures). Scanned with OCR: search inside the PDF can be unreliable. |
| `MR` | *Problem Solving with Algorithms and Data Structures*, Release 3.0 — Brad Miller, David Ranum (Runestone Interactive (online edition), 2013) | Python 3 | +4 | `local-books/MR.pdf` | Gentle intuition and visuals. This PDF covers chapters 1–6 only (through trees and heaps); there is no graph chapter. |
| `DSAME` | *Data Structures and Algorithms Made Easy*, 5th edition — Narasimha Karumanchi (CareerMonk Publications, 2017) | C | +0 | `local-books/DSAME.pdf` | Interview-style problem banks (“Problems & Solutions” sections) used for practice sets. Printed page numbers equal PDF page numbers. |

**Coverage gaps (not in any registered book, so not scheduled):** Fenwick / binary indexed trees, sparse tables & LCA via binary lifting, Hopcroft–Karp, Aho–Corasick, Z-algorithm, 2-SAT, Manacher.

## Core track (81 topics)

### Module 00 — Foundations: Math, C, C++ & Memory

*Prerequisites:* —

- [x] **00.1 Mathematical toolkit: exponents, logs, series, induction, modular arithmetic**
  - Files: `docs/00-foundations/math-toolkit.md` · `src/c/foundations/math_toolkit.c` · `src/cpp/foundations/math_toolkit.cpp`
  - Status: [x] doc · [x] C · [x] C++ · [x] gcc -Werror · [x] g++ -Werror · [x] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 1 *Programming: A General Overview* — §1.2 “Mathematics Review” — pp. 2–8 (PDF 21–27)
    - `CLRS` Ch. 3 *Growth of Functions* — §3.2 “Standard notations and common functions” — pp. 53–61 (PDF 74–82)
    - `CLRS` App. A *Summations* — §A.1–A.2 “Summation formulas and properties” → “Bounding summations” — pp. 1145–1157 (PDF 1166–1178)
    - `DSAME` Ch. 1 *Introduction* — §1.21 “Commonly used Logarithms and Summations” — pp. 31–32 (PDF 31–32)
  - Practice pool: `WEISS` Ch. 1 Exercises (pp. 46–48, PDF 65); `CLRS` Ch. 3 Problems (pp. 61–64, PDF 82); `DSAME` Ch. 1 Divide and Conquer Master Theorem: Problems & Solutions (pp. 33–34, PDF 33); `DSAME` Ch. 1 Algorithms Analysis: Problems & Solutions (pp. 38–60, PDF 38)
- [x] **00.2 Pointers, structs, dynamic memory & multidimensional arrays in C**
  - Files: `docs/00-foundations/pointers-memory.md` · `src/c/foundations/pointers_memory.c` · `src/cpp/foundations/pointers_memory.cpp`
  - Status: [x] doc · [x] C · [x] C++ · [x] gcc -Werror · [x] g++ -Werror · [x] sources.md regenerated
  - Sources:
    - ⭐ `HSF` Ch. 4 *Lists* — §4.1 “Pointers” — pp. 135–139 (PDF 151–155)
    - `HSF` Ch. 2 *Arrays And Structures* — §2.2 “Structures and Unions” — pp. 53–59 (PDF 69–75)
    - `HSF` Ch. 2 *Arrays And Structures* — §2.5 “The Representation Of Multidimensional Arrays” — pp. 78–80 (PDF 94–96)
    - `CLRS` Ch. 10 *Elementary Data Structures* — §10.3 “Implementing pointers and objects” — pp. 241–246 (PDF 262–267)
    - `WEISS` Ch. 1 *Programming: A General Overview* — §1.5.1 “Pointers” — pp. 21–23 (PDF 40–42)
    - `WEISS` Ch. 1 *Programming: A General Overview* — §1.5.7 “C-style Arrays and Strings” — pp. 35–36 (PDF 54–55)
    - `DSAME` Ch. 1 *Introduction* — §1.1–1.2 “Variables” → “Data Types” — pp. 15–17 (PDF 15–17)
  - Practice pool: `HSF` Ch. 4 Additional Exercises (pp. 183–185, PDF 199); `HSF` Ch. 2 Additional Exercises (pp. 92–100, PDF 108); `CLRS` Ch. 10 Problems (pp. 249–252, PDF 270); `WEISS` Ch. 1 Exercises (pp. 46–48, PDF 65); `DSAME` Ch. 1 Divide and Conquer Master Theorem: Problems & Solutions (pp. 33–34, PDF 33); `DSAME` Ch. 1 Algorithms Analysis: Problems & Solutions (pp. 38–60, PDF 38)
- [ ] **00.3 C++ for DSA: classes, references, move semantics, the Big-Five & RAII**
  - Files: `docs/00-foundations/cpp-essentials.md` · `src/c/foundations/cpp_essentials.c` · `src/cpp/foundations/cpp_essentials.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 1 *Programming: A General Overview* — §1.4 “C++ Classes” — pp. 12–21 (PDF 31–40)
    - `WEISS` Ch. 1 *Programming: A General Overview* — §1.5.2–1.5.6 “Lvalues, Rvalues, and References” → “The Big-Five: Destructor, Copy Constructor, Move Constructor, Copy Assignment operator=, Move Assignment operator=” — pp. 23–35 (PDF 42–54)
    - `WEISS` Ch. 1 *Programming: A General Overview* — §1.7 “Using Matrices” — pp. 44–46 (PDF 63–65)
  - Practice pool: `WEISS` Ch. 1 Exercises (pp. 46–48, PDF 65)
- [ ] **00.4 Generic programming: templates, comparators & function objects (void* vs templates)**
  - Files: `docs/00-foundations/generic-programming.md` · `src/c/foundations/generic_programming.c` · `src/cpp/foundations/generic_programming.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 1 *Programming: A General Overview* — §1.6 “Templates” — pp. 36–44 (PDF 55–63)
    - `HSF` Ch. 1 *Basic Concepts* — §1.3 “Data Abstraction” — pp. 14–18 (PDF 30–34)
  - Practice pool: `WEISS` Ch. 1 Exercises (pp. 46–48, PDF 65)
- [ ] **00.5 Recursion & the call stack**
  - Files: `docs/00-foundations/recursion.md` · `src/c/foundations/recursion.c` · `src/cpp/foundations/recursion.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 1 *Programming: A General Overview* — §1.3 “A Brief Introduction to Recursion” — pp. 8–12 (PDF 27–31)
    - `HSF` Ch. 1 *Basic Concepts* — §1.2.2 “Recursive Algorithms” — pp. 10–14 (PDF 26–30)
    - `MR` Ch. 4 *Recursion* — §4.2–4.5 “What is Recursion?” → “Complex Recursive Problems” — pp. 117–135 (PDF 121–139)
    - `DSAME` Ch. 2 *Recursion and Backtracking* — §2.1–2.9 “Introduction” → “Recursion: Problems & Solutions” — pp. 61–67 (PDF 61–67)
  - Practice pool: `WEISS` Ch. 1 Exercises (pp. 46–48, PDF 65); `MR` Ch. 4 Programming Exercises (pp. 145–146, PDF 149); `DSAME` Ch. 2 Recursion: Problems & Solutions (pp. 66–67, PDF 66); `DSAME` Ch. 2 Backtracking: Problems & Solutions (pp. 68–72, PDF 68)
- [ ] **00.6 Bit manipulation for systems programmers**
  - Files: `docs/00-foundations/bit-manipulation.md` · `src/c/foundations/bit_manipulation.c` · `src/cpp/foundations/bit_manipulation.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `DSAME` Ch. 21 *Miscellaneous Concepts* — §21.2 “Hacks on Bit-wise Programming” — pp. 807–815 (PDF 807–815)

### Module 01 — Algorithm Analysis & Complexity

*Prerequisites:* 00

- [ ] **01.1 Asymptotic notation: O, Ω, Θ, o, ω**
  - Files: `docs/01-analysis/asymptotic-notation.md` · `src/c/analysis/asymptotic_growth.c` · `src/cpp/analysis/asymptotic_growth.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 3 *Growth of Functions* — §3.1 “Asymptotic notation” — pp. 43–53 (PDF 64–74)
    - `WEISS` Ch. 2 *Algorithm Analysis* — §2.1 “Mathematical Background” — pp. 51–54 (PDF 70–73)
    - `KT` Ch. 2 *Basics of Algorithm Analysis* — §2.2 “Asymptotic Order of Growth” — pp. 35–42 (PDF 61–68)
    - `HSF` Ch. 1 *Basic Concepts* — §1.4.3 “Asymptotic Notation” — pp. 30–37 (PDF 46–53)
    - `DSAME` Ch. 1 *Introduction* — §1.10–1.20 “What is Rate of Growth?” → “Simplyfying properties of asymptotic notations” — pp. 19–31 (PDF 19–31)
    - `MR` Ch. 2 *Algorithm Analysis* — §2.2.1 “Big-O Notation” — pp. 44–48 (PDF 48–52)
  - Practice pool: `CLRS` Ch. 3 Problems (pp. 61–64, PDF 82); `WEISS` Ch. 2 Exercises (pp. 71–76, PDF 90); `KT` Ch. 2 Solved Exercises (pp. 65–67, PDF 91); `KT` Ch. 2 Exercises (pp. 67–70, PDF 93); `DSAME` Ch. 1 Divide and Conquer Master Theorem: Problems & Solutions (pp. 33–34, PDF 33); `DSAME` Ch. 1 Algorithms Analysis: Problems & Solutions (pp. 38–60, PDF 38); `MR` Ch. 2 Programming Exercises (p. 60, PDF 64)
- [ ] **01.2 Running-time & space analysis (max subsequence sum case study)**
  - Files: `docs/01-analysis/running-time-analysis.md` · `src/c/analysis/max_subsequence_sum.c` · `src/cpp/analysis/max_subsequence_sum.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 2 *Algorithm Analysis* — §2.2–2.4 “Model” → “Running-Time Calculations” — pp. 54–70 (PDF 73–89)
    - `CLRS` Ch. 2 *Getting Started* — §2.2 “Analyzing algorithms” — pp. 23–29 (PDF 44–50)
    - `HSF` Ch. 1 *Basic Concepts* — §1.4.1–1.4.2 “Space Complexity” → “Time Complexity” — pp. 19–30 (PDF 35–46)
    - `HSF` Ch. 1 *Basic Concepts* — §1.4.4–1.5 “Practical Complexities” → “Performance Measurement” — pp. 37–47 (PDF 53–63)
    - `KT` Ch. 2 *Basics of Algorithm Analysis* — §2.1 “Computational Tractability” — pp. 29–35 (PDF 55–61)
    - `KT` Ch. 2 *Basics of Algorithm Analysis* — §2.4 “A Survey of Common Running Times” — pp. 47–57 (PDF 73–83)
    - `DSAME` Ch. 1 *Introduction* — §1.5–1.9 “What is an Algorithm?” → “How to Compare Algorithms” — pp. 18–19 (PDF 18–19)
    - `MR` Ch. 2 *Algorithm Analysis* — §2.2.2–2.3 “An Anagram Detection Example” → “Performance of Python Data Structures” — pp. 48–59 (PDF 52–63)
  - Practice pool: `WEISS` Ch. 2 Exercises (pp. 71–76, PDF 90); `CLRS` Ch. 2 Problems (pp. 39–42, PDF 60); `KT` Ch. 2 Solved Exercises (pp. 65–67, PDF 91); `KT` Ch. 2 Exercises (pp. 67–70, PDF 93); `DSAME` Ch. 1 Divide and Conquer Master Theorem: Problems & Solutions (pp. 33–34, PDF 33); `DSAME` Ch. 1 Algorithms Analysis: Problems & Solutions (pp. 38–60, PDF 38); `MR` Ch. 2 Programming Exercises (p. 60, PDF 64)
- [ ] **01.3 Recurrences: substitution, recursion trees & the master theorem**
  - Files: `docs/01-analysis/recurrences.md` · `src/c/analysis/recurrences.c` · `src/cpp/analysis/recurrences.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 4 *Divide-and-Conquer* — §4.3–4.6 “The substitution method for solving recurrences” → “Proof of the master theorem” — pp. 83–107 (PDF 104–128)
    - `KT` Ch. 5 *Divide and Conquer* — §5.1–5.2 “A First Recurrence: The Mergesort Algorithm” → “Further Recurrence Relations” — pp. 210–221 (PDF 236–247)
    - `WEISS` Ch. 10 *Algorithm Design Techniques* — §10.2.1 “Running Time of Divide-and-Conquer Algorithms” — pp. 468–470 (PDF 487–489)
    - `DSAME` Ch. 1 *Introduction* — §1.22–1.26 “Master Theorem for Divide and Conquer Recurrences” → “Method of Guessing and Confirming” — pp. 32–37 (PDF 32–37)
  - Practice pool: `CLRS` Ch. 4 Problems (pp. 107–111, PDF 128); `KT` Ch. 5 Solved Exercises (pp. 242–246, PDF 268); `KT` Ch. 5 Exercises (pp. 246–249, PDF 272); `WEISS` Ch. 10 Exercises (pp. 518–527, PDF 537); `DSAME` Ch. 1 Divide and Conquer Master Theorem: Problems & Solutions (pp. 33–34, PDF 33); `DSAME` Ch. 1 Algorithms Analysis: Problems & Solutions (pp. 38–60, PDF 38)
- [ ] **01.4 Amortized analysis: aggregate, accounting, potential; dynamic tables**
  - Files: `docs/01-analysis/amortized-analysis.md` · `src/c/analysis/amortized_dynamic_table.c` · `src/cpp/analysis/amortized_dynamic_table.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 17 *Amortized Analysis* — §17.1–17.4 “Aggregate analysis” → “Dynamic tables” — pp. 452–472 (PDF 473–493)
    - `WEISS` Ch. 11 *Amortized Analysis* — §11.1 “An Unrelated Puzzle” — p. 534 (PDF 553)
    - `HSF` Ch. 9 *Heap Structures* — §9.4.1 “Cost Amortization” — pp. 453–454 (PDF 469–470)
    - `DSAME` Ch. 1 *Introduction* — §1.27 “Amortized Analysis” — pp. 37–38 (PDF 37–38)
  - Practice pool: `CLRS` Ch. 17 Problems (pp. 472–478, PDF 493); `WEISS` Ch. 11 Exercises (pp. 556–557, PDF 575); `DSAME` Ch. 1 Divide and Conquer Master Theorem: Problems & Solutions (pp. 33–34, PDF 33); `DSAME` Ch. 1 Algorithms Analysis: Problems & Solutions (pp. 38–60, PDF 38)
- [ ] **01.5 Probabilistic analysis, indicator variables & random permutations**
  - Files: `docs/01-analysis/probabilistic-analysis.md` · `src/c/analysis/random_permutation.c` · `src/cpp/analysis/random_permutation.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 5 *Probabilistic Analysis and Randomized Algorithms* — §5.1–5.4 “The hiring problem” → “Probabilistic analysis and further uses of indicator random variables” — pp. 114–143 (PDF 135–164)
    - `KT` Ch. 13 *Randomized Algorithms* — §13.3 “Random Variables and Their Expectations” — pp. 719–724 (PDF 745–750)
    - `KT` Ch. 13 *Randomized Algorithms* — §13.12 “Background: Some Basic Probability Definitions” — pp. 769–776 (PDF 795–802)
    - `WEISS` Ch. 10 *Algorithm Design Techniques* — §10.4.1 “Random-Number Generators” — pp. 495–500 (PDF 514–519)
  - Practice pool: `CLRS` Ch. 5 Problems (pp. 143–145, PDF 164); `KT` Ch. 13 Solved Exercises (pp. 776–782, PDF 802); `KT` Ch. 13 Exercises (pp. 782–793, PDF 808); `WEISS` Ch. 10 Exercises (pp. 518–527, PDF 537)

### Module 02 — Linear Data Structures

*Prerequisites:* 00, 01

- [ ] **02.1 Arrays, dynamic arrays & the vector ADT**
  - Files: `docs/02-linear/dynamic-arrays.md` · `src/c/linear/dynamic_array.c` · `src/cpp/linear/dynamic_array.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 3 *Lists, Stacks, and Queues* — §3.1–3.4 “Abstract Data Types (ADTs)” → “Implementation of vector” — pp. 77–91 (PDF 96–110)
    - `HSF` Ch. 2 *Arrays And Structures* — §2.1 “The Array As An Abstract Data Type” — pp. 49–53 (PDF 65–69)
    - `CLRS` Ch. 17 *Amortized Analysis* — §17.4 “Dynamic tables” — pp. 463–472 (PDF 484–493)
    - `DSAME` Ch. 3 *Linked Lists* — §3.4–3.5 “Arrays Overview” → “Comparison of Linked Lists with Arrays & Dynamic Arrays” — pp. 74–77 (PDF 74–77)
    - `MR` Ch. 2 *Algorithm Analysis* — §2.3.1 “Lists” — pp. 52–56 (PDF 56–60)
  - Practice pool: `WEISS` Ch. 3 Exercises (pp. 116–120, PDF 135); `HSF` Ch. 2 Additional Exercises (pp. 92–100, PDF 108); `CLRS` Ch. 17 Problems (pp. 472–478, PDF 493); `DSAME` Ch. 3 Linked Lists: Problems & Solutions (pp. 122–161, PDF 122); `MR` Ch. 2 Programming Exercises (p. 60, PDF 64)
- [ ] **02.2 Singly linked lists**
  - Files: `docs/02-linear/singly-linked-list.md` · `src/c/linear/singly_linked_list.c` · `src/cpp/linear/singly_linked_list.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `HSF` Ch. 4 *Lists* — §4.2 “Singly Linked Lists” — pp. 139–147 (PDF 155–163)
    - `HSF` Ch. 4 *Lists* — §4.5.1 “Operations For Chains” — p. 163 (PDF 179)
    - `CLRS` Ch. 10 *Elementary Data Structures* — §10.2 “Linked lists” — pp. 236–241 (PDF 257–262)
    - `WEISS` Ch. 3 *Lists, Stacks, and Queues* — §3.2.2 “Simple Linked Lists” — pp. 79–80 (PDF 98–99)
    - `DSAME` Ch. 3 *Linked Lists* — §3.1–3.3 “What is a Linked List?” → “Why Linked Lists?” — pp. 73–74 (PDF 73–74)
    - `DSAME` Ch. 3 *Linked Lists* — §3.6 “Singly Linked Lists” — pp. 77–87 (PDF 77–87)
    - `MR` Ch. 3 *Basic Data Structures* — §3.7–3.9 “Lists” → “Implementing an Unordered List: Linked Lists” — pp. 97–108 (PDF 101–112)
  - Practice pool: `HSF` Ch. 4 Additional Exercises (pp. 183–185, PDF 199); `CLRS` Ch. 10 Problems (pp. 249–252, PDF 270); `WEISS` Ch. 3 Exercises (pp. 116–120, PDF 135); `DSAME` Ch. 3 Linked Lists: Problems & Solutions (pp. 122–161, PDF 122); `MR` Ch. 3 Programming Exercises (pp. 113–116, PDF 117)
- [ ] **02.3 Doubly & circular linked lists, sentinels and iterators**
  - Files: `docs/02-linear/doubly-circular-lists.md` · `src/c/linear/doubly_linked_list.c` · `src/cpp/linear/doubly_linked_list.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 3 *Lists, Stacks, and Queues* — §3.5 “Implementation of list” — pp. 91–103 (PDF 110–122)
    - `HSF` Ch. 4 *Lists* — §4.8 “Doubly Linked Lists” — pp. 179–182 (PDF 195–198)
    - `HSF` Ch. 4 *Lists* — §4.5.2 “Operations For Circularly Linked Lists” — pp. 163–166 (PDF 179–182)
    - `CLRS` Ch. 10 *Elementary Data Structures* — §10.2 “Linked lists” — pp. 236–241 (PDF 257–262)
    - `DSAME` Ch. 3 *Linked Lists* — §3.7–3.8 “Doubly Linked Lists” → “Circular Linked Lists” — pp. 87–106 (PDF 87–106)
  - Practice pool: `WEISS` Ch. 3 Exercises (pp. 116–120, PDF 135); `HSF` Ch. 4 Additional Exercises (pp. 183–185, PDF 199); `CLRS` Ch. 10 Problems (pp. 249–252, PDF 270); `DSAME` Ch. 3 Linked Lists: Problems & Solutions (pp. 122–161, PDF 122)
- [ ] **02.4 List applications: ordered lists, polynomials & sparse matrices**
  - Files: `docs/02-linear/list-applications.md` · `src/c/linear/polynomial_sparse.c` · `src/cpp/linear/polynomial_sparse.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `HSF` Ch. 4 *Lists* — §4.4 “Polynomials” — pp. 150–163 (PDF 166–179)
    - `HSF` Ch. 4 *Lists* — §4.7 “Sparse Matrices” — pp. 171–179 (PDF 187–195)
    - `HSF` Ch. 2 *Arrays And Structures* — §2.3–2.4 “The Polynomial Abstract Data Type” → “The Sparse Matrix Abstract Data Type” — pp. 59–78 (PDF 75–94)
    - `MR` Ch. 3 *Basic Data Structures* — §3.10 “The Ordered List Abstract Data Type” — pp. 108–111 (PDF 112–115)
  - Practice pool: `HSF` Ch. 4 Additional Exercises (pp. 183–185, PDF 199); `HSF` Ch. 2 Additional Exercises (pp. 92–100, PDF 108); `MR` Ch. 3 Programming Exercises (pp. 113–116, PDF 117)
- [ ] **02.6 Stacks (array & linked implementations)**
  - Files: `docs/02-linear/stacks.md` · `src/c/linear/stack.c` · `src/cpp/linear/stack.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 10 *Elementary Data Structures* — §10.1 “Stacks and queues” — pp. 232–236 (PDF 253–257)
    - `WEISS` Ch. 3 *Lists, Stacks, and Queues* — §3.6.1–3.6.2 “Stack Model” → “Implementation of Stacks” — pp. 103–104 (PDF 122–123)
    - `HSF` Ch. 3 *Stacks And Queues* — §3.1 “The Stack Abstract Data Type” — pp. 101–105 (PDF 117–121)
    - `HSF` Ch. 4 *Lists* — §4.3 “Dynamically Linked Stacks And Queues” — pp. 147–150 (PDF 163–166)
    - `MR` Ch. 3 *Basic Data Structures* — §3.3–3.4.2 “Stacks” → “Self Check” — pp. 62–67 (PDF 66–71)
    - `DSAME` Ch. 4 *Stacks* — §4.1–4.6 “What is a Stack?” → “Comparison of Implementations” — pp. 162–173 (PDF 162–173)
  - Practice pool: `CLRS` Ch. 10 Problems (pp. 249–252, PDF 270); `WEISS` Ch. 3 Exercises (pp. 116–120, PDF 135); `HSF` Ch. 3 Additional Exercises (pp. 132–134, PDF 148); `HSF` Ch. 4 Additional Exercises (pp. 183–185, PDF 199); `MR` Ch. 3 Programming Exercises (pp. 113–116, PDF 117); `DSAME` Ch. 4 Stacks: Problems & Solutions (pp. 173–203, PDF 173)
- [ ] **02.7 Stack applications: balanced symbols, infix→postfix, postfix evaluation**
  - Files: `docs/02-linear/stack-applications.md` · `src/c/linear/expression_eval.c` · `src/cpp/linear/expression_eval.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `HSF` Ch. 3 *Stacks And Queues* — §3.4 “Evaluation of Expressions” — pp. 116–128 (PDF 132–144)
    - `WEISS` Ch. 3 *Lists, Stacks, and Queues* — §3.6.3 “Applications” — pp. 104–112 (PDF 123–131)
    - `MR` Ch. 3 *Basic Data Structures* — §3.4.3–3.4.10 “Simple Balance Parentheses” → “Postfix Evaluation” — pp. 67–82 (PDF 71–86)
    - `DSAME` Ch. 4 *Stacks* — §4.7 “Stacks: Problems & Solutions” — pp. 173–203 (PDF 173–203)
  - Practice pool: `HSF` Ch. 3 Additional Exercises (pp. 132–134, PDF 148); `WEISS` Ch. 3 Exercises (pp. 116–120, PDF 135); `MR` Ch. 3 Programming Exercises (pp. 113–116, PDF 117); `DSAME` Ch. 4 Stacks: Problems & Solutions (pp. 173–203, PDF 173)
- [ ] **02.8 Queues & circular buffers**
  - Files: `docs/02-linear/queues.md` · `src/c/linear/queue.c` · `src/cpp/linear/queue.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 10 *Elementary Data Structures* — §10.1 “Stacks and queues” — pp. 232–236 (PDF 253–257)
    - `WEISS` Ch. 3 *Lists, Stacks, and Queues* — §3.7 “The Queue ADT” — pp. 112–116 (PDF 131–135)
    - `HSF` Ch. 3 *Stacks And Queues* — §3.2 “The Queue Abstract Data Type” — pp. 105–112 (PDF 121–128)
    - `HSF` Ch. 4 *Lists* — §4.3 “Dynamically Linked Stacks And Queues” — pp. 147–150 (PDF 163–166)
    - `MR` Ch. 3 *Basic Data Structures* — §3.5 “Queues” — pp. 82–94 (PDF 86–98)
    - `DSAME` Ch. 5 *Queues* — §5.1–5.6 “What is a Queue?” → “Implementation” — pp. 204–213 (PDF 204–213)
  - Practice pool: `CLRS` Ch. 10 Problems (pp. 249–252, PDF 270); `WEISS` Ch. 3 Exercises (pp. 116–120, PDF 135); `HSF` Ch. 3 Additional Exercises (pp. 132–134, PDF 148); `HSF` Ch. 4 Additional Exercises (pp. 183–185, PDF 199); `MR` Ch. 3 Programming Exercises (pp. 113–116, PDF 117); `DSAME` Ch. 5 Queues: Problems & Solutions (pp. 213–222, PDF 213)
- [ ] **02.9 Deques, multiple stacks in one array & monotonic deques**
  - Files: `docs/02-linear/deques.md` · `src/c/linear/deque.c` · `src/cpp/linear/deque.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `MR` Ch. 3 *Basic Data Structures* — §3.6 “Deques” — pp. 94–97 (PDF 98–101)
    - `HSF` Ch. 3 *Stacks And Queues* — §3.5 “Multiple Stacks And Queues” — pp. 128–131 (PDF 144–147)
    - `DSAME` Ch. 5 *Queues* — §5.7 “Queues: Problems & Solutions” — pp. 213–222 (PDF 213–222)
  - Practice pool: `MR` Ch. 3 Programming Exercises (pp. 113–116, PDF 117); `HSF` Ch. 3 Additional Exercises (pp. 132–134, PDF 148); `DSAME` Ch. 5 Queues: Problems & Solutions (pp. 213–222, PDF 213)

### Module 03 — Searching & Sorting

*Prerequisites:* 01, 02

- [ ] **03.1 Linear & binary search (lower/upper bound, interpolation)**
  - Files: `docs/03-sorting/binary-search.md` · `src/c/sorting/binary_search.c` · `src/cpp/sorting/binary_search.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `HSF` Ch. 7 *Sorting* — §7.1 “Searching And List Verification” — pp. 319–326 (PDF 335–342)
    - `WEISS` Ch. 2 *Algorithm Analysis* — §2.4.4 “Logarithms in the Running Time” — pp. 66–70 (PDF 85–89)
    - `MR` Ch. 5 *Sorting and Searching* — §5.2.1–5.2.2 “The Sequential Search” → “The Binary Search” — pp. 148–153 (PDF 152–157)
    - `DSAME` Ch. 11 *Searching* — §11.1–11.8 “What is Searching?” → “Comparing Basic Searching Algorithms” — pp. 546–552 (PDF 546–552)
  - Practice pool: `HSF` Ch. 7 Additional Exercises (pp. 393–394, PDF 409); `WEISS` Ch. 2 Exercises (pp. 71–76, PDF 90); `MR` Ch. 5 Programming Exercises (pp. 183–184, PDF 187); `DSAME` Ch. 11 Searching: Problems & Solutions (pp. 552–588, PDF 552)
- [ ] **03.2 Elementary sorts: bubble, selection, insertion**
  - Files: `docs/03-sorting/elementary-sorts.md` · `src/c/sorting/elementary_sorts.c` · `src/cpp/sorting/elementary_sorts.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 2 *Getting Started* — §2.1 “Insertion sort” — pp. 16–23 (PDF 37–44)
    - `WEISS` Ch. 7 *Sorting* — §7.1–7.3 “Preliminaries” → “A Lower Bound for Simple Sorting Algorithms” — pp. 291–296 (PDF 310–315)
    - `HSF` Ch. 7 *Sorting* — §7.2–7.3 “Definitions” → “Insertion Sort” — pp. 326–329 (PDF 342–345)
    - `MR` Ch. 5 *Sorting and Searching* — §5.3.1–5.3.3 “Bubble Sort” → “The Insertion Sort” — pp. 164–171 (PDF 168–175)
    - `DSAME` Ch. 10 *Sorting* — §10.1–10.7 “What is Sorting?” → “Insertion Sort” — pp. 503–511 (PDF 503–511)
  - Practice pool: `CLRS` Ch. 2 Problems (pp. 39–42, PDF 60); `WEISS` Ch. 7 Exercises (pp. 341–347, PDF 360); `HSF` Ch. 7 Additional Exercises (pp. 393–394, PDF 409); `MR` Ch. 5 Programming Exercises (pp. 183–184, PDF 187); `DSAME` Ch. 10 Sorting: Problems & Solutions (pp. 527–545, PDF 527)
- [ ] **03.3 Shellsort & gap sequences**
  - Files: `docs/03-sorting/shellsort.md` · `src/c/sorting/shellsort.c` · `src/cpp/sorting/shellsort.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 7 *Sorting* — §7.4 “Shellsort” — pp. 296–300 (PDF 315–319)
    - `MR` Ch. 5 *Sorting and Searching* — §5.3.4 “Shell Sort” — pp. 171–174 (PDF 175–178)
    - `DSAME` Ch. 10 *Sorting* — §10.8 “Shell Sort” — pp. 511–513 (PDF 511–513)
  - Practice pool: `WEISS` Ch. 7 Exercises (pp. 341–347, PDF 360); `MR` Ch. 5 Programming Exercises (pp. 183–184, PDF 187); `DSAME` Ch. 10 Sorting: Problems & Solutions (pp. 527–545, PDF 527)
- [ ] **03.4 Merge sort (top-down, bottom-up) & counting inversions**
  - Files: `docs/03-sorting/merge-sort.md` · `src/c/sorting/merge_sort.c` · `src/cpp/sorting/merge_sort.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 2 *Getting Started* — §2.3 “Designing algorithms” — pp. 29–39 (PDF 50–60)
    - `WEISS` Ch. 7 *Sorting* — §7.6 “Mergesort” — pp. 304–309 (PDF 323–328)
    - `HSF` Ch. 7 *Sorting* — §7.6 “Merge Sort” — pp. 335–347 (PDF 351–363)
    - `KT` Ch. 5 *Divide and Conquer* — §5.1 “A First Recurrence: The Mergesort Algorithm” — pp. 210–214 (PDF 236–240)
    - `KT` Ch. 5 *Divide and Conquer* — §5.3 “Counting Inversions” — pp. 221–225 (PDF 247–251)
    - `MR` Ch. 5 *Sorting and Searching* — §5.3.5 “The Merge Sort” — pp. 174–177 (PDF 178–181)
    - `DSAME` Ch. 10 *Sorting* — §10.9 “Merge Sort” — pp. 513–516 (PDF 513–516)
  - Practice pool: `CLRS` Ch. 2 Problems (pp. 39–42, PDF 60); `WEISS` Ch. 7 Exercises (pp. 341–347, PDF 360); `HSF` Ch. 7 Additional Exercises (pp. 393–394, PDF 409); `KT` Ch. 5 Solved Exercises (pp. 242–246, PDF 268); `KT` Ch. 5 Exercises (pp. 246–249, PDF 272); `MR` Ch. 5 Programming Exercises (pp. 183–184, PDF 187); `DSAME` Ch. 10 Sorting: Problems & Solutions (pp. 527–545, PDF 527)
- [ ] **03.5 Quicksort: partition schemes, pivots, randomization, 3-way**
  - Files: `docs/03-sorting/quicksort.md` · `src/c/sorting/quicksort.c` · `src/cpp/sorting/quicksort.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 7 *Quicksort* — §7.1–7.4 “Description of quicksort” → “Analysis of quicksort” — pp. 170–185 (PDF 191–206)
    - `WEISS` Ch. 7 *Sorting* — §7.7.1–7.7.5 “Picking the Pivot” → “Analysis of Quicksort” — pp. 311–321 (PDF 330–340)
    - `HSF` Ch. 7 *Sorting* — §7.4 “Quick Sort” — pp. 329–333 (PDF 345–349)
    - `KT` Ch. 13 *Randomized Algorithms* — §13.5 “Randomized Divide and Conquer: Median-Finding and Quicksort” — pp. 727–734 (PDF 753–760)
    - `MR` Ch. 5 *Sorting and Searching* — §5.3.6 “The Quick Sort” — pp. 177–181 (PDF 181–185)
    - `DSAME` Ch. 10 *Sorting* — §10.11 “Quick Sort” — pp. 517–521 (PDF 517–521)
  - Practice pool: `CLRS` Ch. 7 Problems (pp. 185–190, PDF 206); `WEISS` Ch. 7 Exercises (pp. 341–347, PDF 360); `HSF` Ch. 7 Additional Exercises (pp. 393–394, PDF 409); `KT` Ch. 13 Solved Exercises (pp. 776–782, PDF 802); `KT` Ch. 13 Exercises (pp. 782–793, PDF 808); `MR` Ch. 5 Programming Exercises (pp. 183–184, PDF 187); `DSAME` Ch. 10 Sorting: Problems & Solutions (pp. 527–545, PDF 527)
- [ ] **03.6 Lower bounds: decision trees & adversary arguments**
  - Files: `docs/03-sorting/sorting-lower-bound.md` · `src/c/sorting/sorting_lower_bound.c` · `src/cpp/sorting/sorting_lower_bound.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 8 *Sorting in Linear Time* — §8.1 “Lower bounds for sorting” — pp. 191–194 (PDF 212–215)
    - `WEISS` Ch. 7 *Sorting* — §7.8–7.10 “A General Lower Bound for Sorting” → “Adversary Lower Bounds” — pp. 323–331 (PDF 342–350)
    - `HSF` Ch. 7 *Sorting* — §7.5 “Optimal Sorting Time” — pp. 333–335 (PDF 349–351)
  - Practice pool: `CLRS` Ch. 8 Problems (pp. 205–211, PDF 226); `WEISS` Ch. 7 Exercises (pp. 341–347, PDF 360); `HSF` Ch. 7 Additional Exercises (pp. 393–394, PDF 409)
- [ ] **03.7 Linear-time sorting: counting, radix & bucket sort**
  - Files: `docs/03-sorting/linear-time-sorts.md` · `src/c/sorting/linear_sorts.c` · `src/cpp/sorting/linear_sorts.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 8 *Sorting in Linear Time* — §8.2–8.4 “Counting sort” → “Bucket sort” — pp. 194–205 (PDF 215–226)
    - `WEISS` Ch. 7 *Sorting* — §7.11 “Linear-Time Sorts: Bucket Sort and Radix Sort” — pp. 331–336 (PDF 350–355)
    - `HSF` Ch. 7 *Sorting* — §7.8 “Radix Sort” — pp. 350–357 (PDF 366–373)
    - `DSAME` Ch. 10 *Sorting* — §10.14–10.17 “Linear Sorting Algorithms” → “Radix Sort” — pp. 522–525 (PDF 522–525)
  - Practice pool: `CLRS` Ch. 8 Problems (pp. 205–211, PDF 226); `WEISS` Ch. 7 Exercises (pp. 341–347, PDF 360); `HSF` Ch. 7 Additional Exercises (pp. 393–394, PDF 409); `DSAME` Ch. 10 Sorting: Problems & Solutions (pp. 527–545, PDF 527)
- [ ] **03.8 Selection: quickselect & median-of-medians**
  - Files: `docs/03-sorting/selection.md` · `src/c/sorting/selection.c` · `src/cpp/sorting/selection.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 9 *Medians and Order Statistics* — §9.1–9.3 “Minimum and maximum” → “Selection in worst-case linear time” — pp. 214–224 (PDF 235–245)
    - `WEISS` Ch. 7 *Sorting* — §7.7.6 “A Linear-Expected-Time Algorithm for Selection” — pp. 321–323 (PDF 340–342)
    - `WEISS` Ch. 10 *Algorithm Design Techniques* — §10.2.3 “The Selection Problem” — pp. 475–478 (PDF 494–497)
    - `DSAME` Ch. 12 *Selection Algorithms [Medians]* — §12.1–12.6 “What are Selection Algorithms?” → “Selection Algorithms: Problems & Solutions” — pp. 589–604 (PDF 589–604)
  - Practice pool: `CLRS` Ch. 9 Problems (pp. 224–227, PDF 245); `WEISS` Ch. 7 Exercises (pp. 341–347, PDF 360); `WEISS` Ch. 10 Exercises (pp. 518–527, PDF 537); `DSAME` Ch. 12 Selection Algorithms: Problems & Solutions (pp. 590–604, PDF 590)
- [ ] **03.9 Sorting in practice: stability, list/table sorts, hybrids**
  - Files: `docs/03-sorting/sorting-in-practice.md` · `src/c/sorting/hybrid_sort.c` · `src/cpp/sorting/hybrid_sort.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `HSF` Ch. 7 *Sorting* — §7.9–7.10 “List And Table Sorts” → “Summary Of Internal Sorting” — pp. 357–372 (PDF 373–388)
    - `DSAME` Ch. 10 *Sorting* — §10.4 “Other Classifications” — p. 505 (PDF 505)
    - `DSAME` Ch. 10 *Sorting* — §10.13 “Comparison of Sorting Algorithms” — pp. 521–522 (PDF 521–522)
    - `WEISS` Ch. 7 *Sorting* — §7.2.2 “STL Implementation of Insertion Sort” — pp. 293–294 (PDF 312–313)
  - Practice pool: `HSF` Ch. 7 Additional Exercises (pp. 393–394, PDF 409); `DSAME` Ch. 10 Sorting: Problems & Solutions (pp. 527–545, PDF 527); `WEISS` Ch. 7 Exercises (pp. 341–347, PDF 360)

### Module 04 — Hashing

*Prerequisites:* 02, 03

- [ ] **04.1 Hash functions & separate chaining**
  - Files: `docs/04-hashing/hashing-chaining.md` · `src/c/hashing/hash_chaining.c` · `src/cpp/hashing/hash_chaining.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 11 *Hash Tables* — §11.1–11.3 “Direct-address tables” → “Hash functions” — pp. 254–269 (PDF 275–290)
    - `WEISS` Ch. 5 *Hashing* — §5.1–5.3 “General Idea” → “Separate Chaining” — pp. 193–201 (PDF 212–220)
    - `HSF` Ch. 8 *Hashing* — §8.1–8.2.2 “The Symbol Table Abstract Data Type” → “Hashing Functions” — pp. 395–401 (PDF 411–417)
    - `MR` Ch. 5 *Sorting and Searching* — §5.2.3 “Hashing” — pp. 153–163 (PDF 157–167)
    - `DSAME` Ch. 13 *Symbol Tables* — §13.1–13.4 “Introduction” → “Comparison Table of Symbols for Implementations” — pp. 605–608 (PDF 605–608)
    - `DSAME` Ch. 14 *Hashing* — §14.1–14.11 “What is Hashing?” → “Separate Chaining” — pp. 609–615 (PDF 609–615)
  - Practice pool: `CLRS` Ch. 11 Problems (pp. 282–285, PDF 303); `WEISS` Ch. 5 Exercises (pp. 237–241, PDF 256); `MR` Ch. 5 Programming Exercises (pp. 183–184, PDF 187); `DSAME` Ch. 14 Hashing: Problems & Solutions (pp. 623–638, PDF 623)
- [ ] **04.2 Open addressing (linear, quadratic, double hashing) & rehashing**
  - Files: `docs/04-hashing/open-addressing.md` · `src/c/hashing/open_addressing.c` · `src/cpp/hashing/open_addressing.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 11 *Hash Tables* — §11.4 “Open addressing” — pp. 269–277 (PDF 290–298)
    - `WEISS` Ch. 5 *Hashing* — §5.4–5.6 “Hash Tables without Linked Lists” → “Hash Tables in the Standard Library” — pp. 201–212 (PDF 220–231)
    - `HSF` Ch. 8 *Hashing* — §8.2.3–8.2.4 “Overflow Handling” → “Theoretical Evaluation Of Overflow Techniques” — pp. 401–413 (PDF 417–429)
    - `DSAME` Ch. 14 *Hashing* — §14.12–14.14 “Open Addressing” → “How Hashing Gets O(1) Complexity?” — pp. 615–620 (PDF 615–620)
  - Practice pool: `CLRS` Ch. 11 Problems (pp. 282–285, PDF 303); `WEISS` Ch. 5 Exercises (pp. 237–241, PDF 256); `DSAME` Ch. 14 Hashing: Problems & Solutions (pp. 623–638, PDF 623)

### Module 05 — Trees & Search Trees

*Prerequisites:* 00.5 (recursion), 02

- [ ] **05.1 Tree terminology & representations (left-child/right-sibling)**
  - Files: `docs/05-trees/tree-basics.md` · `src/c/trees/general_tree.c` · `src/cpp/trees/general_tree.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 4 *Trees* — §4.1 “Preliminaries” — pp. 121–126 (PDF 140–145)
    - `HSF` Ch. 5 *Trees* — §5.1 “Introduction” — pp. 186–191 (PDF 202–207)
    - `CLRS` Ch. 10 *Elementary Data Structures* — §10.4 “Representing rooted trees” — pp. 246–249 (PDF 267–270)
    - `CLRS` App. B *Sets, Etc.* — §B.5 “Trees” — pp. 1173–1182 (PDF 1194–1203)
    - `MR` Ch. 6 *Trees and Tree Algorithms* — §6.2–6.4 “Examples Of Trees” → “Implementation” — pp. 185–198 (PDF 189–202)
    - `DSAME` Ch. 6 *Trees* — §6.1–6.2 “What is a Tree?” → “Glossary” — pp. 223–226 (PDF 223–226)
    - `DSAME` Ch. 6 *Trees* — §6.7 “Generic Trees (N-ary Trees)” — pp. 272–283 (PDF 272–283)
  - Practice pool: `WEISS` Ch. 4 Exercises (pp. 182–189, PDF 201); `HSF` Ch. 5 Additional Exercises (pp. 254–256, PDF 270); `CLRS` Ch. 10 Problems (pp. 249–252, PDF 270); `MR` Ch. 6 Programming Exercises (pp. 233–234, PDF 237)
- [ ] **05.2 Binary trees: properties & representations**
  - Files: `docs/05-trees/binary-trees.md` · `src/c/trees/binary_tree.c` · `src/cpp/trees/binary_tree.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `HSF` Ch. 5 *Trees* — §5.2 “Binary Trees” — pp. 191–200 (PDF 207–216)
    - `WEISS` Ch. 4 *Trees* — §4.2 “Binary Trees” — pp. 126–132 (PDF 145–151)
    - `DSAME` Ch. 6 *Trees* — §6.3–6.5 “Binary Trees” → “Properties of Binary Trees” — pp. 226–231 (PDF 226–231)
  - Practice pool: `HSF` Ch. 5 Additional Exercises (pp. 254–256, PDF 270); `WEISS` Ch. 4 Exercises (pp. 182–189, PDF 201)
- [ ] **05.3 Binary tree traversals: recursive, iterative, level-order**
  - Files: `docs/05-trees/tree-traversals.md` · `src/c/trees/tree_traversals.c` · `src/cpp/trees/tree_traversals.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `HSF` Ch. 5 *Trees* — §5.3–5.4 “Binary Tree Traversals” → “Additional Binary Tree Operations” — pp. 200–211 (PDF 216–227)
    - `WEISS` Ch. 4 *Trees* — §4.6 “Tree Traversals (Revisited)” — pp. 166–168 (PDF 185–187)
    - `MR` Ch. 6 *Trees and Tree Algorithms* — §6.7 “Tree Traversals” — pp. 212–215 (PDF 216–219)
    - `DSAME` Ch. 6 *Trees* — §6.6 “Binary Tree Traversals” — pp. 231–272 (PDF 231–272)
  - Practice pool: `HSF` Ch. 5 Additional Exercises (pp. 254–256, PDF 270); `WEISS` Ch. 4 Exercises (pp. 182–189, PDF 201); `MR` Ch. 6 Programming Exercises (pp. 233–234, PDF 237)
- [ ] **05.5 Expression trees & parse trees**
  - Files: `docs/05-trees/expression-trees.md` · `src/c/trees/expression_tree.c` · `src/cpp/trees/expression_tree.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 4 *Trees* — §4.2.2 “An Example: Expression Trees” — pp. 128–132 (PDF 147–151)
    - `MR` Ch. 6 *Trees and Tree Algorithms* — §6.6 “Binary Tree Applications” — pp. 206–212 (PDF 210–216)
    - `DSAME` Ch. 6 *Trees* — §6.9 “Expression Trees” — pp. 294–298 (PDF 294–298)
  - Practice pool: `WEISS` Ch. 4 Exercises (pp. 182–189, PDF 201); `MR` Ch. 6 Programming Exercises (pp. 233–234, PDF 237)
- [ ] **05.6 Binary search trees**
  - Files: `docs/05-trees/bst.md` · `src/c/trees/bst.c` · `src/cpp/trees/bst.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 12 *Binary Search Trees* — §12.1–12.4 “What is a binary search tree?” → “Randomly built binary search trees” — pp. 286–303 (PDF 307–324)
    - `WEISS` Ch. 4 *Trees* — §4.3 “The Search Tree ADT—Binary Search Trees” — pp. 132–144 (PDF 151–163)
    - `WEISS` Ch. 4 *Trees* — §4.8 “Sets and Maps in the Standard Library” — pp. 173–181 (PDF 192–200)
    - `HSF` Ch. 5 *Trees* — §5.7 “Binary Search Trees” — pp. 226–232 (PDF 242–248)
    - `MR` Ch. 6 *Trees and Tree Algorithms* — §6.8 “Binary Search Trees” — pp. 215–231 (PDF 219–235)
    - `DSAME` Ch. 6 *Trees* — §6.11 “Binary Search Trees (BSTs)” — pp. 300–328 (PDF 300–328)
  - Practice pool: `CLRS` Ch. 12 Problems (pp. 303–307, PDF 324); `WEISS` Ch. 4 Exercises (pp. 182–189, PDF 201); `HSF` Ch. 5 Additional Exercises (pp. 254–256, PDF 270); `MR` Ch. 6 Programming Exercises (pp. 233–234, PDF 237)
- [ ] **05.7 AVL trees**
  - Files: `docs/05-trees/avl-trees.md` · `src/c/trees/avl_tree.c` · `src/cpp/trees/avl_tree.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 4 *Trees* — §4.4 “AVL Trees” — pp. 144–158 (PDF 163–177)
    - `HSF` Ch. 10 *Search Structures* — §10.2 “AVL Trees” — pp. 480–496 (PDF 496–512)
    - `DSAME` Ch. 6 *Trees* — §6.12–6.13 “Balanced Binary Search Trees” → “AVL (Adelson-Velskii and Landis) Trees” — pp. 328–361 (PDF 328–361)
  - Practice pool: `WEISS` Ch. 4 Exercises (pp. 182–189, PDF 201)
- [ ] **05.8 Splay trees (bottom-up & top-down)**
  - Files: `docs/05-trees/splay-trees.md` · `src/c/trees/splay_tree.c` · `src/cpp/trees/splay_tree.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 4 *Trees* — §4.5 “Splay Trees” — pp. 158–166 (PDF 177–185)
    - `WEISS` Ch. 11 *Amortized Analysis* — §11.5 “Splay Trees” — pp. 551–555 (PDF 570–574)
    - `WEISS` Ch. 12 *Advanced Data Structures and Implementation* — §12.1 “Top-Down Splay Trees” — pp. 559–566 (PDF 578–585)
    - `HSF` Ch. 10 *Search Structures* — §10.7 “Splay Trees” — pp. 542–548 (PDF 558–564)
    - `DSAME` Ch. 6 *Trees* — §6.14.2 “Splay Trees” — pp. 361–362 (PDF 361–362)
  - Practice pool: `WEISS` Ch. 4 Exercises (pp. 182–189, PDF 201); `WEISS` Ch. 11 Exercises (pp. 556–557, PDF 575); `WEISS` Ch. 12 Exercises (pp. 608–612, PDF 627)
- [ ] **05.9 Red-black trees**
  - Files: `docs/05-trees/red-black-trees.md` · `src/c/trees/red_black_tree.c` · `src/cpp/trees/red_black_tree.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 13 *Red-Black Trees* — §13.1–13.4 “Properties of red-black trees” → “Deletion” — pp. 308–331 (PDF 329–352)
    - `WEISS` Ch. 12 *Advanced Data Structures and Implementation* — §12.2 “Red-Black Trees” — pp. 566–576 (PDF 585–595)
    - `HSF` Ch. 10 *Search Structures* — §10.5 “Red-Black Trees” — pp. 518–528 (PDF 534–544)
    - `DSAME` Ch. 6 *Trees* — §6.14.1 “Red-Black Trees” — p. 361 (PDF 361)
  - Practice pool: `CLRS` Ch. 13 Problems (pp. 331–337, PDF 352); `WEISS` Ch. 12 Exercises (pp. 608–612, PDF 627)
- [ ] **05.10 2-3, 2-3-4 & B-trees**
  - Files: `docs/05-trees/b-trees.md` · `src/c/trees/b_tree.c` · `src/cpp/trees/b_tree.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 18 *B-Trees* — §18.1–18.3 “Deﬁnition of B-trees” → “Deleting a key from a B-tree” — pp. 488–502 (PDF 509–523)
    - `WEISS` Ch. 4 *Trees* — §4.7 “B-Trees” — pp. 168–173 (PDF 187–192)
    - `HSF` Ch. 10 *Search Structures* — §10.3–10.4 “2-3 Trees” → “2-3-4 Trees” — pp. 496–518 (PDF 512–534)
    - `HSF` Ch. 10 *Search Structures* — §10.6 “B-Trees” — pp. 528–542 (PDF 544–558)
    - `DSAME` Ch. 6 *Trees* — §6.14.3 “B-Trees” — pp. 362–363 (PDF 362–363)
  - Practice pool: `CLRS` Ch. 18 Problems (pp. 502–504, PDF 523); `WEISS` Ch. 4 Exercises (pp. 182–189, PDF 201)
- [ ] **05.12 Augmented trees: order statistics & interval trees**
  - Files: `docs/05-trees/augmented-trees.md` · `src/c/trees/order_statistic_tree.c` · `src/cpp/trees/order_statistic_tree.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 14 *Augmenting Data Structures* — §14.1–14.3 “Dynamic order statistics” → “Interval trees” — pp. 339–354 (PDF 360–375)
    - `DSAME` Ch. 6 *Trees* — §6.14.4 “Augmented Trees” — pp. 363–364 (PDF 363–364)
  - Practice pool: `CLRS` Ch. 14 Problems (pp. 354–355, PDF 375)
- [ ] **05.13 Segment trees for range queries**
  - Files: `docs/05-trees/segment-trees.md` · `src/c/trees/segment_tree.c` · `src/cpp/trees/segment_tree.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `DSAME` Ch. 6 *Trees* — §6.14.5 “Interval Trees [Segment Trees]” — pp. 364–366 (PDF 364–366)

### Module 06 — Priority Queues & Heaps

*Prerequisites:* 05.2 (binary trees), 03

- [ ] **06.1 Binary heaps & priority queues**
  - Files: `docs/06-heaps/binary-heap.md` · `src/c/heaps/binary_heap.c` · `src/cpp/heaps/binary_heap.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 6 *Heapsort* — §6.1–6.3 “Heaps” → “Building a heap” — pp. 151–159 (PDF 172–180)
    - `CLRS` Ch. 6 *Heapsort* — §6.5 “Priority queues” — pp. 162–166 (PDF 183–187)
    - `WEISS` Ch. 6 *Priority Queues (Heaps)* — §6.1–6.4 “Model” → “Applications of Priority Queues” — pp. 245–260 (PDF 264–279)
    - `HSF` Ch. 5 *Trees* — §5.6 “Heaps” — pp. 217–226 (PDF 233–242)
    - `KT` Ch. 2 *Basics of Algorithm Analysis* — §2.5 “A More Complex Data Structure: Priority Queues” — pp. 57–65 (PDF 83–91)
    - `MR` Ch. 6 *Trees and Tree Algorithms* — §6.5 “Priority Queues with Binary Heaps” — pp. 198–206 (PDF 202–210)
    - `DSAME` Ch. 7 *Priority Queues and Heaps* — §7.1–7.6 “What is a Priority Queue?” → “Binary Heaps” — pp. 368–385 (PDF 368–385)
  - Practice pool: `CLRS` Ch. 6 Problems (pp. 166–168, PDF 187); `WEISS` Ch. 6 Exercises (pp. 283–288, PDF 302); `HSF` Ch. 5 Additional Exercises (pp. 254–256, PDF 270); `KT` Ch. 2 Solved Exercises (pp. 65–67, PDF 91); `KT` Ch. 2 Exercises (pp. 67–70, PDF 93); `MR` Ch. 6 Programming Exercises (pp. 233–234, PDF 237); `DSAME` Ch. 7 Priority Queues [Heaps]: Problems & Solutions (pp. 386–407, PDF 386)
- [ ] **06.2 Heapsort**
  - Files: `docs/06-heaps/heapsort.md` · `src/c/heaps/heapsort.c` · `src/cpp/heaps/heapsort.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 6 *Heapsort* — §6.4 “The heapsort algorithm” — pp. 159–162 (PDF 180–183)
    - `WEISS` Ch. 7 *Sorting* — §7.5 “Heapsort” — pp. 300–304 (PDF 319–323)
    - `HSF` Ch. 7 *Sorting* — §7.7 “Heap Sort” — pp. 347–350 (PDF 363–366)
    - `DSAME` Ch. 7 *Priority Queues and Heaps* — §7.7 “Heapsort” — pp. 385–386 (PDF 385–386)
    - `DSAME` Ch. 10 *Sorting* — §10.10 “Heap Sort” — pp. 516–517 (PDF 516–517)
  - Practice pool: `CLRS` Ch. 6 Problems (pp. 166–168, PDF 187); `WEISS` Ch. 7 Exercises (pp. 341–347, PDF 360); `HSF` Ch. 7 Additional Exercises (pp. 393–394, PDF 409); `DSAME` Ch. 7 Priority Queues [Heaps]: Problems & Solutions (pp. 386–407, PDF 386); `DSAME` Ch. 10 Sorting: Problems & Solutions (pp. 527–545, PDF 527)
- [ ] **06.3 d-ary, leftist & skew heaps**
  - Files: `docs/06-heaps/mergeable-heaps.md` · `src/c/heaps/leftist_heap.c` · `src/cpp/heaps/leftist_heap.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 6 *Priority Queues (Heaps)* — §6.5–6.7 “d-Heaps” → “Skew Heaps” — pp. 260–271 (PDF 279–290)
    - `WEISS` Ch. 11 *Amortized Analysis* — §11.3 “Skew Heaps” — pp. 539–541 (PDF 558–560)
    - `HSF` Ch. 9 *Heap Structures* — §9.3 “Leftist Trees” — pp. 446–453 (PDF 462–469)
  - Practice pool: `WEISS` Ch. 6 Exercises (pp. 283–288, PDF 302); `WEISS` Ch. 11 Exercises (pp. 556–557, PDF 575)
- [ ] **06.5 Binomial queues**
  - Files: `docs/06-heaps/binomial-queues.md` · `src/c/heaps/binomial_queue.c` · `src/cpp/heaps/binomial_queue.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 6 *Priority Queues (Heaps)* — §6.8 “Binomial Queues” — pp. 271–282 (PDF 290–301)
    - `WEISS` Ch. 11 *Amortized Analysis* — §11.2 “Binomial Queues” — pp. 534–539 (PDF 553–558)
    - `HSF` Ch. 9 *Heap Structures* — §9.4 “Binomial Heaps” — pp. 453–461 (PDF 469–477)
  - Practice pool: `WEISS` Ch. 6 Exercises (pp. 283–288, PDF 302); `WEISS` Ch. 11 Exercises (pp. 556–557, PDF 575)

### Module 07 — Disjoint Sets

*Prerequisites:* 02

- [ ] **07.1 Union–find: union by rank/size & path compression**
  - Files: `docs/07-disjoint-sets/union-find.md` · `src/c/disjoint-sets/union_find.c` · `src/cpp/disjoint-sets/union_find.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 21 *Data Structures for Disjoint Sets* — §21.1–21.4 “Disjoint-set operations” → “Analysis of union by rank with path compression” — pp. 561–582 (PDF 582–603)
    - `WEISS` Ch. 8 *The Disjoint Sets Class* — §8.1–8.7 “Equivalence Relations” → “An Application” — pp. 351–374 (PDF 370–393)
    - `HSF` Ch. 5 *Trees* — §5.10 “Set Representation” — pp. 238–247 (PDF 254–263)
    - `HSF` Ch. 4 *Lists* — §4.6 “Equivalence Relations” — pp. 166–171 (PDF 182–187)
    - `KT` Ch. 4 *Greedy Algorithms* — §4.6 “Implementing Kruskal’s Algorithm: The Union-Find Data Structure” — pp. 151–157 (PDF 177–183)
    - `DSAME` Ch. 8 *Disjoint Sets ADT* — §8.1–8.11 “Introduction” → “Disjoint Sets: Problems & Solutions” — pp. 408–424 (PDF 408–424)
  - Practice pool: `CLRS` Ch. 21 Problems (pp. 582–585, PDF 603); `WEISS` Ch. 8 Exercises (pp. 375–376, PDF 394); `HSF` Ch. 5 Additional Exercises (pp. 254–256, PDF 270); `HSF` Ch. 4 Additional Exercises (pp. 183–185, PDF 199); `KT` Ch. 4 Solved Exercises (pp. 183–188, PDF 209); `KT` Ch. 4 Exercises (pp. 188–205, PDF 214); `DSAME` Ch. 8 Disjoint Sets: Problems & Solutions (pp. 422–424, PDF 422)

### Module 08 — Graph Fundamentals

*Prerequisites:* 02 (stacks/queues), 07

- [ ] **08.1 Graph definitions & representations (adjacency list/matrix, CSR)**
  - Files: `docs/08-graphs/graph-representations.md` · `src/c/graphs/graph_repr.c` · `src/cpp/graphs/graph_repr.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 22 *Elementary Graph Algorithms* — §22.1 “Representations of graphs” — pp. 589–594 (PDF 610–615)
    - `CLRS` App. B *Sets, Etc.* — §B.4 “Graphs” — pp. 1168–1173 (PDF 1189–1194)
    - `WEISS` Ch. 9 *Graph Algorithms* — §9.1 “Definitions” — pp. 379–382 (PDF 398–401)
    - `HSF` Ch. 6 *Graphs* — §6.1 “The Graph Abstract Data Type” — pp. 257–272 (PDF 273–288)
    - `KT` Ch. 3 *Graphs* — §3.1 “Basic Definitions and Applications” — pp. 73–78 (PDF 99–104)
    - `DSAME` Ch. 9 *Graph Algorithms* — §9.1–9.4 “Introduction” → “Graph Representation” — pp. 425–436 (PDF 425–436)
  - Practice pool: `CLRS` Ch. 22 Problems (pp. 621–623, PDF 642); `WEISS` Ch. 9 Exercises (pp. 437–445, PDF 456); `HSF` Ch. 6 Additional Exercises (p. 318, PDF 334); `KT` Ch. 3 Solved Exercises (pp. 104–107, PDF 130); `KT` Ch. 3 Exercises (pp. 107–112, PDF 133); `DSAME` Ch. 9 Graph Algorithms: Problems & Solutions (pp. 470–502, PDF 470)
- [ ] **08.2 Breadth-first search & unweighted shortest paths**
  - Files: `docs/08-graphs/bfs.md` · `src/c/graphs/bfs.c` · `src/cpp/graphs/bfs.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 22 *Elementary Graph Algorithms* — §22.2 “Breadth-ﬁrst search” — pp. 594–603 (PDF 615–624)
    - `KT` Ch. 3 *Graphs* — §3.2–3.3 “Graph Connectivity and Graph Traversal” → “Implementing Graph Traversal Using Queues and Stacks” — pp. 78–94 (PDF 104–120)
    - `WEISS` Ch. 9 *Graph Algorithms* — §9.3.1 “Unweighted Shortest Paths” — pp. 387–391 (PDF 406–410)
    - `HSF` Ch. 6 *Graphs* — §6.2.2 “Breadth First Search” — pp. 273–276 (PDF 289–292)
    - `DSAME` Ch. 9 *Graph Algorithms* — §9.5 “Graph Traversals” — pp. 436–448 (PDF 436–448)
  - Practice pool: `CLRS` Ch. 22 Problems (pp. 621–623, PDF 642); `KT` Ch. 3 Solved Exercises (pp. 104–107, PDF 130); `KT` Ch. 3 Exercises (pp. 107–112, PDF 133); `WEISS` Ch. 9 Exercises (pp. 437–445, PDF 456); `HSF` Ch. 6 Additional Exercises (p. 318, PDF 334); `DSAME` Ch. 9 Graph Algorithms: Problems & Solutions (pp. 470–502, PDF 470)
- [ ] **08.3 Depth-first search & edge classification**
  - Files: `docs/08-graphs/dfs.md` · `src/c/graphs/dfs.c` · `src/cpp/graphs/dfs.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 22 *Elementary Graph Algorithms* — §22.3 “Depth-ﬁrst search” — pp. 603–612 (PDF 624–633)
    - `HSF` Ch. 6 *Graphs* — §6.2.1 “Depth First Search” — pp. 272–273 (PDF 288–289)
    - `WEISS` Ch. 9 *Graph Algorithms* — §9.6.1 “Undirected Graphs” — pp. 420–421 (PDF 439–440)
    - `KT` Ch. 3 *Graphs* — §3.2 “Graph Connectivity and Graph Traversal” — pp. 78–87 (PDF 104–113)
  - Practice pool: `CLRS` Ch. 22 Problems (pp. 621–623, PDF 642); `HSF` Ch. 6 Additional Exercises (p. 318, PDF 334); `WEISS` Ch. 9 Exercises (pp. 437–445, PDF 456); `KT` Ch. 3 Solved Exercises (pp. 104–107, PDF 130); `KT` Ch. 3 Exercises (pp. 107–112, PDF 133)
- [ ] **08.4 Connected components & bipartiteness**
  - Files: `docs/08-graphs/components-bipartite.md` · `src/c/graphs/components_bipartite.c` · `src/cpp/graphs/components_bipartite.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `KT` Ch. 3 *Graphs* — §3.4 “Testing Bipartiteness: An Application of Breadth-First Search” — pp. 94–97 (PDF 120–123)
    - `HSF` Ch. 6 *Graphs* — §6.2.3 “Connected Components” — p. 276 (PDF 292)
  - Practice pool: `KT` Ch. 3 Solved Exercises (pp. 104–107, PDF 130); `KT` Ch. 3 Exercises (pp. 107–112, PDF 133); `HSF` Ch. 6 Additional Exercises (p. 318, PDF 334)
- [ ] **08.5 Topological sort & DAGs (Kahn and DFS)**
  - Files: `docs/08-graphs/topological-sort.md` · `src/c/graphs/topological_sort.c` · `src/cpp/graphs/topological_sort.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 22 *Elementary Graph Algorithms* — §22.4 “Topological sort” — pp. 612–615 (PDF 633–636)
    - `KT` Ch. 3 *Graphs* — §3.6 “Directed Acyclic Graphs and Topological Ordering” — pp. 99–104 (PDF 125–130)
    - `WEISS` Ch. 9 *Graph Algorithms* — §9.2 “Topological Sort” — pp. 382–386 (PDF 401–405)
    - `HSF` Ch. 6 *Graphs* — §6.5.1 “Activity On Vertex (AOV) Networks” — pp. 303–309 (PDF 319–325)
    - `DSAME` Ch. 9 *Graph Algorithms* — §9.6 “Topological Sort” — pp. 448–450 (PDF 448–450)
    - `DSAME` Ch. 10 *Sorting* — §10.18 “Topological Sort” — p. 525 (PDF 525)
  - Practice pool: `CLRS` Ch. 22 Problems (pp. 621–623, PDF 642); `KT` Ch. 3 Solved Exercises (pp. 104–107, PDF 130); `KT` Ch. 3 Exercises (pp. 107–112, PDF 133); `WEISS` Ch. 9 Exercises (pp. 437–445, PDF 456); `HSF` Ch. 6 Additional Exercises (p. 318, PDF 334); `DSAME` Ch. 9 Graph Algorithms: Problems & Solutions (pp. 470–502, PDF 470); `DSAME` Ch. 10 Sorting: Problems & Solutions (pp. 527–545, PDF 527)
- [ ] **08.6 Strongly connected components (Kosaraju, Tarjan)**
  - Files: `docs/08-graphs/scc.md` · `src/c/graphs/scc.c` · `src/cpp/graphs/scc.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 22 *Elementary Graph Algorithms* — §22.5 “Strongly connected components” — pp. 615–621 (PDF 636–642)
    - `KT` Ch. 3 *Graphs* — §3.5 “Connectivity in Directed Graphs” — pp. 97–99 (PDF 123–125)
    - `WEISS` Ch. 9 *Graph Algorithms* — §9.6.4–9.6.5 “Directed Graphs” → “Finding Strong Components” — pp. 429–432 (PDF 448–451)
  - Practice pool: `CLRS` Ch. 22 Problems (pp. 621–623, PDF 642); `KT` Ch. 3 Solved Exercises (pp. 104–107, PDF 130); `KT` Ch. 3 Exercises (pp. 107–112, PDF 133); `WEISS` Ch. 9 Exercises (pp. 437–445, PDF 456)
- [ ] **08.7 Biconnectivity: articulation points & bridges**
  - Files: `docs/08-graphs/biconnectivity.md` · `src/c/graphs/articulation_points.c` · `src/cpp/graphs/articulation_points.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `HSF` Ch. 6 *Graphs* — §6.2.5 “Biconnected Components And Articulation Points” — pp. 278–284 (PDF 294–300)
    - `WEISS` Ch. 9 *Graph Algorithms* — §9.6.2 “Biconnectivity” — pp. 421–425 (PDF 440–444)
  - Practice pool: `HSF` Ch. 6 Additional Exercises (p. 318, PDF 334); `WEISS` Ch. 9 Exercises (pp. 437–445, PDF 456)

### Module 09 — Weighted Graphs & Network Flow

*Prerequisites:* 06 (heaps), 07, 08

- [ ] **09.1 Dijkstra's algorithm**
  - Files: `docs/09-weighted-graphs/dijkstra.md` · `src/c/weighted-graphs/dijkstra.c` · `src/cpp/weighted-graphs/dijkstra.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 24 *Single-Source Shortest Paths* — §24.3 “Dijkstra’s algorithm” — pp. 658–664 (PDF 679–685)
    - `CLRS` Ch. 24 *Single-Source Shortest Paths* — §24.5 “Proofs of shortest-paths properties” — pp. 671–678 (PDF 692–699)
    - `KT` Ch. 4 *Greedy Algorithms* — §4.4 “Shortest Paths in a Graph” — pp. 137–142 (PDF 163–168)
    - `WEISS` Ch. 9 *Graph Algorithms* — §9.3.2 “Dijkstra’s Algorithm” — pp. 391–400 (PDF 410–419)
    - `HSF` Ch. 6 *Graphs* — §6.4.1 “Single Source All Destination” — pp. 292–295 (PDF 308–311)
    - `DSAME` Ch. 9 *Graph Algorithms* — §9.7 “Shortest Path Algorithms” — pp. 450–460 (PDF 450–460)
  - Practice pool: `CLRS` Ch. 24 Problems (pp. 678–682, PDF 699); `KT` Ch. 4 Solved Exercises (pp. 183–188, PDF 209); `KT` Ch. 4 Exercises (pp. 188–205, PDF 214); `WEISS` Ch. 9 Exercises (pp. 437–445, PDF 456); `HSF` Ch. 6 Additional Exercises (p. 318, PDF 334); `DSAME` Ch. 9 Graph Algorithms: Problems & Solutions (pp. 470–502, PDF 470)
- [ ] **09.2 Bellman–Ford, DAG shortest paths, negative cycles & difference constraints**
  - Files: `docs/09-weighted-graphs/bellman-ford.md` · `src/c/weighted-graphs/bellman_ford.c` · `src/cpp/weighted-graphs/bellman_ford.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 24 *Single-Source Shortest Paths* — §24.1–24.2 “The Bellman-Ford algorithm” → “Single-source shortest paths in directed acyclic graphs” — pp. 651–658 (PDF 672–679)
    - `CLRS` Ch. 24 *Single-Source Shortest Paths* — §24.4 “Difference constraints and shortest paths” — pp. 664–671 (PDF 685–692)
    - `KT` Ch. 6 *Dynamic Programming* — §6.8–6.10 “Shortest Paths in a Graph” → “Negative Cycles in a Graph” — pp. 290–307 (PDF 316–333)
    - `WEISS` Ch. 9 *Graph Algorithms* — §9.3.3–9.3.4 “Graphs with Negative Edge Costs” → “Acyclic Graphs” — pp. 400–404 (PDF 419–423)
  - Practice pool: `CLRS` Ch. 24 Problems (pp. 678–682, PDF 699); `KT` Ch. 6 Solved Exercises (pp. 307–312, PDF 333); `KT` Ch. 6 Exercises (pp. 312–335, PDF 338); `WEISS` Ch. 9 Exercises (pp. 437–445, PDF 456)
- [ ] **09.3 All-pairs shortest paths: Floyd–Warshall, transitive closure, Johnson**
  - Files: `docs/09-weighted-graphs/all-pairs-shortest-paths.md` · `src/c/weighted-graphs/floyd_warshall.c` · `src/cpp/weighted-graphs/floyd_warshall.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 25 *All-Pairs Shortest Paths* — §25.1–25.3 “Shortest paths and matrix multiplication” → “Johnson’s algorithm for sparse graphs” — pp. 686–705 (PDF 707–726)
    - `WEISS` Ch. 9 *Graph Algorithms* — §9.3.5 “All-Pairs Shortest Path” — p. 404 (PDF 423)
    - `WEISS` Ch. 10 *Algorithm Design Techniques* — §10.3.4 “All-Pairs Shortest Path” — pp. 491–494 (PDF 510–513)
    - `HSF` Ch. 6 *Graphs* — §6.4.2–6.4.3 “All Pairs Shortest Paths” → “Transitive Closure” — pp. 295–303 (PDF 311–319)
  - Practice pool: `CLRS` Ch. 25 Problems (pp. 705–706, PDF 726); `WEISS` Ch. 9 Exercises (pp. 437–445, PDF 456); `WEISS` Ch. 10 Exercises (pp. 518–527, PDF 537); `HSF` Ch. 6 Additional Exercises (p. 318, PDF 334)
- [ ] **09.4 Minimum spanning trees: Kruskal & Prim**
  - Files: `docs/09-weighted-graphs/mst.md` · `src/c/weighted-graphs/mst.c` · `src/cpp/weighted-graphs/mst.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 23 *Minimum Spanning Trees* — §23.1–23.2 “Growing a minimum spanning tree” → “The algorithms of Kruskal and Prim” — pp. 625–638 (PDF 646–659)
    - `KT` Ch. 4 *Greedy Algorithms* — §4.5–4.6 “The Minimum Spanning Tree Problem” → “Implementing Kruskal’s Algorithm: The Union-Find Data Structure” — pp. 142–157 (PDF 168–183)
    - `WEISS` Ch. 9 *Graph Algorithms* — §9.5 “Minimum Spanning Tree” — pp. 413–419 (PDF 432–438)
    - `HSF` Ch. 6 *Graphs* — §6.2.4 “Spanning Trees” — pp. 276–278 (PDF 292–294)
    - `HSF` Ch. 6 *Graphs* — §6.3 “Minimum Cost Spanning Trees” — pp. 284–292 (PDF 300–308)
    - `DSAME` Ch. 9 *Graph Algorithms* — §9.8 “Minimal Spanning Tree” — pp. 460–470 (PDF 460–470)
  - Practice pool: `CLRS` Ch. 23 Problems (pp. 638–641, PDF 659); `KT` Ch. 4 Solved Exercises (pp. 183–188, PDF 209); `KT` Ch. 4 Exercises (pp. 188–205, PDF 214); `WEISS` Ch. 9 Exercises (pp. 437–445, PDF 456); `HSF` Ch. 6 Additional Exercises (p. 318, PDF 334); `DSAME` Ch. 9 Graph Algorithms: Problems & Solutions (pp. 470–502, PDF 470)
- [ ] **09.6 Activity networks (AOV/AOE) & critical paths**
  - Files: `docs/09-weighted-graphs/activity-networks.md` · `src/c/weighted-graphs/critical_path.c` · `src/cpp/weighted-graphs/critical_path.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `HSF` Ch. 6 *Graphs* — §6.5 “Activity Networks” — pp. 303–316 (PDF 319–332)
    - `WEISS` Ch. 9 *Graph Algorithms* — §9.3.4 “Acyclic Graphs” — pp. 400–404 (PDF 419–423)
  - Practice pool: `HSF` Ch. 6 Additional Exercises (p. 318, PDF 334); `WEISS` Ch. 9 Exercises (pp. 437–445, PDF 456)
- [ ] **09.7 Maximum flow: Ford–Fulkerson & Edmonds–Karp; min-cut**
  - Files: `docs/09-weighted-graphs/max-flow.md` · `src/c/weighted-graphs/max_flow.c` · `src/cpp/weighted-graphs/max_flow.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 26 *Maximum Flow* — §26.1–26.2 “Flow networks” → “The Ford-Fulkerson method” — pp. 709–732 (PDF 730–753)
    - `KT` Ch. 7 *Network Flow* — §7.1–7.3 “The Maximum-Flow Problem and the Ford-Fulkerson Algorithm” → “Choosing Good Augmenting Paths” — pp. 338–357 (PDF 364–383)
    - `WEISS` Ch. 9 *Graph Algorithms* — §9.4 “Network Flow Problems” — pp. 406–413 (PDF 425–432)
  - Practice pool: `CLRS` Ch. 26 Problems (pp. 760–765, PDF 781); `KT` Ch. 7 Solved Exercises (pp. 411–415, PDF 437); `KT` Ch. 7 Exercises (pp. 415–448, PDF 441); `WEISS` Ch. 9 Exercises (pp. 437–445, PDF 456)
- [ ] **09.8 Bipartite matching & flow applications**
  - Files: `docs/09-weighted-graphs/bipartite-matching.md` · `src/c/weighted-graphs/bipartite_matching.c` · `src/cpp/weighted-graphs/bipartite_matching.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `KT` Ch. 7 *Network Flow* — §7.5–7.6 “A First Application: The Bipartite Matching Problem” → “Disjoint Paths in Directed and Undirected Graphs” — pp. 367–378 (PDF 393–404)
    - `CLRS` Ch. 26 *Maximum Flow* — §26.3 “Maximum bipartite matching” — pp. 732–736 (PDF 753–757)
    - `KT` Ch. 7 *Network Flow* — §7.7–7.12 “Extensions to the Maximum-Flow Problem” → “Baseball Elimination” — pp. 378–404 (PDF 404–430)
  - Practice pool: `KT` Ch. 7 Solved Exercises (pp. 411–415, PDF 437); `KT` Ch. 7 Exercises (pp. 415–448, PDF 441); `CLRS` Ch. 26 Problems (pp. 760–765, PDF 781)

### Module 10 — Algorithm Design Paradigms

*Prerequisites:* 03, 06, 08

- [ ] **10.1 Greedy algorithms: interval scheduling & exchange arguments**
  - Files: `docs/10-paradigms/greedy.md` · `src/c/paradigms/greedy_scheduling.c` · `src/cpp/paradigms/greedy_scheduling.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `KT` Ch. 4 *Greedy Algorithms* — §4.1–4.3 “Interval Scheduling: The Greedy Algorithm Stays Ahead” → “Optimal Caching: A More Complex Exchange Argument” — pp. 116–137 (PDF 142–163)
    - `CLRS` Ch. 16 *Greedy Algorithms* — §16.1–16.2 “An activity-selection problem” → “Elements of the greedy strategy” — pp. 415–428 (PDF 436–449)
    - `WEISS` Ch. 10 *Algorithm Design Techniques* — §10.1.1 “A Simple Scheduling Problem” — pp. 450–453 (PDF 469–472)
    - `DSAME` Ch. 17 *Greedy Algorithms* — §17.1–17.8 “Introduction” → “Greedy Algorithms: Problems & Solutions” — pp. 689–704 (PDF 689–704)
  - Practice pool: `KT` Ch. 4 Solved Exercises (pp. 183–188, PDF 209); `KT` Ch. 4 Exercises (pp. 188–205, PDF 214); `CLRS` Ch. 16 Problems (pp. 446–450, PDF 467); `WEISS` Ch. 10 Exercises (pp. 518–527, PDF 537); `DSAME` Ch. 17 Greedy Algorithms: Problems & Solutions (pp. 695–704, PDF 695)
- [ ] **10.2 Huffman coding**
  - Files: `docs/10-paradigms/huffman.md` · `src/c/paradigms/huffman.c` · `src/cpp/paradigms/huffman.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 16 *Greedy Algorithms* — §16.3 “Huffman codes” — pp. 428–437 (PDF 449–458)
    - `KT` Ch. 4 *Greedy Algorithms* — §4.8 “Huffman Codes and Data Compression” — pp. 161–177 (PDF 187–203)
    - `WEISS` Ch. 10 *Algorithm Design Techniques* — §10.1.2 “Huffman Codes” — pp. 453–459 (PDF 472–478)
  - Practice pool: `CLRS` Ch. 16 Problems (pp. 446–450, PDF 467); `KT` Ch. 4 Solved Exercises (pp. 183–188, PDF 209); `KT` Ch. 4 Exercises (pp. 188–205, PDF 214); `WEISS` Ch. 10 Exercises (pp. 518–527, PDF 537)
- [ ] **10.4 Divide & conquer: maximum subarray, Karatsuba, Strassen**
  - Files: `docs/10-paradigms/divide-and-conquer.md` · `src/c/paradigms/divide_conquer.c` · `src/cpp/paradigms/divide_conquer.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 4 *Divide-and-Conquer* — §4.1–4.2 “The maximum-subarray problem” → “Strassen’s algorithm for matrix multiplication” — pp. 68–83 (PDF 89–104)
    - `KT` Ch. 5 *Divide and Conquer* — §5.5 “Integer Multiplication” — pp. 231–234 (PDF 257–260)
    - `WEISS` Ch. 10 *Algorithm Design Techniques* — §10.2.4 “Theoretical Improvements for Arithmetic Problems” — pp. 478–482 (PDF 497–501)
    - `DSAME` Ch. 18 *Divide and Conquer Algorithms* — §18.1–18.10 “Introduction” → “Divide and Conquer: Problems & Solutions” — pp. 705–732 (PDF 705–732)
  - Practice pool: `CLRS` Ch. 4 Problems (pp. 107–111, PDF 128); `KT` Ch. 5 Solved Exercises (pp. 242–246, PDF 268); `KT` Ch. 5 Exercises (pp. 246–249, PDF 272); `WEISS` Ch. 10 Exercises (pp. 518–527, PDF 537); `DSAME` Ch. 18 Divide and Conquer: Problems & Solutions (pp. 709–732, PDF 709)
- [ ] **10.5 Closest pair of points**
  - Files: `docs/10-paradigms/closest-pair.md` · `src/c/paradigms/closest_pair.c` · `src/cpp/paradigms/closest_pair.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `KT` Ch. 5 *Divide and Conquer* — §5.4 “Finding the Closest Pair of Points” — pp. 225–231 (PDF 251–257)
    - `WEISS` Ch. 10 *Algorithm Design Techniques* — §10.2.2 “Closest-Points Problem” — pp. 470–475 (PDF 489–494)
    - `CLRS` Ch. 33 *Computational Geometry* — §33.4 “Finding the closest pair of points” — pp. 1039–1044 (PDF 1060–1065)
    - `KT` Ch. 13 *Randomized Algorithms* — §13.7 “Finding the Closest Pair of Points: A Randomized Approach” — pp. 741–750 (PDF 767–776)
  - Practice pool: `KT` Ch. 5 Solved Exercises (pp. 242–246, PDF 268); `KT` Ch. 5 Exercises (pp. 246–249, PDF 272); `WEISS` Ch. 10 Exercises (pp. 518–527, PDF 537); `CLRS` Ch. 33 Problems (pp. 1044–1047, PDF 1065); `KT` Ch. 13 Solved Exercises (pp. 776–782, PDF 802); `KT` Ch. 13 Exercises (pp. 782–793, PDF 808)
- [ ] **10.7 Backtracking: N-Queens, subsets, mazes, turnpike reconstruction**
  - Files: `docs/10-paradigms/backtracking.md` · `src/c/paradigms/backtracking.c` · `src/cpp/paradigms/backtracking.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 10 *Algorithm Design Techniques* — §10.5.1 “The Turnpike Reconstruction Problem” — pp. 506–511 (PDF 525–530)
    - `DSAME` Ch. 2 *Recursion and Backtracking* — §2.10–2.12 “What is Backtracking?” → “Backtracking: Problems & Solutions” — pp. 67–72 (PDF 67–72)
    - `HSF` Ch. 3 *Stacks And Queues* — §3.3 “A Mazing Problem” — pp. 112–116 (PDF 128–132)
    - `MR` Ch. 4 *Recursion* — §4.6 “Exploring a Maze” — pp. 135–144 (PDF 139–148)
  - Practice pool: `WEISS` Ch. 10 Exercises (pp. 518–527, PDF 537); `DSAME` Ch. 2 Recursion: Problems & Solutions (pp. 66–67, PDF 66); `DSAME` Ch. 2 Backtracking: Problems & Solutions (pp. 68–72, PDF 68); `HSF` Ch. 3 Additional Exercises (pp. 132–134, PDF 148); `MR` Ch. 4 Programming Exercises (pp. 145–146, PDF 149)
- [ ] **10.10 Skip lists**
  - Files: `docs/10-paradigms/skip-lists.md` · `src/c/paradigms/skip_list.c` · `src/cpp/paradigms/skip_list.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 10 *Algorithm Design Techniques* — §10.4.2 “Skip Lists” — pp. 500–503 (PDF 519–522)
    - `DSAME` Ch. 3 *Linked Lists* — §3.11 “Skip Lists” — pp. 117–122 (PDF 117–122)
  - Practice pool: `WEISS` Ch. 10 Exercises (pp. 518–527, PDF 537); `DSAME` Ch. 3 Linked Lists: Problems & Solutions (pp. 122–161, PDF 122)

### Module 11 — Dynamic Programming

*Prerequisites:* 01.3 (recurrences), 10

- [ ] **11.1 DP fundamentals: memoization vs tabulation, weighted interval scheduling**
  - Files: `docs/11-dp/dp-fundamentals.md` · `src/c/dp/weighted_interval.c` · `src/cpp/dp/weighted_interval.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `KT` Ch. 6 *Dynamic Programming* — §6.1–6.2 “Weighted Interval Scheduling: A Recursive Procedure” → “Principles of Dynamic Programming: Memoization or Iteration over Subproblems” — pp. 252–261 (PDF 278–287)
    - `CLRS` Ch. 15 *Dynamic Programming* — §15.3 “Elements of dynamic programming” — pp. 378–390 (PDF 399–411)
    - `WEISS` Ch. 10 *Algorithm Design Techniques* — §10.3.1 “Using a Table Instead of Recursion” — pp. 483–485 (PDF 502–504)
    - `DSAME` Ch. 19 *Dynamic Programming* — §19.1–19.7 “Introduction” → “Understanding Dynamic Programming” — pp. 733–740 (PDF 733–740)
  - Practice pool: `KT` Ch. 6 Solved Exercises (pp. 307–312, PDF 333); `KT` Ch. 6 Exercises (pp. 312–335, PDF 338); `CLRS` Ch. 15 Problems (pp. 404–412, PDF 425); `WEISS` Ch. 10 Exercises (pp. 518–527, PDF 537); `DSAME` Ch. 19 Dynamic Programming: Problems & Solutions (pp. 743–793, PDF 743)
- [ ] **11.2 Rod cutting & segmented least squares**
  - Files: `docs/11-dp/rod-cutting.md` · `src/c/dp/rod_cutting.c` · `src/cpp/dp/rod_cutting.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 15 *Dynamic Programming* — §15.1 “Rod cutting” — pp. 360–370 (PDF 381–391)
    - `KT` Ch. 6 *Dynamic Programming* — §6.3 “Segmented Least Squares: Multi-way Choices” — pp. 261–266 (PDF 287–292)
  - Practice pool: `CLRS` Ch. 15 Problems (pp. 404–412, PDF 425); `KT` Ch. 6 Solved Exercises (pp. 307–312, PDF 333); `KT` Ch. 6 Exercises (pp. 312–335, PDF 338)
- [ ] **11.3 Matrix-chain multiplication**
  - Files: `docs/11-dp/matrix-chain.md` · `src/c/dp/matrix_chain.c` · `src/cpp/dp/matrix_chain.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 15 *Dynamic Programming* — §15.2 “Matrix-chain multiplication” — pp. 370–378 (PDF 391–399)
    - `WEISS` Ch. 10 *Algorithm Design Techniques* — §10.3.2 “Ordering Matrix Multiplications” — pp. 485–487 (PDF 504–506)
    - `HSF` Ch. 5 *Trees* — §5.11.3 “Matrix Multiplication” — pp. 251–253 (PDF 267–269)
  - Practice pool: `CLRS` Ch. 15 Problems (pp. 404–412, PDF 425); `WEISS` Ch. 10 Exercises (pp. 518–527, PDF 537); `HSF` Ch. 5 Additional Exercises (pp. 254–256, PDF 270)
- [ ] **11.4 LCS, edit distance & sequence alignment (incl. Hirschberg)**
  - Files: `docs/11-dp/lcs-edit-distance.md` · `src/c/dp/lcs_alignment.c` · `src/cpp/dp/lcs_alignment.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 15 *Dynamic Programming* — §15.4 “Longest common subsequence” — pp. 390–397 (PDF 411–418)
    - `KT` Ch. 6 *Dynamic Programming* — §6.6–6.7 “Sequence Alignment” → “Sequence Alignment in Linear Space via Divide and Conquer” — pp. 278–290 (PDF 304–316)
    - `DSAME` Ch. 19 *Dynamic Programming* — §19.8 “Longest Common Subsequence” — pp. 740–743 (PDF 740–743)
  - Practice pool: `CLRS` Ch. 15 Problems (pp. 404–412, PDF 425); `KT` Ch. 6 Solved Exercises (pp. 307–312, PDF 333); `KT` Ch. 6 Exercises (pp. 312–335, PDF 338); `DSAME` Ch. 19 Dynamic Programming: Problems & Solutions (pp. 743–793, PDF 743)
- [ ] **11.5 0/1 knapsack & subset sum**
  - Files: `docs/11-dp/knapsack.md` · `src/c/dp/knapsack.c` · `src/cpp/dp/knapsack.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `KT` Ch. 6 *Dynamic Programming* — §6.4 “Subset Sums and Knapsacks: Adding a Variable” — pp. 266–272 (PDF 292–298)
    - `KT` Ch. 11 *Approximation Algorithms* — §11.8 “Arbitrarily Good Approximations: The Knapsack Problem” — pp. 644–649 (PDF 670–675)
    - `CLRS` Ch. 35 *Approximation Algorithms* — §35.5 “The subset-sum problem” — pp. 1128–1134 (PDF 1149–1155)
  - Practice pool: `KT` Ch. 6 Solved Exercises (pp. 307–312, PDF 333); `KT` Ch. 6 Exercises (pp. 312–335, PDF 338); `KT` Ch. 11 Solved Exercises (pp. 649–651, PDF 675); `KT` Ch. 11 Exercises (pp. 651–659, PDF 677); `CLRS` Ch. 35 Problems (pp. 1134–1138, PDF 1155)
- [ ] **11.6 Optimal binary search trees**
  - Files: `docs/11-dp/optimal-bst.md` · `src/c/dp/optimal_bst.c` · `src/cpp/dp/optimal_bst.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 15 *Dynamic Programming* — §15.5 “Optimal binary search trees” — pp. 397–404 (PDF 418–425)
    - `WEISS` Ch. 10 *Algorithm Design Techniques* — §10.3.3 “Optimal Binary Search Tree” — pp. 487–491 (PDF 506–510)
    - `HSF` Ch. 10 *Search Structures* — §10.1 “Optimal Binary Search Trees” — pp. 470–480 (PDF 486–496)
  - Practice pool: `CLRS` Ch. 15 Problems (pp. 404–412, PDF 425); `WEISS` Ch. 10 Exercises (pp. 518–527, PDF 537)
- [ ] **11.8 DP on graphs & trees (shortest paths as DP, independent set on trees)**
  - Files: `docs/11-dp/dp-on-graphs-trees.md` · `src/c/dp/tree_dp.c` · `src/cpp/dp/tree_dp.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `KT` Ch. 6 *Dynamic Programming* — §6.8–6.9 “Shortest Paths in a Graph” → “Shortest Paths and Distance Vector Protocols” — pp. 290–301 (PDF 316–327)
    - `KT` Ch. 10 *Extending the Limits of Tractability* — §10.2 “Solving NP-Hard Problems on Trees” — pp. 558–563 (PDF 584–589)
    - `CLRS` Ch. 25 *All-Pairs Shortest Paths* — §25.1 “Shortest paths and matrix multiplication” — pp. 686–693 (PDF 707–714)
  - Practice pool: `KT` Ch. 6 Solved Exercises (pp. 307–312, PDF 333); `KT` Ch. 6 Exercises (pp. 312–335, PDF 338); `KT` Ch. 10 Solved Exercises (pp. 591–594, PDF 617); `KT` Ch. 10 Exercises (pp. 594–598, PDF 620); `CLRS` Ch. 25 Problems (pp. 705–706, PDF 726)
- [ ] **11.9 DP problem catalogue: LIS, coin change, partition & more**
  - Files: `docs/11-dp/dp-catalogue.md` · `src/c/dp/dp_catalogue.c` · `src/cpp/dp/dp_catalogue.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `DSAME` Ch. 19 *Dynamic Programming* — §19.9 “Dynamic Programming: Problems & Solutions” — pp. 743–793 (PDF 743–793)
    - `CLRS` Ch. 15 *Dynamic Programming* — Ch. 15 Problems “Problems” — pp. 404–412 (PDF 425–433)
    - `KT` Ch. 6 *Dynamic Programming* — Ch. 6 Exercises “Exercises” — pp. 312–335 (PDF 338–361)
  - Practice pool: `DSAME` Ch. 19 Dynamic Programming: Problems & Solutions (pp. 743–793, PDF 743)

### Module 12 — String Algorithms

*Prerequisites:* 04, 05

- [ ] **12.1 String ADT & naive pattern matching**
  - Files: `docs/12-strings/naive-matching.md` · `src/c/strings/naive_match.c` · `src/cpp/strings/naive_match.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 32 *String Matching* — §32.1 “The naive string-matching algorithm” — pp. 988–990 (PDF 1009–1011)
    - `HSF` Ch. 2 *Arrays And Structures* — §2.6.1 “Introduction” — pp. 80–84 (PDF 96–100)
    - `DSAME` Ch. 15 *String Algorithms* — §15.1–15.3 “Introduction” → “Brute Force Method” — pp. 639–641 (PDF 639–641)
  - Practice pool: `CLRS` Ch. 32 Problems (pp. 1012–1013, PDF 1033); `HSF` Ch. 2 Additional Exercises (pp. 92–100, PDF 108); `DSAME` Ch. 15 String Algorithms: Problems & Solutions (pp. 667–683, PDF 667)
- [ ] **12.2 Rabin–Karp**
  - Files: `docs/12-strings/rabin-karp.md` · `src/c/strings/rabin_karp.c` · `src/cpp/strings/rabin_karp.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 32 *String Matching* — §32.2 “The Rabin-Karp algorithm” — pp. 990–995 (PDF 1011–1016)
    - `DSAME` Ch. 15 *String Algorithms* — §15.4 “Rabin-Karp String Matching Algorithm” — pp. 641–642 (PDF 641–642)
  - Practice pool: `CLRS` Ch. 32 Problems (pp. 1012–1013, PDF 1033); `DSAME` Ch. 15 String Algorithms: Problems & Solutions (pp. 667–683, PDF 667)
- [ ] **12.3 Finite-automaton matching & Knuth–Morris–Pratt**
  - Files: `docs/12-strings/kmp.md` · `src/c/strings/kmp.c` · `src/cpp/strings/kmp.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 32 *String Matching* — §32.3–32.4 “String matching with ﬁnite automata” → “The Knuth-Morris-Pratt algorithm” — pp. 995–1012 (PDF 1016–1033)
    - `HSF` Ch. 2 *Arrays And Structures* — §2.6.2 “Pattern Matching” — pp. 84–92 (PDF 100–108)
    - `DSAME` Ch. 15 *String Algorithms* — §15.5–15.6 “String Matching with Finite Automata” → “KMP Algorithm” — pp. 642–650 (PDF 642–650)
  - Practice pool: `CLRS` Ch. 32 Problems (pp. 1012–1013, PDF 1033); `HSF` Ch. 2 Additional Exercises (pp. 92–100, PDF 108); `DSAME` Ch. 15 String Algorithms: Problems & Solutions (pp. 667–683, PDF 667)
- [ ] **12.5 Tries, ternary search trees & Patricia**
  - Files: `docs/12-strings/tries.md` · `src/c/strings/trie.c` · `src/cpp/strings/trie.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `DSAME` Ch. 15 *String Algorithms* — §15.8–15.13 “Data Structures for Storing Strings” → “Comparing BSTs, Tries and TSTs” — pp. 650–663 (PDF 650–663)
    - `HSF` Ch. 10 *Search Structures* — §10.8–10.9 “Digital Search Trees” → “Tries” — pp. 548–563 (PDF 564–579)
  - Practice pool: `DSAME` Ch. 15 String Algorithms: Problems & Solutions (pp. 667–683, PDF 667)

### Module 13 — Advanced & Specialized Structures

*Prerequisites:* 05, 11

- [ ] **13.4 Number-theoretic algorithms: GCD, modular exponentiation, Miller–Rabin, RSA**
  - Files: `docs/13-advanced/number-theory.md` · `src/c/advanced/number_theory.c` · `src/cpp/advanced/number_theory.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 31 *Number-Theoretic Algorithms* — §31.1–31.8 “Elementary number-theoretic notions” → “Primality testing” — pp. 927–975 (PDF 948–996)
    - `WEISS` Ch. 1 *Programming: A General Overview* — §1.2.4 “Modular Arithmetic” — pp. 5–6 (PDF 24–25)
    - `WEISS` Ch. 10 *Algorithm Design Techniques* — §10.4.3 “Primality Testing” — pp. 503–506 (PDF 522–525)
  - Practice pool: `CLRS` Ch. 31 Problems (pp. 981–982, PDF 1002); `WEISS` Ch. 1 Exercises (pp. 46–48, PDF 65); `WEISS` Ch. 10 Exercises (pp. 518–527, PDF 537)

### Module 14 — Intractability & Coping With It

*Prerequisites:* 08, 09, 11

- [ ] **14.1 P, NP, reductions & NP-completeness**
  - Files: `docs/14-intractability/np-completeness.md` · `src/c/intractability/sat_verifier.c` · `src/cpp/intractability/sat_verifier.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 34 *NP-Completeness* — §34.1–34.5 “Polynomial time” → “NP-complete problems” — pp. 1053–1101 (PDF 1074–1122)
    - `KT` Ch. 8 *NP and Computational Intractability* — §8.1–8.10 “Polynomial-Time Reductions” → “A Partial Taxonomy of Hard Problems” — pp. 452–500 (PDF 478–526)
    - `WEISS` Ch. 9 *Graph Algorithms* — §9.7 “Introduction to NP-Completeness” — pp. 432–437 (PDF 451–456)
    - `DSAME` Ch. 20 *Complexity Classes* — §20.1–20.8 “Introduction” → “Complexity Classes: Problems & Solutions” — pp. 794–806 (PDF 794–806)
  - Practice pool: `CLRS` Ch. 34 Problems (pp. 1101–1104, PDF 1122); `KT` Ch. 8 Solved Exercises (pp. 500–505, PDF 526); `KT` Ch. 8 Exercises (pp. 505–529, PDF 531); `WEISS` Ch. 9 Exercises (pp. 437–445, PDF 456); `DSAME` Ch. 20 Complexity Classes: Problems & Solutions (pp. 803–806, PDF 803)
- [ ] **14.2 Approximation algorithms: vertex cover, TSP, set cover, load balancing, bin packing**
  - Files: `docs/14-intractability/approximation.md` · `src/c/intractability/approximation.c` · `src/cpp/intractability/approximation.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 35 *Approximation Algorithms* — §35.1–35.3 “The vertex-cover problem” → “The set-covering problem” — pp. 1108–1123 (PDF 1129–1144)
    - `KT` Ch. 11 *Approximation Algorithms* — §11.1–11.4 “Greedy Algorithms and Bounds on the Optimum: A Load Balancing Problem” → “The Pricing Method: Vertex Cover” — pp. 600–624 (PDF 626–650)
    - `WEISS` Ch. 10 *Algorithm Design Techniques* — §10.1.3 “Approximate Bin Packing” — pp. 459–467 (PDF 478–486)
  - Practice pool: `CLRS` Ch. 35 Problems (pp. 1134–1138, PDF 1155); `KT` Ch. 11 Solved Exercises (pp. 649–651, PDF 675); `KT` Ch. 11 Exercises (pp. 651–659, PDF 677); `WEISS` Ch. 10 Exercises (pp. 518–527, PDF 537)

## Optional track (24 topics)

*Scheduled after every Core topic is done. Each topic still lives in its own module folder.*

### Module 02 — Linear Data Structures

- [ ] **02.5 Memory-efficient lists: XOR lists & unrolled linked lists** ★
  - Files: `docs/02-linear/xor-unrolled-lists.md` · `src/c/linear/unrolled_list.c` · `src/cpp/linear/unrolled_list.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `DSAME` Ch. 3 *Linked Lists* — §3.9–3.10 “A Memory-efficient Doubly Linked List” → “Unrolled Linked Lists” — pp. 106–117 (PDF 106–117)
  - Practice pool: `DSAME` Ch. 3 Linked Lists: Problems & Solutions (pp. 122–161, PDF 122)

### Module 04 — Hashing

- [ ] **04.3 Universal, perfect & cuckoo hashing** ★
  - Files: `docs/04-hashing/advanced-hashing.md` · `src/c/hashing/cuckoo_hash.c` · `src/cpp/hashing/cuckoo_hash.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 5 *Hashing* — §5.7–5.8 “Hash Tables with Worst-Case O(1) Access” → “Universal Hashing” — pp. 212–233 (PDF 231–252)
    - `CLRS` Ch. 11 *Hash Tables* — §11.5 “Perfect hashing” — pp. 277–282 (PDF 298–303)
    - `KT` Ch. 13 *Randomized Algorithms* — §13.6 “Hashing: A Randomized Implementation of Dictionaries” — pp. 734–741 (PDF 760–767)
  - Practice pool: `WEISS` Ch. 5 Exercises (pp. 237–241, PDF 256); `CLRS` Ch. 11 Problems (pp. 282–285, PDF 303); `KT` Ch. 13 Solved Exercises (pp. 776–782, PDF 802); `KT` Ch. 13 Exercises (pp. 782–793, PDF 808)
- [ ] **04.4 Extendible / dynamic hashing** ★
  - Files: `docs/04-hashing/extendible-hashing.md` · `src/c/hashing/extendible_hash.c` · `src/cpp/hashing/extendible_hash.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 5 *Hashing* — §5.9 “Extendible Hashing” — pp. 233–236 (PDF 252–255)
    - `HSF` Ch. 8 *Hashing* — §8.3 “Dynamic Hashing” — pp. 413–428 (PDF 429–444)
  - Practice pool: `WEISS` Ch. 5 Exercises (pp. 237–241, PDF 256)
- [ ] **04.5 Bloom filters** ★
  - Files: `docs/04-hashing/bloom-filters.md` · `src/c/hashing/bloom_filter.c` · `src/cpp/hashing/bloom_filter.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `DSAME` Ch. 14 *Hashing* — §14.17 “Bloom Filters” — pp. 620–623 (PDF 620–623)
  - Practice pool: `DSAME` Ch. 14 Hashing: Problems & Solutions (pp. 623–638, PDF 623)

### Module 05 — Trees & Search Trees

- [ ] **05.4 Threaded binary trees & Morris traversal** ★
  - Files: `docs/05-trees/threaded-trees.md` · `src/c/trees/threaded_tree.c` · `src/cpp/trees/threaded_tree.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `HSF` Ch. 5 *Trees* — §5.5 “Threaded Binary Trees” — pp. 211–217 (PDF 227–233)
    - `DSAME` Ch. 6 *Trees* — §6.8 “Threaded Binary Tree Traversals (Stack or Queue-less Traversals)” — pp. 283–294 (PDF 283–294)
  - Practice pool: `HSF` Ch. 5 Additional Exercises (pp. 254–256, PDF 270)
- [ ] **05.11 Treaps & randomly built BSTs** ★
  - Files: `docs/05-trees/treaps.md` · `src/c/trees/treap.c` · `src/cpp/trees/treap.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 12 *Advanced Data Structures and Implementation* — §12.3 “Treaps” — pp. 576–579 (PDF 595–598)
    - `CLRS` Ch. 12 *Binary Search Trees* — §12.4 “Randomly built binary search trees” — pp. 299–303 (PDF 320–324)
  - Practice pool: `WEISS` Ch. 12 Exercises (pp. 608–612, PDF 627); `CLRS` Ch. 12 Problems (pp. 303–307, PDF 324)

### Module 06 — Priority Queues & Heaps

- [ ] **06.4 Double-ended priority queues: min-max heaps & deaps** ★
  - Files: `docs/06-heaps/double-ended-pq.md` · `src/c/heaps/min_max_heap.c` · `src/cpp/heaps/min_max_heap.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `HSF` Ch. 9 *Heap Structures* — §9.1–9.2 “Min-Max Heaps” → “Deaps” — pp. 430–446 (PDF 446–462)
- [ ] **06.6 Fibonacci heaps** ★
  - Files: `docs/06-heaps/fibonacci-heaps.md` · `src/c/heaps/fibonacci_heap.c` · `src/cpp/heaps/fibonacci_heap.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 19 *Fibonacci Heaps* — §19.1–19.4 “Structure of Fibonacci heaps” → “Bounding the maximum degree” — pp. 507–526 (PDF 528–547)
    - `WEISS` Ch. 11 *Amortized Analysis* — §11.4 “Fibonacci Heaps” — pp. 541–551 (PDF 560–570)
    - `HSF` Ch. 9 *Heap Structures* — §9.5 “Fibonacci Heaps” — pp. 461–469 (PDF 477–485)
  - Practice pool: `CLRS` Ch. 19 Problems (pp. 526–530, PDF 547); `WEISS` Ch. 11 Exercises (pp. 556–557, PDF 575)
- [ ] **06.7 Pairing heaps** ★
  - Files: `docs/06-heaps/pairing-heaps.md` · `src/c/heaps/pairing_heap.c` · `src/cpp/heaps/pairing_heap.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 12 *Advanced Data Structures and Implementation* — §12.6 “Pairing Heaps” — pp. 602–606 (PDF 621–625)
  - Practice pool: `WEISS` Ch. 12 Exercises (pp. 608–612, PDF 627)
- [ ] **06.8 Selection trees & external sorting (k-way merge, replacement selection)** ★
  - Files: `docs/06-heaps/external-sorting.md` · `src/c/heaps/external_sort.c` · `src/cpp/heaps/external_sort.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 7 *Sorting* — §7.12 “External Sorting” — pp. 336–341 (PDF 355–360)
    - `HSF` Ch. 5 *Trees* — §5.8 “Selection Trees” — pp. 232–236 (PDF 248–252)
    - `HSF` Ch. 7 *Sorting* — §7.11 “External Sorting” — pp. 372–393 (PDF 388–409)
    - `DSAME` Ch. 10 *Sorting* — §10.19 “External Sorting” — pp. 525–527 (PDF 525–527)
  - Practice pool: `WEISS` Ch. 7 Exercises (pp. 341–347, PDF 360); `HSF` Ch. 5 Additional Exercises (pp. 254–256, PDF 270); `HSF` Ch. 7 Additional Exercises (pp. 393–394, PDF 409); `DSAME` Ch. 10 Sorting: Problems & Solutions (pp. 527–545, PDF 527)

### Module 08 — Graph Fundamentals

- [ ] **08.8 Euler paths & circuits (Hierholzer)** ★
  - Files: `docs/08-graphs/euler-circuits.md` · `src/c/graphs/euler_circuit.c` · `src/cpp/graphs/euler_circuit.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 9 *Graph Algorithms* — §9.6.3 “Euler Circuits” — pp. 425–429 (PDF 444–448)
  - Practice pool: `WEISS` Ch. 9 Exercises (pp. 437–445, PDF 456)

### Module 09 — Weighted Graphs & Network Flow

- [ ] **09.5 MST application: k-clustering** ★
  - Files: `docs/09-weighted-graphs/clustering.md` · `src/c/weighted-graphs/k_clustering.c` · `src/cpp/weighted-graphs/k_clustering.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `KT` Ch. 4 *Greedy Algorithms* — §4.7 “Clustering” — pp. 157–161 (PDF 183–187)
  - Practice pool: `KT` Ch. 4 Solved Exercises (pp. 183–188, PDF 209); `KT` Ch. 4 Exercises (pp. 188–205, PDF 214)
- [ ] **09.9 Push–relabel maximum flow** ★
  - Files: `docs/09-weighted-graphs/push-relabel.md` · `src/c/weighted-graphs/push_relabel.c` · `src/cpp/weighted-graphs/push_relabel.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 26 *Maximum Flow* — §26.4–26.5 “Push-relabel algorithms” → “The relabel-to-front algorithm” — pp. 736–760 (PDF 757–781)
    - `KT` Ch. 7 *Network Flow* — §7.4 “The Preflow-Push Maximum-Flow Algorithm” — pp. 357–367 (PDF 383–393)
  - Practice pool: `CLRS` Ch. 26 Problems (pp. 760–765, PDF 781); `KT` Ch. 7 Solved Exercises (pp. 411–415, PDF 437); `KT` Ch. 7 Exercises (pp. 415–448, PDF 441)

### Module 10 — Algorithm Design Paradigms

- [ ] **10.3 Matroids & unit-task scheduling** ★
  - Files: `docs/10-paradigms/matroids.md` · `src/c/paradigms/task_scheduling.c` · `src/cpp/paradigms/task_scheduling.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 16 *Greedy Algorithms* — §16.4–16.5 “Matroids and greedy methods” → “A task-scheduling problem as a matroid” — pp. 437–446 (PDF 458–467)
  - Practice pool: `CLRS` Ch. 16 Problems (pp. 446–450, PDF 467)
- [ ] **10.6 Polynomial multiplication & the FFT** ★
  - Files: `docs/10-paradigms/fft.md` · `src/c/paradigms/fft.c` · `src/cpp/paradigms/fft.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 30 *Polynomials and the FFT* — §30.1–30.3 “Representing polynomials” → “Efﬁcient FFT implementations” — pp. 900–920 (PDF 921–941)
    - `KT` Ch. 5 *Divide and Conquer* — §5.6 “Convolutions and the Fast Fourier Transform” — pp. 234–242 (PDF 260–268)
  - Practice pool: `CLRS` Ch. 30 Problems (pp. 920–924, PDF 941); `KT` Ch. 5 Solved Exercises (pp. 242–246, PDF 268); `KT` Ch. 5 Exercises (pp. 246–249, PDF 272)
- [ ] **10.8 Game trees: minimax & alpha–beta pruning** ★
  - Files: `docs/10-paradigms/game-trees.md` · `src/c/paradigms/minimax.c` · `src/cpp/paradigms/minimax.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 10 *Algorithm Design Techniques* — §10.5.2 “Games” — pp. 511–518 (PDF 530–537)
  - Practice pool: `WEISS` Ch. 10 Exercises (pp. 518–527, PDF 537)
- [ ] **10.9 Randomized algorithms: contention resolution, global min-cut, MAX-3SAT** ★
  - Files: `docs/10-paradigms/randomized-algorithms.md` · `src/c/paradigms/karger_min_cut.c` · `src/cpp/paradigms/karger_min_cut.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `KT` Ch. 13 *Randomized Algorithms* — §13.1–13.2 “A First Application: Contention Resolution” → “Finding the Global Minimum Cut” — pp. 708–719 (PDF 734–745)
    - `KT` Ch. 13 *Randomized Algorithms* — §13.4 “A Randomized Approximation Algorithm for MAX 3-SAT” — pp. 724–727 (PDF 750–753)
  - Practice pool: `KT` Ch. 13 Solved Exercises (pp. 776–782, PDF 802); `KT` Ch. 13 Exercises (pp. 782–793, PDF 808)

### Module 11 — Dynamic Programming

- [ ] **11.7 Interval DP: RNA secondary structure** ★
  - Files: `docs/11-dp/interval-dp.md` · `src/c/dp/rna_folding.c` · `src/cpp/dp/rna_folding.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `KT` Ch. 6 *Dynamic Programming* — §6.5 “RNA Secondary Structure: Dynamic Programming over Intervals” — pp. 272–278 (PDF 298–304)
  - Practice pool: `KT` Ch. 6 Solved Exercises (pp. 307–312, PDF 333); `KT` Ch. 6 Exercises (pp. 312–335, PDF 338)

### Module 12 — String Algorithms

- [ ] **12.4 Boyer–Moore** ★
  - Files: `docs/12-strings/boyer-moore.md` · `src/c/strings/boyer_moore.c` · `src/cpp/strings/boyer_moore.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `DSAME` Ch. 15 *String Algorithms* — §15.7 “Boyer-Moore Algorithm” — p. 650 (PDF 650)
  - Practice pool: `DSAME` Ch. 15 String Algorithms: Problems & Solutions (pp. 667–683, PDF 667)
- [ ] **12.6 Suffix arrays & suffix trees** ★
  - Files: `docs/12-strings/suffix-structures.md` · `src/c/strings/suffix_array.c` · `src/cpp/strings/suffix_array.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 12 *Advanced Data Structures and Implementation* — §12.4 “Suffix Arrays and Suffix Trees” — pp. 579–596 (PDF 598–615)
    - `DSAME` Ch. 15 *String Algorithms* — §15.14 “Suffix Trees” — pp. 663–667 (PDF 663–667)
  - Practice pool: `WEISS` Ch. 12 Exercises (pp. 608–612, PDF 627); `DSAME` Ch. 15 String Algorithms: Problems & Solutions (pp. 667–683, PDF 667)

### Module 13 — Advanced & Specialized Structures

- [ ] **13.1 k-d trees** ★
  - Files: `docs/13-advanced/kd-trees.md` · `src/c/advanced/kd_tree.c` · `src/cpp/advanced/kd_tree.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `WEISS` Ch. 12 *Advanced Data Structures and Implementation* — §12.5 “k-d Trees” — pp. 596–602 (PDF 615–621)
  - Practice pool: `WEISS` Ch. 12 Exercises (pp. 608–612, PDF 627)
- [ ] **13.2 van Emde Boas trees** ★
  - Files: `docs/13-advanced/van-emde-boas.md` · `src/c/advanced/van_emde_boas.c` · `src/cpp/advanced/van_emde_boas.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 20 *van Emde Boas Trees* — §20.1–20.3 “Preliminary approaches” → “The van Emde Boas tree” — pp. 532–557 (PDF 553–578)
  - Practice pool: `CLRS` Ch. 20 Problems (pp. 557–559, PDF 578)
- [ ] **13.3 Computational geometry: segment tests & convex hull** ★
  - Files: `docs/13-advanced/convex-hull.md` · `src/c/advanced/convex_hull.c` · `src/cpp/advanced/convex_hull.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `CLRS` Ch. 33 *Computational Geometry* — §33.1–33.3 “Line-segment properties” → “Finding the convex hull” — pp. 1015–1039 (PDF 1036–1060)
  - Practice pool: `CLRS` Ch. 33 Problems (pp. 1044–1047, PDF 1065)

### Module 14 — Intractability & Coping With It

- [ ] **14.3 Beyond worst case: small vertex covers & NP-hard problems on trees** ★
  - Files: `docs/14-intractability/fpt-special-cases.md` · `src/c/intractability/vertex_cover_fpt.c` · `src/cpp/intractability/vertex_cover_fpt.cpp`
  - Status: [ ] doc · [ ] C · [ ] C++ · [ ] gcc -Werror · [ ] g++ -Werror · [ ] sources.md regenerated
  - Sources:
    - ⭐ `KT` Ch. 10 *Extending the Limits of Tractability* — §10.1–10.2 “Finding Small Vertex Covers” → “Solving NP-Hard Problems on Trees” — pp. 554–563 (PDF 580–589)
  - Practice pool: `KT` Ch. 10 Solved Exercises (pp. 591–594, PDF 617); `KT` Ch. 10 Exercises (pp. 594–598, PDF 620)

## Session log

| Date | Phase | Work done | Next step |
|---|---|---|---|
| 2026-12-12 | 1 | Registered 6 books, verified page offsets, built 15-module syllabus with section/page mapping | Await approval → Phase 2 |
| 2026-12-12 | 2 | Scaffolded repo: MkDocs Material config, book-link and nav hooks, sources generator, test runner, CI + Pages workflows, templates. Verified strict build (with and without local PDFs) and template compilation | Await topic name → Phase 3 |
| 2026-12-12 | 3 | Batch 1: 00.1 Mathematical toolkit and 00.2 Pointers & memory — docs, C and C++ files; tests pass sanitized (-O0) and -O2 with gcc, and warning-free with clang; every citation checked against its PDF page; strict build passes | 00.3 C++ essentials |
