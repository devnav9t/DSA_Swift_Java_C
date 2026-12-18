package dsa;

import java.util.*;

/**
 * Backtracking and greedy algorithms.
 */
public final class BacktrackingGreedy {
    private BacktrackingGreedy() {}

    // ============================================================ Backtracking

    public static List<List<Integer>> subsets(int[] a) {
        List<List<Integer>> res = new ArrayList<>();
        subRec(a, 0, new ArrayList<>(), res);
        return res;
    }
    private static void subRec(int[] a, int i, List<Integer> cur, List<List<Integer>> res) {
        if (i == a.length) { res.add(new ArrayList<>(cur)); return; }
        subRec(a, i + 1, cur, res);                       // skip a[i]
        cur.add(a[i]); subRec(a, i + 1, cur, res); cur.remove(cur.size() - 1); // take a[i]
    }

    public static List<List<Integer>> permutations(int[] a) {
        List<List<Integer>> res = new ArrayList<>();
        perm(a, new boolean[a.length], new ArrayList<>(), res);
        return res;
    }
    private static void perm(int[] a, boolean[] used, List<Integer> cur, List<List<Integer>> res) {
        if (cur.size() == a.length) { res.add(new ArrayList<>(cur)); return; }
        for (int i = 0; i < a.length; i++) {
            if (used[i]) continue;
            used[i] = true; cur.add(a[i]);
            perm(a, used, cur, res);
            cur.remove(cur.size() - 1); used[i] = false;
        }
    }

    /** All k-combinations of 1..n. */
    public static List<List<Integer>> combinations(int n, int k) {
        List<List<Integer>> res = new ArrayList<>();
        comb(n, k, 1, new ArrayList<>(), res);
        return res;
    }
    private static void comb(int n, int k, int start, List<Integer> cur, List<List<Integer>> res) {
        if (cur.size() == k) { res.add(new ArrayList<>(cur)); return; }
        for (int i = start; i <= n; i++) { cur.add(i); comb(n, k, i + 1, cur, res); cur.remove(cur.size() - 1); }
    }

    /** Combination Sum: candidates can be reused. */
    public static List<List<Integer>> combinationSum(int[] c, int target) {
        int[] a = c.clone(); Arrays.sort(a);
        List<List<Integer>> res = new ArrayList<>();
        cs(a, target, 0, new ArrayList<>(), res);
        return res;
    }
    private static void cs(int[] a, int rem, int start, List<Integer> cur, List<List<Integer>> res) {
        if (rem == 0) { res.add(new ArrayList<>(cur)); return; }
        for (int i = start; i < a.length && a[i] <= rem; i++) { cur.add(a[i]); cs(a, rem - a[i], i, cur, res); cur.remove(cur.size() - 1); }
    }

    /** Number of N-Queens solutions (column / diagonal bitmasks = fast pruning). */
    public static int nQueens(int n) { return queens(n, 0, 0, 0, 0); }
    private static int queens(int n, int row, int cols, int d1, int d2) {
        if (row == n) return 1;
        int count = 0;
        for (int c = 0; c < n; c++) {
            int a = 1 << c, b = 1 << (row + c), d = 1 << (row - c + n - 1);
            if ((cols & a) != 0 || (d1 & b) != 0 || (d2 & d) != 0) continue;
            count += queens(n, row + 1, cols | a, d1 | b, d2 | d);
        }
        return count;
    }
    /** One N-Queens placement: result[row] = column, or null. */
    public static int[] nQueensOne(int n) {
        int[] pos = new int[n];
        return place(pos, 0, n) ? pos : null;
    }
    private static boolean place(int[] pos, int row, int n) {
        if (row == n) return true;
        for (int c = 0; c < n; c++) {
            boolean ok = true;
            for (int r = 0; r < row && ok; r++) if (pos[r] == c || Math.abs(pos[r] - c) == row - r) ok = false;
            if (ok) { pos[row] = c; if (place(pos, row + 1, n)) return true; }
        }
        return false;
    }

    /** Sudoku solver (0 = empty). Modifies board; returns true if solved. */
    public static boolean solveSudoku(int[][] b) {
        for (int r = 0; r < 9; r++) for (int c = 0; c < 9; c++) {
            if (b[r][c] != 0) continue;
            for (int v = 1; v <= 9; v++) {
                if (sudokuOk(b, r, c, v)) { b[r][c] = v; if (solveSudoku(b)) return true; b[r][c] = 0; }
            }
            return false;
        }
        return true;
    }
    private static boolean sudokuOk(int[][] b, int r, int c, int v) {
        for (int i = 0; i < 9; i++) if (b[r][i] == v || b[i][c] == v || b[r / 3 * 3 + i / 3][c / 3 * 3 + i % 3] == v) return false;
        return true;
    }

