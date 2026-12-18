#include "graphs.h"

/* ------------------------------------------------------------ Graph basics */

static void ev_push(EdgeVec *v, Edge e) {
    if (v->len == v->cap) {
        v->cap = v->cap ? v->cap * 2 : 4;
        v->e = realloc(v->e, sizeof(Edge) * (size_t)v->cap);
    }
    v->e[v->len++] = e;
}

void graph_init(Graph *g, int n, bool directed) {
    g->n = n;
    g->directed = directed;
    g->adj = calloc((size_t)n, sizeof(EdgeVec));
    g->edges.e = NULL;
    g->edges.len = g->edges.cap = 0;
}

void graph_add_edge(Graph *g, int u, int v, ll w) {
    Edge fwd = {u, v, w};
    ev_push(&g->adj[u], fwd);
    ev_push(&g->edges, fwd);
    if (!g->directed) {
        Edge back = {v, u, w};
        ev_push(&g->adj[v], back);
    }
}

ll *graph_adjacency_matrix(const Graph *g) {
    int n = g->n;
    ll *m = malloc(sizeof(ll) * (size_t)n * (size_t)n);
    for (int i = 0; i < n * n; i++) m[i] = INF;
    for (int i = 0; i < n; i++) m[i * n + i] = 0;
    for (int i = 0; i < g->edges.len; i++) {
        Edge e = g->edges.e[i];
        m[e.from * n + e.to] = MIN(m[e.from * n + e.to], e.w);
        if (!g->directed) m[e.to * n + e.from] = MIN(m[e.to * n + e.from], e.w);
    }
    return m;
}

void graph_free(Graph *g) {
    for (int i = 0; i < g->n; i++) free(g->adj[i].e);
    free(g->adj);
    free(g->edges.e);
    g->adj = NULL;
    g->edges.e = NULL;
    g->n = 0;
}

/* ------------------------------------------------------------- Traversals */

void g_bfs(const Graph *g, int s, IntVec *order) {
    bool *seen = calloc((size_t)g->n, sizeof(bool));
    int *q = malloc(sizeof(int) * (size_t)g->n);
    int head = 0, tail = 0;
    q[tail++] = s;
    seen[s] = true;
    while (head < tail) {
        int u = q[head++];
        iv_push(order, u);
        for (int i = 0; i < g->adj[u].len; i++) {
            int v = g->adj[u].e[i].to;
            if (!seen[v]) { seen[v] = true; q[tail++] = v; }
        }
    }
    free(seen);
    free(q);
}

static void dfs_rec(const Graph *g, int u, bool *seen, IntVec *order) {
    seen[u] = true;
    if (order) iv_push(order, u);
    for (int i = 0; i < g->adj[u].len; i++) {
        int v = g->adj[u].e[i].to;
        if (!seen[v]) dfs_rec(g, v, seen, order);
    }
}

void g_dfs_recursive(const Graph *g, int s, IntVec *order) {
    bool *seen = calloc((size_t)g->n, sizeof(bool));
    dfs_rec(g, s, seen, order);
    free(seen);
}

void g_dfs_iterative(const Graph *g, int s, IntVec *order) {
    bool *seen = calloc((size_t)g->n, sizeof(bool));
    IntVec st;
    iv_init(&st);
    iv_push(&st, s);
    while (st.len > 0) {
        int u = iv_pop(&st);
        if (seen[u]) continue;
        seen[u] = true;
        iv_push(order, u);
        for (int i = g->adj[u].len - 1; i >= 0; i--) {   /* reverse so the visit order matches the recursive one */
            int v = g->adj[u].e[i].to;
            if (!seen[v]) iv_push(&st, v);
        }
    }
    iv_free(&st);
    free(seen);
}

