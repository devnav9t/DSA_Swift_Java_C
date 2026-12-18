#include "stralgo.h"

static char *dup_n(const char *s, int n) {
    char *r = malloc((size_t)n + 1);
    memcpy(r, s, (size_t)n);
    r[n] = '\0';
    return r;
}

/* ------------------------------------------------------------------ Basics */

void char_frequency(const char *s, int freq[26]) {
    for (int i = 0; i < 26; i++) freq[i] = 0;
    for (; *s; s++) if (*s >= 'a' && *s <= 'z') freq[*s - 'a']++;
}

bool is_anagram(const char *a, const char *b) {
    int fa[26], fb[26];
    char_frequency(a, fa);
    char_frequency(b, fb);
    return memcmp(fa, fb, sizeof fa) == 0;
}

bool is_palindrome(const char *s) {
    for (int i = 0, j = (int)strlen(s) - 1; i < j; i++, j--) if (s[i] != s[j]) return false;
    return true;
}

char *str_reverse(const char *s) {
    int n = (int)strlen(s);
    char *r = malloc((size_t)n + 1);
    for (int i = 0; i < n; i++) r[i] = s[n - 1 - i];
    r[n] = '\0';
    return r;
}

/* -------------------------------------------------------- Pattern matching */

void naive_search(const char *t, const char *p, IntVec *out) {
    int n = (int)strlen(t), m = (int)strlen(p);
    for (int i = 0; i + m <= n; i++) if (strncmp(t + i, p, (size_t)m) == 0) iv_push(out, i);
}

int *prefix_function(const char *p) {
    int m = (int)strlen(p);
    int *lps = calloc((size_t)(m > 0 ? m : 1), sizeof(int));
    for (int i = 1, k = 0; i < m; i++) {
        while (k > 0 && p[i] != p[k]) k = lps[k - 1];
        if (p[i] == p[k]) k++;
        lps[i] = k;
    }
    return lps;
}

void kmp_search(const char *t, const char *p, IntVec *out) {
    int n = (int)strlen(t), m = (int)strlen(p);
    if (m == 0) return;
    int *lps = prefix_function(p);
    for (int i = 0, k = 0; i < n; i++) {
        while (k > 0 && t[i] != p[k]) k = lps[k - 1];
        if (t[i] == p[k]) k++;
        if (k == m) { iv_push(out, i - k + 1); k = lps[k - 1]; }
    }
    free(lps);
}

void rabin_karp(const char *t, const char *p, IntVec *out) {
    int n = (int)strlen(t), m = (int)strlen(p);
    if (m == 0 || m > n) return;
    const ll MOD = 1000000007LL, B = 131;
    ll hp = 0, ht = 0, pw = 1;
    for (int i = 0; i < m; i++) {
        hp = (hp * B + (unsigned char)p[i]) % MOD;
        ht = (ht * B + (unsigned char)t[i]) % MOD;
        if (i > 0) pw = pw * B % MOD;
    }
    for (int i = 0;; i++) {
        if (hp == ht && strncmp(t + i, p, (size_t)m) == 0) iv_push(out, i);   /* verify: avoid false positives */
        if (i + m >= n) break;
        ht = ((ht - (unsigned char)t[i] * pw % MOD + MOD) * B + (unsigned char)t[i + m]) % MOD;
    }
}

int *z_function(const char *s) {
    int n = (int)strlen(s);
    int *z = calloc((size_t)(n > 0 ? n : 1), sizeof(int));
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        if (i < r) z[i] = MIN(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) { l = i; r = i + z[i]; }
    }
    return z;
}

void z_search(const char *t, const char *p, IntVec *out) {
    int n = (int)strlen(t), m = (int)strlen(p);
    if (m == 0) return;
    char *joined = malloc((size_t)(m + n) + 2);
    memcpy(joined, p, (size_t)m);
    joined[m] = '\x01';                                    /* separator that is not in either string */
    memcpy(joined + m + 1, t, (size_t)n + 1);
    int *z = z_function(joined);
    for (int i = m + 1; i < m + 1 + n; i++) if (z[i] == m) iv_push(out, i - m - 1);
    free(z);
    free(joined);
}

