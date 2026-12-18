#include "backtracking_greedy.h"
#include "stralgo.h"

static int cmp_int(const void *x, const void *y) { int a = *(const int *)x, b = *(const int *)y; return (a > b) - (a < b); }

/* ============================================================ Backtracking */

static void sub_rec(const int *a, int n, int i, IntVec *cur, IntLists *res) {
    if (i == n) { il_push(res, cur->data, cur->len); return; }
    sub_rec(a, n, i + 1, cur, res);                         /* skip a[i] */
    iv_push(cur, a[i]);                                     /* take a[i] */
    sub_rec(a, n, i + 1, cur, res);
    iv_pop(cur);
}

void bt_subsets(const int *a, int n, IntLists *out) {
    IntVec cur;
    iv_init(&cur);
    sub_rec(a, n, 0, &cur, out);
    iv_free(&cur);
}

static void perm_rec(const int *a, int n, bool *used, IntVec *cur, IntLists *res) {
    if (cur->len == n) { il_push(res, cur->data, cur->len); return; }
    for (int i = 0; i < n; i++) {
        if (used[i]) continue;
        used[i] = true;
        iv_push(cur, a[i]);
        perm_rec(a, n, used, cur, res);
        iv_pop(cur);
        used[i] = false;
    }
}

void bt_permutations(const int *a, int n, IntLists *out) {
    bool *used = calloc((size_t)(n > 0 ? n : 1), sizeof(bool));
    IntVec cur;
    iv_init(&cur);
    perm_rec(a, n, used, &cur, out);
    iv_free(&cur);
    free(used);
}

static void comb_rec(int n, int k, int start, IntVec *cur, IntLists *res) {
    if (cur->len == k) { il_push(res, cur->data, cur->len); return; }
    for (int i = start; i <= n; i++) { iv_push(cur, i); comb_rec(n, k, i + 1, cur, res); iv_pop(cur); }
}

void bt_combinations(int n, int k, IntLists *out) {
    IntVec cur;
    iv_init(&cur);
    comb_rec(n, k, 1, &cur, out);
    iv_free(&cur);
}

static void cs_rec(const int *a, int n, int rem, int start, IntVec *cur, IntLists *res) {
    if (rem == 0) { il_push(res, cur->data, cur->len); return; }
    for (int i = start; i < n && a[i] <= rem; i++) {
        iv_push(cur, a[i]);
        cs_rec(a, n, rem - a[i], i, cur, res);              /* i, not i+1: the same number may be reused */
        iv_pop(cur);
    }
}

void bt_combination_sum(const int *c, int n, int target, IntLists *out) {
    int *a = malloc(sizeof(int) * (size_t)n);
    memcpy(a, c, sizeof(int) * (size_t)n);
    qsort(a, (size_t)n, sizeof(int), cmp_int);
    IntVec cur;
    iv_init(&cur);
    cs_rec(a, n, target, 0, &cur, out);
    iv_free(&cur);
    free(a);
}

static int queens(int n, int row, int cols, int d1, int d2) {
    if (row == n) return 1;
    int count = 0;
    for (int c = 0; c < n; c++) {
        int a = 1 << c, b = 1 << (row + c), d = 1 << (row - c + n - 1);
        if ((cols & a) || (d1 & b) || (d2 & d)) continue;   /* bitmasks give instant pruning */
        count += queens(n, row + 1, cols | a, d1 | b, d2 | d);
    }
    return count;
}

int n_queens(int n) { return queens(n, 0, 0, 0, 0); }

static bool place(int *pos, int row, int n) {
    if (row == n) return true;
    for (int c = 0; c < n; c++) {
        bool ok = true;
        for (int r = 0; r < row && ok; r++) if (pos[r] == c || abs(pos[r] - c) == row - r) ok = false;
        if (ok) { pos[row] = c; if (place(pos, row + 1, n)) return true; }
    }
    return false;
}

bool n_queens_one(int n, int *pos) { return place(pos, 0, n); }

