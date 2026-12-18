#include "advanced.h"

/* ============================================================ Merkle tree */

static u64 hash_pair(u64 a, u64 b) { return mix64(a * 0x9E3779B97F4A7C15ULL ^ mix64(b + 0x7F4A7C15ULL)); }

void merkle_init(MerkleTree *m, const char **data, int n) {
    int levels = 1;
    for (int s = n; s > 1; s = (s + 1) / 2) levels++;
    int total = 0;
    m->level_start = malloc(sizeof(int) * (size_t)levels);
    m->level_size = malloc(sizeof(int) * (size_t)levels);
    int s = n;
    for (int l = 0; l < levels; l++) { m->level_start[l] = total; m->level_size[l] = s; total += s; s = (s + 1) / 2; }
    m->nodes = malloc(sizeof(u64) * (size_t)total);
    m->levels = levels;
    for (int i = 0; i < n; i++) m->nodes[i] = hash_str(data[i]);
    for (int l = 1; l < levels; l++) {
        const u64 *prev = m->nodes + m->level_start[l - 1];
        int psize = m->level_size[l - 1];
        for (int i = 0; i < m->level_size[l]; i++) {
            u64 left = prev[2 * i], right = 2 * i + 1 < psize ? prev[2 * i + 1] : left;   /* odd node pairs with itself */
            m->nodes[m->level_start[l] + i] = hash_pair(left, right);
        }
    }
}

u64 merkle_root(const MerkleTree *m) { return m->nodes[m->level_start[m->levels - 1]]; }

void merkle_free(MerkleTree *m) { free(m->nodes); free(m->level_start); free(m->level_size); }

/* ================================================================ K-D tree */

void kd_init(KdTree *t) { t->root = NULL; }

static KdNode *kd_ins(KdNode *n, double x, double y, int d) {
    if (!n) { n = calloc(1, sizeof(KdNode)); n->p[0] = x; n->p[1] = y; return n; }
    double v = d == 0 ? x : y;
    if (v < n->p[d]) n->l = kd_ins(n->l, x, y, 1 - d); else n->r = kd_ins(n->r, x, y, 1 - d);
    return n;
}

void kd_insert(KdTree *t, double x, double y) { t->root = kd_ins(t->root, x, y, 0); }

static void kd_near(const KdNode *n, const double q[2], int d, double *best, double out[2]) {
    if (!n) return;
    double dist = hypot(n->p[0] - q[0], n->p[1] - q[1]);
    if (dist < *best) { *best = dist; out[0] = n->p[0]; out[1] = n->p[1]; }
    const KdNode *first = q[d] < n->p[d] ? n->l : n->r;
    const KdNode *second = first == n->l ? n->r : n->l;
    kd_near(first, q, 1 - d, best, out);
    if (fabs(q[d] - n->p[d]) < *best) kd_near(second, q, 1 - d, best, out);   /* the other side might still hold a closer point */
}

void kd_nearest(const KdTree *t, double x, double y, double *out_x, double *out_y) {
    double q[2] = {x, y}, best = DBL_MAX, out[2] = {0, 0};
    kd_near(t->root, q, 0, &best, out);
    *out_x = out[0];
    *out_y = out[1];
}

static void kd_free_rec(KdNode *n) { if (!n) return; kd_free_rec(n->l); kd_free_rec(n->r); free(n); }
void kd_free(KdTree *t) { kd_free_rec(t->root); t->root = NULL; }

/* ================================================================ Quadtree */

QuadTree *qt_new(double x, double y, double size, int cap) {
    QuadTree *q = calloc(1, sizeof(QuadTree));
    q->x = x; q->y = y; q->size = size; q->cap = cap;
    return q;
}

