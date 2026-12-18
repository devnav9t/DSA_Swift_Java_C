#ifndef DSA_SEARCHSORT_H
#define DSA_SEARCHSORT_H

/* Searching, sorting and array/sequence algorithms.
 * Arrays are passed as (pointer, length). Sorts work in place.
 * Functions that return a malloc'd array say so: free() it. */

#include "common.h"

/* ---- searching ---- */
int linear_search(const int *a, int n, int x);
int binary_search(const int *a, int n, int x);
int binary_search_recursive(const int *a, int x, int lo, int hi);
int lower_bound(const int *a, int n, int x);          /* first i with a[i] >= x */
int upper_bound(const int *a, int n, int x);          /* first i with a[i] >  x */
int first_occurrence(const int *a, int n, int x);
int last_occurrence(const int *a, int n, int x);
int ternary_search_max_index(const int *a, int n);
int jump_search(const int *a, int n, int x);
int interpolation_search(const int *a, int n, int x);
int exponential_search(const int *a, int n, int x);
int search_rotated(const int *a, int n, int x);
bool search_matrix(const int *m, int rows, int cols, int x);   /* rows and columns sorted */
typedef bool (*LongPred)(ll x, void *ctx);
ll first_true(ll lo, ll hi, LongPred ok, void *ctx);           /* binary search on the answer */
ll int_sqrt(ll n);
int bitonic_peak(const int *a, int n);
int quickselect(const int *src, int n, int k);                 /* k-th smallest, 0-based */

/* ---- sorting ---- */
void bubble_sort(int *a, int n);
void selection_sort(int *a, int n);
void insertion_sort(int *a, int n);
void gnome_sort(int *a, int n);
void comb_sort(int *a, int n);
void cocktail_sort(int *a, int n);
void shell_sort(int *a, int n);
void cycle_sort(int *a, int n);
void merge_sort(int *a, int n);
void quick_sort(int *a, int n);
void tree_sort(int *a, int n);
void intro_sort(int *a, int n);
/* heap sort lives in trees.h: heap_sort(int *a, int n) */

/* ---- non-comparison sorts ---- */
void counting_sort(int *a, int n, int max);
void radix_sort(int *a, int n);
void bucket_sort(double *a, int n);                            /* values in [0,1) */
void pigeonhole_sort(int *a, int n);
void bitonic_sort(int *a, int n);                              /* n must be a power of two */
void sort_strings_by_length(const char **a, int n);            /* by length, then alphabetically */

/* ---- array & sequence algorithms ---- */
void reverse_in_place(int *a, int n);
void dutch_flag(int *a, int n);
int partition_by(int *a, int n, int pivot);                    /* returns count of elements < pivot */
void cyclic_sort(int *a, int n);
int first_missing_positive(const int *src, int n);
ll *prefix_sum(const int *a, int n);                           /* n+1 entries */
ll range_sum(const ll *prefix, int l, int r);
int *prefix_xor(const int *a, int n);                          /* n+1 entries */
int *apply_range_updates(int n, const int *updates, int k);    /* updates: k triples {l, r, v} */
ll *prefix_sum_2d(const int *m, int rows, int cols);           /* (rows+1)*(cols+1) entries */
ll rect_sum(const ll *p, int cols, int r1, int c1, int r2, int c2);
ll kadane(const int *a, int n);
int *compress(const int *a, int n);                            /* rank of each value, 0-based */
bool two_sum_sorted(const int *a, int n, int target, int *i, int *j);
int *merge_sorted(const int *a, int na, const int *b, int nb);
int max_overlap(const int *intervals, int n);                  /* n pairs {start, end} */
void shuffle(int *a, int n, Rng *rng);
void reservoir_sample(const int *stream, int n, int k, Rng *rng, int *out);
bool is_sorted(const int *a, int n);

#endif
