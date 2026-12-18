#include "dp.h"

static int cmp_int(const void *x, const void *y) { int a = *(const int *)x, b = *(const int *)y; return (a > b) - (a < b); }

/* --------------------------------------------------------- Foundations */

ll fib_memo(int n, ll *memo) {
    if (n < 2) return n;
    if (memo[n] >= 0) return memo[n];
    return memo[n] = fib_memo(n - 1, memo) + fib_memo(n - 2, memo);
}

ll fib_tab(int n) {
    if (n < 2) return n;
    ll a = 0, b = 1;
    for (int i = 2; i <= n; i++) { ll t = a + b; a = b; b = t; }
    return b;
}

/* ------------------------------------------------------------- 1-D DP */

ll climb_stairs(int n) { return fib_tab(n + 1); }

int house_robber(const int *a, int n) {
    int prev = 0, cur = 0;
    for (int i = 0; i < n; i++) { int t = MAX(cur, prev + a[i]); prev = cur; cur = t; }
    return cur;
}

int min_cost_climbing_stairs(const int *cost, int n) {
    int a = 0, b = 0;
    for (int i = 2; i <= n; i++) { int t = MIN(b + cost[i - 1], a + cost[i - 2]); a = b; b = t; }
    return b;
}

int decode_ways(const char *s) {
    int n = (int)strlen(s);
    if (n == 0 || s[0] == '0') return 0;
    int a = 1, b = 1;                              /* ways for prefix i-2 and i-1 */
    for (int i = 2; i <= n; i++) {
        int cur = 0;
        if (s[i - 1] != '0') cur += b;
        int two = (s[i - 2] - '0') * 10 + (s[i - 1] - '0');
        if (two >= 10 && two <= 26) cur += a;
        a = b;
        b = cur;
    }
    return b;
}

int max_product_subarray(const int *a, int n) {
    int mx = a[0], mn = a[0], best = a[0];
    for (int i = 1; i < n; i++) {
        int x = a[i], t = mx;
        mx = MAX(x, MAX(x * mx, x * mn));
        mn = MIN(x, MIN(x * t, x * mn));
        best = MAX(best, mx);
    }
    return best;
}

/* ------------------------------------------------------------- Grid DP */

ll unique_paths(int m, int n) {
    ll *dp = malloc(sizeof(ll) * (size_t)n);
    for (int j = 0; j < n; j++) dp[j] = 1;
    for (int i = 1; i < m; i++) for (int j = 1; j < n; j++) dp[j] += dp[j - 1];
    ll r = dp[n - 1];
    free(dp);
    return r;
}

ll unique_paths_with_obstacles(const int *g, int rows, int cols) {
    ll *dp = calloc((size_t)cols, sizeof(ll));
    dp[0] = g[0] == 1 ? 0 : 1;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            if (g[i * cols + j] == 1) dp[j] = 0;
            else if (j > 0) dp[j] += dp[j - 1];
        }
    ll r = dp[cols - 1];
    free(dp);
    return r;
}

int min_path_sum(const int *g, int rows, int cols) {
    int *dp = malloc(sizeof(int) * (size_t)rows * (size_t)cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            if (i == 0 && j == 0) dp[0] = g[0];
            else {
                int up = i > 0 ? dp[(i - 1) * cols + j] : INT_MAX;
                int left = j > 0 ? dp[i * cols + j - 1] : INT_MAX;
                dp[i * cols + j] = g[i * cols + j] + MIN(up, left);
            }
        }
    int r = dp[rows * cols - 1];
    free(dp);
    return r;
}

int min_falling_path_sum(const int *g, int n) {
    int *prev = malloc(sizeof(int) * (size_t)n), *cur = malloc(sizeof(int) * (size_t)n);
    memcpy(prev, g, sizeof(int) * (size_t)n);
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int best = prev[j];
            if (j > 0) best = MIN(best, prev[j - 1]);
            if (j < n - 1) best = MIN(best, prev[j + 1]);
            cur[j] = g[i * n + j] + best;
        }
        int *t = prev; prev = cur; cur = t;
    }
    int r = prev[0];
    for (int j = 1; j < n; j++) r = MIN(r, prev[j]);
    free(prev);
    free(cur);
    return r;
}

/* ----------------------------------------------------- Knapsack family */

