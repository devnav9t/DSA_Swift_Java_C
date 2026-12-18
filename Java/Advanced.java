package dsa;

import java.util.*;

/**
 * Advanced structures and techniques: Merkle tree, Quadtree, K-D tree, Union-Find with rollback,
 * Mo's algorithm, sqrt decomposition, Convex Hull Trick, Euler tour, Heavy-Light-free helpers,
 * Karger-style helpers and local search / simulated annealing.
 */
public final class Advanced {
    private Advanced() {}

    // ----------------------------------------------------------- Merkle tree

    /** Merkle tree: every parent stores a hash of its children, so one root hash summarises all data. */
    public static class MerkleTree {
        private final List<List<String>> levels = new ArrayList<>();
        public MerkleTree(List<String> data) {
            List<String> cur = new ArrayList<>();
            for (String d : data) cur.add(hash(d));
            levels.add(cur);
            while (cur.size() > 1) {
                List<String> next = new ArrayList<>();
                for (int i = 0; i < cur.size(); i += 2) next.add(hash(cur.get(i) + (i + 1 < cur.size() ? cur.get(i + 1) : cur.get(i))));
                levels.add(next); cur = next;
            }
        }
        public String root() { return levels.get(levels.size() - 1).get(0); }
        private static String hash(String s) {
            try {
                byte[] d = java.security.MessageDigest.getInstance("SHA-256").digest(s.getBytes(java.nio.charset.StandardCharsets.UTF_8));
                StringBuilder sb = new StringBuilder();
                for (byte b : d) sb.append(String.format("%02x", b));
                return sb.toString();
            } catch (java.security.NoSuchAlgorithmException e) { throw new IllegalStateException(e); }
        }
    }

    // --------------------------------------------------------------- K-D tree

    /** 2-D K-D tree with nearest-neighbour search. */
    public static class KdTree {
        private static class N { double[] p; N l, r; N(double[] p) { this.p = p; } }
        private N root;
        public void insert(double x, double y) { root = ins(root, new double[]{x, y}, 0); }
        private N ins(N n, double[] p, int d) {
            if (n == null) return new N(p);
            if (p[d] < n.p[d]) n.l = ins(n.l, p, 1 - d); else n.r = ins(n.r, p, 1 - d);
            return n;
        }
        public double[] nearest(double x, double y) { double[] best = {Double.MAX_VALUE, 0, 0}; near(root, new double[]{x, y}, 0, best); return new double[]{best[1], best[2]}; }
        private void near(N n, double[] q, int d, double[] best) {
            if (n == null) return;
            double dist = Math.hypot(n.p[0] - q[0], n.p[1] - q[1]);
            if (dist < best[0]) { best[0] = dist; best[1] = n.p[0]; best[2] = n.p[1]; }
            N first = q[d] < n.p[d] ? n.l : n.r, second = first == n.l ? n.r : n.l;
            near(first, q, 1 - d, best);
            if (Math.abs(q[d] - n.p[d]) < best[0]) near(second, q, 1 - d, best);
        }
    }

    // --------------------------------------------------------------- Quadtree

    /** Point quadtree over a square region: counts points inside a query rectangle. */
    public static class QuadTree {
        private final double x, y, size; private final int cap;
        private final List<double[]> pts = new ArrayList<>();
        private QuadTree[] kids;
        public QuadTree(double x, double y, double size, int cap) { this.x = x; this.y = y; this.size = size; this.cap = cap; }
        public boolean insert(double px, double py) {
            if (px < x || py < y || px >= x + size || py >= y + size) return false;
            if (kids == null && pts.size() < cap) { pts.add(new double[]{px, py}); return true; }
            if (kids == null) split();
            for (QuadTree k : kids) if (k.insert(px, py)) return true;
            return false;
        }
        private void split() {
            double h = size / 2;
            kids = new QuadTree[]{new QuadTree(x, y, h, cap), new QuadTree(x + h, y, h, cap), new QuadTree(x, y + h, h, cap), new QuadTree(x + h, y + h, h, cap)};
            for (double[] p : pts) for (QuadTree k : kids) if (k.insert(p[0], p[1])) break;
            pts.clear();
        }
        public int count(double x1, double y1, double x2, double y2) {
            if (x2 < x || y2 < y || x1 >= x + size || y1 >= y + size) return 0;
            int c = 0;
            for (double[] p : pts) if (p[0] >= x1 && p[0] <= x2 && p[1] >= y1 && p[1] <= y2) c++;
            if (kids != null) for (QuadTree k : kids) c += k.count(x1, y1, x2, y2);
            return c;
        }
    }

    // ---------------------------------------------- Rollback DSU (undo support)

