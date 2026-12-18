#ifndef DSA_COMMON_H
#define DSA_COMMON_H

/* Shared helpers used by every other C file:
 * hashing, a tiny random number generator, a growable int array (IntVec),
 * a growable string list (StrVec) and a generic binary min-heap. */

#include <stdbool.h>
#include <stdint.h>
#include <limits.h>
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;
typedef unsigned long long u64;

#define INF (LLONG_MAX / 4)
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* ---------- hashing ---------- */
u64 mix64(u64 x);                               /* SplitMix64 finaliser */
u64 hash_int(ll x, int seed, u64 mult);         /* many hash functions from one: vary `seed` */
u64 hash_str(const char *s);
int bucket_of(u64 h, int m);                    /* h % m as an int */

/* ---------- deterministic random numbers ---------- */
typedef struct { u64 state; } Rng;
void rng_seed(Rng *r, u64 seed);
u64 rng_next(Rng *r);
int rng_range(Rng *r, int lo, int hi);          /* inclusive both ends */
double rng_double(Rng *r);                      /* [0, 1) */

/* ---------- growable int array ---------- */
typedef struct { int *data; int len, cap; } IntVec;
void iv_init(IntVec *v);
void iv_push(IntVec *v, int x);
int iv_pop(IntVec *v);                          /* removes and returns the last element */
void iv_clear(IntVec *v);
void iv_free(IntVec *v);

/* ---------- list of int lists (for subsets, permutations, ...) ---------- */
typedef struct { IntVec *items; int len, cap; } IntLists;
void il_init(IntLists *l);
void il_push(IntLists *l, const int *a, int n); /* copies a[0..n) */
void il_free(IntLists *l);

/* ---------- growable list of strings (each one is copied) ---------- */
typedef struct { char **data; int len, cap; } StrVec;
void sv_init(StrVec *v);
void sv_push(StrVec *v, const char *s);
void sv_free(StrVec *v);

/* ---------- generic binary min-heap ----------
 * Items are ordered by `key` (smallest first). `a` and `b` carry any payload.
 * For a max-heap, push the NEGATIVE of your key. */
typedef struct { ll key, a, b; } HeapItem;
typedef struct { HeapItem *d; int len, cap; } Heap;
void heap_init(Heap *h);
void heap_push(Heap *h, ll key, ll a, ll b);
bool heap_pop(Heap *h, HeapItem *out);
bool heap_peek(const Heap *h, HeapItem *out);
void heap_free(Heap *h);

#endif
