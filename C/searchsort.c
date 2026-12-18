#include "searchsort.h"
#include "trees.h"

static void swap_int(int *a, int i, int j) { int t = a[i]; a[i] = a[j]; a[j] = t; }
static int cmp_int(const void *x, const void *y) { int a = *(const int *)x, b = *(const int *)y; return (a > b) - (a < b); }

/* ------------------------------------------------------------- Searching */

int linear_search(const int *a, int n, int x) {
    for (int i = 0; i < n; i++) if (a[i] == x) return i;
    return -1;
}

int binary_search(const int *a, int n, int x) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == x) return mid;
        if (a[mid] < x) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}

int binary_search_recursive(const int *a, int x, int lo, int hi) {
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    if (a[mid] == x) return mid;
    return a[mid] < x ? binary_search_recursive(a, x, mid + 1, hi) : binary_search_recursive(a, x, lo, mid - 1);
}

int lower_bound(const int *a, int n, int x) {
    int lo = 0, hi = n;
    while (lo < hi) { int m = lo + (hi - lo) / 2; if (a[m] >= x) hi = m; else lo = m + 1; }
    return lo;
}

int upper_bound(const int *a, int n, int x) {
    int lo = 0, hi = n;
    while (lo < hi) { int m = lo + (hi - lo) / 2; if (a[m] > x) hi = m; else lo = m + 1; }
    return lo;
}

int first_occurrence(const int *a, int n, int x) { int i = lower_bound(a, n, x); return i < n && a[i] == x ? i : -1; }
int last_occurrence(const int *a, int n, int x) { int i = upper_bound(a, n, x) - 1; return i >= 0 && a[i] == x ? i : -1; }

int ternary_search_max_index(const int *a, int n) {
    int lo = 0, hi = n - 1;
    while (hi - lo > 2) {
        int m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        if (a[m1] < a[m2]) lo = m1; else hi = m2;
    }
    int best = lo;
    for (int i = lo; i <= hi; i++) if (a[i] > a[best]) best = i;
    return best;
}

int jump_search(const int *a, int n, int x) {
    if (n == 0) return -1;
    int step = (int)sqrt((double)n), prev = 0;
    if (step < 1) step = 1;
    int jump = step;
    while (a[MIN(step, n) - 1] < x) {
        prev = step;
        step += jump;
        if (prev >= n) return -1;
    }
    for (int i = prev; i < MIN(step, n); i++) if (a[i] == x) return i;
    return -1;
}

int interpolation_search(const int *a, int n, int x) {
    int lo = 0, hi = n - 1;
    while (lo <= hi && x >= a[lo] && x <= a[hi]) {
        if (a[hi] == a[lo]) return a[lo] == x ? lo : -1;
        int pos = lo + (int)((ll)(x - a[lo]) * (hi - lo) / ((ll)a[hi] - a[lo]));
        if (a[pos] == x) return pos;
        if (a[pos] < x) lo = pos + 1; else hi = pos - 1;
    }
    return -1;
}

int exponential_search(const int *a, int n, int x) {
    if (n == 0) return -1;
    if (a[0] == x) return 0;
    int i = 1;
    while (i < n && a[i] <= x) i *= 2;
    int lo = i / 2, hi = MIN(i, n - 1);
    while (lo <= hi) {
        int m = lo + (hi - lo) / 2;
        if (a[m] == x) return m;
        if (a[m] < x) lo = m + 1; else hi = m - 1;
    }
    return -1;
}

int search_rotated(const int *a, int n, int x) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int m = lo + (hi - lo) / 2;
        if (a[m] == x) return m;
        if (a[lo] <= a[m]) { if (a[lo] <= x && x < a[m]) hi = m - 1; else lo = m + 1; }
        else { if (a[m] < x && x <= a[hi]) lo = m + 1; else hi = m - 1; }
    }
    return -1;
}

bool search_matrix(const int *m, int rows, int cols, int x) {
    if (rows == 0 || cols == 0) return false;
    int r = 0, c = cols - 1;
    while (r < rows && c >= 0) {
        int v = m[r * cols + c];
        if (v == x) return true;
        if (v > x) c--; else r++;
    }
    return false;
}

