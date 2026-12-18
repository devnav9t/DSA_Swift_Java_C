package dsa;

import java.util.*;

/**
 * Graph data structures and algorithms. Vertices are 0..n-1.
 */
public final class Graphs {
    private Graphs() {}

    public static final long INF = Long.MAX_VALUE / 4;

    public static class Edge {
        public final int from, to; public final long w;
        public Edge(int from, int to, long w) { this.from = from; this.to = to; this.w = w; }
    }

    /** Graph stored as an adjacency list (also offers matrix and edge-list views). */
    public static class Graph {
        public final int n; public final boolean directed;
        public final List<List<Edge>> adj = new ArrayList<>();
        public final List<Edge> edges = new ArrayList<>();

        public Graph(int n, boolean directed) {
            this.n = n; this.directed = directed;
            for (int i = 0; i < n; i++) adj.add(new ArrayList<>());
        }
        public void addEdge(int u, int v) { addEdge(u, v, 1); }
        public void addEdge(int u, int v, long w) {
            adj.get(u).add(new Edge(u, v, w));
            edges.add(new Edge(u, v, w));
            if (!directed) adj.get(v).add(new Edge(v, u, w));
        }
        public long[][] toAdjacencyMatrix() {
            long[][] m = new long[n][n];
            for (long[] r : m) Arrays.fill(r, INF);
            for (int i = 0; i < n; i++) m[i][i] = 0;
            for (Edge e : edges) { m[e.from][e.to] = Math.min(m[e.from][e.to], e.w); if (!directed) m[e.to][e.from] = Math.min(m[e.to][e.from], e.w); }
            return m;
        }
    }

    // --------------------------------------------------------------- Traversals

    public static List<Integer> bfs(Graph g, int s) {
        List<Integer> order = new ArrayList<>();
        boolean[] seen = new boolean[g.n];
        Queue<Integer> q = new ArrayDeque<>();
        q.add(s); seen[s] = true;
        while (!q.isEmpty()) {
            int u = q.poll(); order.add(u);
            for (Edge e : g.adj.get(u)) if (!seen[e.to]) { seen[e.to] = true; q.add(e.to); }
        }
        return order;
    }

    public static List<Integer> dfsRecursive(Graph g, int s) {
        List<Integer> order = new ArrayList<>();
        dfs(g, s, new boolean[g.n], order);
        return order;
    }
    private static void dfs(Graph g, int u, boolean[] seen, List<Integer> order) {
        seen[u] = true; order.add(u);
        for (Edge e : g.adj.get(u)) if (!seen[e.to]) dfs(g, e.to, seen, order);
    }

    public static List<Integer> dfsIterative(Graph g, int s) {
        List<Integer> order = new ArrayList<>();
        boolean[] seen = new boolean[g.n];
        Deque<Integer> st = new ArrayDeque<>();
        st.push(s);
        while (!st.isEmpty()) {
            int u = st.pop();
            if (seen[u]) continue;
            seen[u] = true; order.add(u);
            List<Edge> out = g.adj.get(u);
            for (int i = out.size() - 1; i >= 0; i--) if (!seen[out.get(i).to]) st.push(out.get(i).to); // keep same order as recursive
        }
        return order;
    }

    /** Shortest path (edge count) from s to every vertex; -1 if unreachable. */
    public static int[] bfsDistances(Graph g, int s) {
        int[] d = new int[g.n]; Arrays.fill(d, -1);
        Queue<Integer> q = new ArrayDeque<>();
        d[s] = 0; q.add(s);
        while (!q.isEmpty()) { int u = q.poll(); for (Edge e : g.adj.get(u)) if (d[e.to] < 0) { d[e.to] = d[u] + 1; q.add(e.to); } }
        return d;
    }

    /** Multi-source BFS. */
    public static int[] multiSourceBfs(Graph g, int[] sources) {
        int[] d = new int[g.n]; Arrays.fill(d, -1);
        Queue<Integer> q = new ArrayDeque<>();
        for (int s : sources) { d[s] = 0; q.add(s); }
        while (!q.isEmpty()) { int u = q.poll(); for (Edge e : g.adj.get(u)) if (d[e.to] < 0) { d[e.to] = d[u] + 1; q.add(e.to); } }
        return d;
    }

