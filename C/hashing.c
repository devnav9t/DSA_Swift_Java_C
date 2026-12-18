#include "hashing.h"

/* ============================== Chained hash map ============================== */

void chm_init(ChainedHashMap *m) { m->nb = 8; m->count = 0; m->table = (HEntry **)calloc(8, sizeof(HEntry *)); }
static int chm_bucket(int k, int nb) { return bucket_of(hash_int(k, 0, 31), nb); }
static void chm_resize(ChainedHashMap *m) {
    int nb = m->nb * 2;
    HEntry **t = (HEntry **)calloc((size_t)nb, sizeof(HEntry *));
    for (int i = 0; i < m->nb; i++) {
        HEntry *e = m->table[i];
        while (e) {
            HEntry *nx = e->next;
            int b = chm_bucket(e->k, nb);
            e->next = t[b]; t[b] = e;
            e = nx;
        }
    }
    free(m->table);
    m->table = t; m->nb = nb;
}
void chm_put(ChainedHashMap *m, int k, int v) {
    int b = chm_bucket(k, m->nb);
    for (HEntry *e = m->table[b]; e; e = e->next) if (e->k == k) { e->v = v; return; }
    HEntry *e = (HEntry *)malloc(sizeof(HEntry));
    e->k = k; e->v = v; e->next = m->table[b]; m->table[b] = e;
    m->count++;
    if (m->count > m->nb * 3 / 4) chm_resize(m);
}
bool chm_get(const ChainedHashMap *m, int k, int *out) {
    for (HEntry *e = m->table[chm_bucket(k, m->nb)]; e; e = e->next) if (e->k == k) { if (out) *out = e->v; return true; }
    return false;
}
bool chm_remove(ChainedHashMap *m, int k) {
    HEntry **p = &m->table[chm_bucket(k, m->nb)];
    while (*p) {
        if ((*p)->k == k) { HEntry *d = *p; *p = d->next; free(d); m->count--; return true; }
        p = &(*p)->next;
    }
    return false;
}
void chm_free(ChainedHashMap *m) {
    for (int i = 0; i < m->nb; i++) { HEntry *e = m->table[i]; while (e) { HEntry *nx = e->next; free(e); e = nx; } }
    free(m->table);
    m->table = NULL; m->count = 0;
}

/* ============================== Linear probing map ============================== */

void lpm_init(LinearProbingMap *m) { m->cap = 8; m->count = m->usedOrDeleted = 0; m->slots = (ProbeSlot *)calloc(8, sizeof(ProbeSlot)); }
static void lpm_rehash(LinearProbingMap *m, int cap);
void lpm_put(LinearProbingMap *m, int k, int v) {
    if ((m->usedOrDeleted + 1) * 2 > m->cap) lpm_rehash(m, m->count * 4 > m->cap ? m->cap * 2 : m->cap);
    int i = bucket_of(hash_int(k, 0, 31), m->cap), firstFree = -1;
    for (;;) {
        ProbeSlot *s = &m->slots[i];
        if (s->state == 0) {                             /* empty: the key is not in the table */
            if (firstFree >= 0) i = firstFree; else m->usedOrDeleted++;
            m->slots[i] = (ProbeSlot){1, k, v};
            m->count++;
            return;
        }
        if (s->state == 2) { if (firstFree < 0) firstFree = i; }          /* tombstone: remember it */
        else if (s->k == k) { s->v = v; return; }
        i = (i + 1) % m->cap;
    }
}
static void lpm_rehash(LinearProbingMap *m, int cap) {
    ProbeSlot *old = m->slots; int oc = m->cap;
    m->slots = (ProbeSlot *)calloc((size_t)cap, sizeof(ProbeSlot));
    m->cap = cap; m->count = m->usedOrDeleted = 0;
    for (int i = 0; i < oc; i++) if (old[i].state == 1) lpm_put(m, old[i].k, old[i].v);
    free(old);
}
bool lpm_get(const LinearProbingMap *m, int k, int *out) {
    int i = bucket_of(hash_int(k, 0, 31), m->cap);
    for (;;) {
        const ProbeSlot *s = &m->slots[i];
        if (s->state == 0) return false;
        if (s->state == 1 && s->k == k) { if (out) *out = s->v; return true; }
        i = (i + 1) % m->cap;
    }
}
bool lpm_remove(LinearProbingMap *m, int k) {
    int i = bucket_of(hash_int(k, 0, 31), m->cap);
    for (;;) {
        ProbeSlot *s = &m->slots[i];
        if (s->state == 0) return false;
        if (s->state == 1 && s->k == k) { s->state = 2; m->count--; return true; }
        i = (i + 1) % m->cap;
    }
}
void lpm_free(LinearProbingMap *m) { free(m->slots); m->slots = NULL; m->count = 0; }