static bool sudoku_ok(const int *b, int r, int c, int v) {
    for (int i = 0; i < 9; i++)
        if (b[r * 9 + i] == v || b[i * 9 + c] == v || b[(r / 3 * 3 + i / 3) * 9 + c / 3 * 3 + i % 3] == v) return false;
    return true;
}

bool solve_sudoku(int *b) {
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++) {
            if (b[r * 9 + c] != 0) continue;
            for (int v = 1; v <= 9; v++)
                if (sudoku_ok(b, r, c, v)) {
                    b[r * 9 + c] = v;
                    if (solve_sudoku(b)) return true;
                    b[r * 9 + c] = 0;
                }
            return false;
        }
    return true;
}

static const int RDR[4] = {1, 0, 0, -1}, RDC[4] = {0, -1, 1, 0};
static const char RCH[4] = {'D', 'L', 'R', 'U'};

static bool rat(const int *m, int n, int r, int c, bool *seen, char *path, int *len) {
    if (r == n - 1 && c == n - 1) return true;
    seen[r * n + c] = true;
    for (int k = 0; k < 4; k++) {
        int nr = r + RDR[k], nc = c + RDC[k];
        if (nr < 0 || nc < 0 || nr >= n || nc >= n || m[nr * n + nc] == 0 || seen[nr * n + nc]) continue;
        path[(*len)++] = RCH[k];
        if (rat(m, n, nr, nc, seen, path, len)) return true;
        (*len)--;
    }
    seen[r * n + c] = false;
    return false;
}

bool rat_in_maze(const int *m, int n, char *path) {
    if (m[0] == 0) return false;
    bool *seen = calloc((size_t)n * (size_t)n, sizeof(bool));
    int len = 0;
    bool ok = rat(m, n, 0, 0, seen, path, &len);
    path[ok ? len : 0] = '\0';
    free(seen);
    return ok;
}

static bool ws(char *g, int rows, int cols, const char *w, int k, int r, int c) {
    if (w[k] == '\0') return true;
    if (r < 0 || c < 0 || r >= rows || c >= cols || g[r * cols + c] != w[k]) return false;
    char t = g[r * cols + c];
    g[r * cols + c] = '#';                                  /* mark as used */
    bool ok = ws(g, rows, cols, w, k + 1, r + 1, c) || ws(g, rows, cols, w, k + 1, r - 1, c) ||
              ws(g, rows, cols, w, k + 1, r, c + 1) || ws(g, rows, cols, w, k + 1, r, c - 1);
    g[r * cols + c] = t;                                    /* undo */
    return ok;
}

bool word_search(char *g, int rows, int cols, const char *w) {
    for (int i = 0; i < rows; i++) for (int j = 0; j < cols; j++) if (ws(g, rows, cols, w, 0, i, j)) return true;
    return false;
}

static void gp(int n, int open, int close, char *buf, int len, StrVec *res) {
    if (len == 2 * n) { buf[len] = '\0'; sv_push(res, buf); return; }
    if (open < n) { buf[len] = '('; gp(n, open + 1, close, buf, len + 1, res); }
    if (close < open) { buf[len] = ')'; gp(n, open, close + 1, buf, len + 1, res); }
}

void generate_parentheses(int n, StrVec *out) {
    char *buf = malloc((size_t)(2 * n) + 1);
    gp(n, 0, 0, buf, 0, out);
    free(buf);
}

static bool is_pal_range(const char *s, int i, int j) {
    while (i < j) if (s[i++] != s[j--]) return false;
    return true;
}

static void pp(const char *s, int n, int start, char *buf, int len, StrVec *res) {
    if (start == n) { buf[len > 0 ? len - 1 : 0] = '\0'; sv_push(res, buf); return; }   /* drop the trailing '|' */
    for (int e = start + 1; e <= n; e++) {
        if (!is_pal_range(s, start, e - 1)) continue;
        int add = e - start;
        memcpy(buf + len, s + start, (size_t)add);
        buf[len + add] = '|';
        pp(s, n, e, buf, len + add + 1, res);
    }
}

