#ifndef DSA_GRAPHS_H
#define DSA_GRAPHS_H

/* Graph data structure and algorithms. Vertices are 0..n-1.
 * Functions that return an `ll *` / `int *` / `bool *` give you a malloc'd array: free() it.
 * Functions that fill an IntVec append to it (call iv_init first, iv_free after).
 * Grids are stored flat: cell (r, c) is grid[r * cols + c]. */

#include "common.h"
#include "trees.h"

typedef struct { int from, to; ll w; } Edge;
typedef struct { Edge *e; int len, cap; } EdgeVec;

typedef struct {
    int n;
    bool directed;
    EdgeVec *adj;     /* adjacency list: adj[u] = edges leaving u */
    EdgeVec edges;    /* edge list: every edge once, as it was added */
} Graph;

void graph_init(Graph *g, int n, bool directed);
void graph_add_edge(Graph *g, int u, int v, ll w);
ll *graph_adjacency_matrix(const Graph *g);          /* n*n, INF where no edge, 0 on the diagonal */
void graph_free(Graph *g);

/* traversals */
void g_bfs(const Graph *g, int s, IntVec *order);
void g_dfs_recursive(const Graph *g, int s, IntVec *order);
void g_dfs_iterative(const Graph *g, int s, IntVec *order);
int *g_bfs_distances(const Graph *g, int s);                         /* -1 = unreachable */
int *g_multi_source_bfs(const Graph *g, const int *sources, int k);
ll *g_zero_one_bfs(const Graph *g, int s);
int g_flood_fill(int *grid, int rows, int cols, int r, int c, int new_color); /* returns region size */
int g_count_islands(const int *grid, int rows, int cols);
int g_connected_components(const Graph *g);

/* cycles */
bool g_has_cycle_undirected(const Graph *g);
bool g_has_cycle_directed(const Graph *g);

/* shortest paths */
ll *g_dijkstra(const Graph *g, int s);
void g_shortest_path(const Graph *g, int s, int t, IntVec *path);    /* empty if unreachable */
ll *g_bellman_ford(const Graph *g, int s);                           /* NULL if negative cycle */
ll *g_floyd_warshall(const Graph *g);                                /* n*n matrix */
ll *g_dag_shortest_path(const Graph *g, int s);
int g_astar_grid(const int *grid, int rows, int cols, int sr, int sc, int tr, int tc);

/* topological sort */
void g_topo_sort_kahn(const Graph *g, IntVec *out);                  /* empty if cycle */
void g_topo_sort_dfs(const Graph *g, IntVec *out);

/* minimum spanning tree */
ll g_kruskal(const Graph *g);
ll g_prim(const Graph *g);

/* connectivity */
int *g_kosaraju_scc(const Graph *g);                                 /* component id per vertex */
int g_scc_count(const int *comp, int n);
void g_bridges(const Graph *g, IntVec *out);                         /* flat pairs: u0,v0,u1,v1,... */
void g_articulation_points(const Graph *g, IntVec *out);             /* ascending */
bool g_is_bipartite(const Graph *g);

/* flow, matching, euler, colouring, closure */
ll g_max_flow(const ll *capacity, int n, int s, int t);              /* capacity is n*n */
int g_bipartite_matching(const IntLists *adj, int right_size);
void g_eulerian_path(const Graph *g, IntVec *out);                   /* empty if none */
int *g_greedy_coloring(const Graph *g);
bool *g_transitive_closure(const Graph *g);                          /* n*n */

#endif