int knapsack01(const int *wt, const int *val, int n, int cap) {
    int *dp = calloc((size_t)cap + 1, sizeof(int));
    for (int i = 0; i < n; i++)
        for (int w = cap; w >= wt[i]; w--) dp[w] = MAX(dp[w], dp[w - wt[i]] + val[i]);   /* downwards: each item once */
    int r = dp[cap];
    free(dp);
    return r;
}

int unbounded_knapsack(const int *wt, const int *val, int n, int cap) {
    int *dp = calloc((size_t)cap + 1, sizeof(int));
    for (int w = 1; w <= cap; w++)
        for (int i = 0; i < n; i++) if (wt[i] <= w) dp[w] = MAX(dp[w], dp[w - wt[i]] + val[i]);
    int r = dp[cap];
    free(dp);
    return r;
}

bool subset_sum(const int *a, int n, int target) {
    bool *dp = calloc((size_t)target + 1, sizeof(bool));
    dp[0] = true;
    for (int i = 0; i < n; i++) for (int s = target; s >= a[i]; s--) dp[s] = dp[s] || dp[s - a[i]];
    bool r = dp[target];
    free(dp);
    return r;
}

bool equal_partition(const int *a, int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) sum += a[i];
    return sum % 2 == 0 && subset_sum(a, n, sum / 2);
}

int target_sum(const int *a, int n, int target) {
    int sum = 0;
    for (int i = 0; i < n; i++) sum += a[i];
    if (abs(target) > sum || (sum + target) % 2 != 0) return 0;
    int s = (sum + target) / 2;
    int *dp = calloc((size_t)s + 1, sizeof(int));
    dp[0] = 1;
    for (int i = 0; i < n; i++) for (int j = s; j >= a[i]; j--) dp[j] += dp[j - a[i]];
    int r = dp[s];
    free(dp);
    return r;
}

int coin_change_min(const int *coins, int n, int amount) {
    int *dp = malloc(sizeof(int) * ((size_t)amount + 1));
    for (int i = 0; i <= amount; i++) dp[i] = INT_MAX;
    dp[0] = 0;
    for (int a = 1; a <= amount; a++)
        for (int i = 0; i < n; i++)
            if (coins[i] <= a && dp[a - coins[i]] != INT_MAX) dp[a] = MIN(dp[a], dp[a - coins[i]] + 1);
    int r = dp[amount] == INT_MAX ? -1 : dp[amount];
    free(dp);
    return r;
}

ll coin_change_ways(const int *coins, int n, int amount) {
    ll *dp = calloc((size_t)amount + 1, sizeof(ll));
    dp[0] = 1;
    for (int i = 0; i < n; i++) for (int a = coins[i]; a <= amount; a++) dp[a] += dp[a - coins[i]];
    ll r = dp[amount];
    free(dp);
    return r;
}

int rod_cutting(const int *price, int np, int n) {
    int *dp = calloc((size_t)n + 1, sizeof(int));
    for (int len = 1; len <= n; len++)
        for (int cut = 1; cut <= len && cut <= np; cut++) dp[len] = MAX(dp[len], price[cut - 1] + dp[len - cut]);
    int r = dp[n];
    free(dp);
    return r;
}

/* ------------------------------------------------------ Subsequence DP */

int lis(const int *a, int n) {
    int *tails = malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    int size = 0;
    for (int i = 0; i < n; i++) {
        int lo = 0, hi = size;
        while (lo < hi) { int m = lo + (hi - lo) / 2; if (tails[m] < a[i]) lo = m + 1; else hi = m; }
        tails[lo] = a[i];
        if (lo == size) size++;
    }
    free(tails);
    return size;
}

/* builds the (la+1) x (lb+1) LCS table, caller frees */
static int *lcs_table(const char *a, const char *b) {
    int la = (int)strlen(a), lb = (int)strlen(b), W = lb + 1;
    int *dp = calloc((size_t)(la + 1) * (size_t)W, sizeof(int));
    for (int i = 1; i <= la; i++)
        for (int j = 1; j <= lb; j++)
            dp[i * W + j] = a[i - 1] == b[j - 1] ? dp[(i - 1) * W + j - 1] + 1 : MAX(dp[(i - 1) * W + j], dp[i * W + j - 1]);
    return dp;
}