    /** 0-1 BFS: edge weights must be 0 or 1. Uses a deque. */
    public static long[] zeroOneBfs(Graph g, int s) {
        long[] d = new long[g.n]; Arrays.fill(d, INF);
        Deque<Integer> dq = new ArrayDeque<>();
        d[s] = 0; dq.add(s);
        while (!dq.isEmpty()) {
            int u = dq.pollFirst();
            for (Edge e : g.adj.get(u)) if (d[u] + e.w < d[e.to]) {
                d[e.to] = d[u] + e.w;
                if (e.w == 0) dq.addFirst(e.to); else dq.addLast(e.to);
            }
        }
        return d;
    }

    /** Flood fill on a grid: recolours the connected region and returns its size. */
    public static int floodFill(int[][] grid, int r, int c, int newColor) {
        int old = grid[r][c];
        if (old == newColor) return 0;
        int count = 0;
        Deque<int[]> st = new ArrayDeque<>();
        st.push(new int[]{r, c});
        while (!st.isEmpty()) {
            int[] p = st.pop();
            int y = p[0], x = p[1];
            if (y < 0 || x < 0 || y >= grid.length || x >= grid[0].length || grid[y][x] != old) continue;
            grid[y][x] = newColor; count++;
            st.push(new int[]{y + 1, x}); st.push(new int[]{y - 1, x}); st.push(new int[]{y, x + 1}); st.push(new int[]{y, x - 1});
        }
        return count;
    }

    /** Number of islands (4-directional) in a 0/1 grid. */
    public static int countIslands(int[][] grid) {
        int[][] g = new int[grid.length][];
        for (int i = 0; i < grid.length; i++) g[i] = grid[i].clone();
        int n = 0;
        for (int i = 0; i < g.length; i++) for (int j = 0; j < g[0].length; j++) if (g[i][j] == 1) { floodFill(g, i, j, 2); n++; }
        return n;
    }

    public static int connectedComponents(Graph g) {
        boolean[] seen = new boolean[g.n]; int c = 0;
        for (int i = 0; i < g.n; i++) if (!seen[i]) { c++; dfs(g, i, seen, new ArrayList<>()); }
        return c;
    }

    // ---------------------------------------------------------- Cycle detection

    /** Undirected: DFS that ignores the edge we came from. (Assumes no parallel edges.) */
    public static boolean hasCycleUndirected(Graph g) {
        boolean[] seen = new boolean[g.n];
        for (int i = 0; i < g.n; i++) if (!seen[i] && cycU(g, i, -1, seen)) return true;
        return false;
    }
    private static boolean cycU(Graph g, int u, int parent, boolean[] seen) {
        seen[u] = true;
        for (Edge e : g.adj.get(u)) {
            if (!seen[e.to]) { if (cycU(g, e.to, u, seen)) return true; }
            else if (e.to != parent) return true;
        }
        return false;
    }

    /** Directed: DFS with colours (0 = new, 1 = on current path, 2 = done). */
    public static boolean hasCycleDirected(Graph g) {
        int[] color = new int[g.n];
        for (int i = 0; i < g.n; i++) if (color[i] == 0 && cycD(g, i, color)) return true;
        return false;
    }
    private static boolean cycD(Graph g, int u, int[] color) {
        color[u] = 1;
        for (Edge e : g.adj.get(u)) {
            if (color[e.to] == 1) return true;
            if (color[e.to] == 0 && cycD(g, e.to, color)) return true;
        }
        color[u] = 2;
        return false;
    }

    // ------------------------------------------------------------ Shortest paths