void palindrome_partitions(const char *s, StrVec *out) {
    int n = (int)strlen(s);
    char *buf = malloc((size_t)(2 * n) + 2);
    pp(s, n, 0, buf, 0, out);
    free(buf);
}

static bool gc(const Graph *g, int m, int *color, int v) {
    if (v == g->n) return true;
    for (int c = 1; c <= m; c++) {
        bool ok = true;
        for (int i = 0; i < g->adj[v].len; i++) if (color[g->adj[v].e[i].to] == c) { ok = false; break; }
        if (!ok) continue;
        color[v] = c;
        if (gc(g, m, color, v + 1)) return true;
        color[v] = 0;
    }
    return false;
}

bool graph_coloring(const Graph *g, int m) {
    int *color = calloc((size_t)g->n, sizeof(int));
    bool r = gc(g, m, color, 0);
    free(color);
    return r;
}

static bool ham(const Graph *g, int u, int count, bool *seen) {
    if (count == g->n) return true;
    for (int i = 0; i < g->adj[u].len; i++) {
        int v = g->adj[u].e[i].to;
        if (seen[v]) continue;
        seen[v] = true;
        if (ham(g, v, count + 1, seen)) return true;
        seen[v] = false;
    }
    return false;
}

bool hamiltonian_path(const Graph *g) {
    bool *seen = calloc((size_t)g->n, sizeof(bool));
    bool found = false;
    for (int s = 0; s < g->n && !found; s++) {
        memset(seen, 0, sizeof(bool) * (size_t)g->n);
        seen[s] = true;
        found = ham(g, s, 1, seen);
    }
    free(seen);
    return found;
}

static const int KDX[8] = {2, 1, -1, -2, -2, -1, 1, 2}, KDY[8] = {1, 2, 2, 1, -1, -2, -2, -1};

static int knight_degree(const int *b, int n, int x, int y) {
    int d = 0;
    for (int k = 0; k < 8; k++) {
        int nx = x + KDX[k], ny = y + KDY[k];
        if (nx >= 0 && ny >= 0 && nx < n && ny < n && b[nx * n + ny] == -1) d++;
    }
    return d;
}

static bool tour(int *b, int n, int x, int y, int step) {
    if (step == n * n) return true;
    int nx[8], ny[8], deg[8], cnt = 0;
    for (int k = 0; k < 8; k++) {
        int tx = x + KDX[k], ty = y + KDY[k];
        if (tx >= 0 && ty >= 0 && tx < n && ty < n && b[tx * n + ty] == -1) {
            nx[cnt] = tx; ny[cnt] = ty; deg[cnt] = knight_degree(b, n, tx, ty); cnt++;
        }
    }
    for (int i = 1; i < cnt; i++) {                         /* stable insertion sort: Warnsdorff, fewest onward moves first */
        int tx = nx[i], ty = ny[i], td = deg[i], j = i - 1;
        while (j >= 0 && deg[j] > td) { nx[j + 1] = nx[j]; ny[j + 1] = ny[j]; deg[j + 1] = deg[j]; j--; }
        nx[j + 1] = tx; ny[j + 1] = ty; deg[j + 1] = td;
    }
    for (int i = 0; i < cnt; i++) {
        b[nx[i] * n + ny[i]] = step;
        if (tour(b, n, nx[i], ny[i], step + 1)) return true;
        b[nx[i] * n + ny[i]] = -1;
    }
    return false;
}

bool knights_tour(int n, int *board) {
    for (int i = 0; i < n * n; i++) board[i] = -1;
    board[0] = 0;
    return tour(board, n, 0, 0, 1);
}

/* =============================================================== Greedy */

static int cmp_pair_by_second(const void *x, const void *y) {
    const int *a = x, *b = y;
    return (a[1] > b[1]) - (a[1] < b[1]);
}
static int cmp_pair_by_first(const void *x, const void *y) {
    const int *a = x, *b = y;
    return (a[0] > b[0]) - (a[0] < b[0]);
}
static int cmp_pair_profit_desc(const void *x, const void *y) {
    const int *a = x, *b = y;
    return (b[1] > a[1]) - (b[1] < a[1]);
}

