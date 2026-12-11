# DSA in C & C++ Handbook

A data structures and algorithms handbook built with MkDocs Material and published on GitHub Pages. Each topic is explained once, from scratch, by combining six textbooks, and implemented twice: in pure C17 (structs, pointers, `malloc`/`free`) and in C++20 (STL, RAII, templates). Every claim cites the book, chapter, section and page it came from. Every program is compiled with `-Wall -Wextra -Werror` under AddressSanitizer and UndefinedBehaviorSanitizer before the site deploys.

Progress and the full syllabus live in [`PIPELINE.md`](PIPELINE.md).

## Quick start

```bash
python -m venv .venv && source .venv/bin/activate
pip install -r requirements.txt

# 1. Put the book PDFs in local-books/ (names below), then check them
python scripts/check_books.py

# 2. Regenerate the Sources page and module indexes
python scripts/gen_sources.py

# 3. Preview: citation links open your local PDFs at the exact page
mkdocs serve            # http://127.0.0.1:8000

# 4. Compile and test all C/C++ code the way CI does
scripts/run_tests.sh                      # sanitized debug build
SANITIZE=0 OPT=-O2 scripts/run_tests.sh   # optimised build
```

## Book PDFs (`local-books/`, git-ignored)

The page map in `books.json` was measured on specific PDF files. Rename your copies to the names below. `check_books.py` compares page counts to confirm you have the same files.

| Put this file at | Book | Uploaded as | Pages |
|---|---|---|---|
| `local-books/CLRS.pdf` | Cormen, Leiserson, Rivest, Stein, *Introduction to Algorithms*, 3rd ed. | `…Cormen_Introduction_to_Algorithms.pdf` | 1313 |
| `local-books/KT.pdf` | Kleinberg, Tardos, *Algorithm Design* | `a30fa6c1-9ce98c127c79e548ebea18966f526ae9.pdf` | 864 |
| `local-books/WEISS.pdf` | Weiss, *Data Structures and Algorithm Analysis in C++*, 4th ed. | `…DataStructures.pdf` | 654 |
| `local-books/HSF.pdf` | Horowitz, Sahni, Anderson-Freed, *Fundamentals of Data Structures in C* | `…fundamentals-of-data-structures-in-c-by-ellis-horowitz….pdf` | 602 |
| `local-books/MR.pdf` | Miller, Ranum, *Problem Solving with Algorithms and Data Structures* | `…ProblemSolvingwithAlgorithmsandDataStructures.pdf` | 240 |
| `local-books/DSAME.pdf` | Karumanchi, *Data Structures and Algorithms Made Easy*, 5th ed. | `4f91b8db-dae0-4737-8194-94ad5a70b1f8.pdf` | 827 |

How citation links resolve (`hooks/books.py`):

- **PDF present locally:** the PDF is served with the site and `{{CLRS_URL}}#page=315` becomes a relative link to `local-books/CLRS.pdf#page=315`. Browsers' built-in PDF viewers jump to that page.
- **PDF absent** (for example on GitHub Pages): the link goes to `public_url` from `books.json` if you set one, otherwise to the book's entry on the Sources page. The public site never has broken links, and the PDFs are never published.

## Repository layout

```text
books.json              book registry: IDs, offsets (PDF page = printed + offset), chapter page ranges, local paths
syllabus.json           15 modules / 105 topics → book sections and page ranges (machine-readable)
PIPELINE.md             progress tracker; resume work from here
mkdocs.yml              Material theme, tabbed C/C++ blocks, MathJax, search, snippets
hooks/books.py          resolves {{BOOKID_URL}}#page=N; warns on unknown IDs or out-of-range pages
hooks/nav.py            builds the sidebar from syllabus.json (only pages that exist)
scripts/gen_sources.py  writes docs/sources.md + docs/NN-module/index.md (use --check in CI)
scripts/run_tests.sh    compiles and runs every .c/.cpp in src/ and templates/
scripts/check_books.py  verifies local PDFs
templates/              topic.md, topic.c, topic.cpp skeletons (also compiled in CI)
docs/                   the site (index, guide, generated sources and module pages, topic pages)
src/c/<module>/         pure C17 implementations, one standalone file per topic
src/cpp/<module>/       C++20 implementations, one standalone file per topic
.github/workflows/      test-code.yml (compile/run matrix), deploy-pages.yml (test → build → deploy)
```

Topic pages embed their code straight from `src/` with `--8<-- "src/c/…"`. The listing on the site is always the file CI tested, and a missing file fails the build.

## Publishing on GitHub Pages

1. Create the repository and push. In `mkdocs.yml`, replace `YOUR-GITHUB-USERNAME` in `site_url` and `repo_url`.
2. In **Settings → Pages**, set **Source** to **GitHub Actions**.
3. Every push to `main` runs the tests, regenerates the sources pages, runs `mkdocs build --strict` and deploys. Pull requests run the same checks without deploying.

`requirements.txt` pins MkDocs 1.6.1. MkDocs 2.0 drops the plugin and hook system this site depends on, so don't upgrade past 1.x.

## Adding a topic (Phase 3)

Follow the per-topic checklist in `PIPELINE.md`. In short: copy the three templates, write the page with citations, make `scripts/run_tests.sh <files>` pass, run `python scripts/gen_sources.py && mkdocs build --strict`, then tick the topic in `PIPELINE.md`.