    /** Rat in a maze: 1 = open. Returns path as string of D/R/U/L (lexicographically first) or null. */
    public static String ratInMaze(int[][] m) {
        int n = m.length;
        if (m[0][0] == 0) return null;
        boolean[][] seen = new boolean[n][n];
        StringBuilder path = new StringBuilder();
        return rat(m, 0, 0, seen, path) ? path.toString() : null;
    }
    private static final int[] RDR = {1, 0, 0, -1}, RDC = {0, -1, 1, 0}; private static final char[] RCH = {'D', 'L', 'R', 'U'};
    private static boolean rat(int[][] m, int r, int c, boolean[][] seen, StringBuilder path) {
        int n = m.length;
        if (r == n - 1 && c == n - 1) return true;
        seen[r][c] = true;
        for (int k = 0; k < 4; k++) {
            int nr = r + RDR[k], nc = c + RDC[k];
            if (nr < 0 || nc < 0 || nr >= n || nc >= n || m[nr][nc] == 0 || seen[nr][nc]) continue;
            path.append(RCH[k]);
            if (rat(m, nr, nc, seen, path)) return true;
            path.deleteCharAt(path.length() - 1);
        }
        seen[r][c] = false;
        return false;
    }

    /** Word search: is the word in the grid (adjacent cells, no reuse)? */
    public static boolean wordSearch(char[][] g, String w) {
        for (int i = 0; i < g.length; i++) for (int j = 0; j < g[0].length; j++) if (ws(g, w, 0, i, j)) return true;
        return false;
    }
    private static boolean ws(char[][] g, String w, int k, int r, int c) {
        if (k == w.length()) return true;
        if (r < 0 || c < 0 || r >= g.length || c >= g[0].length || g[r][c] != w.charAt(k)) return false;
        char t = g[r][c]; g[r][c] = '#';
        boolean ok = ws(g, w, k + 1, r + 1, c) || ws(g, w, k + 1, r - 1, c) || ws(g, w, k + 1, r, c + 1) || ws(g, w, k + 1, r, c - 1);
        g[r][c] = t;
        return ok;
    }

    public static List<String> generateParentheses(int n) {
        List<String> res = new ArrayList<>();
        gp(n, 0, 0, new StringBuilder(), res);
        return res;
    }
    private static void gp(int n, int open, int close, StringBuilder sb, List<String> res) {
        if (sb.length() == 2 * n) { res.add(sb.toString()); return; }
        if (open < n) { sb.append('('); gp(n, open + 1, close, sb, res); sb.deleteCharAt(sb.length() - 1); }
        if (close < open) { sb.append(')'); gp(n, open, close + 1, sb, res); sb.deleteCharAt(sb.length() - 1); }
    }

    public static List<List<String>> palindromePartitions(String s) {
        List<List<String>> res = new ArrayList<>();
        pp(s, 0, new ArrayList<>(), res);
        return res;
    }
    private static void pp(String s, int start, List<String> cur, List<List<String>> res) {
        if (start == s.length()) { res.add(new ArrayList<>(cur)); return; }
        for (int e = start + 1; e <= s.length(); e++) {
            String p = s.substring(start, e);
            if (Strings.isPalindrome(p)) { cur.add(p); pp(s, e, cur, res); cur.remove(cur.size() - 1); }
        }
    }

    /** Can the graph be coloured with m colours so neighbours differ? */
    public static boolean graphColoring(Graphs.Graph g, int m) { return gc(g, m, new int[g.n], 0); }
    private static boolean gc(Graphs.Graph g, int m, int[] color, int v) {
        if (v == g.n) return true;
        for (int c = 1; c <= m; c++) {
            boolean ok = true;
            for (Graphs.Edge e : g.adj.get(v)) if (color[e.to] == c) { ok = false; break; }
            if (!ok) continue;
            color[v] = c;
            if (gc(g, m, color, v + 1)) return true;
            color[v] = 0;
        }
        return false;
    }