void horspool(const char *t, const char *p, IntVec *out) {
    int n = (int)strlen(t), m = (int)strlen(p);
    if (m == 0 || m > n) return;
    int shift[256];
    for (int i = 0; i < 256; i++) shift[i] = m;
    for (int i = 0; i < m - 1; i++) shift[(unsigned char)p[i]] = m - 1 - i;
    int i = 0;
    while (i <= n - m) {
        int j = m - 1;
        while (j >= 0 && t[i + j] == p[j]) j--;
        if (j < 0) iv_push(out, i);
        i += shift[(unsigned char)t[i + m - 1]];
    }
}

typedef struct { int go[26]; int fail; IntVec out; } AcNode;

void aho_corasick(const char *text, const char **patterns, int k, StrVec *out) {
    int cap = 8, cnt = 1;
    AcNode *nodes = malloc(sizeof(AcNode) * (size_t)cap);
    for (int c = 0; c < 26; c++) nodes[0].go[c] = -1;
    nodes[0].fail = 0;
    iv_init(&nodes[0].out);
    for (int pi = 0; pi < k; pi++) {                      /* 1) build the trie */
        int cur = 0;
        for (const char *s = patterns[pi]; *s; s++) {
            int x = *s - 'a';
            if (nodes[cur].go[x] == -1) {
                if (cnt == cap) { cap *= 2; nodes = realloc(nodes, sizeof(AcNode) * (size_t)cap); }
                for (int c = 0; c < 26; c++) nodes[cnt].go[c] = -1;
                nodes[cnt].fail = 0;
                iv_init(&nodes[cnt].out);
                nodes[cur].go[x] = cnt++;
            }
            cur = nodes[cur].go[x];
        }
        iv_push(&nodes[cur].out, pi);
    }
    int *q = malloc(sizeof(int) * (size_t)cnt);           /* 2) failure links with BFS */
    int head = 0, tail = 0;
    for (int c = 0; c < 26; c++) {
        int v = nodes[0].go[c];
        if (v == -1) nodes[0].go[c] = 0; else { nodes[v].fail = 0; q[tail++] = v; }
    }
    while (head < tail) {
        int u = q[head++];
        for (int c = 0; c < 26; c++) {
            int v = nodes[u].go[c];
            if (v == -1) nodes[u].go[c] = nodes[nodes[u].fail].go[c];
            else {
                nodes[v].fail = nodes[nodes[u].fail].go[c];
                const IntVec *fo = &nodes[nodes[v].fail].out;
                for (int i = 0; i < fo->len; i++) iv_push(&nodes[v].out, fo->data[i]);
                q[tail++] = v;
            }
        }
    }
    int cur = 0;                                          /* 3) scan the text */
    for (int i = 0; text[i]; i++) {
        cur = nodes[cur].go[text[i] - 'a'];
        for (int j = 0; j < nodes[cur].out.len; j++) {
            int pi = nodes[cur].out.data[j];
            char buf[512];
            snprintf(buf, sizeof buf, "%s@%d", patterns[pi], i - (int)strlen(patterns[pi]) + 1);
            sv_push(out, buf);
        }
    }
    for (int i = 0; i < cnt; i++) iv_free(&nodes[i].out);
    free(nodes);
    free(q);
}

/* ------------------------------------------------------- Advanced strings */

char *longest_palindrome(const char *s) {
    int n = (int)strlen(s);
    if (n == 0) return dup_n("", 0);
    int tl = 2 * n + 3;                                   /* ^ # c # c # ... # $ */
    char *t = malloc((size_t)tl + 1);
    int k = 0;
    t[k++] = '^';
    for (int i = 0; i < n; i++) { t[k++] = '#'; t[k++] = s[i]; }
    t[k++] = '#';
    t[k++] = '$';
    t[k] = '\0';
    int *p = calloc((size_t)tl, sizeof(int));
    int c = 0, r = 0, best = 0, bi = 0;
    for (int i = 1; i < tl - 1; i++) {
        if (i < r) p[i] = MIN(r - i, p[2 * c - i]);
        while (t[i + 1 + p[i]] == t[i - 1 - p[i]]) p[i]++;
        if (i + p[i] > r) { c = i; r = i + p[i]; }
        if (p[i] > best) { best = p[i]; bi = i; }
    }
    int start = (bi - best) / 2;
    char *res = dup_n(s + start, best);
    free(t);
    free(p);
    return res;
}