static int *bfs_from(const Graph *g, const int *sources, int k) {
    int *d = malloc(sizeof(int) * (size_t)g->n);
    int *q = malloc(sizeof(int) * (size_t)g->n);
    int head = 0, tail = 0;
    for (int i = 0; i < g->n; i++) d[i] = -1;
    for (int i = 0; i < k; i++) {
        if (d[sources[i]] == -1) { d[sources[i]] = 0; q[tail++] = sources[i]; }
    }
    while (head < tail) {
        int u = q[head++];
        for (int i = 0; i < g->adj[u].len; i++) {
            int v = g->adj[u].e[i].to;
            if (d[v] < 0) { d[v] = d[u] + 1; q[tail++] = v; }
        }
    }
    free(q);
    return d;
}

int *g_bfs_distances(const Graph *g, int s) { return bfs_from(g, &s, 1); }
int *g_multi_source_bfs(const Graph *g, const int *sources, int k) { return bfs_from(g, sources, k); }

/* 0-1 BFS: weights must be 0 or 1. The deque is a circular buffer. */
ll *g_zero_one_bfs(const Graph *g, int s) {
    ll *d = malloc(sizeof(ll) * (size_t)g->n);
    for (int i = 0; i < g->n; i++) d[i] = INF;
    int cap = g->edges.len * 2 + g->n + 4;
    int *dq = malloc(sizeof(int) * (size_t)cap);
    int head = 0, count = 0;
    d[s] = 0;
    dq[head] = s;
    count = 1;
    while (count > 0) {
        int u = dq[head];
        head = (head + 1) % cap;
        count--;
        for (int i = 0; i < g->adj[u].len; i++) {
            Edge e = g->adj[u].e[i];
            if (d[u] + e.w < d[e.to]) {
                d[e.to] = d[u] + e.w;
                if (count >= cap) break;              /* cannot happen: cap > total pushes */
                if (e.w == 0) { head = (head + cap - 1) % cap; dq[head] = e.to; }
                else { dq[(head + count) % cap] = e.to; }
                count++;
            }
        }
    }
    free(dq);
    return d;
}

int g_flood_fill(int *grid, int rows, int cols, int r, int c, int new_color) {
    int old = grid[r * cols + c];
    if (old == new_color) return 0;
    int count = 0;
    IntVec st;
    iv_init(&st);
    iv_push(&st, r * cols + c);
    while (st.len > 0) {
        int p = iv_pop(&st);
        int y = p / cols, x = p % cols;
        if (grid[y * cols + x] != old) continue;
        grid[y * cols + x] = new_color;
        count++;
        if (y + 1 < rows) iv_push(&st, (y + 1) * cols + x);
        if (y > 0) iv_push(&st, (y - 1) * cols + x);
        if (x + 1 < cols) iv_push(&st, y * cols + x + 1);
        if (x > 0) iv_push(&st, y * cols + x - 1);
    }
    iv_free(&st);
    return count;
}

int g_count_islands(const int *grid, int rows, int cols) {
    int *copy = malloc(sizeof(int) * (size_t)rows * (size_t)cols);
    memcpy(copy, grid, sizeof(int) * (size_t)rows * (size_t)cols);
    int n = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (copy[i * cols + j] == 1) { g_flood_fill(copy, rows, cols, i, j, 2); n++; }
    free(copy);
    return n;
}

int g_connected_components(const Graph *g) {
    bool *seen = calloc((size_t)g->n, sizeof(bool));
    int c = 0;
    for (int i = 0; i < g->n; i++)
        if (!seen[i]) { c++; dfs_rec(g, i, seen, NULL); }
    free(seen);
    return c;
}

/* ------------------------------------------------------- Cycle detection */

static bool cyc_u(const Graph *g, int u, int parent, bool *seen) {
    seen[u] = true;
    for (int i = 0; i < g->adj[u].len; i++) {
        int v = g->adj[u].e[i].to;
        if (!seen[v]) { if (cyc_u(g, v, u, seen)) return true; }
        else if (v != parent) return true;
    }
    return false;
}

bool g_has_cycle_undirected(const Graph *g) {
    bool *seen = calloc((size_t)g->n, sizeof(bool));
    bool found = false;
    for (int i = 0; i < g->n && !found; i++)
        if (!seen[i] && cyc_u(g, i, -1, seen)) found = true;
    free(seen);
    return found;
}