ll first_true(ll lo, ll hi, LongPred ok, void *ctx) {
    while (lo < hi) { ll m = lo + (hi - lo) / 2; if (ok(m, ctx)) hi = m; else lo = m + 1; }
    return lo;
}

static bool sqrt_pred(ll x, void *ctx) { return x * x > *(ll *)ctx; }
ll int_sqrt(ll n) { return first_true(0, 3037000500LL, sqrt_pred, &n) - 1; }

int bitonic_peak(const int *a, int n) {
    int lo = 0, hi = n - 1;
    while (lo < hi) { int m = lo + (hi - lo) / 2; if (a[m] < a[m + 1]) lo = m + 1; else hi = m; }
    return lo;
}

int quickselect(const int *src, int n, int k) {
    int *a = malloc(sizeof(int) * (size_t)n);
    memcpy(a, src, sizeof(int) * (size_t)n);
    Rng rng;
    rng_seed(&rng, 1);
    int lo = 0, hi = n - 1, result;
    for (;;) {
        if (lo == hi) { result = a[lo]; break; }
        int p = rng_range(&rng, lo, hi);
        int pivot = a[p];
        swap_int(a, p, hi);
        int store = lo;
        for (int i = lo; i < hi; i++) if (a[i] < pivot) swap_int(a, i, store++);
        swap_int(a, store, hi);
        if (k == store) { result = a[k]; break; }
        if (k < store) hi = store - 1; else lo = store + 1;
    }
    free(a);
    return result;
}

/* --------------------------------------------------------------- Sorting */

void bubble_sort(int *a, int n) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) if (a[j] > a[j + 1]) { swap_int(a, j, j + 1); swapped = true; }
        if (!swapped) return;                     /* already sorted */
    }
}

void selection_sort(int *a, int n) {
    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int j = i + 1; j < n; j++) if (a[j] < a[m]) m = j;
        swap_int(a, i, m);
    }
}

void insertion_sort(int *a, int n) {
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key) { a[j + 1] = a[j]; j--; }
        a[j + 1] = key;
    }
}

void gnome_sort(int *a, int n) {
    int i = 0;
    while (i < n) { if (i == 0 || a[i - 1] <= a[i]) i++; else { swap_int(a, i, i - 1); i--; } }
}

void comb_sort(int *a, int n) {
    int gap = n;
    bool swapped = true;
    while (gap > 1 || swapped) {
        gap = MAX(1, (int)(gap / 1.3));
        swapped = false;
        for (int i = 0; i + gap < n; i++) if (a[i] > a[i + gap]) { swap_int(a, i, i + gap); swapped = true; }
    }
}

void cocktail_sort(int *a, int n) {
    int lo = 0, hi = n - 1;
    bool swapped = true;
    while (swapped) {
        swapped = false;
        for (int i = lo; i < hi; i++) if (a[i] > a[i + 1]) { swap_int(a, i, i + 1); swapped = true; }
        hi--;
        for (int i = hi; i > lo; i--) if (a[i - 1] > a[i]) { swap_int(a, i, i - 1); swapped = true; }
        lo++;
    }
}

void shell_sort(int *a, int n) {
    for (int gap = n / 2; gap > 0; gap /= 2)
        for (int i = gap; i < n; i++) {
            int t = a[i], j = i;
            while (j >= gap && a[j - gap] > t) { a[j] = a[j - gap]; j -= gap; }
            a[j] = t;
        }
}

void cycle_sort(int *a, int n) {
    for (int start = 0; start < n - 1; start++) {
        int item = a[start], pos = start;
        for (int i = start + 1; i < n; i++) if (a[i] < item) pos++;
        if (pos == start) continue;
        while (item == a[pos]) pos++;
        int t = a[pos]; a[pos] = item; item = t;
        while (pos != start) {
            pos = start;
            for (int i = start + 1; i < n; i++) if (a[i] < item) pos++;
            while (item == a[pos]) pos++;
            t = a[pos]; a[pos] = item; item = t;
        }
    }
}

static void msort(int *a, int *tmp, int lo, int hi) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    msort(a, tmp, lo, mid);
    msort(a, tmp, mid + 1, hi);
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) tmp[k++] = a[i] <= a[j] ? a[i++] : a[j++];   /* <= keeps it stable */
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= hi) tmp[k++] = a[j++];
    memcpy(a + lo, tmp + lo, sizeof(int) * (size_t)(hi - lo + 1));
}