/* ============================== Frequency map ============================== */

static int cmp_int(const void *a, const void *b) { int x = *(const int *)a, y = *(const int *)b; return (x > y) - (x < y); }
int frequency_map(const int *a, int n, int *keys, int *counts) {
    int *s = (int *)malloc((size_t)n * sizeof(int));
    memcpy(s, a, (size_t)n * sizeof(int));
    qsort(s, (size_t)n, sizeof(int), cmp_int);
    int d = 0;
    for (int i = 0; i < n; i++) {
        if (d > 0 && keys[d - 1] == s[i]) counts[d - 1]++;
        else { keys[d] = s[i]; counts[d] = 1; d++; }
    }
    free(s);
    return d;
}

/* ============================== Bloom filters ============================== */

void bloom_init(BloomFilter *b, int m, int k) { b->m = m; b->k = k; b->bits = (unsigned char *)calloc((size_t)m, 1); }
void bloom_add(BloomFilter *b, int x) { for (int i = 0; i < b->k; i++) b->bits[bucket_of(hash_int(x, i, 31), b->m)] = 1; }
bool bloom_might_contain(const BloomFilter *b, int x) {
    for (int i = 0; i < b->k; i++) if (!b->bits[bucket_of(hash_int(x, i, 31), b->m)]) return false;
    return true;
}
void bloom_free(BloomFilter *b) { free(b->bits); b->bits = NULL; }

void cbloom_init(CountingBloom *b, int m, int k) { b->m = m; b->k = k; b->c = (int *)calloc((size_t)m, sizeof(int)); }
void cbloom_add(CountingBloom *b, int x) { for (int i = 0; i < b->k; i++) b->c[bucket_of(hash_int(x, i, 31), b->m)]++; }
bool cbloom_might_contain(const CountingBloom *b, int x) {
    for (int i = 0; i < b->k; i++) if (b->c[bucket_of(hash_int(x, i, 31), b->m)] <= 0) return false;
    return true;
}
void cbloom_remove(CountingBloom *b, int x) {
    if (!cbloom_might_contain(b, x)) return;
    for (int i = 0; i < b->k; i++) b->c[bucket_of(hash_int(x, i, 31), b->m)]--;
}
void cbloom_free(CountingBloom *b) { free(b->c); b->c = NULL; }

/* ============================== Count-Min Sketch ============================== */

void cms_init(CountMinSketch *s, int width, int depth) { s->w = width; s->d = depth; s->t = (int *)calloc((size_t)width * depth, sizeof(int)); }
void cms_add(CountMinSketch *s, int x, int count) {
    for (int r = 0; r < s->d; r++) s->t[r * s->w + bucket_of(hash_int(x, r, 131), s->w)] += count;
}
int cms_estimate(const CountMinSketch *s, int x) {
    int best = INT_MAX;
    for (int r = 0; r < s->d; r++) best = MIN(best, s->t[r * s->w + bucket_of(hash_int(x, r, 131), s->w)]);
    return s->d ? best : 0;
}
void cms_free(CountMinSketch *s) { free(s->t); s->t = NULL; }

/* ============================== HyperLogLog ============================== */