static bool cyc_d(const Graph *g, int u, int *color) {
    color[u] = 1;
    for (int i = 0; i < g->adj[u].len; i++) {
        int v = g->adj[u].e[i].to;
        if (color[v] == 1) return true;
        if (color[v] == 0 && cyc_d(g, v, color)) return true;
    }
    color[u] = 2;
    return false;
}

bool g_has_cycle_directed(const Graph *g) {
    int *color = calloc((size_t)g->n, sizeof(int));
    bool found = false;
    for (int i = 0; i < g->n && !found; i++)
        if (color[i] == 0 && cyc_d(g, i, color)) found = true;
    free(color);
    return found;
}

/* --------------------------------------------------------- Shortest paths */

static ll *dijkstra_impl(const Graph *g, int s, int *prev) {
    ll *d = malloc(sizeof(ll) * (size_t)g->n);
    for (int i = 0; i < g->n; i++) d[i] = INF;
    Heap pq;
    heap_init(&pq);
    d[s] = 0;
    heap_push(&pq, 0, s, 0);
    HeapItem t;
    while (heap_pop(&pq, &t)) {
        int u = (int)t.a;
        if (t.key > d[u]) continue;                   /* stale entry */
        for (int i = 0; i < g->adj[u].len; i++) {
            Edge e = g->adj[u].e[i];
            if (d[u] + e.w < d[e.to]) {
                d[e.to] = d[u] + e.w;
                if (prev) prev[e.to] = u;
                heap_push(&pq, d[e.to], e.to, 0);
            }
        }
    }
    heap_free(&pq);
    return d;
}

ll *g_dijkstra(const Graph *g, int s) { return dijkstra_impl(g, s, NULL); }

void g_shortest_path(const Graph *g, int s, int t, IntVec *path) {
    int *prev = malloc(sizeof(int) * (size_t)g->n);
    for (int i = 0; i < g->n; i++) prev[i] = -1;
    ll *d = dijkstra_impl(g, s, prev);
    if (d[t] < INF) {
        for (int v = t; v != -1; v = prev[v]) iv_push(path, v);
        for (int i = 0, j = path->len - 1; i < j; i++, j--) {   /* built backwards: reverse it */
            int tmp = path->data[i]; path->data[i] = path->data[j]; path->data[j] = tmp;
        }
    }
    free(prev);
    free(d);
}

ll *g_bellman_ford(const Graph *g, int s) {
    ll *d = malloc(sizeof(ll) * (size_t)g->n);
    for (int i = 0; i < g->n; i++) d[i] = INF;
    d[s] = 0;
    for (int i = 0; i < g->n - 1; i++) {
        bool changed = false;
        for (int k = 0; k < g->edges.len; k++) {
            Edge e = g->edges.e[k];
            if (d[e.from] < INF && d[e.from] + e.w < d[e.to]) { d[e.to] = d[e.from] + e.w; changed = true; }
            if (!g->directed && d[e.to] < INF && d[e.to] + e.w < d[e.from]) { d[e.from] = d[e.to] + e.w; changed = true; }
        }
        if (!changed) break;
    }
    for (int k = 0; k < g->edges.len; k++) {
        Edge e = g->edges.e[k];
        bool bad = (d[e.from] < INF && d[e.from] + e.w < d[e.to]) ||
                   (!g->directed && d[e.to] < INF && d[e.to] + e.w < d[e.from]);
        if (bad) { free(d); return NULL; }
    }
    return d;
}

ll *g_floyd_warshall(const Graph *g) {
    int n = g->n;
    ll *d = graph_adjacency_matrix(g);
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (d[i * n + k] < INF && d[k * n + j] < INF && d[i * n + k] + d[k * n + j] < d[i * n + j])
                    d[i * n + j] = d[i * n + k] + d[k * n + j];
    return d;
}