void merge_sort(int *a, int n) {
    if (n < 2) return;
    int *tmp = malloc(sizeof(int) * (size_t)n);
    msort(a, tmp, 0, n - 1);
    free(tmp);
}

static void qsort_rec(int *a, int lo, int hi, Rng *rng) {
    while (lo < hi) {
        int p = rng_range(rng, lo, hi);
        swap_int(a, p, hi);
        int pivot = a[hi], i = lo;
        for (int j = lo; j < hi; j++) if (a[j] < pivot) swap_int(a, i++, j);
        swap_int(a, i, hi);
        /* recurse into the smaller half, loop on the larger: keeps the stack shallow */
        if (i - lo < hi - i) { qsort_rec(a, lo, i - 1, rng); lo = i + 1; }
        else { qsort_rec(a, i + 1, hi, rng); hi = i - 1; }
    }
}

void quick_sort(int *a, int n) {
    Rng rng;
    rng_seed(&rng, 3);
    qsort_rec(a, 0, n - 1, &rng);
}

/* Tree sort: put everything in a BST, then read it back in order.
 * Duplicates are kept with a counter on each node. */
typedef struct CNode { int key, count; struct CNode *l, *r; } CNode;

static CNode *cnode_insert(CNode *n, int key) {
    if (!n) {
        n = calloc(1, sizeof(CNode));
        n->key = key;
        n->count = 1;
        return n;
    }
    if (key < n->key) n->l = cnode_insert(n->l, key);
    else if (key > n->key) n->r = cnode_insert(n->r, key);
    else n->count++;
    return n;
}

static void cnode_read(CNode *n, int *a, int *k) {
    if (!n) return;
    cnode_read(n->l, a, k);
    for (int c = 0; c < n->count; c++) a[(*k)++] = n->key;
    cnode_read(n->r, a, k);
    free(n);
}

void tree_sort(int *a, int n) {
    CNode *root = NULL;
    for (int i = 0; i < n; i++) root = cnode_insert(root, a[i]);
    int k = 0;
    cnode_read(root, a, &k);
}

static void intro(int *a, int lo, int hi, int depth) {
    if (hi - lo < 16) {
        for (int i = lo + 1; i <= hi; i++) {
            int k = a[i], j = i - 1;
            while (j >= lo && a[j] > k) { a[j + 1] = a[j]; j--; }
            a[j + 1] = k;
        }
        return;
    }
    if (depth == 0) { heap_sort(a + lo, hi - lo + 1); return; }
    int mid = lo + (hi - lo) / 2;
    if (a[mid] < a[lo]) swap_int(a, mid, lo);
    if (a[hi] < a[lo]) swap_int(a, hi, lo);
    if (a[hi] < a[mid]) swap_int(a, hi, mid);
    int pivot = a[mid];
    swap_int(a, mid, hi - 1);
    int i = lo, j = hi - 1;
    for (;;) {
        while (a[++i] < pivot) { }
        while (a[--j] > pivot && j > lo) { }
        if (i >= j) break;
        swap_int(a, i, j);
    }
    swap_int(a, i, hi - 1);
    intro(a, lo, i - 1, depth - 1);
    intro(a, i + 1, hi, depth - 1);
}

void intro_sort(int *a, int n) {
    int depth = 0;
    for (int m = MAX(1, n); m > 0; m >>= 1) depth++;
    intro(a, 0, n - 1, 2 * depth);
}

/* ------------------------------------------------- Non-comparison sorts */

void counting_sort(int *a, int n, int max) {
    int *c = calloc((size_t)max + 1, sizeof(int));
    for (int i = 0; i < n; i++) c[a[i]]++;
    int k = 0;
    for (int v = 0; v <= max; v++) while (c[v]-- > 0) a[k++] = v;
    free(c);
}

void radix_sort(int *a, int n) {
    int max = 0;
    for (int i = 0; i < n; i++) max = MAX(max, a[i]);
    int *out = malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    for (ll exp = 1; max / exp > 0; exp *= 10) {
        int c[10] = {0};
        for (int i = 0; i < n; i++) c[(a[i] / exp) % 10]++;
        for (int i = 1; i < 10; i++) c[i] += c[i - 1];
        for (int i = n - 1; i >= 0; i--) out[--c[(a[i] / exp) % 10]] = a[i];
        memcpy(a, out, sizeof(int) * (size_t)n);
    }
    free(out);
}