void hll_init(HyperLogLog *h, int precision) { h->p = precision; h->m = 1 << precision; h->reg = (unsigned char *)calloc((size_t)h->m, 1); }
static int leading_zeros64(u64 x) { if (!x) return 64; int n = 0; while (!(x & (1ULL << 63))) { x <<= 1; n++; } return n; }
void hll_add(HyperLogLog *h, int x) {
    u64 hv = mix64((u64)(ll)x);
    int idx = (int)(hv >> (64 - h->p));
    u64 rest = hv << h->p;
    int rank = rest == 0 ? 64 - h->p + 1 : leading_zeros64(rest) + 1;
    if (rank > h->reg[idx]) h->reg[idx] = (unsigned char)rank;
}
double hll_estimate(const HyperLogLog *h) {
    double sum = 0; int zeros = 0;
    for (int i = 0; i < h->m; i++) { sum += pow(2.0, -(double)h->reg[i]); if (h->reg[i] == 0) zeros++; }
    double md = h->m, alpha = 0.7213 / (1 + 1.079 / md);
    double e = alpha * md * md / sum;
    if (e <= 2.5 * md && zeros > 0) e = md * log(md / zeros);          /* small-range correction */
    return e;
}
void hll_free(HyperLogLog *h) { free(h->reg); h->reg = NULL; }

/* ============================== MinHash ============================== */

void minhash_signature(const int *set, int n, int num_hashes, u64 *sig) {
    for (int i = 0; i < num_hashes; i++) sig[i] = ~0ULL;
    for (int j = 0; j < n; j++)
        for (int i = 0; i < num_hashes; i++) { u64 h = hash_int(set[j], i, 1000003); if (h < sig[i]) sig[i] = h; }
}
double minhash_similarity(const u64 *a, const u64 *b, int n) {
    int same = 0;
    for (int i = 0; i < n; i++) if (a[i] == b[i]) same++;
    return (double)same / n;
}

/* ============================== Consistent hash ring ============================== */

void chr_init(ConsistentHashRing *r, int replicas) { memset(r, 0, sizeof *r); r->replicas = replicas; }
static int ring_cmp(const void *a, const void *b) {
    u64 x = ((const RingEntry *)a)->hash, y = ((const RingEntry *)b)->hash;
    return (x > y) - (x < y);
}
void chr_add_node(ConsistentHashRing *r, const char *name) {
    r->names = (char **)realloc(r->names, (size_t)(r->nnames + 1) * sizeof(char *));
    size_t n = strlen(name);
    r->names[r->nnames] = (char *)malloc(n + 1);
    memcpy(r->names[r->nnames], name, n + 1);
    int id = r->nnames++;
    for (int i = 0; i < r->replicas; i++) {
        char buf[128];
        snprintf(buf, sizeof buf, "%s#%d", name, i);
        if (r->len == r->cap) { r->cap = r->cap ? r->cap * 2 : 64; r->ring = (RingEntry *)realloc(r->ring, (size_t)r->cap * sizeof(RingEntry)); }
        r->ring[r->len++] = (RingEntry){hash_str(buf), id};
    }
    qsort(r->ring, (size_t)r->len, sizeof(RingEntry), ring_cmp);
}
void chr_remove_node(ConsistentHashRing *r, const char *name) {
    int id = -1;
    for (int i = 0; i < r->nnames; i++) if (r->names[i] && strcmp(r->names[i], name) == 0) id = i;
    if (id < 0) return;
    int w = 0;
    for (int i = 0; i < r->len; i++) if (r->ring[i].node != id) r->ring[w++] = r->ring[i];
    r->len = w;
    free(r->names[id]); r->names[id] = NULL;             /* keep the slot so other node ids stay valid */
}
const char *chr_node_for(const ConsistentHashRing *r, const char *key) {
    if (r->len == 0) return NULL;
    u64 h = hash_str(key);
    int lo = 0, hi = r->len;                             /* first entry with hash >= h; wrap if none */
    while (lo < hi) { int m = (lo + hi) / 2; if (r->ring[m].hash >= h) hi = m; else lo = m + 1; }
    return r->names[r->ring[lo == r->len ? 0 : lo].node];
}
void chr_free(ConsistentHashRing *r) {
    for (int i = 0; i < r->nnames; i++) free(r->names[i]);
    free(r->names); free(r->ring);
    memset(r, 0, sizeof *r);
}