ll *g_dag_shortest_path(const Graph *g, int s) {
    IntVec order;
    iv_init(&order);
    g_topo_sort_dfs(g, &order);
    ll *d = malloc(sizeof(ll) * (size_t)g->n);
    for (int i = 0; i < g->n; i++) d[i] = INF;
    d[s] = 0;
    for (int k = 0; k < order.len; k++) {
        int u = order.data[k];
        if (d[u] >= INF) continue;
        for (int i = 0; i < g->adj[u].len; i++) {
            Edge e = g->adj[u].e[i];
            d[e.to] = MIN(d[e.to], d[u] + e.w);
        }
    }
    iv_free(&order);
    return d;
}

int g_astar_grid(const int *grid, int rows, int cols, int sr, int sc, int tr, int tc) {
    if (grid[sr * cols + sc] == 1 || grid[tr * cols + tc] == 1) return -1;
    int *best = malloc(sizeof(int) * (size_t)rows * (size_t)cols);
    for (int i = 0; i < rows * cols; i++) best[i] = INT_MAX;
    Heap pq;
    heap_init(&pq);
    best[sr * cols + sc] = 0;
    heap_push(&pq, abs(sr - tr) + abs(sc - tc), 0, sr * cols + sc);   /* key = f, a = g, b = cell */
    static const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
    int result = -1;
    HeapItem t;
    while (heap_pop(&pq, &t)) {
        int cr = (int)(t.b / cols), cc = (int)(t.b % cols);
        int gcost = (int)t.a;
        if (cr == tr && cc == tc) { result = gcost; break; }
        if (gcost > best[cr * cols + cc]) continue;
        for (int k = 0; k < 4; k++) {
            int nr = cr + dr[k], nc = cc + dc[k];
            if (nr < 0 || nc < 0 || nr >= rows || nc >= cols || grid[nr * cols + nc] == 1) continue;
            int ng = gcost + 1;
            if (ng < best[nr * cols + nc]) {
                best[nr * cols + nc] = ng;
                heap_push(&pq, ng + abs(nr - tr) + abs(nc - tc), ng, nr * cols + nc);
            }
        }
    }
    heap_free(&pq);
    free(best);
    return result;
}

/* ----------------------------------------------------- Topological sort */

void g_topo_sort_kahn(const Graph *g, IntVec *out) {
    int *indeg = calloc((size_t)g->n, sizeof(int));
    for (int i = 0; i < g->edges.len; i++) indeg[g->edges.e[i].to]++;
    int *q = malloc(sizeof(int) * (size_t)g->n);
    int head = 0, tail = 0;
    for (int i = 0; i < g->n; i++) if (indeg[i] == 0) q[tail++] = i;
    while (head < tail) {
        int u = q[head++];
        for (int i = 0; i < g->adj[u].len; i++) {
            int v = g->adj[u].e[i].to;
            if (--indeg[v] == 0) q[tail++] = v;
        }
    }
    if (tail == g->n) for (int i = 0; i < tail; i++) iv_push(out, q[i]);
    free(indeg);
    free(q);
}

/* appends vertices in finishing order (post-order) */
static void post_order(const Graph *g, int u, bool *seen, IntVec *post) {
    seen[u] = true;
    for (int i = 0; i < g->adj[u].len; i++) {
        int v = g->adj[u].e[i].to;
        if (!seen[v]) post_order(g, v, seen, post);
    }
    iv_push(post, u);
}

static void reverse_ints(int *a, int n) {
    for (int i = 0, j = n - 1; i < j; i++, j--) { int t = a[i]; a[i] = a[j]; a[j] = t; }
}

void g_topo_sort_dfs(const Graph *g, IntVec *out) {
    bool *seen = calloc((size_t)g->n, sizeof(bool));
    int start = out->len;
    for (int i = 0; i < g->n; i++) if (!seen[i]) post_order(g, i, seen, out);
    reverse_ints(out->data + start, out->len - start);   /* reverse post-order = topological order */
    free(seen);
}

/* ------------------------------------------------ Minimum spanning tree */