int lcs(const char *a, const char *b) {
    int *dp = lcs_table(a, b);
    int r = dp[(strlen(a) + 1) * (strlen(b) + 1) - 1];
    free(dp);
    return r;
}

char *lcs_string(const char *a, const char *b) {
    int la = (int)strlen(a), lb = (int)strlen(b), W = lb + 1;
    int *dp = lcs_table(a, b);
    int len = dp[la * W + lb];
    char *out = malloc((size_t)len + 1);
    out[len] = '\0';
    int k = len;
    for (int i = la, j = lb; i > 0 && j > 0;) {
        if (a[i - 1] == b[j - 1]) { out[--k] = a[i - 1]; i--; j--; }
        else if (dp[(i - 1) * W + j] >= dp[i * W + j - 1]) i--;
        else j--;
    }
    free(dp);
    return out;
}

int longest_palindromic_subsequence(const char *s) {
    int n = (int)strlen(s);
    char *r = malloc((size_t)n + 1);
    for (int i = 0; i < n; i++) r[i] = s[n - 1 - i];
    r[n] = '\0';
    int v = lcs(s, r);
    free(r);
    return v;
}

int shortest_common_supersequence_length(const char *a, const char *b) { return (int)(strlen(a) + strlen(b)) - lcs(a, b); }

int max_sum_increasing_subsequence(const int *a, int n) {
    int *dp = malloc(sizeof(int) * (size_t)n);
    memcpy(dp, a, sizeof(int) * (size_t)n);
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) if (a[j] < a[i]) dp[i] = MAX(dp[i], dp[j] + a[i]);
        best = MAX(best, dp[i]);
    }
    free(dp);
    return best;
}

int longest_bitonic_subsequence(const int *a, int n) {
    int *inc = malloc(sizeof(int) * (size_t)n), *dec = malloc(sizeof(int) * (size_t)n);
    int best = 0;
    for (int i = 0; i < n; i++) { inc[i] = 1; for (int j = 0; j < i; j++) if (a[j] < a[i]) inc[i] = MAX(inc[i], inc[j] + 1); }
    for (int i = n - 1; i >= 0; i--) { dec[i] = 1; for (int j = n - 1; j > i; j--) if (a[j] < a[i]) dec[i] = MAX(dec[i], dec[j] + 1); }
    for (int i = 0; i < n; i++) best = MAX(best, inc[i] + dec[i] - 1);
    free(inc);
    free(dec);
    return best;
}

/* ---------------------------------------------------------- String DP */

int edit_distance(const char *a, const char *b) {
    int la = (int)strlen(a), lb = (int)strlen(b), W = lb + 1;
    int *dp = malloc(sizeof(int) * (size_t)(la + 1) * (size_t)W);
    for (int i = 0; i <= la; i++) dp[i * W] = i;
    for (int j = 0; j <= lb; j++) dp[j] = j;
    for (int i = 1; i <= la; i++)
        for (int j = 1; j <= lb; j++)
            dp[i * W + j] = a[i - 1] == b[j - 1] ? dp[(i - 1) * W + j - 1]
                          : 1 + MIN(dp[(i - 1) * W + j - 1], MIN(dp[(i - 1) * W + j], dp[i * W + j - 1]));
    int r = dp[la * W + lb];
    free(dp);
    return r;
}

int distinct_subsequences(const char *s, const char *t) {
    int lt = (int)strlen(t);
    int *dp = calloc((size_t)lt + 1, sizeof(int));
    dp[0] = 1;
    for (const char *c = s; *c; c++)
        for (int j = lt; j >= 1; j--) if (t[j - 1] == *c) dp[j] += dp[j - 1];
    int r = dp[lt];
    free(dp);
    return r;
}

bool is_interleave(const char *a, const char *b, const char *c) {
    int la = (int)strlen(a), lb = (int)strlen(b), W = lb + 1;
    if (la + lb != (int)strlen(c)) return false;
    bool *dp = calloc((size_t)(la + 1) * (size_t)W, sizeof(bool));
    dp[0] = true;
    for (int i = 0; i <= la; i++)
        for (int j = 0; j <= lb; j++) {
            if (i > 0 && dp[(i - 1) * W + j] && a[i - 1] == c[i + j - 1]) dp[i * W + j] = true;
            if (j > 0 && dp[i * W + j - 1] && b[j - 1] == c[i + j - 1]) dp[i * W + j] = true;
        }
    bool r = dp[la * W + lb];
    free(dp);
    return r;
}