    /** Hamiltonian path exists? (backtracking over all start vertices) */
    public static boolean hamiltonianPath(Graphs.Graph g) {
        for (int s = 0; s < g.n; s++) { boolean[] seen = new boolean[g.n]; seen[s] = true; if (ham(g, s, 1, seen)) return true; }
        return false;
    }
    private static boolean ham(Graphs.Graph g, int u, int count, boolean[] seen) {
        if (count == g.n) return true;
        for (Graphs.Edge e : g.adj.get(u)) if (!seen[e.to]) { seen[e.to] = true; if (ham(g, e.to, count + 1, seen)) return true; seen[e.to] = false; }
        return false;
    }

    /** Knight's tour on an n x n board using Warnsdorff's heuristic. Returns move numbers or null. */
    public static int[][] knightsTour(int n) {
        int[][] board = new int[n][n];
        for (int[] r : board) Arrays.fill(r, -1);
        int[] dx = {2, 1, -1, -2, -2, -1, 1, 2}, dy = {1, 2, 2, 1, -1, -2, -2, -1};
        board[0][0] = 0;
        return tour(board, 0, 0, 1, dx, dy) ? board : null;
    }
    private static boolean tour(int[][] b, int x, int y, int step, int[] dx, int[] dy) {
        int n = b.length;
        if (step == n * n) return true;
        List<int[]> next = new ArrayList<>();
        for (int k = 0; k < 8; k++) { int nx = x + dx[k], ny = y + dy[k]; if (nx >= 0 && ny >= 0 && nx < n && ny < n && b[nx][ny] == -1) next.add(new int[]{nx, ny, degree(b, nx, ny, dx, dy)}); }
        next.sort(Comparator.comparingInt(t -> t[2])); // Warnsdorff: fewest onward moves first
        for (int[] t : next) { b[t[0]][t[1]] = step; if (tour(b, t[0], t[1], step + 1, dx, dy)) return true; b[t[0]][t[1]] = -1; }
        return false;
    }
    private static int degree(int[][] b, int x, int y, int[] dx, int[] dy) {
        int d = 0, n = b.length;
        for (int k = 0; k < 8; k++) { int nx = x + dx[k], ny = y + dy[k]; if (nx >= 0 && ny >= 0 && nx < n && ny < n && b[nx][ny] == -1) d++; }
        return d;
    }

    // ================================================================== Greedy

    /** Activity selection: max number of non-overlapping activities. {start, end} */
    public static int activitySelection(int[][] acts) {
        int[][] a = acts.clone();
        Arrays.sort(a, Comparator.comparingInt(x -> x[1]));
        int count = 0, end = Integer.MIN_VALUE;
        for (int[] x : a) if (x[0] >= end) { count++; end = x[1]; }
        return count;
    }

    /** Interval scheduling's cousin: minimum number of intervals to remove so none overlap. */
    public static int eraseOverlapIntervals(int[][] iv) { return iv.length - activitySelection(iv); }

    /** Fractional knapsack: items can be split. */
    public static double fractionalKnapsack(int[] wt, int[] val, int cap) {
        Integer[] idx = new Integer[wt.length];
        for (int i = 0; i < idx.length; i++) idx[i] = i;
        Arrays.sort(idx, (a, b) -> Double.compare((double) val[b] / wt[b], (double) val[a] / wt[a]));
        double total = 0;
        for (int i : idx) {
            if (cap == 0) break;
            int take = Math.min(cap, wt[i]);
            total += (double) val[i] * take / wt[i]; cap -= take;
        }
        return total;
    }

    /** Job sequencing: jobs {deadline, profit}; each takes 1 time unit. Returns max profit. */
    public static int jobSequencing(int[][] jobs) {
        int[][] a = jobs.clone();
        Arrays.sort(a, (x, y) -> y[1] - x[1]);
        int maxD = 0; for (int[] j : a) maxD = Math.max(maxD, j[0]);
        boolean[] slot = new boolean[maxD + 1]; int profit = 0;
        for (int[] j : a) for (int t = Math.min(maxD, j[0]); t > 0; t--) if (!slot[t]) { slot[t] = true; profit += j[1]; break; }
        return profit;
    }