static int cmp_edge_w(const void *a, const void *b) {
    ll x = ((const Edge *)a)->w, y = ((const Edge *)b)->w;
    return (x > y) - (x < y);
}

ll g_kruskal(const Graph *g) {
    int m = g->edges.len;
    Edge *sorted = malloc(sizeof(Edge) * (size_t)(m > 0 ? m : 1));
    if (m > 0) memcpy(sorted, g->edges.e, sizeof(Edge) * (size_t)m);
    qsort(sorted, (size_t)m, sizeof(Edge), cmp_edge_w);
    DSU dsu;
    dsu_init(&dsu, g->n);
    ll total = 0;
    for (int i = 0; i < m; i++)
        if (dsu_union(&dsu, sorted[i].from, sorted[i].to)) total += sorted[i].w;
    dsu_free(&dsu);
    free(sorted);
    return total;
}

ll g_prim(const Graph *g) {
    bool *in = calloc((size_t)g->n, sizeof(bool));
    Heap pq;
    heap_init(&pq);
    heap_push(&pq, 0, 0, 0);
    ll total = 0;
    HeapItem t;
    while (heap_pop(&pq, &t)) {
        int u = (int)t.a;
        if (in[u]) continue;
        in[u] = true;
        total += t.key;
        for (int i = 0; i < g->adj[u].len; i++) {
            Edge e = g->adj[u].e[i];
            if (!in[e.to]) heap_push(&pq, e.w, e.to, 0);
        }
    }
    heap_free(&pq);
    free(in);
    return total;
}

/* -------------------------------------------------------- Connectivity */

int *g_kosaraju_scc(const Graph *g) {
    int n = g->n;
    bool *seen = calloc((size_t)n, sizeof(bool));
    IntVec order;
    iv_init(&order);
    for (int i = 0; i < n; i++) if (!seen[i]) post_order(g, i, seen, &order);
    reverse_ints(order.data, order.len);                 /* decreasing finish time */

    Graph rev;
    graph_init(&rev, n, true);
    for (int i = 0; i < g->edges.len; i++) graph_add_edge(&rev, g->edges.e[i].to, g->edges.e[i].from, 1);

    int *comp = malloc(sizeof(int) * (size_t)n);
    for (int i = 0; i < n; i++) comp[i] = -1;
    int c = 0;
    IntVec st;
    iv_init(&st);
    for (int k = 0; k < order.len; k++) {
        int s = order.data[k];
        if (comp[s] != -1) continue;
        iv_push(&st, s);
        comp[s] = c;
        while (st.len > 0) {
            int u = iv_pop(&st);
            for (int i = 0; i < rev.adj[u].len; i++) {
                int v = rev.adj[u].e[i].to;
                if (comp[v] == -1) { comp[v] = c; iv_push(&st, v); }
            }
        }
        c++;
    }
    iv_free(&st);
    iv_free(&order);
    graph_free(&rev);
    free(seen);
    return comp;
}

int g_scc_count(const int *comp, int n) {
    int m = -1;
    for (int i = 0; i < n; i++) m = MAX(m, comp[i]);
    return m + 1;
}

typedef struct { int *tin, *low; int timer; IntVec *out; bool *is_ap; } LowLink;

static void bridge_dfs(const Graph *g, int u, int p, LowLink *L) {
    L->tin[u] = L->low[u] = L->timer++;
    for (int i = 0; i < g->adj[u].len; i++) {
        int v = g->adj[u].e[i].to;
        if (v == p) continue;
        if (L->tin[v] != -1) L->low[u] = MIN(L->low[u], L->tin[v]);
        else {
            bridge_dfs(g, v, u, L);
            L->low[u] = MIN(L->low[u], L->low[v]);
            if (L->low[v] > L->tin[u]) { iv_push(L->out, u); iv_push(L->out, v); }
        }
    }
}