static int *copy_ints(const int *a, int n) {
    int *c = malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    memcpy(c, a, sizeof(int) * (size_t)n);
    return c;
}

int activity_selection(const int *acts, int n) {
    int *a = copy_ints(acts, 2 * n);
    qsort(a, (size_t)n, 2 * sizeof(int), cmp_pair_by_second);   /* earliest finish first */
    int count = 0, end = INT_MIN;
    for (int i = 0; i < n; i++) if (a[2 * i] >= end) { count++; end = a[2 * i + 1]; }
    free(a);
    return count;
}

int erase_overlap_intervals(const int *iv, int n) { return n - activity_selection(iv, n); }

typedef struct { const int *wt, *val; } KnapCtx;
static const KnapCtx *g_knap;
static int cmp_ratio_desc(const void *x, const void *y) {
    int a = *(const int *)x, b = *(const int *)y;
    double ra = (double)g_knap->val[a] / g_knap->wt[a], rb = (double)g_knap->val[b] / g_knap->wt[b];
    return (rb > ra) - (rb < ra);
}

double fractional_knapsack(const int *wt, const int *val, int n, int cap) {
    int *idx = malloc(sizeof(int) * (size_t)n);
    for (int i = 0; i < n; i++) idx[i] = i;
    KnapCtx ctx = {wt, val};
    g_knap = &ctx;
    qsort(idx, (size_t)n, sizeof(int), cmp_ratio_desc);     /* best value per kg first */
    double total = 0;
    for (int k = 0; k < n && cap > 0; k++) {
        int i = idx[k], take = MIN(cap, wt[i]);
        total += (double)val[i] * take / wt[i];
        cap -= take;
    }
    free(idx);
    return total;
}

int job_sequencing(const int *jobs, int n) {
    int *a = copy_ints(jobs, 2 * n);
    qsort(a, (size_t)n, 2 * sizeof(int), cmp_pair_profit_desc);
    int max_d = 0;
    for (int i = 0; i < n; i++) max_d = MAX(max_d, a[2 * i]);
    bool *slot = calloc((size_t)max_d + 1, sizeof(bool));
    int profit = 0;
    for (int i = 0; i < n; i++)
        for (int t = MIN(max_d, a[2 * i]); t > 0; t--)
            if (!slot[t]) { slot[t] = true; profit += a[2 * i + 1]; break; }
    free(slot);
    free(a);
    return profit;
}

typedef struct HNode { int ch, freq; struct HNode *l, *r; } HNode;

static void huff_codes(const HNode *n, char *buf, int depth, char *codes[256]) {
    if (!n->l) {
        buf[depth] = '\0';
        codes[n->ch] = malloc((size_t)depth + 2);
        if (depth == 0) memcpy(codes[n->ch], "0", 2);       /* single-symbol text gets the code "0" */
        else memcpy(codes[n->ch], buf, (size_t)depth + 1);  /* includes the '\0' */
        return;
    }
    buf[depth] = '0'; huff_codes(n->l, buf, depth + 1, codes);
    buf[depth] = '1'; huff_codes(n->r, buf, depth + 1, codes);
}

static void huff_free(HNode *n) { if (!n) return; huff_free(n->l); huff_free(n->r); free(n); }

void huffman(const char *text, char *codes[256]) {
    for (int i = 0; i < 256; i++) codes[i] = NULL;
    int freq[256] = {0};
    for (const char *p = text; *p; p++) freq[(unsigned char)*p]++;
    Heap pq;
    heap_init(&pq);
    int order = 0;
    for (int c = 0; c < 256; c++) {
        if (!freq[c]) continue;
        HNode *n = calloc(1, sizeof(HNode));
        n->ch = c; n->freq = freq[c];
        heap_push(&pq, (ll)n->freq * 100000 + order++, (ll)(size_t)n, 0);   /* key = freq, ties by creation order */
    }
    if (pq.len == 0) { heap_free(&pq); return; }
    HeapItem x, y;
    while (pq.len > 1) {
        heap_pop(&pq, &x);
        heap_pop(&pq, &y);
        HNode *a = (HNode *)(size_t)x.a, *b = (HNode *)(size_t)y.a;
        HNode *p = calloc(1, sizeof(HNode));
        p->freq = a->freq + b->freq; p->l = a; p->r = b;
        heap_push(&pq, (ll)p->freq * 100000 + order++, (ll)(size_t)p, 0);
    }
    heap_pop(&pq, &x);
    HNode *root = (HNode *)(size_t)x.a;
    char buf[300];
    huff_codes(root, buf, 0, codes);
    huff_free(root);
    heap_free(&pq);
}