static const char *g_sa_text;                             /* used by the qsort comparator below */
static int cmp_suffix(const void *x, const void *y) { return strcmp(g_sa_text + *(const int *)x, g_sa_text + *(const int *)y); }

int *suffix_array(const char *s) {
    int n = (int)strlen(s);
    int *r = malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    for (int i = 0; i < n; i++) r[i] = i;
    g_sa_text = s;
    qsort(r, (size_t)n, sizeof(int), cmp_suffix);
    return r;
}

int *lcp_array(const char *s, const int *sa) {
    int n = (int)strlen(s);
    int *rank = malloc(sizeof(int) * (size_t)(n > 0 ? n : 1)), *lcp = calloc((size_t)(n > 0 ? n : 1), sizeof(int));
    for (int i = 0; i < n; i++) rank[sa[i]] = i;
    for (int i = 0, h = 0; i < n; i++) {
        if (rank[i] > 0) {
            int j = sa[rank[i] - 1];
            while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
            lcp[rank[i]] = h;
            if (h > 0) h--;
        } else h = 0;
    }
    free(rank);
    return lcp;
}

char *longest_repeated_substring(const char *s) {
    int n = (int)strlen(s);
    int *sa = suffix_array(s), *lcp = lcp_array(s, sa);
    int best = 0, at = 0;
    for (int i = 1; i < n; i++) if (lcp[i] > best) { best = lcp[i]; at = sa[i]; }
    char *r = dup_n(s + at, best);
    free(sa);
    free(lcp);
    return r;
}

char *longest_common_substring(const char *a, const char *b) {
    int la = (int)strlen(a), lb = (int)strlen(b), W = lb + 1;
    int *dp = calloc((size_t)(la + 1) * (size_t)W, sizeof(int));
    int best = 0, end = 0;
    for (int i = 1; i <= la; i++)
        for (int j = 1; j <= lb; j++)
            if (a[i - 1] == b[j - 1]) {
                dp[i * W + j] = dp[(i - 1) * W + j - 1] + 1;
                if (dp[i * W + j] > best) { best = dp[i * W + j]; end = i; }
            }
    free(dp);
    return dup_n(a + end - best, best);
}

void lyndon_factorization(const char *s, StrVec *out) {
    int n = (int)strlen(s), i = 0;
    while (i < n) {
        int j = i + 1, k = i;
        while (j < n && s[k] <= s[j]) { k = s[k] < s[j] ? i : k + 1; j++; }
        while (i <= k) {
            char *piece = dup_n(s + i, j - k);
            sv_push(out, piece);
            free(piece);
            i += j - k;
        }
    }
}

static const char *g_bwt_text;
static int g_bwt_n;
static int cmp_rotation(const void *x, const void *y) {
    int a = *(const int *)x, b = *(const int *)y;
    for (int i = 0; i < g_bwt_n; i++) {                   /* compare the two rotations char by char */
        char ca = g_bwt_text[(a + i) % g_bwt_n], cb = g_bwt_text[(b + i) % g_bwt_n];
        if (ca != cb) return (unsigned char)ca < (unsigned char)cb ? -1 : 1;
    }
    return 0;
}

char *bwt(const char *s) {
    int n = (int)strlen(s) + 1;
    char *t = malloc((size_t)n + 1);
    memcpy(t, s, (size_t)n - 1);
    t[n - 1] = '$';
    t[n] = '\0';
    int *idx = malloc(sizeof(int) * (size_t)n);
    for (int i = 0; i < n; i++) idx[i] = i;
    g_bwt_text = t;
    g_bwt_n = n;
    qsort(idx, (size_t)n, sizeof(int), cmp_rotation);
    char *out = malloc((size_t)n + 1);
    for (int i = 0; i < n; i++) out[i] = t[(idx[i] + n - 1) % n];
    out[n] = '\0';
    free(idx);
    free(t);
    return out;
}