void g_bridges(const Graph *g, IntVec *out) {
    LowLink L = { malloc(sizeof(int) * (size_t)g->n), malloc(sizeof(int) * (size_t)g->n), 0, out, NULL };
    for (int i = 0; i < g->n; i++) L.tin[i] = -1;
    for (int i = 0; i < g->n; i++) if (L.tin[i] == -1) bridge_dfs(g, i, -1, &L);
    free(L.tin);
    free(L.low);
}

static void ap_dfs(const Graph *g, int u, int p, LowLink *L) {
    L->tin[u] = L->low[u] = L->timer++;
    int children = 0;
    for (int i = 0; i < g->adj[u].len; i++) {
        int v = g->adj[u].e[i].to;
        if (v == p) continue;
        if (L->tin[v] != -1) L->low[u] = MIN(L->low[u], L->tin[v]);
        else {
            ap_dfs(g, v, u, L);
            L->low[u] = MIN(L->low[u], L->low[v]);
            if (L->low[v] >= L->tin[u] && p != -1) L->is_ap[u] = true;
            children++;
        }
    }
    if (p == -1 && children > 1) L->is_ap[u] = true;
}

void g_articulation_points(const Graph *g, IntVec *out) {
    LowLink L = { malloc(sizeof(int) * (size_t)g->n), malloc(sizeof(int) * (size_t)g->n), 0, out,
                  calloc((size_t)g->n, sizeof(bool)) };
    for (int i = 0; i < g->n; i++) L.tin[i] = -1;
    for (int i = 0; i < g->n; i++) if (L.tin[i] == -1) ap_dfs(g, i, -1, &L);
    for (int i = 0; i < g->n; i++) if (L.is_ap[i]) iv_push(out, i);   /* ascending order */
    free(L.tin);
    free(L.low);
    free(L.is_ap);
}

bool g_is_bipartite(const Graph *g) {
    int *color = malloc(sizeof(int) * (size_t)g->n);
    int *q = malloc(sizeof(int) * (size_t)g->n);
    for (int i = 0; i < g->n; i++) color[i] = -1;
    bool ok = true;
    for (int s = 0; s < g->n && ok; s++) {
        if (color[s] != -1) continue;
        int head = 0, tail = 0;
        q[tail++] = s;
        color[s] = 0;
        while (head < tail && ok) {
            int u = q[head++];
            for (int i = 0; i < g->adj[u].len; i++) {
                int v = g->adj[u].e[i].to;
                if (color[v] == -1) { color[v] = 1 - color[u]; q[tail++] = v; }
                else if (color[v] == color[u]) { ok = false; break; }
            }
        }
    }
    free(color);
    free(q);
    return ok;
}

/* -------------------------------------------------------- Network flow */

ll g_max_flow(const ll *capacity, int n, int s, int t) {
    ll *res = malloc(sizeof(ll) * (size_t)n * (size_t)n);
    memcpy(res, capacity, sizeof(ll) * (size_t)n * (size_t)n);
    int *prev = malloc(sizeof(int) * (size_t)n);
    int *q = malloc(sizeof(int) * (size_t)n);
    ll flow = 0;
    for (;;) {
        for (int i = 0; i < n; i++) prev[i] = -1;
        prev[s] = s;
        int head = 0, tail = 0;
        q[tail++] = s;
        while (head < tail && prev[t] == -1) {
            int u = q[head++];
            for (int v = 0; v < n; v++)
                if (prev[v] == -1 && res[u * n + v] > 0) { prev[v] = u; q[tail++] = v; }
        }
        if (prev[t] == -1) break;
        ll push = LLONG_MAX;
        for (int v = t; v != s; v = prev[v]) push = MIN(push, res[prev[v] * n + v]);
        for (int v = t; v != s; v = prev[v]) { res[prev[v] * n + v] -= push; res[v * n + prev[v]] += push; }
        flow += push;
    }
    free(res);
    free(prev);
    free(q);
    return flow;
}

static bool augment(const IntLists *adj, int u, bool *seen, int *match_r) {
    const IntVec *list = &adj->items[u];
    for (int i = 0; i < list->len; i++) {
        int v = list->data[i];
        if (seen[v]) continue;
        seen[v] = true;
        if (match_r[v] == -1 || augment(adj, match_r[v], seen, match_r)) { match_r[v] = u; return true; }
    }
    return false;
}

