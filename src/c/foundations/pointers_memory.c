/*
 * 00.2 Pointers, structs, dynamic memory & multidimensional arrays — pure C17
 *
 * Handbook page : docs/00-foundations/pointers-memory.md
 * Primary source: Horowitz, Sahni & Anderson-Freed, Fundamentals of Data Structures in C,
 *                 Ch. 4 §4.1 "Pointers", pp. 135–139
 * Also          : HSF §2.2 (structs/unions) pp. 53–59, §2.5 (multidimensional arrays) pp. 78–80;
 *                 CLRS 3e §10.3 (implementing pointers and objects) pp. 241–246;
 *                 Weiss 4e §1.5.1 (pointers) pp. 21–23, §1.5.7 (C-style arrays and strings) pp. 35–36
 *
 * Build & test  : gcc -std=c17 -Wall -Wextra -Werror -fsanitize=address,undefined \
 *                     src/c/foundations/pointers_memory.c -o /tmp/t && /tmp/t
 *
 * Contents
 *   1. Pointer basics: &, *, NULL, pointer arithmetic, a[i] == *(a + i)
 *   2. Struct layout: padding and alignment; field-wise equality
 *   3. Tagged unions (a union plus an enum that says which member is live)
 *   4. Self-referential structs linked by hand
 *   5. Strings and heap memory: str_dup, bounded copy
 *   6. 2-D arrays three ways: contiguous matrix, jagged rows (with leak-free failure
 *      handling, tested by injecting allocation failures), and the row-major formula
 *   7. Pointers without pointers: CLRS's array-based object pool with a free list
 */
#include <stdalign.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

/* ---------- allocation wrapper with failure injection --------------------
 * Every heap allocation in this file goes through xmalloc/xfree so the tests can
 * (a) count live blocks and (b) make the k-th allocation fail on purpose, which is
 * the only practical way to test the error-handling paths. */
static long g_fail_countdown = -1; /* -1: never fail; k >= 0: fail the allocation k from now */
static long g_live_blocks = 0;

static void *xmalloc(size_t n) {
    if (g_fail_countdown == 0) {
        g_fail_countdown = -1;
        return NULL;
    }
    if (g_fail_countdown > 0) --g_fail_countdown;
    void *p = malloc(n ? n : 1); /* malloc(0) may return NULL legitimately; avoid the ambiguity */
    if (p) ++g_live_blocks;
    return p;
}

static void xfree(void *p) {
    if (p) {
        --g_live_blocks;
        free(p);
    }
}

/* ========== 1. pointer basics ============================================== */

static void swap_int(int *a, int *b) { /* call-by-value of two addresses */
    int t = *a;
    *a = *b;
    *b = t;
}

/* An array parameter is really a pointer: the callee cannot know n unless told. */
static long sum_ints(const int *a, size_t n) {
    long s = 0;
    for (const int *p = a; p != a + n; ++p) s += *p; /* a + n: one past the end, legal to form */
    return s;
}

static void test_pointer_basics(void) {
    int i = 0, *pi = &i;
    *pi = 10; /* store through the pointer */
    CHECK(i == 10);

    int x = 1, y = 2;
    swap_int(&x, &y);
    CHECK(x == 2 && y == 1);

    int a[5] = {0, 1, 2, 3, 4};
    for (size_t k = 0; k < 5; ++k) {
        CHECK(a[k] == *(a + k));   /* subscripting is pointer arithmetic */
        CHECK(&a[k] == a + k);     /* "+ k" moves k elements, not k bytes */
    }
    CHECK((char *)&a[1] - (char *)&a[0] == (ptrdiff_t)sizeof(int));
    CHECK(&a[4] - &a[1] == 3);     /* pointer difference counts elements */
    CHECK(sizeof a == 5 * sizeof(int)); /* in the declaring scope the size is known */
    CHECK(sum_ints(a, 5) == 10);
    CHECK(sum_ints(a, 0) == 0);    /* empty range: p starts at the end */

    int *nothing = NULL;
    CHECK(!nothing);               /* NULL compares false */
}

/* ========== 2. struct layout and equality ================================== */

struct Padded {    /* char, then 8-aligned double: the compiler inserts holes */
    char c;
    double d;
    char e;
};
struct Reordered { /* biggest-alignment member first: fewer holes */
    double d;
    char c;
    char e;
};

