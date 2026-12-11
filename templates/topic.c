/*
 * <Topic title> — pure C17 implementation
 *
 * Handbook page : docs/<NN-module>/<topic>.md
 * Primary source: <BOOK> Ch. <n> §<x.y>, pp. <a>–<b>
 *
 * Build & test  : gcc -std=c17 -Wall -Wextra -Werror -fsanitize=address,undefined \
 *                     src/c/<module>/<name>.c -o /tmp/t && /tmp/t
 *
 * Conventions (every C file in the handbook follows them):
 *   - One standalone file: no shared headers, compiles on its own.
 *   - Explicit ownership: every *_create / malloc has a matching *_destroy / free.
 *     Functions that allocate say so in their comment and report failure (NULL or false).
 *   - size_t for sizes and indices; no signed/unsigned mixing.
 *   - main() is the test harness: it checks normal cases AND edge cases (empty input,
 *     single element, duplicates, extremes) and returns non-zero if any check fails.
 *     CHECK() works even when NDEBUG is defined, unlike assert().
 *
 * This template is compiled in CI so it always stays valid. The example below
 * (a growable int stack) only shows the structure; replace it with the topic's code.
 */
#include <stdbool.h>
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

/* ---------- data structure ------------------------------------------------ */
typedef struct {
    int *data;       /* owned; NULL when capacity == 0 */
    size_t size;
    size_t capacity;
} IntStack;

/* Initialise an empty stack. Never allocates. */
static void stack_init(IntStack *s) {
    s->data = NULL;
    s->size = 0;
    s->capacity = 0;
}

/* Release all memory owned by s and leave it empty and reusable. */
static void stack_destroy(IntStack *s) {
    free(s->data);
    stack_init(s);
}

/* Push x. May allocate; returns false (stack unchanged) if allocation fails. */
static bool stack_push(IntStack *s, int x) {
    if (s->size == s->capacity) {
        size_t new_cap = s->capacity ? s->capacity * 2 : 4;
        int *p = realloc(s->data, new_cap * sizeof *p); /* keep old block on failure */
        if (p == NULL) return false;
        s->data = p;
        s->capacity = new_cap;
    }
    s->data[s->size++] = x;
    return true;
}

/* Pop into *out. Returns false on an empty stack (no undefined behaviour). */
static bool stack_pop(IntStack *s, int *out) {
    if (s->size == 0) return false;
    *out = s->data[--s->size];
    return true;
}

/* ---------- tests --------------------------------------------------------- */
static void test_empty(void) {
    IntStack s;
    stack_init(&s);
    int x = 42;
    CHECK(!stack_pop(&s, &x)); /* edge case: pop from empty */
    CHECK(x == 42);            /* output untouched on failure */
    stack_destroy(&s);
}

static void test_lifo_and_growth(void) {
    IntStack s;
    stack_init(&s);
    for (int i = 0; i < 1000; ++i) CHECK(stack_push(&s, i)); /* forces several reallocs */
    CHECK(s.size == 1000);
    for (int i = 999; i >= 0; --i) {
        int x = -1; /* initialise: -O2 builds warn (maybe-uninitialized) otherwise */
        CHECK(stack_pop(&s, &x));
        CHECK(x == i);
    }
    CHECK(s.size == 0);
    stack_destroy(&s);
}

int main(void) {
    test_empty();
    test_lifo_and_growth();
    if (g_failures) {
        fprintf(stderr, "%d check(s) failed\n", g_failures);
        return EXIT_FAILURE;
    }
    puts("all tests passed");
    return EXIT_SUCCESS;
}
