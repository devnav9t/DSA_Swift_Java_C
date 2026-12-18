#ifndef DSA_HASHING_H
#define DSA_HASHING_H

/* Hash-based structures: hash maps (chaining + open addressing), Bloom filters,
 * Count-Min Sketch, HyperLogLog, MinHash and consistent hashing. */

#include "common.h"

/* ---------- Hash map with separate chaining (resizes when load factor > 0.75) ---------- */
typedef struct HEntry { int k, v; struct HEntry *next; } HEntry;
typedef struct { HEntry **table; int nb, count; } ChainedHashMap;
void chm_init(ChainedHashMap *m);
void chm_put(ChainedHashMap *m, int k, int v);
bool chm_get(const ChainedHashMap *m, int k, int *out);
bool chm_remove(ChainedHashMap *m, int k);
void chm_free(ChainedHashMap *m);

/* ---------- Open addressing with linear probing and tombstones ---------- */
typedef struct { unsigned char state; int k, v; } ProbeSlot;   /* state: 0 empty, 1 used, 2 deleted */
typedef struct { ProbeSlot *slots; int cap, count, usedOrDeleted; } LinearProbingMap;
void lpm_init(LinearProbingMap *m);
void lpm_put(LinearProbingMap *m, int k, int v);
bool lpm_get(const LinearProbingMap *m, int k, int *out);
bool lpm_remove(LinearProbingMap *m, int k);
void lpm_free(LinearProbingMap *m);

/* ---------- Frequency map: counts how many times each value appears ----------
 * Returns parallel arrays (keys sorted ascending) and the number of distinct values. */
int frequency_map(const int *a, int n, int *keys, int *counts);

/* ---------- Bloom filter: "definitely not" or "probably yes" ---------- */
typedef struct { unsigned char *bits; int m, k; } BloomFilter;
void bloom_init(BloomFilter *b, int m, int k);
void bloom_add(BloomFilter *b, int x);
bool bloom_might_contain(const BloomFilter *b, int x);
void bloom_free(BloomFilter *b);

/* ---------- Counting Bloom filter: counters, so removal works ---------- */
typedef struct { int *c; int m, k; } CountingBloom;
void cbloom_init(CountingBloom *b, int m, int k);
void cbloom_add(CountingBloom *b, int x);
void cbloom_remove(CountingBloom *b, int x);
bool cbloom_might_contain(const CountingBloom *b, int x);
void cbloom_free(CountingBloom *b);

/* ---------- Count-Min Sketch: approximate counts, never too low ---------- */
typedef struct { int *t; int w, d; } CountMinSketch;
void cms_init(CountMinSketch *s, int width, int depth);
void cms_add(CountMinSketch *s, int x, int count);
int cms_estimate(const CountMinSketch *s, int x);
void cms_free(CountMinSketch *s);

/* ---------- HyperLogLog: estimates the number of DISTINCT items ---------- */
typedef struct { unsigned char *reg; int p, m; } HyperLogLog;
void hll_init(HyperLogLog *h, int precision);
void hll_add(HyperLogLog *h, int x);
double hll_estimate(const HyperLogLog *h);
void hll_free(HyperLogLog *h);

/* ---------- MinHash: estimate how similar two sets are ---------- */
void minhash_signature(const int *set, int n, int num_hashes, u64 *sig);
double minhash_similarity(const u64 *a, const u64 *b, int n);

/* ---------- Consistent hashing ring: adding/removing a server moves few keys ---------- */
typedef struct { u64 hash; int node; } RingEntry;
typedef struct {
    RingEntry *ring; int len, cap;
    int replicas;
    char **names; int nnames;
} ConsistentHashRing;
void chr_init(ConsistentHashRing *r, int replicas);
void chr_add_node(ConsistentHashRing *r, const char *name);
void chr_remove_node(ConsistentHashRing *r, const char *name);
const char *chr_node_for(const ConsistentHashRing *r, const char *key);   /* NULL if the ring is empty */
void chr_free(ConsistentHashRing *r);

#endif