    /** Dijkstra with a priority queue. Non-negative weights only. */
    public static long[] dijkstra(Graph g, int s) {
        long[] d = new long[g.n]; Arrays.fill(d, INF);
        PriorityQueue<long[]> pq = new PriorityQueue<>((a, b) -> Long.compare(a[0], b[0]));
        d[s] = 0; pq.add(new long[]{0, s});
        while (!pq.isEmpty()) {
            long[] t = pq.poll();
            int u = (int) t[1];
            if (t[0] > d[u]) continue; // lazy deletion of stale entries
            for (Edge e : g.adj.get(u)) if (d[u] + e.w < d[e.to]) { d[e.to] = d[u] + e.w; pq.add(new long[]{d[e.to], e.to}); }
        }
        return d;
    }

    /** Dijkstra that also rebuilds the actual path from s to t (empty list if unreachable). */
    public static List<Integer> shortestPath(Graph g, int s, int t) {
        long[] d = new long[g.n]; Arrays.fill(d, INF);
        int[] prev = new int[g.n]; Arrays.fill(prev, -1);
        PriorityQueue<long[]> pq = new PriorityQueue<>((a, b) -> Long.compare(a[0], b[0]));
        d[s] = 0; pq.add(new long[]{0, s});
        while (!pq.isEmpty()) {
            long[] x = pq.poll(); int u = (int) x[1];
            if (x[0] > d[u]) continue;
            for (Edge e : g.adj.get(u)) if (d[u] + e.w < d[e.to]) { d[e.to] = d[u] + e.w; prev[e.to] = u; pq.add(new long[]{d[e.to], e.to}); }
        }
        LinkedList<Integer> path = new LinkedList<>();
        if (d[t] >= INF) return path;
        for (int v = t; v != -1; v = prev[v]) path.addFirst(v);
        return path;
    }

    /** Bellman-Ford. Returns null if a negative cycle is reachable from s. */
    public static long[] bellmanFord(Graph g, int s) {
        long[] d = new long[g.n]; Arrays.fill(d, INF);
        d[s] = 0;
        for (int i = 0; i < g.n - 1; i++) {
            boolean changed = false;
            for (Edge e : g.edges) {
                if (d[e.from] < INF && d[e.from] + e.w < d[e.to]) { d[e.to] = d[e.from] + e.w; changed = true; }
                if (!g.directed && d[e.to] < INF && d[e.to] + e.w < d[e.from]) { d[e.from] = d[e.to] + e.w; changed = true; }
            }
            if (!changed) break;
        }
        for (Edge e : g.edges) {
            if (d[e.from] < INF && d[e.from] + e.w < d[e.to]) return null;
            if (!g.directed && d[e.to] < INF && d[e.to] + e.w < d[e.from]) return null;
        }
        return d;
    }

    /** Floyd-Warshall: all-pairs shortest paths. */
    public static long[][] floydWarshall(Graph g) {
        long[][] d = g.toAdjacencyMatrix();
        for (int k = 0; k < g.n; k++) for (int i = 0; i < g.n; i++) for (int j = 0; j < g.n; j++)
            if (d[i][k] < INF && d[k][j] < INF && d[i][k] + d[k][j] < d[i][j]) d[i][j] = d[i][k] + d[k][j];
        return d;
    }

    /** Shortest path in a DAG using topological order (works with negative weights). */
    public static long[] dagShortestPath(Graph g, int s) {
        List<Integer> order = topoSortDfs(g);
        long[] d = new long[g.n]; Arrays.fill(d, INF);
        d[s] = 0;
        for (int u : order) if (d[u] < INF) for (Edge e : g.adj.get(u)) d[e.to] = Math.min(d[e.to], d[u] + e.w);
        return d;
    }