static int cmp_double(const void *x, const void *y) {
    double a = *(const double *)x, b = *(const double *)y;
    return (a > b) - (a < b);
}

void bucket_sort(double *a, int n) {
    if (n == 0) return;
    int *count = calloc((size_t)n, sizeof(int));
    for (int i = 0; i < n; i++) count[(int)(a[i] * n)]++;
    int *start = malloc(sizeof(int) * (size_t)n);
    int run = 0;
    for (int b = 0; b < n; b++) { start[b] = run; run += count[b]; }
    double *out = malloc(sizeof(double) * (size_t)n);
    int *fill = calloc((size_t)n, sizeof(int));
    for (int i = 0; i < n; i++) { int b = (int)(a[i] * n); out[start[b] + fill[b]++] = a[i]; }
    for (int b = 0; b < n; b++) qsort(out + start[b], (size_t)count[b], sizeof(double), cmp_double);  /* sort each small bucket */
    memcpy(a, out, sizeof(double) * (size_t)n);
    free(count); free(start); free(out); free(fill);
}

void pigeonhole_sort(int *a, int n) {
    if (n == 0) return;
    int mn = a[0], mx = a[0];
    for (int i = 0; i < n; i++) { mn = MIN(mn, a[i]); mx = MAX(mx, a[i]); }
    int size = mx - mn + 1;
    int *holes = calloc((size_t)size, sizeof(int));
    for (int i = 0; i < n; i++) holes[a[i] - mn]++;
    int k = 0;
    for (int i = 0; i < size; i++) while (holes[i]-- > 0) a[k++] = i + mn;
    free(holes);
}

void bitonic_sort(int *a, int n) {
    for (int k = 2; k <= n; k <<= 1)
        for (int j = k >> 1; j > 0; j >>= 1)
            for (int i = 0; i < n; i++) {
                int l = i ^ j;
                if (l > i) { bool asc = (i & k) == 0; if ((a[i] > a[l]) == asc) swap_int(a, i, l); }
            }
}

static int cmp_len_then_alpha(const void *x, const void *y) {
    const char *a = *(const char *const *)x, *b = *(const char *const *)y;
    size_t la = strlen(a), lb = strlen(b);
    if (la != lb) return la < lb ? -1 : 1;
    return strcmp(a, b);
}

void sort_strings_by_length(const char **a, int n) { qsort(a, (size_t)n, sizeof(const char *), cmp_len_then_alpha); }

/* --------------------------------------------- Array & sequence algorithms */

void reverse_in_place(int *a, int n) { for (int i = 0, j = n - 1; i < j; i++, j--) swap_int(a, i, j); }

void dutch_flag(int *a, int n) {
    int lo = 0, mid = 0, hi = n - 1;
    while (mid <= hi) {
        if (a[mid] == 0) swap_int(a, lo++, mid++);
        else if (a[mid] == 1) mid++;
        else swap_int(a, mid, hi--);
    }
}

int partition_by(int *a, int n, int pivot) {
    int i = 0;
    for (int j = 0; j < n; j++) if (a[j] < pivot) swap_int(a, i++, j);
    return i;
}

void cyclic_sort(int *a, int n) {
    int i = 0;
    while (i < n) { int c = a[i] - 1; if (a[i] != a[c]) swap_int(a, i, c); else i++; }
}

int first_missing_positive(const int *src, int n) {
    int *a = malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    memcpy(a, src, sizeof(int) * (size_t)n);
    for (int i = 0; i < n; i++)
        while (a[i] > 0 && a[i] <= n && a[a[i] - 1] != a[i]) swap_int(a, i, a[i] - 1);
    int result = n + 1;
    for (int i = 0; i < n; i++) if (a[i] != i + 1) { result = i + 1; break; }
    free(a);
    return result;
}

ll *prefix_sum(const int *a, int n) {
    ll *p = calloc((size_t)n + 1, sizeof(ll));
    for (int i = 0; i < n; i++) p[i + 1] = p[i] + a[i];
    return p;
}
ll range_sum(const ll *prefix, int l, int r) { return prefix[r + 1] - prefix[l]; }