static void qt_split(QuadTree *q) {
    double h = q->size / 2;
    q->kids[0] = qt_new(q->x, q->y, h, q->cap);
    q->kids[1] = qt_new(q->x + h, q->y, h, q->cap);
    q->kids[2] = qt_new(q->x, q->y + h, h, q->cap);
    q->kids[3] = qt_new(q->x + h, q->y + h, h, q->cap);
    q->split = true;
    for (int i = 0; i < q->npts; i++)
        for (int k = 0; k < 4; k++) if (qt_insert(q->kids[k], q->pts[2 * i], q->pts[2 * i + 1])) break;
    q->npts = 0;
}

bool qt_insert(QuadTree *q, double px, double py) {
    if (px < q->x || py < q->y || px >= q->x + q->size || py >= q->y + q->size) return false;
    if (!q->split && q->npts < q->cap) {
        if (q->npts == q->pcap) { q->pcap = q->pcap ? q->pcap * 2 : 4; q->pts = realloc(q->pts, sizeof(double) * 2 * (size_t)q->pcap); }
        q->pts[2 * q->npts] = px;
        q->pts[2 * q->npts + 1] = py;
        q->npts++;
        return true;
    }
    if (!q->split) qt_split(q);
    for (int k = 0; k < 4; k++) if (qt_insert(q->kids[k], px, py)) return true;
    return false;
}

int qt_count(const QuadTree *q, double x1, double y1, double x2, double y2) {
    if (x2 < q->x || y2 < q->y || x1 >= q->x + q->size || y1 >= q->y + q->size) return 0;   /* no overlap: skip the whole branch */
    int c = 0;
    for (int i = 0; i < q->npts; i++) {
        double px = q->pts[2 * i], py = q->pts[2 * i + 1];
        if (px >= x1 && px <= x2 && py >= y1 && py <= y2) c++;
    }
    if (q->split) for (int k = 0; k < 4; k++) c += qt_count(q->kids[k], x1, y1, x2, y2);
    return c;
}

void qt_free(QuadTree *q) {
    if (!q) return;
    for (int k = 0; k < 4; k++) qt_free(q->kids[k]);
    free(q->pts);
    free(q);
}

/* ============================================================ Rollback DSU */

void rdsu_init(RollbackDSU *d, int n) {
    d->n = n;
    d->parent = malloc(sizeof(int) * (size_t)n);
    d->size = malloc(sizeof(int) * (size_t)n);
    for (int i = 0; i < n; i++) { d->parent[i] = i; d->size[i] = 1; }
    d->hist_a = d->hist_b = NULL;
    d->hlen = d->hcap = 0;
}

int rdsu_find(const RollbackDSU *d, int x) {              /* no path compression, so undo is possible */
    while (d->parent[x] != x) x = d->parent[x];
    return x;
}

static void rdsu_push(RollbackDSU *d, int a, int b) {
    if (d->hlen == d->hcap) {
        d->hcap = d->hcap ? d->hcap * 2 : 8;
        d->hist_a = realloc(d->hist_a, sizeof(int) * (size_t)d->hcap);
        d->hist_b = realloc(d->hist_b, sizeof(int) * (size_t)d->hcap);
    }
    d->hist_a[d->hlen] = a;
    d->hist_b[d->hlen] = b;
    d->hlen++;
}

bool rdsu_union(RollbackDSU *d, int a, int b) {
    a = rdsu_find(d, a);
    b = rdsu_find(d, b);
    if (a == b) { rdsu_push(d, -1, -1); return false; }   /* still record it, so rollback stays in step */
    if (d->size[a] < d->size[b]) { int t = a; a = b; b = t; }
    d->parent[b] = a;
    d->size[a] += d->size[b];
    rdsu_push(d, b, a);
    return true;
}

void rdsu_rollback(RollbackDSU *d) {
    if (d->hlen == 0) return;
    d->hlen--;
    int b = d->hist_a[d->hlen], a = d->hist_b[d->hlen];
    if (b == -1) return;
    d->size[a] -= d->size[b];
    d->parent[b] = b;
}

bool rdsu_connected(const RollbackDSU *d, int a, int b) { return rdsu_find(d, a) == rdsu_find(d, b); }

