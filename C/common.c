#include "common.h"

/* ============================== hashing ============================== */

u64 mix64(u64 x) {
    u64 z = x + 0x9E3779B97F4A7C15ULL;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
}
u64 hash_int(ll x, int seed, u64 mult) { return mix64((u64)x * mult + (u64)(ll)seed); }
u64 hash_str(const char *s) {
    u64 h = 1125899906842597ULL;
    for (; *s; s++) h = mix64(h * 31 + (unsigned char)*s);
    return h >> 1;
}
int bucket_of(u64 h, int m) { return (int)(h % (u64)m); }

/* ============================== random ============================== */

void rng_seed(Rng *r, u64 seed) { r->state = seed; }
u64 rng_next(Rng *r) { r->state += 1; return mix64(r->state); }
int rng_range(Rng *r, int lo, int hi) { return lo + (int)(rng_next(r) % (u64)(hi - lo + 1)); }
double rng_double(Rng *r) { return (double)(rng_next(r) >> 11) / 9007199254740992.0; }

/* ============================== IntVec ============================== */

void iv_init(IntVec *v) { v->data = NULL; v->len = v->cap = 0; }
void iv_push(IntVec *v, int x) {
    if (v->len == v->cap) {
        v->cap = v->cap ? v->cap * 2 : 8;
        v->data = (int *)realloc(v->data, (size_t)v->cap * sizeof(int));
    }
    v->data[v->len++] = x;
}
int iv_pop(IntVec *v) { return v->data[--v->len]; }
void iv_clear(IntVec *v) { v->len = 0; }
void iv_free(IntVec *v) { free(v->data); v->data = NULL; v->len = v->cap = 0; }

/* ============================== IntLists ============================== */

void il_init(IntLists *l) { l->items = NULL; l->len = l->cap = 0; }
void il_push(IntLists *l, const int *a, int n) {
    if (l->len == l->cap) {
        l->cap = l->cap ? l->cap * 2 : 8;
        l->items = (IntVec *)realloc(l->items, (size_t)l->cap * sizeof(IntVec));
    }
    IntVec *v = &l->items[l->len++];
    iv_init(v);
    for (int i = 0; i < n; i++) iv_push(v, a[i]);
}
void il_free(IntLists *l) {
    for (int i = 0; i < l->len; i++) iv_free(&l->items[i]);
    free(l->items);
    l->items = NULL; l->len = l->cap = 0;
}

/* ============================== StrVec ============================== */

void sv_init(StrVec *v) { v->data = NULL; v->len = v->cap = 0; }
void sv_push(StrVec *v, const char *s) {
    if (v->len == v->cap) {
        v->cap = v->cap ? v->cap * 2 : 8;
        v->data = (char **)realloc(v->data, (size_t)v->cap * sizeof(char *));
    }
    size_t n = strlen(s);
    char *c = (char *)malloc(n + 1);
    memcpy(c, s, n + 1);
    v->data[v->len++] = c;
}
void sv_free(StrVec *v) {
    for (int i = 0; i < v->len; i++) free(v->data[i]);
    free(v->data);
    v->data = NULL; v->len = v->cap = 0;
}

/* ============================== Heap ============================== */

void heap_init(Heap *h) { h->d = NULL; h->len = h->cap = 0; }
void heap_push(Heap *h, ll key, ll a, ll b) {
    if (h->len == h->cap) {
        h->cap = h->cap ? h->cap * 2 : 16;
        h->d = (HeapItem *)realloc(h->d, (size_t)h->cap * sizeof(HeapItem));
    }
    int i = h->len++;
    h->d[i] = (HeapItem){key, a, b};
    while (i > 0 && h->d[i].key < h->d[(i - 1) / 2].key) {      /* sift up */
        HeapItem t = h->d[i]; h->d[i] = h->d[(i - 1) / 2]; h->d[(i - 1) / 2] = t;
        i = (i - 1) / 2;
    }
}
bool heap_peek(const Heap *h, HeapItem *out) {
    if (h->len == 0) return false;
    if (out) *out = h->d[0];
    return true;
}
bool heap_pop(Heap *h, HeapItem *out) {
    if (h->len == 0) return false;
    if (out) *out = h->d[0];
    h->d[0] = h->d[--h->len];
    int i = 0;
    for (;;) {                                                  /* sift down */
        int l = 2 * i + 1, r = l + 1, s = i;
        if (l < h->len && h->d[l].key < h->d[s].key) s = l;
        if (r < h->len && h->d[r].key < h->d[s].key) s = r;
        if (s == i) break;
        HeapItem t = h->d[i]; h->d[i] = h->d[s]; h->d[s] = t;
        i = s;
    }
    return true;
}
void heap_free(Heap *h) { free(h->d); h->d = NULL; h->len = h->cap = 0; }