char *inverse_bwt(const char *last) {
    int n = (int)strlen(last);
    /* Rebuild the sorted rotation table one column at a time (simple, O(n^2 log n)). */
    char **table = malloc(sizeof(char *) * (size_t)n);
    for (int i = 0; i < n; i++) { table[i] = calloc((size_t)n + 1, 1); }
    int cmp_len = 0;
    for (int round = 0; round < n; round++) {
        for (int j = 0; j < n; j++) {
            memmove(table[j] + 1, table[j], (size_t)cmp_len + 1);
            table[j][0] = last[j];
        }
        cmp_len++;
        for (int a = 1; a < n; a++) {                     /* insertion sort of the rows (stable) */
            char *key = table[a];
            int b = a - 1;
            while (b >= 0 && strcmp(table[b], key) > 0) { table[b + 1] = table[b]; b--; }
            table[b + 1] = key;
        }
    }
    char *result = dup_n("", 0);
    for (int i = 0; i < n; i++) {
        if (table[i][n - 1] == '$') { free(result); result = dup_n(table[i], n - 1); break; }
    }
    for (int i = 0; i < n; i++) free(table[i]);
    free(table);
    return result;
}

char *rle(const char *s) {
    int n = (int)strlen(s);
    char *out = malloc((size_t)n * 11 + 1);               /* worst case: char + up to 10 digits per input char */
    int k = 0;
    for (int i = 0; i < n;) {
        int j = i;
        while (j < n && s[j] == s[i]) j++;
        k += sprintf(out + k, "%c%d", s[i], j - i);
        i = j;
    }
    out[k] = '\0';
    return out;
}

bool wildcard_match(const char *s, const char *p) {
    int n = (int)strlen(s), m = (int)strlen(p), W = m + 1;
    bool *dp = calloc((size_t)(n + 1) * (size_t)W, sizeof(bool));
    dp[0] = true;
    for (int j = 1; j <= m; j++) if (p[j - 1] == '*') dp[j] = dp[j - 1];
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            char c = p[j - 1];
            if (c == '*') dp[i * W + j] = dp[(i - 1) * W + j] || dp[i * W + j - 1];
            else if (c == '?' || c == s[i - 1]) dp[i * W + j] = dp[(i - 1) * W + j - 1];
        }
    bool r = dp[n * W + m];
    free(dp);
    return r;
}

/* -------------------------------------------------------- Text structures */

void gap_init(GapBuffer *g) {
    g->cap = 8;
    g->buf = malloc((size_t)g->cap);
    g->gap_start = 0;
    g->gap_end = g->cap;
}

static void gap_grow(GapBuffer *g) {
    int ncap = g->cap * 2;
    char *nb = malloc((size_t)ncap);
    memcpy(nb, g->buf, (size_t)g->gap_start);
    int tail = g->cap - g->gap_end;
    memcpy(nb + ncap - tail, g->buf + g->gap_end, (size_t)tail);
    g->gap_end = ncap - tail;
    free(g->buf);
    g->buf = nb;
    g->cap = ncap;
}

void gap_move_cursor(GapBuffer *g, int pos) {
    while (g->gap_start > pos) g->buf[--g->gap_end] = g->buf[--g->gap_start];
    while (g->gap_start < pos) g->buf[g->gap_start++] = g->buf[g->gap_end++];
}

void gap_insert(GapBuffer *g, char c) {
    if (g->gap_start == g->gap_end) gap_grow(g);
    g->buf[g->gap_start++] = c;
}

void gap_backspace(GapBuffer *g) { if (g->gap_start > 0) g->gap_start--; }

char *gap_text(const GapBuffer *g) {
    int tail = g->cap - g->gap_end;
    char *r = malloc((size_t)g->gap_start + (size_t)tail + 1);
    memcpy(r, g->buf, (size_t)g->gap_start);
    memcpy(r + g->gap_start, g->buf + g->gap_end, (size_t)tail);
    r[g->gap_start + tail] = '\0';
    return r;
}

void gap_free(GapBuffer *g) { free(g->buf); g->buf = NULL; }

Rope *rope_new(const char *s) {
    Rope *r = calloc(1, sizeof(Rope));
    r->leaf = dup_n(s, (int)strlen(s));
    r->weight = (int)strlen(s);
    return r;
}