void rdsu_free(RollbackDSU *d) { free(d->parent); free(d->size); free(d->hist_a); free(d->hist_b); }

/* ============================================================ Weighted DSU */

void wdsu_init(WeightedDSU *d, int n) {
    d->n = n;
    d->p = malloc(sizeof(int) * (size_t)n);
    d->diff = calloc((size_t)n, sizeof(ll));
    for (int i = 0; i < n; i++) d->p[i] = i;
}

int wdsu_find(WeightedDSU *d, int x) {
    if (d->p[x] == x) return x;
    int parent = d->p[x];
    int r = wdsu_find(d, parent);
    d->diff[x] += d->diff[parent];                         /* path compression keeps the running difference correct */
    d->p[x] = r;
    return r;
}

void wdsu_union(WeightedDSU *d, int a, int b, ll w) {
    int ra = wdsu_find(d, a), rb = wdsu_find(d, b);
    if (ra == rb) return;
    d->p[rb] = ra;
    d->diff[rb] = d->diff[a] + w - d->diff[b];
}

ll wdsu_difference(WeightedDSU *d, int a, int b) {
    wdsu_find(d, a);
    wdsu_find(d, b);
    return d->diff[b] - d->diff[a];
}

void wdsu_free(WeightedDSU *d) { free(d->p); free(d->diff); }

/* ================================================================== Mo's */

static const int *g_mo_q;
static int g_mo_block;
static int cmp_mo(const void *x, const void *y) {
    int qx = *(const int *)x, qy = *(const int *)y;
    int bx = g_mo_q[2 * qx] / g_mo_block, by = g_mo_q[2 * qy] / g_mo_block;
    if (bx != by) return bx - by;
    return (bx & 1) == 0 ? g_mo_q[2 * qx + 1] - g_mo_q[2 * qy + 1] : g_mo_q[2 * qy + 1] - g_mo_q[2 * qx + 1];
}

int *distinct_in_ranges(const int *a, int n, const int *queries, int q) {
    int block = MAX(1, (int)sqrt((double)n));
    int *order = malloc(sizeof(int) * (size_t)q);
    for (int i = 0; i < q; i++) order[i] = i;
    g_mo_q = queries;
    g_mo_block = block;
    qsort(order, (size_t)q, sizeof(int), cmp_mo);
    int mx = 0;
    for (int i = 0; i < n; i++) mx = MAX(mx, a[i]);
    int *cnt = calloc((size_t)mx + 1, sizeof(int)), *ans = malloc(sizeof(int) * (size_t)q);
    int L = 0, R = -1, distinct = 0;
    for (int k = 0; k < q; k++) {
        int qi = order[k], l = queries[2 * qi], r = queries[2 * qi + 1];
        while (L > l) { if (cnt[a[--L]]++ == 0) distinct++; }      /* move the window edges one step at a time */
        while (R < r) { if (cnt[a[++R]]++ == 0) distinct++; }
        while (L < l) { if (--cnt[a[L++]] == 0) distinct--; }
        while (R > r) { if (--cnt[a[R--]] == 0) distinct--; }
        ans[qi] = distinct;
    }
    free(order);
    free(cnt);
    return ans;
}

/* ====================================================== Sqrt decomposition */

void sqrtd_init(SqrtDecomposition *s, const int *src, int n) {
    s->n = n;
    s->a = malloc(sizeof(int) * (size_t)n);
    memcpy(s->a, src, sizeof(int) * (size_t)n);
    s->bs = MAX(1, (int)sqrt((double)n));
    s->nblocks = (n + s->bs - 1) / s->bs;
    s->blocks = calloc((size_t)s->nblocks, sizeof(ll));
    for (int i = 0; i < n; i++) s->blocks[i / s->bs] += s->a[i];
}

void sqrtd_update(SqrtDecomposition *s, int i, int v) {
    s->blocks[i / s->bs] += v - s->a[i];
    s->a[i] = v;
}