    /** A* on a grid (0 = free, 1 = wall), 4 directions, Manhattan heuristic. Returns path length or -1. */
    public static int aStarGrid(int[][] grid, int sr, int sc, int tr, int tc) {
        int R = grid.length, C = grid[0].length;
        if (grid[sr][sc] == 1 || grid[tr][tc] == 1) return -1;
        int[][] best = new int[R][C];
        for (int[] row : best) Arrays.fill(row, Integer.MAX_VALUE);
        PriorityQueue<int[]> pq = new PriorityQueue<>((a, b) -> Integer.compare(a[0], b[0])); // f, g, r, c
        best[sr][sc] = 0;
        pq.add(new int[]{Math.abs(sr - tr) + Math.abs(sc - tc), 0, sr, sc});
        int[] dr = {1, -1, 0, 0}, dc = {0, 0, 1, -1};
        while (!pq.isEmpty()) {
            int[] t = pq.poll();
            if (t[2] == tr && t[3] == tc) return t[1];
            if (t[1] > best[t[2]][t[3]]) continue;
            for (int k = 0; k < 4; k++) {
                int nr = t[2] + dr[k], nc = t[3] + dc[k];
                if (nr < 0 || nc < 0 || nr >= R || nc >= C || grid[nr][nc] == 1) continue;
                int ng = t[1] + 1;
                if (ng < best[nr][nc]) { best[nr][nc] = ng; pq.add(new int[]{ng + Math.abs(nr - tr) + Math.abs(nc - tc), ng, nr, nc}); }
            }
        }
        return -1;
    }

    // ---------------------------------------------------------- Topological sort

    /** Kahn's algorithm (BFS). Returns empty list if the graph has a cycle. */
    public static List<Integer> topoSortKahn(Graph g) {
        int[] indeg = new int[g.n];
        for (Edge e : g.edges) indeg[e.to]++;
        Queue<Integer> q = new ArrayDeque<>();
        for (int i = 0; i < g.n; i++) if (indeg[i] == 0) q.add(i);
        List<Integer> out = new ArrayList<>();
        while (!q.isEmpty()) {
            int u = q.poll(); out.add(u);
            for (Edge e : g.adj.get(u)) if (--indeg[e.to] == 0) q.add(e.to);
        }
        return out.size() == g.n ? out : new ArrayList<>();
    }

    /** DFS-based topological sort (reverse post-order). Assumes a DAG. */
    public static List<Integer> topoSortDfs(Graph g) {
        boolean[] seen = new boolean[g.n];
        LinkedList<Integer> out = new LinkedList<>();
        for (int i = 0; i < g.n; i++) if (!seen[i]) topo(g, i, seen, out);
        return out;
    }
    private static void topo(Graph g, int u, boolean[] seen, LinkedList<Integer> out) {
        seen[u] = true;
        for (Edge e : g.adj.get(u)) if (!seen[e.to]) topo(g, e.to, seen, out);
        out.addFirst(u);
    }

    // -------------------------------------------------- Minimum spanning tree

    /** Kruskal: sort edges, add the cheapest that does not form a cycle (uses DSU). Returns total weight. */
    public static long kruskal(Graph g) {
        List<Edge> sorted = new ArrayList<>(g.edges);
        sorted.sort(Comparator.comparingLong(e -> e.w));
        Trees.DSU dsu = new Trees.DSU(g.n);
        long total = 0;
        for (Edge e : sorted) if (dsu.union(e.from, e.to)) total += e.w;
        return total;
    }

    /** Prim with a priority queue, starting at vertex 0. Graph must be undirected and connected. */
    public static long prim(Graph g) {
        boolean[] in = new boolean[g.n];
        PriorityQueue<long[]> pq = new PriorityQueue<>((a, b) -> Long.compare(a[0], b[0]));
        pq.add(new long[]{0, 0});
        long total = 0;
        while (!pq.isEmpty()) {
            long[] t = pq.poll(); int u = (int) t[1];
            if (in[u]) continue;
            in[u] = true; total += t[0];
            for (Edge e : g.adj.get(u)) if (!in[e.to]) pq.add(new long[]{e.w, e.to});
        }
        return total;
    }

    // ----------------------------------------------------- Connectivity (SCC...)

    /** Kosaraju's algorithm. Returns component id for each vertex. */
    public static int[] kosarajuScc(Graph g) {
        boolean[] seen = new boolean[g.n];
        LinkedList<Integer> order = new LinkedList<>();
        for (int i = 0; i < g.n; i++) if (!seen[i]) topo(g, i, seen, order); // order = decreasing finish time
        List<List<Integer>> rev = new ArrayList<>();
        for (int i = 0; i < g.n; i++) rev.add(new ArrayList<>());
        for (Edge e : g.edges) rev.get(e.to).add(e.from);
        int[] comp = new int[g.n]; Arrays.fill(comp, -1);
        int c = 0;
        for (int s : order) {
            if (comp[s] != -1) continue;
            Deque<Integer> st = new ArrayDeque<>();
            st.push(s); comp[s] = c;
            while (!st.isEmpty()) { int u = st.pop(); for (int v : rev.get(u)) if (comp[v] == -1) { comp[v] = c; st.push(v); } }
            c++;
        }
        return comp;
    }