typedef struct {
    char name[10];
    int age;
    float salary;
} Person;

/* Field-wise equality. memcmp(&p1, &p2, sizeof p1) is wrong: padding bytes have
 * unspecified values, and name[] bytes after the '\0' may differ. */
static bool person_equal(const Person *p1, const Person *p2) {
    return strcmp(p1->name, p2->name) == 0 && p1->age == p2->age && p1->salary == p2->salary;
}

static void test_struct_layout(void) {
    CHECK(offsetof(struct Padded, c) == 0);                    /* first member at offset 0 */
    CHECK(offsetof(struct Padded, d) % alignof(double) == 0);  /* members are aligned */
    CHECK(sizeof(struct Padded) % alignof(double) == 0);       /* so arrays of it stay aligned */
    CHECK(sizeof(struct Padded) >= sizeof(double) + 2);        /* holes make it bigger... */
    CHECK(sizeof(struct Reordered) <= sizeof(struct Padded));  /* ...reordering removes some */

    Person a = {"james", 10, 35000.0f};
    Person b = a; /* struct assignment copies every member (ANSI C and later) */
    CHECK(person_equal(&a, &b));
    b.age = 11;
    CHECK(!person_equal(&a, &b));
}

/* ========== 3. tagged unions =============================================== */

typedef enum { SHAPE_CIRCLE, SHAPE_RECT, SHAPE_TRIANGLE } ShapeKind;

typedef struct {
    ShapeKind kind; /* the tag says which union member is live */
    union {
        struct { double r; } circle;
        struct { double w, h; } rect;
        struct { double a, b, c; } tri;
    } u;
} Shape;

/* Area, or -1.0 if the shape is invalid. Reading a member other than the one the
 * tag names is a logic error the compiler will not catch, so always switch on it. */
static double shape_area(const Shape *s) {
    const double pi = 3.14159265358979323846;
    switch (s->kind) {
    case SHAPE_CIRCLE:
        return s->u.circle.r < 0 ? -1.0 : pi * s->u.circle.r * s->u.circle.r;
    case SHAPE_RECT:
        return (s->u.rect.w < 0 || s->u.rect.h < 0) ? -1.0 : s->u.rect.w * s->u.rect.h;
    case SHAPE_TRIANGLE: { /* Heron's formula; reject sides that violate the triangle inequality */
        double a = s->u.tri.a, b = s->u.tri.b, c = s->u.tri.c;
        if (a <= 0 || b <= 0 || c <= 0 || a + b <= c || a + c <= b || b + c <= a) return -1.0;
        double p = (a + b + c) / 2;
        double q = p * (p - a) * (p - b) * (p - c);
        double r = q; /* Newton's method for sqrt keeps this file free of <math.h> */
        for (int it = 0; it < 60 && r > 0; ++it) r = 0.5 * (r + q / r);
        return r;
    }
    }
    return -1.0; /* unknown tag */
}

static void test_tagged_union(void) {
    Shape c = {.kind = SHAPE_CIRCLE, .u.circle = {1.0}};
    Shape r = {.kind = SHAPE_RECT, .u.rect = {3.0, 4.0}};
    Shape t = {.kind = SHAPE_TRIANGLE, .u.tri = {3.0, 4.0, 5.0}};
    Shape bad = {.kind = SHAPE_TRIANGLE, .u.tri = {1.0, 2.0, 3.0}}; /* degenerate */
    CHECK(shape_area(&c) > 3.14159 && shape_area(&c) < 3.1416);
    CHECK(shape_area(&r) == 12.0);
    CHECK(shape_area(&t) > 5.999999 && shape_area(&t) < 6.000001);
    CHECK(shape_area(&bad) == -1.0);
    CHECK(sizeof(Shape) < sizeof(ShapeKind) + sizeof(double) * 6); /* members share storage */
}

/* ========== 4. self-referential structs ==================================== */

typedef struct Item {
    char data;
    struct Item *link; /* must say "struct Item": the typedef name is not declared yet */
} Item;

static void test_self_referential(void) {
    Item item1 = {'a', NULL}, item2 = {'b', NULL}, item3 = {'c', NULL};
    item1.link = &item2; /* link the three nodes into a -> b -> c */
    item2.link = &item3;
    char buf[8];
    size_t n = 0;
    for (const Item *p = &item1; p != NULL; p = p->link) buf[n++] = p->data;
    buf[n] = '\0';
    CHECK(strcmp(buf, "abc") == 0);
}