void huffman_free(char *codes[256]) {
    for (int i = 0; i < 256; i++) { free(codes[i]); codes[i] = NULL; }
}

int optimal_merge(const int *sizes, int n) {
    Heap pq;
    heap_init(&pq);
    for (int i = 0; i < n; i++) heap_push(&pq, sizes[i], 0, 0);
    int cost = 0;
    HeapItem x, y;
    while (pq.len > 1) {
        heap_pop(&pq, &x);
        heap_pop(&pq, &y);
        int s = (int)(x.key + y.key);
        cost += s;
        heap_push(&pq, s, 0, 0);
    }
    heap_free(&pq);
    return cost;
}

int gas_station(const int *gas, const int *cost, int n) {
    int total = 0, tank = 0, start = 0;
    for (int i = 0; i < n; i++) {
        int d = gas[i] - cost[i];
        total += d;
        tank += d;
        if (tank < 0) { start = i + 1; tank = 0; }
    }
    return total >= 0 ? start : -1;
}

bool can_jump(const int *a, int n) {
    int far = 0;
    for (int i = 0; i < n; i++) { if (i > far) return false; far = MAX(far, i + a[i]); }
    return true;
}

int min_platforms(const int *arr, const int *dep, int n) {
    int *a = copy_ints(arr, n), *d = copy_ints(dep, n);
    qsort(a, (size_t)n, sizeof(int), cmp_int);
    qsort(d, (size_t)n, sizeof(int), cmp_int);
    int need = 0, best = 0, j = 0;
    for (int i = 0; i < n; i++) {
        while (d[j] < a[i]) { j++; need--; }
        need++;
        best = MAX(best, need);
    }
    free(a);
    free(d);
    return best;
}

int min_arrows(const int *pts, int n) {
    if (n == 0) return 0;
    int *p = copy_ints(pts, 2 * n);
    qsort(p, (size_t)n, 2 * sizeof(int), cmp_pair_by_second);
    int arrows = 1;
    ll end = p[1];
    for (int i = 0; i < n; i++) if (p[2 * i] > end) { arrows++; end = p[2 * i + 1]; }
    free(p);
    return arrows;
}

int meeting_rooms(const int *iv, int n) {
    int *a = copy_ints(iv, 2 * n);
    qsort(a, (size_t)n, 2 * sizeof(int), cmp_pair_by_first);
    Heap ends;
    heap_init(&ends);
    for (int i = 0; i < n; i++) {
        HeapItem top;
        if (heap_peek(&ends, &top) && top.key <= a[2 * i]) heap_pop(&ends, &top);   /* reuse a free room */
        heap_push(&ends, a[2 * i + 1], 0, 0);
    }
    int rooms = ends.len;
    heap_free(&ends);
    free(a);
    return rooms;
}

int task_scheduler(const char *tasks, int n) {
    int f[26] = {0}, mx = 0, max_count = 0, total = 0;
    for (const char *c = tasks; *c; c++) { f[*c - 'A']++; total++; }
    for (int i = 0; i < 26; i++) mx = MAX(mx, f[i]);
    for (int i = 0; i < 26; i++) if (f[i] == mx) max_count++;
    return MAX(total, (mx - 1) * (n + 1) + max_count);
}

int greedy_coins(const int *coins_desc, int k, int amount) {
    int count = 0;
    for (int i = 0; i < k; i++) { count += amount / coins_desc[i]; amount %= coins_desc[i]; }
    return amount == 0 ? count : -1;
}
