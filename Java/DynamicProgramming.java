package dsa;

import java.util.*;

/**
 * Dynamic programming classics. Each method states the DP "state" in its comment.
 */
public final class DynamicProgramming {
    private DynamicProgramming() {}

    // ----------------------------------------------------------- Foundations

    /** Memoization (top-down). */
    public static long fibMemo(int n, Map<Integer, Long> memo) {
        if (n < 2) return n;
        Long c = memo.get(n);
        if (c != null) return c;
        long r = fibMemo(n - 1, memo) + fibMemo(n - 2, memo);
        memo.put(n, r);
        return r;
    }
    /** Tabulation (bottom-up) with rolling variables: O(1) space. */
    public static long fibTab(int n) {
        if (n < 2) return n;
        long a = 0, b = 1;
        for (int i = 2; i <= n; i++) { long t = a + b; a = b; b = t; }
        return b;
    }

    // ------------------------------------------------------------- 1-D DP

    /** dp[i] = ways to reach step i. */
    public static long climbStairs(int n) { return fibTab(n + 1); }

    /** House Robber: dp[i] = best loot using houses 0..i. */
    public static int houseRobber(int[] a) {
        int prev = 0, cur = 0;
        for (int x : a) { int t = Math.max(cur, prev + x); prev = cur; cur = t; }
        return cur;
    }

    public static int minCostClimbingStairs(int[] cost) {
        int a = 0, b = 0;
        for (int i = 2; i <= cost.length; i++) { int t = Math.min(b + cost[i - 1], a + cost[i - 2]); a = b; b = t; }
        return b;
    }

    /** Decode Ways: "12" -> 2 (AB or L). */
    public static int decodeWays(String s) {
        if (s.isEmpty() || s.charAt(0) == '0') return 0;
        int a = 1, b = 1; // ways for prefix i-2, i-1
        for (int i = 2; i <= s.length(); i++) {
            int cur = 0;
            if (s.charAt(i - 1) != '0') cur += b;
            int two = Integer.parseInt(s.substring(i - 2, i));
            if (two >= 10 && two <= 26) cur += a;
            a = b; b = cur;
        }
        return b;
    }

    public static int maxProductSubarray(int[] a) {
        int mx = a[0], mn = a[0], best = a[0];
        for (int i = 1; i < a.length; i++) {
            int x = a[i], t = mx;
            mx = Math.max(x, Math.max(x * mx, x * mn));
            mn = Math.min(x, Math.min(x * t, x * mn));
            best = Math.max(best, mx);
        }
        return best;
    }

    // ----------------------------------------------------------- Grid DP