bool word_break(const char *s, const char **dict, int k) {
    int n = (int)strlen(s);
    bool *dp = calloc((size_t)n + 1, sizeof(bool));
    dp[0] = true;
    for (int i = 1; i <= n; i++)
        for (int j = 0; j < i && !dp[i]; j++) {
            if (!dp[j]) continue;
            for (int w = 0; w < k; w++)
                if ((int)strlen(dict[w]) == i - j && strncmp(s + j, dict[w], (size_t)(i - j)) == 0) { dp[i] = true; break; }
        }
    bool r = dp[n];
    free(dp);
    return r;
}

int min_insertions_to_palindrome(const char *s) { return (int)strlen(s) - longest_palindromic_subsequence(s); }

int palindrome_partition_min_cuts(const char *s) {
    int n = (int)strlen(s);
    bool *pal = calloc((size_t)n * (size_t)n, sizeof(bool));
    int *cut = malloc(sizeof(int) * (size_t)n);
    for (int i = 0; i < n; i++) {
        cut[i] = i;
        for (int j = 0; j <= i; j++)
            if (s[i] == s[j] && (i - j < 2 || pal[(j + 1) * n + i - 1])) {
                pal[j * n + i] = true;
                cut[i] = j == 0 ? 0 : MIN(cut[i], cut[j - 1] + 1);
            }
    }
    int r = cut[n - 1];
    free(pal);
    free(cut);
    return r;
}

/* -------------------------------------------- Interval / partition DP */

int matrix_chain(const int *dims, int nd) {
    int n = nd - 1;
    int *dp = calloc((size_t)n * (size_t)n, sizeof(int));
    for (int len = 2; len <= n; len++)
        for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1;
            dp[i * n + j] = INT_MAX;
            for (int k = i; k < j; k++)
                dp[i * n + j] = MIN(dp[i * n + j], dp[i * n + k] + dp[(k + 1) * n + j] + dims[i] * dims[k + 1] * dims[j + 1]);
        }
    int r = dp[n - 1];
    free(dp);
    return r;
}

int burst_balloons(const int *nums, int n) {
    int *a = malloc(sizeof(int) * (size_t)(n + 2));
    a[0] = a[n + 1] = 1;
    memcpy(a + 1, nums, sizeof(int) * (size_t)n);
    int W = n + 2;
    int *dp = calloc((size_t)W * (size_t)W, sizeof(int));
    for (int len = 1; len <= n; len++)
        for (int l = 1; l + len - 1 <= n; l++) {
            int r = l + len - 1;
            for (int k = l; k <= r; k++)
                dp[l * W + r] = MAX(dp[l * W + r], dp[l * W + k - 1] + a[l - 1] * a[k] * a[r + 1] + dp[(k + 1) * W + r]);
        }
    int res = dp[1 * W + n];
    free(a);
    free(dp);
    return res;
}

int min_cost_to_cut_stick(int n, const int *cuts, int k) {
    int m = k + 2;
    int *c = malloc(sizeof(int) * (size_t)m);
    c[0] = 0;
    memcpy(c + 1, cuts, sizeof(int) * (size_t)k);
    qsort(c + 1, (size_t)k, sizeof(int), cmp_int);
    c[m - 1] = n;
    int *dp = calloc((size_t)m * (size_t)m, sizeof(int));
    for (int len = 2; len < m; len++)
        for (int i = 0; i + len < m; i++) {
            int j = i + len;
            dp[i * m + j] = INT_MAX;
            for (int x = i + 1; x < j; x++) dp[i * m + j] = MIN(dp[i * m + j], dp[i * m + x] + dp[x * m + j] + c[j] - c[i]);
        }
    int r = dp[m - 1];
    free(c);
    free(dp);
    return r;
}