ll sqrtd_sum(const SqrtDecomposition *s, int l, int r) {
    ll sum = 0;
    while (l <= r && l % s->bs != 0) sum += s->a[l++];                 /* ragged left edge */
    while (l + s->bs - 1 <= r) { sum += s->blocks[l / s->bs]; l += s->bs; }   /* whole blocks */
    while (l <= r) sum += s->a[l++];                                   /* ragged right edge */
    return sum;
}

void sqrtd_free(SqrtDecomposition *s) { free(s->a); free(s->blocks); }

/* ======================================================= Convex Hull Trick */

void cht_init(ConvexHullTrick *c) { c->m = c->b = NULL; c->len = c->cap = 0; }

static bool cht_bad(const ConvexHullTrick *c, int i1, int i2, ll m3, ll b3) {
    return (double)(b3 - c->b[i1]) * (double)(c->m[i1] - c->m[i2]) <= (double)(c->b[i2] - c->b[i1]) * (double)(c->m[i1] - m3);
}

void cht_add_line(ConvexHullTrick *c, ll m, ll b) {
    while (c->len >= 2 && cht_bad(c, c->len - 2, c->len - 1, m, b)) c->len--;   /* drop lines that are never the minimum */
    if (c->len == c->cap) {
        c->cap = c->cap ? c->cap * 2 : 8;
        c->m = realloc(c->m, sizeof(ll) * (size_t)c->cap);
        c->b = realloc(c->b, sizeof(ll) * (size_t)c->cap);
    }
    c->m[c->len] = m;
    c->b[c->len] = b;
    c->len++;
}

ll cht_query(const ConvexHullTrick *c, ll x) {
    int lo = 0, hi = c->len - 1;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (c->m[mid] * x + c->b[mid] >= c->m[mid + 1] * x + c->b[mid + 1]) lo = mid + 1; else hi = mid;
    }
    return c->m[lo] * x + c->b[lo];
}

void cht_free(ConvexHullTrick *c) { free(c->m); free(c->b); }

/* ================================================== Euler tour, tree helpers */

static void euler_dfs(EulerTour *e, const Graph *g, int u, int p) {
    e->tin[u] = e->timer++;
    for (int i = 0; i < g->adj[u].len; i++) {
        int v = g->adj[u].e[i].to;
        if (v != p) euler_dfs(e, g, v, u);
    }
    e->tout[u] = e->timer++;
}

void euler_init(EulerTour *e, const Graph *tree, int root) {
    e->n = tree->n;
    e->timer = 0;
    e->tin = calloc((size_t)tree->n, sizeof(int));
    e->tout = calloc((size_t)tree->n, sizeof(int));
    euler_dfs(e, tree, root, -1);
}

bool euler_is_ancestor(const EulerTour *e, int v, int u) { return e->tin[v] <= e->tin[u] && e->tout[u] <= e->tout[v]; }

void euler_free(EulerTour *e) { free(e->tin); free(e->tout); }

static int size_dfs(const Graph *g, int u, int p, int *sz) {
    sz[u] = 1;
    for (int i = 0; i < g->adj[u].len; i++) {
        int v = g->adj[u].e[i].to;
        if (v != p) sz[u] += size_dfs(g, v, u, sz);
    }
    return sz[u];
}

int *subtree_sizes(const Graph *tree, int root) {
    int *sz = calloc((size_t)tree->n, sizeof(int));
    size_dfs(tree, root, -1, sz);
    return sz;
}

int tree_diameter_edges(const Graph *tree) {
    int *d0 = g_bfs_distances(tree, 0);
    int far = 0;
    for (int i = 0; i < tree->n; i++) if (d0[i] > d0[far]) far = i;      /* farthest vertex from any start is one end of a diameter */
    int *d1 = g_bfs_distances(tree, far);
    int best = 0;
    for (int i = 0; i < tree->n; i++) best = MAX(best, d1[i]);
    free(d0);
    free(d1);
    return best;
}