    /** Huffman coding: returns map char -> code. */
    public static Map<Character, String> huffman(String text) {
        Map<Character, Integer> f = new TreeMap<>();
        for (char c : text.toCharArray()) f.merge(c, 1, Integer::sum);
        class Node { char ch; int freq, order; Node l, r; }
        int[] counter = {0};
        PriorityQueue<Node> pq = new PriorityQueue<>((x, y) -> x.freq != y.freq ? x.freq - y.freq : x.order - y.order);
        for (Map.Entry<Character, Integer> e : f.entrySet()) { Node n = new Node(); n.ch = e.getKey(); n.freq = e.getValue(); n.order = counter[0]++; pq.add(n); }
        Map<Character, String> codes = new TreeMap<>();
        if (pq.size() == 1) { codes.put(pq.peek().ch, "0"); return codes; }
        while (pq.size() > 1) {
            Node a = pq.poll(), b = pq.poll(), p = new Node();
            p.freq = a.freq + b.freq; p.l = a; p.r = b; p.order = counter[0]++; pq.add(p);
        }
        Deque<Object[]> st = new ArrayDeque<>();
        st.push(new Object[]{pq.poll(), ""});
        while (!st.isEmpty()) {
            Object[] t = st.pop(); Node n = (Node) t[0]; String code = (String) t[1];
            if (n.l == null) codes.put(n.ch, code);
            else { st.push(new Object[]{n.r, code + "1"}); st.push(new Object[]{n.l, code + "0"}); }
        }
        return codes;
    }

    /** Optimal merge pattern: minimum total cost to merge files of given sizes. */
    public static int optimalMerge(int[] sizes) {
        PriorityQueue<Integer> pq = new PriorityQueue<>();
        for (int s : sizes) pq.add(s);
        int cost = 0;
        while (pq.size() > 1) { int x = pq.poll() + pq.poll(); cost += x; pq.add(x); }
        return cost;
    }

    /** Gas station: index to start from to finish the circuit, or -1. */
    public static int gasStation(int[] gas, int[] cost) {
        int total = 0, tank = 0, start = 0;
        for (int i = 0; i < gas.length; i++) { int d = gas[i] - cost[i]; total += d; tank += d; if (tank < 0) { start = i + 1; tank = 0; } }
        return total >= 0 ? start : -1;
    }

    /** Jump Game: can you reach the last index? */
    public static boolean canJump(int[] a) {
        int far = 0;
        for (int i = 0; i < a.length; i++) { if (i > far) return false; far = Math.max(far, i + a[i]); }
        return true;
    }

    /** Minimum platforms needed so no train waits. */
    public static int minPlatforms(int[] arr, int[] dep) {
        int[] a = arr.clone(), d = dep.clone();
        Arrays.sort(a); Arrays.sort(d);
        int need = 0, best = 0, j = 0;
        for (int i = 0; i < a.length; i++) { while (d[j] < a[i]) { j++; need--; } need++; best = Math.max(best, need); }
        return best;
    }

    /** Minimum arrows to burst balloons ({xstart, xend}). */
    public static int minArrows(int[][] pts) {
        if (pts.length == 0) return 0;
        int[][] p = pts.clone();
        Arrays.sort(p, (x, y) -> Integer.compare(x[1], y[1]));
        int arrows = 1; long end = p[0][1];
        for (int[] q : p) if (q[0] > end) { arrows++; end = q[1]; }
        return arrows;
    }

    /** Minimum meeting rooms (greedy with a min-heap of end times). */
    public static int meetingRooms(int[][] iv) {
        int[][] a = iv.clone();
        Arrays.sort(a, Comparator.comparingInt(x -> x[0]));
        PriorityQueue<Integer> ends = new PriorityQueue<>();
        for (int[] x : a) { if (!ends.isEmpty() && ends.peek() <= x[0]) ends.poll(); ends.add(x[1]); }
        return ends.size();
    }

    /** Minimum CPU time to run tasks with a cooldown n between equal tasks. */
    public static int taskScheduler(char[] tasks, int n) {
        int[] f = new int[26]; int max = 0, maxCount = 0;
        for (char c : tasks) f[c - 'A']++;
        for (int x : f) max = Math.max(max, x);
        for (int x : f) if (x == max) maxCount++;
        return Math.max(tasks.length, (max - 1) * (n + 1) + maxCount);
    }

    /** Coin change greedy (only correct for canonical coin systems like 1,5,10,25). */
    public static int greedyCoins(int[] coinsDesc, int amount) {
        int count = 0;
        for (int c : coinsDesc) { count += amount / c; amount %= c; }
        return amount == 0 ? count : -1;
    }
}