int *prefix_xor(const int *a, int n) {
    int *p = calloc((size_t)n + 1, sizeof(int));
    for (int i = 0; i < n; i++) p[i + 1] = p[i] ^ a[i];
    return p;
}

int *apply_range_updates(int n, const int *updates, int k) {
    int *d = calloc((size_t)n + 1, sizeof(int));
    for (int i = 0; i < k; i++) { d[updates[3 * i]] += updates[3 * i + 2]; d[updates[3 * i + 1] + 1] -= updates[3 * i + 2]; }
    int *res = malloc(sizeof(int) * (size_t)n);
    int run = 0;
    for (int i = 0; i < n; i++) { run += d[i]; res[i] = run; }
    free(d);
    return res;
}

ll *prefix_sum_2d(const int *m, int rows, int cols) {
    int W = cols + 1;
    ll *p = calloc((size_t)(rows + 1) * (size_t)W, sizeof(ll));
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            p[(i + 1) * W + j + 1] = m[i * cols + j] + p[i * W + j + 1] + p[(i + 1) * W + j] - p[i * W + j];
    return p;
}

ll rect_sum(const ll *p, int cols, int r1, int c1, int r2, int c2) {
    int W = cols + 1;
    return p[(r2 + 1) * W + c2 + 1] - p[r1 * W + c2 + 1] - p[(r2 + 1) * W + c1] + p[r1 * W + c1];
}

ll kadane(const int *a, int n) {
    ll best = a[0], cur = a[0];
    for (int i = 1; i < n; i++) { cur = MAX((ll)a[i], cur + a[i]); best = MAX(best, cur); }
    return best;
}

int *compress(const int *a, int n) {
    int *s = malloc(sizeof(int) * (size_t)n);
    memcpy(s, a, sizeof(int) * (size_t)n);
    qsort(s, (size_t)n, sizeof(int), cmp_int);
    int m = 0;
    for (int i = 0; i < n; i++) if (i == 0 || s[i] != s[i - 1]) s[m++] = s[i];   /* distinct sorted values */
    int *r = malloc(sizeof(int) * (size_t)n);
    for (int i = 0; i < n; i++) r[i] = lower_bound(s, m, a[i]);
    free(s);
    return r;
}

bool two_sum_sorted(const int *a, int n, int target, int *i, int *j) {
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int s = a[lo] + a[hi];
        if (s == target) { *i = lo; *j = hi; return true; }
        if (s < target) lo++; else hi--;
    }
    return false;
}

int *merge_sorted(const int *a, int na, const int *b, int nb) {
    int *r = malloc(sizeof(int) * (size_t)(na + nb > 0 ? na + nb : 1));
    int i = 0, j = 0, k = 0;
    while (i < na && j < nb) r[k++] = a[i] <= b[j] ? a[i++] : b[j++];
    while (i < na) r[k++] = a[i++];
    while (j < nb) r[k++] = b[j++];
    return r;
}

int max_overlap(const int *intervals, int n) {
    int *s = malloc(sizeof(int) * (size_t)n), *e = malloc(sizeof(int) * (size_t)n);
    for (int i = 0; i < n; i++) { s[i] = intervals[2 * i]; e[i] = intervals[2 * i + 1]; }
    qsort(s, (size_t)n, sizeof(int), cmp_int);
    qsort(e, (size_t)n, sizeof(int), cmp_int);
    int rooms = 0, best = 0, j = 0;
    for (int i = 0; i < n; i++) {
        while (e[j] <= s[i]) { j++; rooms--; }
        rooms++;
        best = MAX(best, rooms);
    }
    free(s);
    free(e);
    return best;
}

void shuffle(int *a, int n, Rng *rng) {
    for (int i = n - 1; i > 0; i--) swap_int(a, i, rng_range(rng, 0, i));
}

void reservoir_sample(const int *stream, int n, int k, Rng *rng, int *out) {
    for (int i = 0; i < k; i++) out[i] = stream[i];
    for (int i = k; i < n; i++) {
        int j = rng_range(rng, 0, i);
        if (j < k) out[j] = stream[i];
    }
}

bool is_sorted(const int *a, int n) {
    for (int i = 1; i < n; i++) if (a[i - 1] > a[i]) return false;
    return true;
}