Rope *rope_concat(Rope *a, Rope *b) {
    Rope *r = calloc(1, sizeof(Rope));
    r->left = a;
    r->right = b;
    r->weight = rope_length(a);
    return r;
}

int rope_length(const Rope *r) { return r->leaf ? (int)strlen(r->leaf) : r->weight + rope_length(r->right); }

char rope_char_at(const Rope *r, int i) {
    if (r->leaf) return r->leaf[i];
    return i < r->weight ? rope_char_at(r->left, i) : rope_char_at(r->right, i - r->weight);
}

static void rope_write(const Rope *r, char *dst, int *k) {
    if (r->leaf) { int n = (int)strlen(r->leaf); memcpy(dst + *k, r->leaf, (size_t)n); *k += n; return; }
    rope_write(r->left, dst, k);
    rope_write(r->right, dst, k);
}

char *rope_to_string(const Rope *r) {
    char *s = malloc((size_t)rope_length(r) + 1);
    int k = 0;
    rope_write(r, s, &k);
    s[k] = '\0';
    return s;
}

void rope_free(Rope *r) {
    if (!r) return;
    rope_free(r->left);
    rope_free(r->right);
    free(r->leaf);
    free(r);
}

static void pt_add_piece(PieceTable *t, int at, Piece p) {
    if (t->npieces == t->pcap) { t->pcap = t->pcap ? t->pcap * 2 : 4; t->pieces = realloc(t->pieces, sizeof(Piece) * (size_t)t->pcap); }
    memmove(t->pieces + at + 1, t->pieces + at, sizeof(Piece) * (size_t)(t->npieces - at));
    t->pieces[at] = p;
    t->npieces++;
}

void pt_init(PieceTable *t, const char *original) {
    t->original = dup_n(original, (int)strlen(original));
    t->added = NULL;
    t->added_len = t->added_cap = 0;
    t->pieces = NULL;
    t->npieces = t->pcap = 0;
    if (original[0]) pt_add_piece(t, 0, (Piece){false, 0, (int)strlen(original)});
}

void pt_insert(PieceTable *t, int pos, const char *text) {
    int n = (int)strlen(text), start = t->added_len;
    if (t->added_len + n + 1 > t->added_cap) {
        t->added_cap = (t->added_len + n + 1) * 2;
        t->added = realloc(t->added, (size_t)t->added_cap);
    }
    memcpy(t->added + t->added_len, text, (size_t)n);
    t->added_len += n;
    Piece np = {true, start, n};
    int offset = 0;
    for (int i = 0; i < t->npieces; i++) {
        Piece *p = &t->pieces[i];
        if (pos <= offset + p->len) {
            int cut = pos - offset;
            if (cut == 0) pt_add_piece(t, i, np);
            else if (cut == p->len) pt_add_piece(t, i + 1, np);
            else {
                Piece right = {p->from_added, p->start + cut, p->len - cut};
                p->len = cut;
                pt_add_piece(t, i + 1, np);               /* may move the array: do not use `p` after this */
                pt_add_piece(t, i + 2, right);
            }
            return;
        }
        offset += p->len;
    }
    pt_add_piece(t, t->npieces, np);
}

char *pt_text(const PieceTable *t) {
    int total = 0;
    for (int i = 0; i < t->npieces; i++) total += t->pieces[i].len;
    char *r = malloc((size_t)total + 1);
    int k = 0;
    for (int i = 0; i < t->npieces; i++) {
        const Piece *p = &t->pieces[i];
        memcpy(r + k, (p->from_added ? t->added : t->original) + p->start, (size_t)p->len);
        k += p->len;
    }
    r[k] = '\0';
    return r;
}

void pt_free(PieceTable *t) { free(t->original); free(t->added); free(t->pieces); }

StringView view_make(const char *base, int from, int to) { StringView v = {base, from, to}; return v; }
int sview_length(StringView v) { return v.to - v.from; }
char sview_char_at(StringView v, int i) { return v.base[v.from + i]; }
StringView sview_sub(StringView v, int s, int e) { return view_make(v.base, v.from + s, v.from + e); }
char *sview_to_string(StringView v) { return dup_n(v.base + v.from, v.to - v.from); }