    public static class RollbackDSU {
        private final int[] parent, size; private final Deque<int[]> history = new ArrayDeque<>();
        public RollbackDSU(int n) { parent = new int[n]; size = new int[n]; for (int i = 0; i < n; i++) { parent[i] = i; size[i] = 1; } }
        public int find(int x) { while (parent[x] != x) x = parent[x]; return x; } // no path compression, so undo is possible
        public boolean union(int a, int b) {
            a = find(a); b = find(b);
            if (a == b) { history.push(new int[]{-1, -1}); return false; }
            if (size[a] < size[b]) { int t = a; a = b; b = t; }
            parent[b] = a; size[a] += size[b]; history.push(new int[]{b, a});
            return true;
        }
        public void rollback() {
            int[] h = history.pop();
            if (h[0] == -1) return;
            size[h[1]] -= size[h[0]]; parent[h[0]] = h[0];
        }
        public boolean connected(int a, int b) { return find(a) == find(b); }
    }

    /** Weighted DSU: tracks the difference pot[x] - pot[root]. */
    public static class WeightedDSU {
        private final int[] p; private final long[] diff;
        public WeightedDSU(int n) { p = new int[n]; diff = new long[n]; for (int i = 0; i < n; i++) p[i] = i; }
        public int find(int x) { if (p[x] == x) return x; int r = find(p[x]); diff[x] += diff[p[x]]; p[x] = r; return r; }
        /** Record that value[b] - value[a] = w. */
        public void union(int a, int b, long w) {
            int ra = find(a), rb = find(b);
            if (ra == rb) return;
            p[rb] = ra; diff[rb] = diff[a] + w - diff[b];
        }
        /** Returns value[b] - value[a] (they must be connected). */
        public long difference(int a, int b) { find(a); find(b); return diff[b] - diff[a]; }
    }

    // ------------------------------------------------------ Mo's algorithm

    /** Mo's algorithm: answers "number of distinct values in a[l..r]" for many offline queries. */
    public static int[] distinctInRanges(int[] a, int[][] queries) {
        int n = a.length, q = queries.length, block = Math.max(1, (int) Math.sqrt(n));
        Integer[] order = new Integer[q];
        for (int i = 0; i < q; i++) order[i] = i;
        Arrays.sort(order, (x, y) -> {
            int bx = queries[x][0] / block, by = queries[y][0] / block;
            if (bx != by) return bx - by;
            return (bx & 1) == 0 ? queries[x][1] - queries[y][1] : queries[y][1] - queries[x][1];
        });
        int[] cnt = new int[Arrays.stream(a).max().orElse(0) + 1], ans = new int[q];
        int L = 0, R = -1, distinct = 0;
        for (int qi : order) {
            int l = queries[qi][0], r = queries[qi][1];
            while (L > l) { if (cnt[a[--L]]++ == 0) distinct++; }
            while (R < r) { if (cnt[a[++R]]++ == 0) distinct++; }
            while (L < l) { if (--cnt[a[L++]] == 0) distinct--; }
            while (R > r) { if (--cnt[a[R--]] == 0) distinct--; }
            ans[qi] = distinct;
        }
        return ans;
    }

    /** Square-root decomposition: point update, range sum in O(sqrt n). */
    public static class SqrtDecomposition {
        private final int[] a; private final long[] blocks; private final int bs;
        public SqrtDecomposition(int[] src) {
            a = src.clone(); bs = Math.max(1, (int) Math.sqrt(a.length)); blocks = new long[(a.length + bs - 1) / bs];
            for (int i = 0; i < a.length; i++) blocks[i / bs] += a[i];
        }
        public void update(int i, int v) { blocks[i / bs] += v - a[i]; a[i] = v; }
        public long sum(int l, int r) {
            long s = 0;
            while (l <= r && l % bs != 0) s += a[l++];
            while (l + bs - 1 <= r) { s += blocks[l / bs]; l += bs; }
            while (l <= r) s += a[l++];
            return s;
        }
    }

    // ------------------------------------------------- Convex Hull Trick

    /** Convex Hull Trick for MIN queries with lines added in decreasing slope order. */
    public static class ConvexHullTrick {
        private final List<long[]> lines = new ArrayList<>(); // {m, b}
        private boolean bad(long[] l1, long[] l2, long[] l3) { return (double) (l3[1] - l1[1]) * (l1[0] - l2[0]) <= (double) (l2[1] - l1[1]) * (l1[0] - l3[0]); }
        public void addLine(long m, long b) {
            long[] nl = {m, b};
            while (lines.size() >= 2 && bad(lines.get(lines.size() - 2), lines.get(lines.size() - 1), nl)) lines.remove(lines.size() - 1);
            lines.add(nl);
        }
        public long query(long x) {
            int lo = 0, hi = lines.size() - 1;
            while (lo < hi) { int m = (lo + hi) / 2; if (lines.get(m)[0] * x + lines.get(m)[1] >= lines.get(m + 1)[0] * x + lines.get(m + 1)[1]) lo = m + 1; else hi = m; }
            return lines.get(lo)[0] * x + lines.get(lo)[1];
        }
    }

    // ---------------------------------------------------------- Euler tour