/* ========== 5. strings and heap memory ===================================== */

/* Heap copy of s. Allocates strlen(s) + 1 bytes; caller frees. NULL on failure. */
static char *str_dup(const char *s) {
    size_t n = strlen(s) + 1; /* + 1 for the terminating '\0' */
    char *p = xmalloc(n);
    if (p) memcpy(p, s, n);
    return p;
}

/* Copy src into dst[cap], always terminating. Returns false if src was truncated.
 * strcpy assumes dst is big enough; when it is not, it writes past the end. */
static bool str_copy_bounded(char *dst, size_t cap, const char *src) {
    if (cap == 0) return src[0] == '\0';
    size_t n = strlen(src);
    size_t k = n < cap - 1 ? n : cap - 1;
    memcpy(dst, src, k);
    dst[k] = '\0';
    return k == n;
}

static void test_strings_and_heap(void) {
    long before = g_live_blocks;
    char *s = str_dup("pointer");
    CHECK(s && strcmp(s, "pointer") == 0);
    char *e = str_dup(""); /* empty string still needs 1 byte */
    CHECK(e && e[0] == '\0');
    xfree(s);
    xfree(e);
    CHECK(g_live_blocks == before); /* nothing leaked */

    g_fail_countdown = 0;           /* next allocation fails */
    CHECK(str_dup("x") == NULL);
    CHECK(g_live_blocks == before);

    char small[4];
    CHECK(!str_copy_bounded(small, sizeof small, "abcdef")); /* truncated... */
    CHECK(strcmp(small, "abc") == 0);                       /* ...but terminated */
    CHECK(str_copy_bounded(small, sizeof small, "abc"));    /* exactly fits */
    CHECK(str_copy_bounded(small, 0, ""));                  /* zero capacity, nothing to copy */

    int *pi = xmalloc(sizeof *pi); /* "sizeof *pi" stays right if the type changes */
    CHECK(pi != NULL);
    *pi = 1024;
    CHECK(*pi == 1024);
    xfree(pi);
    pi = NULL; /* defensive: a later accidental use is a clean NULL dereference */
    CHECK(g_live_blocks == before);
}

/* ========== 6. two-dimensional arrays ====================================== */

/* (a) contiguous row-major matrix: one allocation, element (i, j) at data[i*cols + j] */
typedef struct {
    size_t rows, cols;
    double *data; /* owned; rows*cols elements */
} Matrix;

/* Allocates. Returns false (m untouched) if rows*cols*sizeof(double) would overflow
 * size_t or the allocation fails. A 0 x n matrix is valid and owns no storage. */
static bool matrix_create(Matrix *m, size_t rows, size_t cols) {
    if (cols != 0 && rows > SIZE_MAX / cols) return false;
    size_t count = rows * cols;
    if (count > SIZE_MAX / sizeof(double)) return false;
    double *p = NULL;
    if (count > 0) {
        p = xmalloc(count * sizeof *p);
        if (!p) return false;
        for (size_t k = 0; k < count; ++k) p[k] = 0.0;
    }
    m->rows = rows;
    m->cols = cols;
    m->data = p;
    return true;
}

static void matrix_destroy(Matrix *m) {
    xfree(m->data);
    m->data = NULL;
    m->rows = m->cols = 0;
}

/* Address of element (i, j), or NULL if out of range (no silent out-of-bounds access). */
static double *matrix_at(const Matrix *m, size_t i, size_t j) {
    if (i >= m->rows || j >= m->cols) return NULL;
    return &m->data[i * m->cols + j];
}

/* (b) jagged rows: an array of row pointers, each row allocated separately.
 * Flexible (rows can differ in length) but rows+1 allocations, and every failure
 * path must free what was already allocated. Returns NULL on failure, leak-free. */
static int **jagged_create(size_t rows, size_t cols) {
    if (rows > SIZE_MAX / sizeof(int *) || (cols != 0 && cols > SIZE_MAX / sizeof(int))) return NULL;
    int **m = xmalloc(rows * sizeof *m);
    if (!m) return NULL;
    for (size_t i = 0; i < rows; ++i) {
        m[i] = xmalloc(cols * sizeof **m);
        if (!m[i]) {            /* roll back rows 0 .. i-1 */
            while (i-- > 0) xfree(m[i]);
            xfree(m);
            return NULL;
        }
        for (size_t j = 0; j < cols; ++j) m[i][j] = (int)(i * cols + j);
    }
    return m;
}