    public static long uniquePaths(int m, int n) {
        long[] dp = new long[n]; Arrays.fill(dp, 1);
        for (int i = 1; i < m; i++) for (int j = 1; j < n; j++) dp[j] += dp[j - 1];
        return dp[n - 1];
    }
    /** Grid with obstacles (1 = blocked). */
    public static long uniquePathsWithObstacles(int[][] g) {
        int n = g[0].length; long[] dp = new long[n];
        dp[0] = g[0][0] == 1 ? 0 : 1;
        for (int[] row : g) for (int j = 0; j < n; j++) {
            if (row[j] == 1) dp[j] = 0; else if (j > 0) dp[j] += dp[j - 1];
        }
        return dp[n - 1];
    }
    public static int minPathSum(int[][] g) {
        int R = g.length, C = g[0].length; int[][] dp = new int[R][C];
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) {
            if (i == 0 && j == 0) dp[i][j] = g[0][0];
            else dp[i][j] = g[i][j] + Math.min(i > 0 ? dp[i - 1][j] : Integer.MAX_VALUE, j > 0 ? dp[i][j - 1] : Integer.MAX_VALUE);
        }
        return dp[R - 1][C - 1];
    }
    public static int minFallingPathSum(int[][] g) {
        int n = g.length; int[] prev = g[0].clone();
        for (int i = 1; i < n; i++) {
            int[] cur = new int[n];
            for (int j = 0; j < n; j++) {
                int best = prev[j];
                if (j > 0) best = Math.min(best, prev[j - 1]);
                if (j < n - 1) best = Math.min(best, prev[j + 1]);
                cur[j] = g[i][j] + best;
            }
            prev = cur;
        }
        return Arrays.stream(prev).min().getAsInt();
    }

    // -------------------------------------------------------- Knapsack family

    /** 0/1 knapsack: dp[w] = best value with capacity w (iterate w downwards so each item is used once). */
    public static int knapsack01(int[] wt, int[] val, int cap) {
        int[] dp = new int[cap + 1];
        for (int i = 0; i < wt.length; i++) for (int w = cap; w >= wt[i]; w--) dp[w] = Math.max(dp[w], dp[w - wt[i]] + val[i]);
        return dp[cap];
    }
    /** Unbounded knapsack: iterate w upwards so items can repeat. */
    public static int unboundedKnapsack(int[] wt, int[] val, int cap) {
        int[] dp = new int[cap + 1];
        for (int w = 1; w <= cap; w++) for (int i = 0; i < wt.length; i++) if (wt[i] <= w) dp[w] = Math.max(dp[w], dp[w - wt[i]] + val[i]);
        return dp[cap];
    }
    public static boolean subsetSum(int[] a, int target) {
        boolean[] dp = new boolean[target + 1]; dp[0] = true;
        for (int x : a) for (int s = target; s >= x; s--) dp[s] |= dp[s - x];
        return dp[target];
    }
    public static boolean equalPartition(int[] a) {
        int sum = Arrays.stream(a).sum();
        return sum % 2 == 0 && subsetSum(a, sum / 2);
    }
    /** Number of ways to assign +/- to reach target. */
    public static int targetSum(int[] a, int target) {
        int sum = Arrays.stream(a).sum();
        if (Math.abs(target) > sum || (sum + target) % 2 != 0) return 0;
        int s = (sum + target) / 2; int[] dp = new int[s + 1]; dp[0] = 1;
        for (int x : a) for (int j = s; j >= x; j--) dp[j] += dp[j - x];
        return dp[s];
    }
    /** Fewest coins to make amount (-1 if impossible). */
    public static int coinChangeMin(int[] coins, int amount) {
        int[] dp = new int[amount + 1]; Arrays.fill(dp, Integer.MAX_VALUE); dp[0] = 0;
        for (int a = 1; a <= amount; a++) for (int c : coins) if (c <= a && dp[a - c] != Integer.MAX_VALUE) dp[a] = Math.min(dp[a], dp[a - c] + 1);
        return dp[amount] == Integer.MAX_VALUE ? -1 : dp[amount];
    }
    /** Number of coin combinations (order does not matter). */
    public static long coinChangeWays(int[] coins, int amount) {
        long[] dp = new long[amount + 1]; dp[0] = 1;
        for (int c : coins) for (int a = c; a <= amount; a++) dp[a] += dp[a - c];
        return dp[amount];
    }
    public static int rodCutting(int[] price, int n) { // price[i] = price of length i+1
        int[] dp = new int[n + 1];
        for (int len = 1; len <= n; len++) for (int cut = 1; cut <= len && cut <= price.length; cut++) dp[len] = Math.max(dp[len], price[cut - 1] + dp[len - cut]);
        return dp[n];
    }

    // ------------------------------------------------------- Subsequence DP

    /** LIS in O(n log n) using patience-style tails array. */
    public static int lis(int[] a) {
        int[] tails = new int[a.length]; int size = 0;
        for (int x : a) {
            int lo = 0, hi = size;
            while (lo < hi) { int m = (lo + hi) >>> 1; if (tails[m] < x) lo = m + 1; else hi = m; }
            tails[lo] = x; if (lo == size) size++;
        }
        return size;
    }
    public static int lcs(String a, String b) {
        int[][] dp = new int[a.length() + 1][b.length() + 1];
        for (int i = 1; i <= a.length(); i++) for (int j = 1; j <= b.length(); j++)
            dp[i][j] = a.charAt(i - 1) == b.charAt(j - 1) ? dp[i - 1][j - 1] + 1 : Math.max(dp[i - 1][j], dp[i][j - 1]);
        return dp[a.length()][b.length()];
    }
    /** Rebuild the actual LCS string. */
    public static String lcsString(String a, String b) {
        int[][] dp = new int[a.length() + 1][b.length() + 1];
        for (int i = 1; i <= a.length(); i++) for (int j = 1; j <= b.length(); j++)
            dp[i][j] = a.charAt(i - 1) == b.charAt(j - 1) ? dp[i - 1][j - 1] + 1 : Math.max(dp[i - 1][j], dp[i][j - 1]);
        StringBuilder sb = new StringBuilder();
        for (int i = a.length(), j = b.length(); i > 0 && j > 0; ) {
            if (a.charAt(i - 1) == b.charAt(j - 1)) { sb.append(a.charAt(i - 1)); i--; j--; }
            else if (dp[i - 1][j] >= dp[i][j - 1]) i--; else j--;
        }
        return sb.reverse().toString();
    }
    public static int longestPalindromicSubsequence(String s) { return lcs(s, new StringBuilder(s).reverse().toString()); }
    public static int shortestCommonSupersequenceLength(String a, String b) { return a.length() + b.length() - lcs(a, b); }
    public static int maxSumIncreasingSubsequence(int[] a) {
        int[] dp = a.clone(); int best = 0;
        for (int i = 0; i < a.length; i++) { for (int j = 0; j < i; j++) if (a[j] < a[i]) dp[i] = Math.max(dp[i], dp[j] + a[i]); best = Math.max(best, dp[i]); }
        return best;
    }
    public static int longestBitonicSubsequence(int[] a) {
        int n = a.length; int[] inc = new int[n], dec = new int[n]; int best = 0;
        for (int i = 0; i < n; i++) { inc[i] = 1; for (int j = 0; j < i; j++) if (a[j] < a[i]) inc[i] = Math.max(inc[i], inc[j] + 1); }
        for (int i = n - 1; i >= 0; i--) { dec[i] = 1; for (int j = n - 1; j > i; j--) if (a[j] < a[i]) dec[i] = Math.max(dec[i], dec[j] + 1); }
        for (int i = 0; i < n; i++) best = Math.max(best, inc[i] + dec[i] - 1);
        return best;
    }

    // ------------------------------------------------------------ String DP

    public static int editDistance(String a, String b) {
        int[][] dp = new int[a.length() + 1][b.length() + 1];
        for (int i = 0; i <= a.length(); i++) dp[i][0] = i;
        for (int j = 0; j <= b.length(); j++) dp[0][j] = j;
        for (int i = 1; i <= a.length(); i++) for (int j = 1; j <= b.length(); j++)
            dp[i][j] = a.charAt(i - 1) == b.charAt(j - 1) ? dp[i - 1][j - 1] : 1 + Math.min(dp[i - 1][j - 1], Math.min(dp[i - 1][j], dp[i][j - 1]));
        return dp[a.length()][b.length()];
    }
    public static int distinctSubsequences(String s, String t) {
        int[] dp = new int[t.length() + 1]; dp[0] = 1;
        for (char c : s.toCharArray()) for (int j = t.length(); j >= 1; j--) if (t.charAt(j - 1) == c) dp[j] += dp[j - 1];
        return dp[t.length()];
    }
    public static boolean isInterleave(String a, String b, String c) {
        if (a.length() + b.length() != c.length()) return false;
        boolean[][] dp = new boolean[a.length() + 1][b.length() + 1]; dp[0][0] = true;
        for (int i = 0; i <= a.length(); i++) for (int j = 0; j <= b.length(); j++) {
            if (i > 0 && dp[i - 1][j] && a.charAt(i - 1) == c.charAt(i + j - 1)) dp[i][j] = true;
            if (j > 0 && dp[i][j - 1] && b.charAt(j - 1) == c.charAt(i + j - 1)) dp[i][j] = true;
        }
        return dp[a.length()][b.length()];
    }
    public static boolean wordBreak(String s, Set<String> dict) {
        boolean[] dp = new boolean[s.length() + 1]; dp[0] = true;
        for (int i = 1; i <= s.length(); i++) for (int j = 0; j < i; j++) if (dp[j] && dict.contains(s.substring(j, i))) { dp[i] = true; break; }
        return dp[s.length()];
    }
    public static int minInsertionsToPalindrome(String s) { return s.length() - longestPalindromicSubsequence(s); }
    /** Fewest cuts so every piece is a palindrome. */
    public static int palindromePartitionMinCuts(String s) {
        int n = s.length(); boolean[][] pal = new boolean[n][n]; int[] cut = new int[n];
        for (int i = 0; i < n; i++) {
            cut[i] = i;
            for (int j = 0; j <= i; j++) if (s.charAt(i) == s.charAt(j) && (i - j < 2 || pal[j + 1][i - 1])) { pal[j][i] = true; cut[i] = j == 0 ? 0 : Math.min(cut[i], cut[j - 1] + 1); }
        }
        return cut[n - 1];
    }

    // ----------------------------------------------- Interval / partition DP

    /** dims[i-1] x dims[i] is matrix i. Returns fewest scalar multiplications. */
    public static int matrixChain(int[] dims) {
        int n = dims.length - 1; int[][] dp = new int[n][n];
        for (int len = 2; len <= n; len++) for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1; dp[i][j] = Integer.MAX_VALUE;
            for (int k = i; k < j; k++) dp[i][j] = Math.min(dp[i][j], dp[i][k] + dp[k + 1][j] + dims[i] * dims[k + 1] * dims[j + 1]);
        }
        return dp[0][n - 1];
    }
    public static int burstBalloons(int[] nums) {
        int n = nums.length; int[] a = new int[n + 2]; a[0] = a[n + 1] = 1;
        System.arraycopy(nums, 0, a, 1, n);
        int[][] dp = new int[n + 2][n + 2];
        for (int len = 1; len <= n; len++) for (int l = 1; l + len - 1 <= n; l++) {
            int r = l + len - 1;
            for (int k = l; k <= r; k++) dp[l][r] = Math.max(dp[l][r], dp[l][k - 1] + a[l - 1] * a[k] * a[r + 1] + dp[k + 1][r]);
        }
        return dp[1][n];
    }
    /** Minimum cost to cut a stick of length n at the given positions. */
    public static int minCostToCutStick(int n, int[] cuts) {
        int[] c = new int[cuts.length + 2]; c[0] = 0; c[c.length - 1] = n;
        int[] sorted = cuts.clone(); Arrays.sort(sorted); System.arraycopy(sorted, 0, c, 1, sorted.length);
        int m = c.length; int[][] dp = new int[m][m];
        for (int len = 2; len < m; len++) for (int i = 0; i + len < m; i++) {
            int j = i + len; dp[i][j] = Integer.MAX_VALUE;
            for (int k = i + 1; k < j; k++) dp[i][j] = Math.min(dp[i][j], dp[i][k] + dp[k][j] + c[j] - c[i]);
        }
        return dp[0][m - 1];
    }
    /** Boolean parenthesization: ways the expression evaluates to true. symbols like "TFT", ops like "&|". */
    public static int booleanParenthesization(String sym, String ops) {
        int n = sym.length(); int[][] t = new int[n][n], f = new int[n][n];
        for (int i = 0; i < n; i++) { t[i][i] = sym.charAt(i) == 'T' ? 1 : 0; f[i][i] = 1 - t[i][i]; }
        for (int len = 2; len <= n; len++) for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1;
            for (int k = i; k < j; k++) {
                int lt = t[i][k], lf = f[i][k], rt = t[k + 1][j], rf = f[k + 1][j], total = (lt + lf) * (rt + rf);
                switch (ops.charAt(k)) {
                    case '&': t[i][j] += lt * rt; f[i][j] += total - lt * rt; break;
                    case '|': f[i][j] += lf * rf; t[i][j] += total - lf * rf; break;
                    default: t[i][j] += lt * rf + lf * rt; f[i][j] += lt * rt + lf * rf;
                }
            }
        }
        return t[0][n - 1];
    }

    // --------------------------------------------------------------- Tree DP

    /** House Robber III: best loot where adjacent tree nodes cannot both be robbed. */
    public static int houseRobberTree(Trees.TreeNode r) { int[] x = rob(r); return Math.max(x[0], x[1]); }
    private static int[] rob(Trees.TreeNode n) { // {skip, take}
        if (n == null) return new int[]{0, 0};
        int[] l = rob(n.left), r = rob(n.right);
        return new int[]{Math.max(l[0], l[1]) + Math.max(r[0], r[1]), n.val + l[0] + r[0]};
    }

    // -------------------------------------------------------- Graph / bitmask

    /** Travelling Salesperson with bitmask DP: O(2^n * n^2). dist is an n x n matrix. */
    public static int tsp(int[][] dist) {
        int n = dist.length, FULL = 1 << n, INF = Integer.MAX_VALUE / 2;
        int[][] dp = new int[FULL][n];
        for (int[] r : dp) Arrays.fill(r, INF);
        dp[1][0] = 0;
        for (int mask = 1; mask < FULL; mask++) for (int last = 0; last < n; last++) {
            if (dp[mask][last] >= INF || (mask >> last & 1) == 0) continue;
            for (int nx = 0; nx < n; nx++) if ((mask >> nx & 1) == 0)
                dp[mask | 1 << nx][nx] = Math.min(dp[mask | 1 << nx][nx], dp[mask][last] + dist[last][nx]);
        }
        int best = INF;
        for (int last = 1; last < n; last++) best = Math.min(best, dp[FULL - 1][last] + dist[last][0]);
        return best;
    }

    /** Count numbers in [0, n] that do NOT contain digit 4 (simple digit DP). */
    public static int countWithoutDigit4(int n) {
        String s = Integer.toString(n);
        Map<String, Integer> memo = new HashMap<>();
        return digit(s, 0, true, memo) - 1; // -1 removes the number 0 itself being counted
    }
    private static int digit(String s, int pos, boolean tight, Map<String, Integer> memo) {
        if (pos == s.length()) return 1;
        String key = pos + "," + tight;
        if (memo.containsKey(key)) return memo.get(key);
        int lim = tight ? s.charAt(pos) - '0' : 9, total = 0;
        for (int d = 0; d <= lim; d++) if (d != 4) total += digit(s, pos + 1, tight && d == lim, memo);
        memo.put(key, total);
        return total;
    }

    /** Sum-over-subsets: f[mask] = sum of a[sub] for all sub subset of mask. */
    public static long[] sosDp(long[] a, int bits) {
        long[] f = a.clone();
        for (int b = 0; b < bits; b++) for (int mask = 0; mask < 1 << bits; mask++) if ((mask >> b & 1) != 0) f[mask] += f[mask ^ 1 << b];
        return f;
    }

    /** Longest path (edges) in a DAG given topological order. */
    public static int longestPathDag(Graphs.Graph g) {
        List<Integer> order = Graphs.topoSortDfs(g);
        int[] d = new int[g.n]; int best = 0;
        for (int u : order) for (Graphs.Edge e : g.adj.get(u)) { d[e.to] = Math.max(d[e.to], d[u] + 1); best = Math.max(best, d[e.to]); }
        return best;
    }
}