int g_bipartite_matching(const IntLists *adj, int right_size) {
    int *match_r = malloc(sizeof(int) * (size_t)right_size);
    bool *seen = malloc(sizeof(bool) * (size_t)right_size);
    for (int i = 0; i < right_size; i++) match_r[i] = -1;
    int result = 0;
    for (int u = 0; u < adj->len; u++) {
        memset(seen, 0, sizeof(bool) * (size_t)right_size);
        if (augment(adj, u, seen, match_r)) result++;
    }
    free(match_r);
    free(seen);
    return result;
}

/* ---------------------------------------------- Euler path (Hierholzer) */

void g_eulerian_path(const Graph *g, IntVec *out) {
    int odd = 0, start = 0;
    for (int i = 0; i < g->n; i++) if (g->adj[i].len % 2 == 1) { odd++; start = i; }
    if (odd != 0 && odd != 2) return;
    if (odd == 0) for (int i = 0; i < g->n; i++) if (g->adj[i].len > 0) { start = i; break; }

    int m = g->edges.len;
    /* a[u] holds (to, edge id) pairs; the edge id is stored in Edge.w */
    EdgeVec *a = calloc((size_t)g->n, sizeof(EdgeVec));
    for (int id = 0; id < m; id++) {
        Edge e = g->edges.e[id];
        Edge fwd = {e.from, e.to, id}, back = {e.to, e.from, id};
        ev_push(&a[e.from], fwd);
        ev_push(&a[e.to], back);
    }
    bool *used = calloc((size_t)(m > 0 ? m : 1), sizeof(bool));
    int *ptr = calloc((size_t)g->n, sizeof(int));
    IntVec st, path;
    iv_init(&st);
    iv_init(&path);
    iv_push(&st, start);
    while (st.len > 0) {
        int u = st.data[st.len - 1];
        int p = ptr[u];
        while (p < a[u].len && used[a[u].e[p].w]) p++;
        ptr[u] = p;
        if (p == a[u].len) iv_push(&path, iv_pop(&st));
        else { used[a[u].e[p].w] = true; iv_push(&st, a[u].e[p].to); }
    }
    if (path.len == m + 1) {
        for (int i = path.len - 1; i >= 0; i--) iv_push(out, path.data[i]);   /* popped order is reversed */
    }
    iv_free(&st);
    iv_free(&path);
    for (int i = 0; i < g->n; i++) free(a[i].e);
    free(a);
    free(used);
    free(ptr);
}

/* ------------------------------------------------------ Graph colouring */

int *g_greedy_coloring(const Graph *g) {
    int *color = malloc(sizeof(int) * (size_t)g->n);
    for (int i = 0; i < g->n; i++) color[i] = -1;
    bool *used = malloc(sizeof(bool) * (size_t)(g->n + 1));
    for (int u = 0; u < g->n; u++) {
        memset(used, 0, sizeof(bool) * (size_t)(g->n + 1));
        for (int i = 0; i < g->adj[u].len; i++) {
            int c = color[g->adj[u].e[i].to];
            if (c >= 0) used[c] = true;
        }
        int c = 0;
        while (used[c]) c++;
        color[u] = c;
    }
    free(used);
    return color;
}

/* ---------------------------------------------------- Transitive closure */

bool *g_transitive_closure(const Graph *g) {
    int n = g->n;
    bool *r = calloc((size_t)n * (size_t)n, sizeof(bool));
    for (int i = 0; i < n; i++) r[i * n + i] = true;
    for (int i = 0; i < g->edges.len; i++) {
        Edge e = g->edges.e[i];
        r[e.from * n + e.to] = true;
        if (!g->directed) r[e.to * n + e.from] = true;
    }
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            if (r[i * n + k])
                for (int j = 0; j < n; j++)
                    if (r[k * n + j]) r[i * n + j] = true;
    return r;
}