static void jagged_destroy(int **m, size_t rows) {
    if (!m) return;
    for (size_t i = 0; i < rows; ++i) xfree(m[i]);
    xfree(m);
}

/* (c) the row-major addressing formula for A[u0][u1]...[u(n-1)]:
 *     offset(i0..i(n-1)) = (((i0 * u1 + i1) * u2 + i2) ... ) * u(n-1) + i(n-1)
 * evaluated Horner-style: one multiplication and one addition per dimension.
 * Returns SIZE_MAX if any index is out of range. */
static size_t rowmajor_offset(const size_t *dims, const size_t *idx, size_t n) {
    size_t off = 0;
    for (size_t j = 0; j < n; ++j) {
        if (idx[j] >= dims[j]) return SIZE_MAX;
        off = off * dims[j] + idx[j];
    }
    return off;
}

static void test_two_d_arrays(void) {
    long before = g_live_blocks;

    Matrix m;
    CHECK(matrix_create(&m, 3, 4));
    *matrix_at(&m, 2, 3) = 7.5;
    CHECK(m.data[2 * 4 + 3] == 7.5);       /* row-major layout */
    CHECK(matrix_at(&m, 3, 0) == NULL);    /* row out of range */
    CHECK(matrix_at(&m, 0, 4) == NULL);    /* column out of range */
    matrix_destroy(&m);

    Matrix empty;
    CHECK(matrix_create(&empty, 0, 5) && empty.data == NULL && matrix_at(&empty, 0, 0) == NULL);
    matrix_destroy(&empty);
    Matrix huge;
    CHECK(!matrix_create(&huge, SIZE_MAX / 2, 3));    /* rows*cols overflows size_t */
    CHECK(!matrix_create(&huge, SIZE_MAX / 16, 4));   /* bytes overflow size_t */
    CHECK(g_live_blocks == before);

    int **j = jagged_create(3, 4);
    CHECK(j && j[2][3] == 11);
    jagged_destroy(j, 3);
    CHECK(g_live_blocks == before);

    /* Fail allocation #k for every k: each partial construction must clean up fully. */
    for (long k = 0; k <= 3; ++k) {
        g_fail_countdown = k;
        CHECK(jagged_create(3, 4) == NULL);
        CHECK(g_live_blocks == before); /* LeakSanitizer would also report a leak */
    }
    g_fail_countdown = -1;

    /* The formula agrees with the compiler's own layout of a native 3-D array. */
    int native[3][4][5];
    const size_t dims[3] = {3, 4, 5};
    for (size_t a = 0; a < 3; ++a)
        for (size_t b = 0; b < 4; ++b)
            for (size_t c = 0; c < 5; ++c) {
                size_t idx[3] = {a, b, c};
                size_t bytes = (size_t)((char *)&native[a][b][c] - (char *)native);
                CHECK(rowmajor_offset(dims, idx, 3) == bytes / sizeof(int));
            }
    size_t bad[3] = {0, 4, 0};
    CHECK(rowmajor_offset(dims, bad, 3) == SIZE_MAX);
    CHECK(rowmajor_offset(dims, bad, 0) == 0); /* 0-dimensional: a single element */
}

/* ========== 7. pointers without pointers (CLRS §10.3) ======================
 * A doubly linked list whose "pointers" are array indices, stored in three parallel
 * arrays key/next/prev (the multiple-array representation). Unused slots form a
 * singly linked free list through next[], used as a stack: allocate pops, free pushes.
 * Both are O(1). */
enum { NIL = -1 };

typedef struct {
    int *key, *next, *prev; /* owned, capacity elements each */
    int capacity;
    int free_head;          /* top of the free-list stack */
    int head;               /* first element of the list L */
    int size;
} Pool;

static bool pool_create(Pool *p, int capacity) {
    if (capacity < 0) return false;
    size_t n = (size_t)capacity;
    p->key = xmalloc(n * sizeof *p->key);
    p->next = xmalloc(n * sizeof *p->next);
    p->prev = xmalloc(n * sizeof *p->prev);
    if (!p->key || !p->next || !p->prev) {
        xfree(p->key);
        xfree(p->next);
        xfree(p->prev);
        return false;
    }
    for (int i = 0; i < capacity; ++i) p->next[i] = (i + 1 < capacity) ? i + 1 : NIL;
    p->free_head = capacity > 0 ? 0 : NIL;
    p->capacity = capacity;
    p->head = NIL;
    p->size = 0;
    return true;
}

