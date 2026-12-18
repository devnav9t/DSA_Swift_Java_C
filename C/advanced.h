#ifndef DSA_ADVANCED_H
#define DSA_ADVANCED_H

/* Advanced structures and techniques: Merkle tree, K-D tree, Quadtree, Union-Find with rollback,
 * weighted Union-Find, Mo's algorithm, sqrt decomposition, Convex Hull Trick, Euler tour,
 * tree helpers, Karger's min cut, local search / simulated annealing, vertex cover, set cover. */

#include "common.h"
#include "trees.h"
#include "graphs.h"

/* ---------------- Merkle tree ----------------
 * Every parent stores a hash of its children, so one root hash summarises all the data.
 * (This teaching version uses a fast 64-bit hash, not a cryptographic one like SHA-256.) */
typedef struct { u64 *nodes; int *level_start, *level_size; int levels; } MerkleTree;
void merkle_init(MerkleTree *m, const char **data, int n);
u64 merkle_root(const MerkleTree *m);
void merkle_free(MerkleTree *m);

/* ---------------- K-D tree (2-D, nearest neighbour) ---------------- */
typedef struct KdNode { double p[2]; struct KdNode *l, *r; } KdNode;
typedef struct { KdNode *root; } KdTree;
void kd_init(KdTree *t);
void kd_insert(KdTree *t, double x, double y);
void kd_nearest(const KdTree *t, double x, double y, double *out_x, double *out_y);
void kd_free(KdTree *t);

/* ---------------- Quadtree (count points in a rectangle) ---------------- */
typedef struct QuadTree {
    double x, y, size;
    int cap, npts, pcap;
    double *pts;                    /* x0,y0,x1,y1,... */
    struct QuadTree *kids[4];
    bool split;
} QuadTree;
QuadTree *qt_new(double x, double y, double size, int cap);
bool qt_insert(QuadTree *q, double px, double py);
int qt_count(const QuadTree *q, double x1, double y1, double x2, double y2);
void qt_free(QuadTree *q);

/* ---------------- Rollback DSU (undo support) ---------------- */
typedef struct { int *parent, *size; int *hist_a, *hist_b; int hlen, hcap, n; } RollbackDSU;
void rdsu_init(RollbackDSU *d, int n);
int rdsu_find(const RollbackDSU *d, int x);
bool rdsu_union(RollbackDSU *d, int a, int b);
void rdsu_rollback(RollbackDSU *d);
bool rdsu_connected(const RollbackDSU *d, int a, int b);
void rdsu_free(RollbackDSU *d);

/* ---------------- Weighted DSU: tracks value[x] - value[root] ---------------- */
typedef struct { int *p; ll *diff; int n; } WeightedDSU;
void wdsu_init(WeightedDSU *d, int n);
int wdsu_find(WeightedDSU *d, int x);
void wdsu_union(WeightedDSU *d, int a, int b, ll w);       /* record value[b] - value[a] = w */
ll wdsu_difference(WeightedDSU *d, int a, int b);          /* value[b] - value[a] */
void wdsu_free(WeightedDSU *d);

/* ---------------- Mo's algorithm: distinct values in many ranges ---------------- */
int *distinct_in_ranges(const int *a, int n, const int *queries, int q);   /* q pairs {l, r}; returns q answers */

/* ---------------- Square-root decomposition ---------------- */
typedef struct { int *a; ll *blocks; int n, bs, nblocks; } SqrtDecomposition;
void sqrtd_init(SqrtDecomposition *s, const int *src, int n);
void sqrtd_update(SqrtDecomposition *s, int i, int v);
ll sqrtd_sum(const SqrtDecomposition *s, int l, int r);
void sqrtd_free(SqrtDecomposition *s);

/* ---------------- Convex Hull Trick (MIN queries, lines added in decreasing slope) ---------------- */
typedef struct { ll *m, *b; int len, cap; } ConvexHullTrick;
void cht_init(ConvexHullTrick *c);
void cht_add_line(ConvexHullTrick *c, ll m, ll b);
ll cht_query(const ConvexHullTrick *c, ll x);
void cht_free(ConvexHullTrick *c);

/* ---------------- Euler tour and tree helpers ---------------- */
typedef struct { int *tin, *tout; int n, timer; } EulerTour;
void euler_init(EulerTour *e, const Graph *tree, int root);
bool euler_is_ancestor(const EulerTour *e, int v, int u);  /* is v an ancestor of u? */
void euler_free(EulerTour *e);
int *subtree_sizes(const Graph *tree, int root);
int tree_diameter_edges(const Graph *tree);
int tree_centroid(const Graph *tree);

/* ---------------- Randomised and approximation algorithms ---------------- */
int karger_min_cut(int n, const int *edges, int m, int trials, Rng *rng);   /* m pairs {u, v} */
int hill_climb(double (*f)(int), int lo, int hi, Rng *rng);                 /* maximises f */
double simulated_annealing(double (*f)(double), double start, u64 seed);    /* minimises f */
int vertex_cover_approx(const int *edges, int m, int n, int *cover);        /* cover has n slots; returns size, ascending */
int set_cover_greedy(const int *universe, int nu, const IntLists *sets, int *chosen);   /* chosen has sets->len slots */

#endif