    public static int sccCount(int[] comp) { int m = -1; for (int c : comp) m = Math.max(m, c); return m + 1; }

    private static int timer;
    /** Bridges in an undirected graph (Tarjan low-link). Each bridge is {u, v}. */
    public static List<int[]> bridges(Graph g) {
        int[] tin = new int[g.n], low = new int[g.n];
        Arrays.fill(tin, -1); timer = 0;
        List<int[]> out = new ArrayList<>();
        for (int i = 0; i < g.n; i++) if (tin[i] == -1) bridgeDfs(g, i, -1, tin, low, out);
        return out;
    }
    private static void bridgeDfs(Graph g, int u, int p, int[] tin, int[] low, List<int[]> out) {
        tin[u] = low[u] = timer++;
        for (Edge e : g.adj.get(u)) {
            if (e.to == p) continue;
            if (tin[e.to] != -1) low[u] = Math.min(low[u], tin[e.to]);
            else {
                bridgeDfs(g, e.to, u, tin, low, out);
                low[u] = Math.min(low[u], low[e.to]);
                if (low[e.to] > tin[u]) out.add(new int[]{u, e.to});
            }
        }
    }

    /** Articulation points (cut vertices) of an undirected graph. */
    public static Set<Integer> articulationPoints(Graph g) {
        int[] tin = new int[g.n], low = new int[g.n];
        Arrays.fill(tin, -1); timer = 0;
        Set<Integer> out = new TreeSet<>();
        for (int i = 0; i < g.n; i++) if (tin[i] == -1) apDfs(g, i, -1, tin, low, out);
        return out;
    }
    private static void apDfs(Graph g, int u, int p, int[] tin, int[] low, Set<Integer> out) {
        tin[u] = low[u] = timer++;
        int children = 0;
        for (Edge e : g.adj.get(u)) {
            if (e.to == p) continue;
            if (tin[e.to] != -1) low[u] = Math.min(low[u], tin[e.to]);
            else {
                apDfs(g, e.to, u, tin, low, out);
                low[u] = Math.min(low[u], low[e.to]);
                if (low[e.to] >= tin[u] && p != -1) out.add(u);
                children++;
            }
        }
        if (p == -1 && children > 1) out.add(u);
    }

    public static boolean isBipartite(Graph g) {
        int[] color = new int[g.n]; Arrays.fill(color, -1);
        for (int s = 0; s < g.n; s++) {
            if (color[s] != -1) continue;
            Queue<Integer> q = new ArrayDeque<>();
            q.add(s); color[s] = 0;
            while (!q.isEmpty()) {
                int u = q.poll();
                for (Edge e : g.adj.get(u)) {
                    if (color[e.to] == -1) { color[e.to] = 1 - color[u]; q.add(e.to); }
                    else if (color[e.to] == color[u]) return false;
                }
            }
        }
        return true;
    }

    // ----------------------------------------------------------- Network flow

    /** Edmonds-Karp (Ford-Fulkerson with BFS) max-flow on an adjacency-matrix of capacities. */
    public static long maxFlow(long[][] capacity, int s, int t) {
        int n = capacity.length;
        long[][] res = new long[n][];
        for (int i = 0; i < n; i++) res[i] = capacity[i].clone();
        long flow = 0;
        while (true) {
            int[] prev = new int[n]; Arrays.fill(prev, -1);
            prev[s] = s;
            Queue<Integer> q = new ArrayDeque<>();
            q.add(s);
            while (!q.isEmpty() && prev[t] == -1) {
                int u = q.poll();
                for (int v = 0; v < n; v++) if (prev[v] == -1 && res[u][v] > 0) { prev[v] = u; q.add(v); }
            }
            if (prev[t] == -1) return flow;
            long push = Long.MAX_VALUE;
            for (int v = t; v != s; v = prev[v]) push = Math.min(push, res[prev[v]][v]);
            for (int v = t; v != s; v = prev[v]) { res[prev[v]][v] -= push; res[v][prev[v]] += push; }
            flow += push;
        }
    }