static void pool_destroy(Pool *p) {
    xfree(p->key);
    xfree(p->next);
    xfree(p->prev);
    p->key = p->next = p->prev = NULL;
    p->capacity = p->size = 0;
    p->head = p->free_head = NIL;
}

static int allocate_object(Pool *p) { /* ALLOCATE-OBJECT: pop the free list */
    if (p->free_head == NIL) return NIL; /* "out of space" */
    int x = p->free_head;
    p->free_head = p->next[x];
    return x;
}

static void free_object(Pool *p, int x) { /* FREE-OBJECT: push onto the free list */
    p->next[x] = p->free_head;
    p->free_head = x;
}

static bool list_insert(Pool *p, int key) { /* insert at the head of L */
    int x = allocate_object(p);
    if (x == NIL) return false;
    p->key[x] = key;
    p->next[x] = p->head;
    p->prev[x] = NIL;
    if (p->head != NIL) p->prev[p->head] = x;
    p->head = x;
    ++p->size;
    return true;
}

static int list_search(const Pool *p, int key) {
    int x = p->head;
    while (x != NIL && p->key[x] != key) x = p->next[x];
    return x;
}

static void list_delete(Pool *p, int x) {
    if (p->prev[x] != NIL) p->next[p->prev[x]] = p->next[x];
    else p->head = p->next[x];
    if (p->next[x] != NIL) p->prev[p->next[x]] = p->prev[x];
    free_object(p, x);
    --p->size;
}

/* Writes the keys of L into out[] (at most cap of them) and returns how many. */
static int list_keys(const Pool *p, int *out, int cap) {
    int n = 0;
    for (int x = p->head; x != NIL && n < cap; x = p->next[x]) out[n++] = p->key[x];
    return n;
}

static void test_object_pool(void) {
    long before = g_live_blocks;
    Pool p;
    CHECK(pool_create(&p, 4));
    /* Build CLRS's example list 9, 16, 4, 1 by inserting at the head in reverse. */
    CHECK(list_insert(&p, 1) && list_insert(&p, 4) && list_insert(&p, 16) && list_insert(&p, 9));
    CHECK(!list_insert(&p, 25)); /* all 4 slots used: out of space */
    int keys[8];
    CHECK(list_keys(&p, keys, 8) == 4 && keys[0] == 9 && keys[1] == 16 && keys[2] == 4 && keys[3] == 1);

    int x = list_search(&p, 16);
    CHECK(x != NIL && p.key[x] == 16);
    CHECK(list_search(&p, 99) == NIL);
    list_delete(&p, x);
    CHECK(p.size == 3 && list_search(&p, 16) == NIL);
    CHECK(list_insert(&p, 25));
    CHECK(list_search(&p, 25) == x); /* the free list is a stack: last freed, first reused */

    list_delete(&p, p.head);         /* delete at the head */
    int tail = p.head;
    while (p.next[tail] != NIL) tail = p.next[tail];
    list_delete(&p, tail);           /* delete at the tail */
    CHECK(list_keys(&p, keys, 8) == 2 && keys[0] == 9 && keys[1] == 4);
    pool_destroy(&p);

    Pool z; /* zero capacity: valid, but every insert fails */
    CHECK(pool_create(&z, 0) && !list_insert(&z, 1) && list_search(&z, 1) == NIL);
    pool_destroy(&z);

    for (long k = 0; k <= 2; ++k) { /* any of the three allocations failing must not leak */
        g_fail_countdown = k;
        Pool f;
        CHECK(!pool_create(&f, 10));
    }
    g_fail_countdown = -1;
    CHECK(g_live_blocks == before);
}

int main(void) {
    test_pointer_basics();
    test_struct_layout();
    test_tagged_union();
    test_self_referential();
    test_strings_and_heap();
    test_two_d_arrays();
    test_object_pool();
    if (g_failures) {
        fprintf(stderr, "%d check(s) failed\n", g_failures);
        return EXIT_FAILURE;
    }
    puts("all tests passed");
    return EXIT_SUCCESS;
}