int tree_centroid(const Graph *tree) {
    int *sz = subtree_sizes(tree, 0);
    int u = 0, n = tree->n, parent = -1;
    bool moved = true;
    while (moved) {
        moved = false;
        for (int i = 0; i < tree->adj[u].len; i++) {
            int v = tree->adj[u].e[i].to;
            if (v != parent && sz[v] > n / 2) { parent = u; u = v; moved = true; break; }
        }
    }
    free(sz);
    return u;
}

/* ====================================================== Karger's min cut */

int karger_min_cut(int n, const int *edges, int m, int trials, Rng *rng) {
    int best = INT_MAX;
    int *idx = malloc(sizeof(int) * (size_t)m);
    for (int t = 0; t < trials; t++) {
        DSU d;
        dsu_init(&d, n);
        for (int i = 0; i < m; i++) idx[i] = i;
        for (int i = m - 1; i > 0; i--) { int j = rng_range(rng, 0, i); int tmp = idx[i]; idx[i] = idx[j]; idx[j] = tmp; }
        int comps = n;
        for (int k = 0; k < m && comps > 2; k++) {                   /* contract random edges until 2 super-vertices remain */
            int e = idx[k];
            if (dsu_union(&d, edges[2 * e], edges[2 * e + 1])) comps--;
        }
        int cut = 0;
        for (int i = 0; i < m; i++) if (!dsu_connected(&d, edges[2 * i], edges[2 * i + 1])) cut++;
        best = MIN(best, cut);
        dsu_free(&d);
    }
    free(idx);
    return best;
}

/* ============================================================ Optimisation */

int hill_climb(double (*f)(int), int lo, int hi, Rng *rng) {
    int x = rng_range(rng, lo, hi);
    for (;;) {
        int best = x;
        if (x > lo && f(x - 1) > f(best)) best = x - 1;
        if (x < hi && f(x + 1) > f(best)) best = x + 1;
        if (best == x) return x;                                     /* no neighbour is better: stop */
        x = best;
    }
}

double simulated_annealing(double (*f)(double), double start, u64 seed) {
    Rng rng;
    rng_seed(&rng, seed);
    double x = start, best = x, T = 10;
    while (T > 1e-4) {
        double nx = x + (rng_double(&rng) - 0.5) * 2;
        double delta = f(nx) - f(x);
        if (delta < 0 || rng_double(&rng) < exp(-delta / T)) x = nx;   /* sometimes accept a worse move */
        if (f(x) < f(best)) best = x;
        T *= 0.999;
    }
    return best;
}

int vertex_cover_approx(const int *edges, int m, int n, int *cover) {
    bool *in = calloc((size_t)n, sizeof(bool));
    for (int i = 0; i < m; i++) {
        int u = edges[2 * i], v = edges[2 * i + 1];
        if (!in[u] && !in[v]) { in[u] = true; in[v] = true; }        /* take both ends of any uncovered edge */
    }
    int k = 0;
    for (int i = 0; i < n; i++) if (in[i]) cover[k++] = i;
    free(in);
    return k;
}

int set_cover_greedy(const int *universe, int nu, const IntLists *sets, int *chosen) {
    bool *left = malloc(sizeof(bool) * (size_t)nu);
    for (int i = 0; i < nu; i++) left[i] = true;
    int remaining = nu, k = 0;
    while (remaining > 0) {
        int best_i = -1, best_gain = 0;
        for (int i = 0; i < sets->len; i++) {
            int gain = 0;
            for (int j = 0; j < sets->items[i].len; j++)
                for (int u = 0; u < nu; u++) if (left[u] && universe[u] == sets->items[i].data[j]) gain++;
            if (gain > best_gain) { best_gain = gain; best_i = i; }
        }
        if (best_i < 0) break;
        chosen[k++] = best_i;
        for (int j = 0; j < sets->items[best_i].len; j++)
            for (int u = 0; u < nu; u++)
                if (left[u] && universe[u] == sets->items[best_i].data[j]) { left[u] = false; remaining--; }
    }
    free(left);
    return k;
}