    /** Maximum bipartite matching with augmenting paths (Kuhn). adj[left] = list of right vertices. */
    public static int bipartiteMatching(List<List<Integer>> adj, int rightSize) {
        int[] matchR = new int[rightSize]; Arrays.fill(matchR, -1);
        int result = 0;
        for (int u = 0; u < adj.size(); u++) if (augment(adj, u, new boolean[rightSize], matchR)) result++;
        return result;
    }
    private static boolean augment(List<List<Integer>> adj, int u, boolean[] seen, int[] matchR) {
        for (int v : adj.get(u)) {
            if (seen[v]) continue;
            seen[v] = true;
            if (matchR[v] == -1 || augment(adj, matchR[v], seen, matchR)) { matchR[v] = u; return true; }
        }
        return false;
    }

    // --------------------------------------------------- Euler path (Hierholzer)

    /** Eulerian circuit/path in an undirected simple-edge graph given as adjacency lists; returns empty if none. */
    public static List<Integer> eulerianPath(Graph g) {
        int odd = 0, start = 0;
        for (int i = 0; i < g.n; i++) if (g.adj.get(i).size() % 2 == 1) { odd++; start = i; }
        if (odd != 0 && odd != 2) return new ArrayList<>();
        if (odd == 0) for (int i = 0; i < g.n; i++) if (!g.adj.get(i).isEmpty()) { start = i; break; }
        // each undirected edge gets an id so it is used once
        Map<Integer, List<int[]>> a = new HashMap<>();
        int id = 0;
        for (Edge e : g.edges) {
            a.computeIfAbsent(e.from, k -> new ArrayList<>()).add(new int[]{e.to, id});
            a.computeIfAbsent(e.to, k -> new ArrayList<>()).add(new int[]{e.from, id});
            id++;
        }
        boolean[] used = new boolean[id];
        Map<Integer, Integer> ptr = new HashMap<>();
        LinkedList<Integer> path = new LinkedList<>();
        Deque<Integer> st = new ArrayDeque<>();
        st.push(start);
        while (!st.isEmpty()) {
            int u = st.peek();
            List<int[]> list = a.getOrDefault(u, new ArrayList<>());
            int p = ptr.getOrDefault(u, 0);
            while (p < list.size() && used[list.get(p)[1]]) p++;
            ptr.put(u, p);
            if (p == list.size()) { path.addFirst(st.pop()); }
            else { int[] e = list.get(p); used[e[1]] = true; st.push(e[0]); }
        }
        return path.size() == id + 1 ? path : new ArrayList<>();
    }

    // ---------------------------------------------------------- Graph colouring

    /** Greedy colouring: gives each vertex the smallest colour not used by neighbours. */
    public static int[] greedyColoring(Graph g) {
        int[] color = new int[g.n]; Arrays.fill(color, -1);
        for (int u = 0; u < g.n; u++) {
            Set<Integer> used = new HashSet<>();
            for (Edge e : g.adj.get(u)) if (color[e.to] >= 0) used.add(color[e.to]);
            int c = 0; while (used.contains(c)) c++;
            color[u] = c;
        }
        return color;
    }

    // ---------------------------------------------------- Transitive closure

    public static boolean[][] transitiveClosure(Graph g) {
        boolean[][] r = new boolean[g.n][g.n];
        for (int i = 0; i < g.n; i++) r[i][i] = true;
        for (Edge e : g.edges) { r[e.from][e.to] = true; if (!g.directed) r[e.to][e.from] = true; }
        for (int k = 0; k < g.n; k++) for (int i = 0; i < g.n; i++) if (r[i][k]) for (int j = 0; j < g.n; j++) if (r[k][j]) r[i][j] = true;
        return r;
    }
}