    /** Euler tour: tin/tout of every vertex so "is u in subtree of v?" becomes an O(1) check. */
    public static class EulerTour {
        public final int[] tin, tout; private int timer;
        public EulerTour(Graphs.Graph tree, int root) {
            tin = new int[tree.n]; tout = new int[tree.n];
            dfs(tree, root, -1);
        }
        private void dfs(Graphs.Graph g, int u, int p) {
            tin[u] = timer++;
            for (Graphs.Edge e : g.adj.get(u)) if (e.to != p) dfs(g, e.to, u);
            tout[u] = timer++;
        }
        public boolean isAncestor(int v, int u) { return tin[v] <= tin[u] && tout[u] <= tout[v]; }
    }

    /** Subtree sizes by DFS. */
    public static int[] subtreeSizes(Graphs.Graph tree, int root) {
        int[] sz = new int[tree.n];
        sizeDfs(tree, root, -1, sz);
        return sz;
    }
    private static int sizeDfs(Graphs.Graph g, int u, int p, int[] sz) {
        sz[u] = 1;
        for (Graphs.Edge e : g.adj.get(u)) if (e.to != p) sz[u] += sizeDfs(g, e.to, u, sz);
        return sz[u];
    }

    /** Tree diameter (edges) with two BFS passes. */
    public static int treeDiameter(Graphs.Graph tree) {
        int[] d0 = Graphs.bfsDistances(tree, 0);
        int far = 0; for (int i = 0; i < d0.length; i++) if (d0[i] > d0[far]) far = i;
        int[] d1 = Graphs.bfsDistances(tree, far);
        return Arrays.stream(d1).max().getAsInt();
    }

    /** Centroid of a tree: removing it leaves no component larger than n/2. */
    public static int centroid(Graphs.Graph tree) {
        int[] sz = subtreeSizes(tree, 0);
        int u = 0, n = tree.n;
        boolean moved = true;
        int parent = -1;
        while (moved) {
            moved = false;
            for (Graphs.Edge e : tree.adj.get(u)) if (e.to != parent && sz[e.to] > n / 2) { parent = u; u = e.to; moved = true; break; }
        }
        return u;
    }

    // ------------------------------------------------ Karger's min cut (random)

    /** Karger's randomised contraction repeated many times. edges are {u,v}. */
    public static int kargerMinCut(int n, int[][] edges, int trials, Random rnd) {
        int best = Integer.MAX_VALUE;
        for (int t = 0; t < trials; t++) {
            Trees.DSU d = new Trees.DSU(n);
            List<int[]> es = new ArrayList<>(Arrays.asList(edges));
            Collections.shuffle(es, rnd);
            int comps = n;
            for (int[] e : es) { if (comps == 2) break; if (d.union(e[0], e[1])) comps--; }
            int cut = 0;
            for (int[] e : edges) if (!d.connected(e[0], e[1])) cut++;
            best = Math.min(best, cut);
        }
        return best;
    }

    // -------------------------------------------- Optimisation: annealing etc.

    /** Hill climbing on f(x) over integers in [lo,hi]; returns the best x found. */
    public static int hillClimb(java.util.function.IntToDoubleFunction f, int lo, int hi, Random rnd) {
        int x = lo + rnd.nextInt(hi - lo + 1);
        while (true) {
            int best = x;
            if (x > lo && f.applyAsDouble(x - 1) > f.applyAsDouble(best)) best = x - 1;
            if (x < hi && f.applyAsDouble(x + 1) > f.applyAsDouble(best)) best = x + 1;
            if (best == x) return x;
            x = best;
        }
    }

    /** Simulated annealing to minimise f(x); accepts worse moves with probability exp(-delta/T). */
    public static double simulatedAnnealing(java.util.function.DoubleUnaryOperator f, double start, long seed) {
        Random rnd = new Random(seed);
        double x = start, best = x, T = 10;
        while (T > 1e-4) {
            double nx = x + (rnd.nextDouble() - 0.5) * 2;
            double delta = f.applyAsDouble(nx) - f.applyAsDouble(x);
            if (delta < 0 || rnd.nextDouble() < Math.exp(-delta / T)) x = nx;
            if (f.applyAsDouble(x) < f.applyAsDouble(best)) best = x;
            T *= 0.999;
        }
        return best;
    }

    /** 2-approximation for vertex cover: take both ends of any uncovered edge. */
    public static Set<Integer> vertexCoverApprox(int[][] edges) {
        Set<Integer> cover = new TreeSet<>();
        for (int[] e : edges) if (!cover.contains(e[0]) && !cover.contains(e[1])) { cover.add(e[0]); cover.add(e[1]); }
        return cover;
    }

    /** Greedy set-cover approximation: repeatedly pick the set that covers the most uncovered items. */
    public static List<Integer> setCoverGreedy(Set<Integer> universe, List<Set<Integer>> sets) {
        Set<Integer> left = new HashSet<>(universe);
        List<Integer> chosen = new ArrayList<>();
        while (!left.isEmpty()) {
            int bestI = -1, bestGain = 0;
            for (int i = 0; i < sets.size(); i++) { int g = 0; for (int x : sets.get(i)) if (left.contains(x)) g++; if (g > bestGain) { bestGain = g; bestI = i; } }
            if (bestI < 0) break;
            chosen.add(bestI); left.removeAll(sets.get(bestI));
        }
        return chosen;
    }
}