int boolean_parenthesization(const char *sym, const char *ops) {
    int n = (int)strlen(sym);
    int *t = calloc((size_t)n * (size_t)n, sizeof(int)), *f = calloc((size_t)n * (size_t)n, sizeof(int));
    for (int i = 0; i < n; i++) { t[i * n + i] = sym[i] == 'T'; f[i * n + i] = 1 - t[i * n + i]; }
    for (int len = 2; len <= n; len++)
        for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1;
            for (int k = i; k < j; k++) {
                int lt = t[i * n + k], lf = f[i * n + k], rt = t[(k + 1) * n + j], rf = f[(k + 1) * n + j];
                int total = (lt + lf) * (rt + rf);
                switch (ops[k]) {
                    case '&': t[i * n + j] += lt * rt; f[i * n + j] += total - lt * rt; break;
                    case '|': f[i * n + j] += lf * rf; t[i * n + j] += total - lf * rf; break;
                    default:  t[i * n + j] += lt * rf + lf * rt; f[i * n + j] += lt * rt + lf * rf;
                }
            }
        }
    int r = t[n - 1];
    free(t);
    free(f);
    return r;
}

/* ------------------------------------------------------------- Tree DP */

/* returns {skip, take} through the two out-parameters */
static void rob(const TreeNode *n, int *skip, int *take) {
    if (!n) { *skip = *take = 0; return; }
    int ls, lt, rs, rt;
    rob(n->left, &ls, &lt);
    rob(n->right, &rs, &rt);
    *skip = MAX(ls, lt) + MAX(rs, rt);
    *take = n->val + ls + rs;
}

int house_robber_tree(const TreeNode *r) {
    int skip, take;
    rob(r, &skip, &take);
    return MAX(skip, take);
}

/* --------------------------------------------------- Graph / bitmask DP */

int tsp(const int *dist, int n) {
    int FULL = 1 << n, BIG = INT_MAX / 2;
    int *dp = malloc(sizeof(int) * (size_t)FULL * (size_t)n);
    for (int i = 0; i < FULL * n; i++) dp[i] = BIG;
    dp[1 * n + 0] = 0;
    for (int mask = 1; mask < FULL; mask++)
        for (int last = 0; last < n; last++) {
            if (dp[mask * n + last] >= BIG || ((mask >> last) & 1) == 0) continue;
            for (int nx = 0; nx < n; nx++)
                if (((mask >> nx) & 1) == 0) {
                    int nm = mask | (1 << nx);
                    dp[nm * n + nx] = MIN(dp[nm * n + nx], dp[mask * n + last] + dist[last * n + nx]);
                }
        }
    int best = BIG;
    for (int last = 1; last < n; last++) best = MIN(best, dp[(FULL - 1) * n + last] + dist[last * n]);
    free(dp);
    return best;
}

/* digit DP: pos = digit position, tight = still equal to the prefix of n */
static int digit_dp(const char *s, int len, int pos, bool tight, int memo[][2]) {
    if (pos == len) return 1;
    if (memo[pos][tight] >= 0) return memo[pos][tight];
    int lim = tight ? s[pos] - '0' : 9, total = 0;
    for (int d = 0; d <= lim; d++) if (d != 4) total += digit_dp(s, len, pos + 1, tight && d == lim, memo);
    return memo[pos][tight] = total;
}

int count_without_digit4(int n) {
    char s[16];
    snprintf(s, sizeof s, "%d", n);
    int len = (int)strlen(s), memo[16][2];
    for (int i = 0; i < 16; i++) memo[i][0] = memo[i][1] = -1;
    return digit_dp(s, len, 0, true, memo) - 1;          /* -1 removes the number 0 itself */
}

ll *sos_dp(const ll *a, int bits) {
    int size = 1 << bits;
    ll *f = malloc(sizeof(ll) * (size_t)size);
    memcpy(f, a, sizeof(ll) * (size_t)size);
    for (int b = 0; b < bits; b++)
        for (int mask = 0; mask < size; mask++) if ((mask >> b) & 1) f[mask] += f[mask ^ (1 << b)];
    return f;
}

int longest_path_dag(const Graph *g) {
    IntVec order;
    iv_init(&order);
    g_topo_sort_dfs(g, &order);
    int *d = calloc((size_t)g->n, sizeof(int));
    int best = 0;
    for (int k = 0; k < order.len; k++) {
        int u = order.data[k];
        for (int i = 0; i < g->adj[u].len; i++) {
            int v = g->adj[u].e[i].to;
            d[v] = MAX(d[v], d[u] + 1);
            best = MAX(best, d[v]);
        }
    }
    free(d);
    iv_free(&order);
    return best;
}
