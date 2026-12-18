#include "trees.h"

/* ============================== Binary tree ============================== */

TreeNode *tn_new(int v, TreeNode *l, TreeNode *r) {
    TreeNode *n = (TreeNode *)malloc(sizeof(TreeNode));
    n->val = v; n->left = l; n->right = r;
    return n;
}
void tree_free(TreeNode *t) {
    if (!t) return;
    tree_free(t->left); tree_free(t->right);
    free(t);
}

void preorder(const TreeNode *r, IntVec *out) { if (!r) return; iv_push(out, r->val); preorder(r->left, out); preorder(r->right, out); }
void inorder(const TreeNode *r, IntVec *out) { if (!r) return; inorder(r->left, out); iv_push(out, r->val); inorder(r->right, out); }
void postorder(const TreeNode *r, IntVec *out) { if (!r) return; postorder(r->left, out); postorder(r->right, out); iv_push(out, r->val); }

void inorder_iterative(const TreeNode *r, IntVec *out) {
    const TreeNode **st = NULL; int top = 0, cap = 0;
    const TreeNode *c = r;
    while (c || top) {
        while (c) {
            if (top == cap) { cap = cap ? cap * 2 : 16; st = (const TreeNode **)realloc((void *)st, (size_t)cap * sizeof *st); }
            st[top++] = c; c = c->left;
        }
        const TreeNode *n = st[--top];
        iv_push(out, n->val); c = n->right;
    }
    free((void *)st);
}

/* Morris traversal: temporary "threads" let us walk back up without a stack. */
void morris_inorder(TreeNode *r, IntVec *out) {
    TreeNode *c = r;
    while (c) {
        if (!c->left) { iv_push(out, c->val); c = c->right; }
        else {
            TreeNode *p = c->left;
            while (p->right && p->right != c) p = p->right;
            if (!p->right) { p->right = c; c = c->left; }                  /* make the thread */
            else { p->right = NULL; iv_push(out, c->val); c = c->right; }  /* remove it again */
        }
    }
}

void level_order(const TreeNode *r, IntLists *out) {
    if (!r) return;
    const TreeNode **q = (const TreeNode **)malloc(sizeof(TreeNode *) * 1024);
    int cap = 1024, head = 0, tail = 0;
    q[tail++] = r;
    while (head < tail) {
        int end = tail;
        IntVec lvl; iv_init(&lvl);
        while (head < end) {
            const TreeNode *x = q[head++];
            iv_push(&lvl, x->val);
            if (tail + 2 > cap) { cap *= 2; q = (const TreeNode **)realloc((void *)q, (size_t)cap * sizeof *q); }
            if (x->left) q[tail++] = x->left;
            if (x->right) q[tail++] = x->right;
        }
        il_push(out, lvl.data, lvl.len);
        iv_free(&lvl);
    }
    free((void *)q);
}
void zigzag_level_order(const TreeNode *r, IntLists *out) {
    level_order(r, out);
    for (int i = 1; i < out->len; i += 2) {
        IntVec *v = &out->items[i];
        for (int a = 0, b = v->len - 1; a < b; a++, b--) { int t = v->data[a]; v->data[a] = v->data[b]; v->data[b] = t; }
    }
}

int tree_height(const TreeNode *n) { return n ? 1 + MAX(tree_height(n->left), tree_height(n->right)) : 0; }

static int diam_depth(const TreeNode *n, int *best) {
    if (!n) return 0;
    int l = diam_depth(n->left, best), r = diam_depth(n->right, best);
    *best = MAX(*best, l + r);
    return 1 + MAX(l, r);
}
int tree_diameter(const TreeNode *r) { int best = 0; diam_depth(r, &best); return best; }

static bool mirror(const TreeNode *a, const TreeNode *b) {
    if (!a || !b) return !a && !b;
    return a->val == b->val && mirror(a->left, b->right) && mirror(a->right, b->left);
}
bool is_symmetric(const TreeNode *r) { return r ? mirror(r->left, r->right) : true; }

TreeNode *invert_tree(TreeNode *n) {
    if (!n) return NULL;
    TreeNode *t = n->left;
    n->left = invert_tree(n->right);
    n->right = invert_tree(t);
    return n;
}
bool has_path_sum(const TreeNode *n, int target) {
    if (!n) return false;
    if (!n->left && !n->right) return n->val == target;
    return has_path_sum(n->left, target - n->val) || has_path_sum(n->right, target - n->val);
}
static int path_gain(const TreeNode *n, int *best) {
    if (!n) return 0;
    int l = MAX(0, path_gain(n->left, best)), r = MAX(0, path_gain(n->right, best));
    *best = MAX(*best, n->val + l + r);
    return n->val + MAX(l, r);
}
int max_path_sum(const TreeNode *r) { int best = INT_MIN; path_gain(r, &best); return best; }

bool is_same_tree(const TreeNode *a, const TreeNode *b) {
    if (!a || !b) return !a && !b;
    return a->val == b->val && is_same_tree(a->left, b->left) && is_same_tree(a->right, b->right);
}
bool is_subtree(const TreeNode *root, const TreeNode *sub) {
    if (!root) return sub == NULL;
    return is_same_tree(root, sub) || is_subtree(root->left, sub) || is_subtree(root->right, sub);
}

/* Preorder with '#' for a missing child. */
typedef struct { char *s; size_t len, cap; } StrBuf;
static void sb_append(StrBuf *b, const char *t) {
    size_t n = strlen(t);
    if (b->len + n + 1 > b->cap) { b->cap = (b->len + n + 1) * 2; b->s = (char *)realloc(b->s, b->cap); }
    memcpy(b->s + b->len, t, n + 1);
    b->len += n;
}
static void ser(const TreeNode *n, StrBuf *b) {
    if (!n) { sb_append(b, "#,"); return; }
    char tmp[32];
    snprintf(tmp, sizeof tmp, "%d,", n->val);
    sb_append(b, tmp);
    ser(n->left, b); ser(n->right, b);
}
char *serialize_tree(const TreeNode *n) {
    StrBuf b = {NULL, 0, 0};
    sb_append(&b, "");
    ser(n, &b);
    return b.s;
}
static TreeNode *deser(const char **p) {
    if (**p == '#') { *p += 2; return NULL; }              /* skip "#," */
    char *end;
    int v = (int)strtol(*p, &end, 10);
    *p = end + 1;                                          /* skip "," */
    TreeNode *n = tn_new(v, NULL, NULL);
    n->left = deser(p);
    n->right = deser(p);
    return n;
}
TreeNode *deserialize_tree(const char *s) { return deser(&s); }

static TreeNode *build_pi(const int *pre, const int *in, int *pi, int lo, int hi) {
    if (lo > hi) return NULL;
    TreeNode *n = tn_new(pre[(*pi)++], NULL, NULL);
    int m = lo;
    while (in[m] != n->val) m++;
    n->left = build_pi(pre, in, pi, lo, m - 1);
    n->right = build_pi(pre, in, pi, m + 1, hi);
    return n;
}
TreeNode *build_from_pre_in(const int *pre, const int *in, int n) { int pi = 0; return build_pi(pre, in, &pi, 0, n - 1); }

TreeNode *tree_lca(TreeNode *r, int a, int b) {
    if (!r) return NULL;
    if (r->val == a || r->val == b) return r;
    TreeNode *l = tree_lca(r->left, a, b), *rr = tree_lca(r->right, a, b);
    return (l && rr) ? r : (l ? l : rr);
}

/* ============================== BST ============================== */

void bst_init(BST *t) { t->root = NULL; t->count = 0; }
static TreeNode *bst_ins(BST *t, TreeNode *n, int v) {
    if (!n) { t->count++; return tn_new(v, NULL, NULL); }
    if (v < n->val) n->left = bst_ins(t, n->left, v);
    else if (v > n->val) n->right = bst_ins(t, n->right, v);
    return n;
}
void bst_insert(BST *t, int v) { t->root = bst_ins(t, t->root, v); }
bool bst_contains(const BST *t, int v) {
    const TreeNode *c = t->root;
    while (c) { if (v == c->val) return true; c = v < c->val ? c->left : c->right; }
    return false;
}
static TreeNode *bst_del(BST *t, TreeNode *n, int v) {
    if (!n) return NULL;
    if (v < n->val) n->left = bst_del(t, n->left, v);
    else if (v > n->val) n->right = bst_del(t, n->right, v);
    else {
        if (!n->left) { TreeNode *r = n->right; free(n); t->count--; return r; }
        if (!n->right) { TreeNode *l = n->left; free(n); t->count--; return l; }
        TreeNode *m = n->right;
        while (m->left) m = m->left;
        n->val = m->val;
        n->right = bst_del(t, n->right, m->val);           /* this call does the count-- */
    }
    return n;
}
void bst_delete(BST *t, int v) { t->root = bst_del(t, t->root, v); }
bool bst_min(const BST *t, int *out) { const TreeNode *c = t->root; if (!c) return false; while (c->left) c = c->left; *out = c->val; return true; }
bool bst_max(const BST *t, int *out) { const TreeNode *c = t->root; if (!c) return false; while (c->right) c = c->right; *out = c->val; return true; }
bool bst_successor(const BST *t, int v, int *out) {
    bool found = false; const TreeNode *c = t->root;
    while (c) { if (c->val > v) { *out = c->val; found = true; c = c->left; } else c = c->right; }
    return found;
}
bool bst_predecessor(const BST *t, int v, int *out) {
    bool found = false; const TreeNode *c = t->root;
    while (c) { if (c->val < v) { *out = c->val; found = true; c = c->right; } else c = c->left; }
    return found;
}
bool bst_kth_smallest(const BST *t, int k, int *out) {
    IntVec v; iv_init(&v);
    inorder(t->root, &v);
    bool ok = k >= 1 && k <= v.len;
    if (ok) *out = v.data[k - 1];
    iv_free(&v);
    return ok;
}
static void range_go(const TreeNode *n, int lo, int hi, IntVec *out) {
    if (!n) return;
    if (n->val > lo) range_go(n->left, lo, hi, out);
    if (n->val >= lo && n->val <= hi) iv_push(out, n->val);
    if (n->val < hi) range_go(n->right, lo, hi, out);
}
void bst_range(const BST *t, int lo, int hi, IntVec *out) { range_go(t->root, lo, hi, out); }
TreeNode *bst_lca(const BST *t, int a, int b) {
    TreeNode *c = t->root;
    while (c) {
        if (a < c->val && b < c->val) c = c->left;
        else if (a > c->val && b > c->val) c = c->right;
        else return c;
    }
    return NULL;
}
static bool valid_bst(const TreeNode *n, ll lo, ll hi) {
    if (!n) return true;
    if (n->val <= lo || n->val >= hi) return false;
    return valid_bst(n->left, lo, n->val) && valid_bst(n->right, n->val, hi);
}
bool is_valid_bst(const TreeNode *n) { return valid_bst(n, LLONG_MIN, LLONG_MAX); }
TreeNode *sorted_array_to_bst(const int *a, int lo, int hi) {
    if (lo > hi) return NULL;
    int m = (lo + hi) / 2;
    TreeNode *l = sorted_array_to_bst(a, lo, m - 1);
    TreeNode *r = sorted_array_to_bst(a, m + 1, hi);
    return tn_new(a[m], l, r);
}
void bst_free(BST *t) { tree_free(t->root); t->root = NULL; t->count = 0; }

/* ============================== AVL tree ============================== */

void avl_init(AVLTree *t) { t->root = NULL; }
static int av_h(const AvlNode *n) { return n ? n->h : 0; }
static void av_upd(AvlNode *n) { n->h = 1 + MAX(av_h(n->l), av_h(n->r)); }
static int av_bal(const AvlNode *n) { return n ? av_h(n->l) - av_h(n->r) : 0; }
static AvlNode *av_rot_r(AvlNode *y) { AvlNode *x = y->l; y->l = x->r; x->r = y; av_upd(y); av_upd(x); return x; }
static AvlNode *av_rot_l(AvlNode *x) { AvlNode *y = x->r; x->r = y->l; y->l = x; av_upd(x); av_upd(y); return y; }
static AvlNode *av_rebalance(AvlNode *n) {
    av_upd(n);
    int b = av_bal(n);
    if (b > 1) { if (av_bal(n->l) < 0) n->l = av_rot_l(n->l); return av_rot_r(n); }
    if (b < -1) { if (av_bal(n->r) > 0) n->r = av_rot_r(n->r); return av_rot_l(n); }
    return n;
}
static AvlNode *av_ins(AvlNode *n, int k) {
    if (!n) { AvlNode *x = (AvlNode *)calloc(1, sizeof(AvlNode)); x->k = k; x->h = 1; return x; }
    if (k < n->k) n->l = av_ins(n->l, k);
    else if (k > n->k) n->r = av_ins(n->r, k);
    else return n;
    return av_rebalance(n);
}
static AvlNode *av_del(AvlNode *n, int k) {
    if (!n) return NULL;
    if (k < n->k) n->l = av_del(n->l, k);
    else if (k > n->k) n->r = av_del(n->r, k);
    else {
        if (!n->l) { AvlNode *r = n->r; free(n); return r; }
        if (!n->r) { AvlNode *l = n->l; free(n); return l; }
        AvlNode *m = n->r;
        while (m->l) m = m->l;
        n->k = m->k;
        n->r = av_del(n->r, m->k);
    }
    return av_rebalance(n);
}
void avl_insert(AVLTree *t, int k) { t->root = av_ins(t->root, k); }
void avl_delete(AVLTree *t, int k) { t->root = av_del(t->root, k); }
bool avl_contains(const AVLTree *t, int k) {
    const AvlNode *c = t->root;
    while (c) { if (k == c->k) return true; c = k < c->k ? c->l : c->r; }
    return false;
}
int avl_height(const AVLTree *t) { return av_h(t->root); }
static bool av_ok(const AvlNode *n) { return !n || (abs(av_bal(n)) <= 1 && av_ok(n->l) && av_ok(n->r)); }
bool avl_is_balanced(const AVLTree *t) { return av_ok(t->root); }
static void av_in(const AvlNode *n, IntVec *out) { if (!n) return; av_in(n->l, out); iv_push(out, n->k); av_in(n->r, out); }
void avl_inorder(const AVLTree *t, IntVec *out) { av_in(t->root, out); }
static void av_free(AvlNode *n) { if (!n) return; av_free(n->l); av_free(n->r); free(n); }
void avl_free(AVLTree *t) { av_free(t->root); t->root = NULL; }

/* ============================== Treap ============================== */

void treap_init(Treap *t) { t->root = NULL; t->counter = 7; }
static TreapNode *tp_rot_r(TreapNode *y) { TreapNode *x = y->l; y->l = x->r; x->r = y; return x; }
static TreapNode *tp_rot_l(TreapNode *x) { TreapNode *y = x->r; x->r = y->l; y->l = x; return y; }
static TreapNode *tp_ins(Treap *t, TreapNode *n, int k) {
    if (!n) { TreapNode *x = (TreapNode *)calloc(1, sizeof(TreapNode)); x->k = k; x->pri = mix64(++t->counter); return x; }
    if (k < n->k) { n->l = tp_ins(t, n->l, k); if (n->l->pri > n->pri) n = tp_rot_r(n); }
    else if (k > n->k) { n->r = tp_ins(t, n->r, k); if (n->r->pri > n->pri) n = tp_rot_l(n); }
    return n;
}
static TreapNode *tp_del(TreapNode *n, int k) {
    if (!n) return NULL;
    if (k < n->k) n->l = tp_del(n->l, k);
    else if (k > n->k) n->r = tp_del(n->r, k);
    else {
        if (!n->l) { TreapNode *r = n->r; free(n); return r; }
        if (!n->r) { TreapNode *l = n->l; free(n); return l; }
        if (n->l->pri > n->r->pri) { n = tp_rot_r(n); n->r = tp_del(n->r, k); }   /* rotate the node down, then delete it */
        else { n = tp_rot_l(n); n->l = tp_del(n->l, k); }
    }
    return n;
}
void treap_insert(Treap *t, int k) { t->root = tp_ins(t, t->root, k); }
void treap_delete(Treap *t, int k) { t->root = tp_del(t->root, k); }
bool treap_contains(const Treap *t, int k) {
    const TreapNode *c = t->root;
    while (c) { if (k == c->k) return true; c = k < c->k ? c->l : c->r; }
    return false;
}
static bool tp_chk(const TreapNode *n) {
    if (!n) return true;
    if (n->l && n->l->pri > n->pri) return false;
    if (n->r && n->r->pri > n->pri) return false;
    return tp_chk(n->l) && tp_chk(n->r);
}
bool treap_heap_property_holds(const Treap *t) { return tp_chk(t->root); }
static void tp_in(const TreapNode *n, IntVec *out) { if (!n) return; tp_in(n->l, out); iv_push(out, n->k); tp_in(n->r, out); }
void treap_inorder(const Treap *t, IntVec *out) { tp_in(t->root, out); }
static void tp_free(TreapNode *n) { if (!n) return; tp_free(n->l); tp_free(n->r); free(n); }
void treap_free(Treap *t) { tp_free(t->root); t->root = NULL; }

/* ============================== Heaps ============================== */

void intheap_init(IntHeap *h, bool is_max) { heap_init(&h->h); h->is_max = is_max; }
void intheap_push(IntHeap *h, int v) { heap_push(&h->h, h->is_max ? -(ll)v : (ll)v, 0, 0); }
bool intheap_pop(IntHeap *h, int *out) {
    HeapItem it;
    if (!heap_pop(&h->h, &it)) return false;
    if (out) *out = (int)(h->is_max ? -it.key : it.key);
    return true;
}
bool intheap_peek(const IntHeap *h, int *out) {
    HeapItem it;
    if (!heap_peek(&h->h, &it)) return false;
    if (out) *out = (int)(h->is_max ? -it.key : it.key);
    return true;
}
int intheap_count(const IntHeap *h) { return h->h.len; }
void intheap_free(IntHeap *h) { heap_free(&h->h); }
void intheap_from_array(IntHeap *h, const int *a, int n, bool is_max) {
    intheap_init(h, is_max);
    h->h.cap = n > 0 ? n : 1;
    h->h.d = (HeapItem *)malloc((size_t)h->h.cap * sizeof(HeapItem));
    h->h.len = n;
    for (int i = 0; i < n; i++) h->h.d[i] = (HeapItem){is_max ? -(ll)a[i] : (ll)a[i], 0, 0};
    for (int start = n / 2 - 1; start >= 0; start--) {                  /* sift every parent down */
        int i = start;
        for (;;) {
            int l = 2 * i + 1, r = l + 1, s = i;
            if (l < n && h->h.d[l].key < h->h.d[s].key) s = l;
            if (r < n && h->h.d[r].key < h->h.d[s].key) s = r;
            if (s == i) break;
            HeapItem t = h->h.d[i]; h->h.d[i] = h->h.d[s]; h->h.d[s] = t;
            i = s;
        }
    }
}

/* Leftist heap */
void leftist_init(LeftistHeap *h) { h->root = NULL; h->count = 0; }
static LeftNode *left_merge(LeftNode *a, LeftNode *b) {
    if (!a) return b;
    if (!b) return a;
    if (b->k < a->k) { LeftNode *t = a; a = b; b = t; }
    a->r = left_merge(a->r, b);
    if (!a->l || (a->r && a->l->npl < a->r->npl)) { LeftNode *t = a->l; a->l = a->r; a->r = t; }
    a->npl = (a->r ? a->r->npl : 0) + 1;
    return a;
}
void leftist_push(LeftistHeap *h, int v) {
    LeftNode *n = (LeftNode *)calloc(1, sizeof(LeftNode));
    n->k = v; n->npl = 1;
    h->root = left_merge(h->root, n); h->count++;
}
bool leftist_pop(LeftistHeap *h, int *out) {
    if (!h->root) return false;
    LeftNode *r = h->root;
    if (out) *out = r->k;
    h->root = left_merge(r->l, r->r); h->count--;
    free(r);
    return true;
}
void leftist_merge_with(LeftistHeap *h, LeftistHeap *o) {
    h->root = left_merge(h->root, o->root); h->count += o->count;
    o->root = NULL; o->count = 0;
}
static void left_free(LeftNode *n) { if (!n) return; left_free(n->l); left_free(n->r); free(n); }
void leftist_free(LeftistHeap *h) { left_free(h->root); h->root = NULL; h->count = 0; }

/* Heap sort: build a max-heap in place, then repeatedly move the max to the end. */
static void sift_down(int *a, int start, int end) {
    int i = start;
    for (;;) {
        int l = 2 * i + 1, r = l + 1, m = i;
        if (l < end && a[l] > a[m]) m = l;
        if (r < end && a[r] > a[m]) m = r;
        if (m == i) return;
        int t = a[i]; a[i] = a[m]; a[m] = t;
        i = m;
    }
}
void heap_sort(int *a, int n) {
    for (int i = n / 2 - 1; i >= 0; i--) sift_down(a, i, n);
    for (int end = n - 1; end > 0; end--) { int t = a[0]; a[0] = a[end]; a[end] = t; sift_down(a, 0, end); }
}

int kth_largest(const int *a, int n, int k) {
    IntHeap h; intheap_init(&h, false);
    for (int i = 0; i < n; i++) { intheap_push(&h, a[i]); if (intheap_count(&h) > k) intheap_pop(&h, NULL); }
    int r = 0;
    intheap_peek(&h, &r);
    intheap_free(&h);
    return r;
}

static int cmp_int(const void *a, const void *b) { int x = *(const int *)a, y = *(const int *)b; return (x > y) - (x < y); }
int top_k_frequent(const int *a, int n, int k, int *out) {
    int *s = (int *)malloc((size_t)n * sizeof(int));
    memcpy(s, a, (size_t)n * sizeof(int));
    qsort(s, (size_t)n, sizeof(int), cmp_int);
    int *keys = (int *)malloc((size_t)n * sizeof(int)), *cnt = (int *)calloc((size_t)n, sizeof(int)), d = 0;
    for (int i = 0; i < n; i++) {
        if (d && keys[d - 1] == s[i]) cnt[d - 1]++;
        else { keys[d] = s[i]; cnt[d] = 1; d++; }
    }
    int w = 0;
    for (; w < k && w < d; w++) {                       /* repeatedly pick the best remaining (count desc, value asc) */
        int best = -1;
        for (int i = 0; i < d; i++) if (cnt[i] > 0 && (best < 0 || cnt[i] > cnt[best])) best = i;
        out[w] = keys[best]; cnt[best] = -1;
    }
    free(s); free(keys); free(cnt);
    return w;
}

int k_way_merge(const int *const *arrays, const int *lens, int k, int *out) {
    Heap h; heap_init(&h);
    for (int i = 0; i < k; i++) if (lens[i] > 0) heap_push(&h, arrays[i][0], i, 0);
    int m = 0;
    HeapItem t;
    while (heap_pop(&h, &t)) {
        out[m++] = (int)t.key;
        int ai = (int)t.a, ix = (int)t.b + 1;
        if (ix < lens[ai]) heap_push(&h, arrays[ai][ix], ai, ix);
    }
    heap_free(&h);
    return m;
}

void median_init(MedianFinder *m) { intheap_init(&m->lo, true); intheap_init(&m->hi, false); }
void median_add(MedianFinder *m, int v) {
    int top;
    if (!intheap_peek(&m->lo, &top) || v <= top) intheap_push(&m->lo, v); else intheap_push(&m->hi, v);
    int x;
    if (intheap_count(&m->lo) > intheap_count(&m->hi) + 1) { intheap_pop(&m->lo, &x); intheap_push(&m->hi, x); }
    else if (intheap_count(&m->hi) > intheap_count(&m->lo)) { intheap_pop(&m->hi, &x); intheap_push(&m->lo, x); }
}
double median_get(const MedianFinder *m) {
    int a = 0, b = 0;
    intheap_peek(&m->lo, &a);
    if (intheap_count(&m->lo) > intheap_count(&m->hi)) return a;
    intheap_peek(&m->hi, &b);
    return ((double)a + b) / 2.0;
}
void median_free(MedianFinder *m) { intheap_free(&m->lo); intheap_free(&m->hi); }

/* ============================== Trie ============================== */

void trie_init(Trie *t) { t->root = (TrieNode *)calloc(1, sizeof(TrieNode)); }
void trie_insert(Trie *t, const char *w) {
    TrieNode *c = t->root;
    for (; *w; w++) {
        int x = *w - 'a';
        if (!c->ch[x]) c->ch[x] = (TrieNode *)calloc(1, sizeof(TrieNode));
        c = c->ch[x]; c->pass++;
    }
    c->end = true;
}
static const TrieNode *trie_find(const Trie *t, const char *p) {
    const TrieNode *c = t->root;
    for (; *p && c; p++) c = c->ch[*p - 'a'];
    return c;
}
bool trie_contains(const Trie *t, const char *w) { const TrieNode *n = trie_find(t, w); return n && n->end; }
bool trie_starts_with(const Trie *t, const char *p) { return trie_find(t, p) != NULL; }
int trie_count_prefix(const Trie *t, const char *p) { const TrieNode *n = trie_find(t, p); return n ? n->pass : 0; }
static void trie_collect(const TrieNode *n, char *buf, int len, StrVec *out) {
    if (n->end) { buf[len] = 0; sv_push(out, buf); }
    for (int i = 0; i < 26; i++) if (n->ch[i]) { buf[len] = (char)('a' + i); trie_collect(n->ch[i], buf, len + 1, out); }
}
void trie_words_with_prefix(const Trie *t, const char *p, StrVec *out) {
    const TrieNode *n = trie_find(t, p);
    if (!n) return;
    char buf[256];
    size_t len = strlen(p);
    memcpy(buf, p, len);
    trie_collect(n, buf, (int)len, out);
}
static void trie_free_node(TrieNode *n) { if (!n) return; for (int i = 0; i < 26; i++) trie_free_node(n->ch[i]); free(n); }
void trie_free(Trie *t) { trie_free_node(t->root); t->root = NULL; }

/* Binary trie: maximum XOR of any two numbers in the array. */
int max_xor_pair(const int *a, int n) {
    int cap = 64, cnt = 1;
    int (*ch)[2] = (int (*)[2])calloc((size_t)cap, sizeof *ch);
    for (int i = 0; i < n; i++) {
        int c = 0;
        for (int b = 30; b >= 0; b--) {
            int bit = (a[i] >> b) & 1;
            if (!ch[c][bit]) {
                if (cnt == cap) { cap *= 2; ch = (int (*)[2])realloc(ch, (size_t)cap * sizeof *ch); memset(ch + cnt, 0, (size_t)(cap - cnt) * sizeof *ch); }
                ch[c][bit] = cnt++;
            }
            c = ch[c][bit];
        }
    }
    int best = 0;
    for (int i = 0; i < n; i++) {
        int c = 0, cur = 0;
        for (int b = 30; b >= 0; b--) {
            int bit = (a[i] >> b) & 1, want = bit ^ 1;
            if (ch[c][want]) { cur |= 1 << b; c = ch[c][want]; } else c = ch[c][bit];
        }
        best = MAX(best, cur);
    }
    free(ch);
    return best;
}

/* ============================== Segment tree ============================== */

static void seg_build(SegmentTree *s, const int *a, int node, int l, int r) {
    if (l == r) { s->sum[node] = a[l]; return; }
    int m = (l + r) / 2;
    seg_build(s, a, node * 2, l, m); seg_build(s, a, node * 2 + 1, m + 1, r);
    s->sum[node] = s->sum[node * 2] + s->sum[node * 2 + 1];
}
void seg_init(SegmentTree *s, const int *a, int n) {
    s->n = n;
    s->sum = (ll *)calloc((size_t)(4 * n), sizeof(ll));
    s->lazy = (ll *)calloc((size_t)(4 * n), sizeof(ll));
    seg_build(s, a, 1, 0, n - 1);
}
static void seg_apply(SegmentTree *s, int node, int l, int r, ll v) { s->sum[node] += v * (r - l + 1); s->lazy[node] += v; }
static void seg_push(SegmentTree *s, int node, int l, int r) {
    if (!s->lazy[node]) return;
    int m = (l + r) / 2;
    seg_apply(s, node * 2, l, m, s->lazy[node]); seg_apply(s, node * 2 + 1, m + 1, r, s->lazy[node]);
    s->lazy[node] = 0;
}
static void seg_add(SegmentTree *s, int node, int l, int r, int ql, int qr, ll v) {
    if (qr < l || r < ql) return;
    if (ql <= l && r <= qr) { seg_apply(s, node, l, r, v); return; }
    seg_push(s, node, l, r);
    int m = (l + r) / 2;
    seg_add(s, node * 2, l, m, ql, qr, v); seg_add(s, node * 2 + 1, m + 1, r, ql, qr, v);
    s->sum[node] = s->sum[node * 2] + s->sum[node * 2 + 1];
}
static ll seg_query(SegmentTree *s, int node, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return 0;
    if (ql <= l && r <= qr) return s->sum[node];
    seg_push(s, node, l, r);
    int m = (l + r) / 2;
    return seg_query(s, node * 2, l, m, ql, qr) + seg_query(s, node * 2 + 1, m + 1, r, ql, qr);
}
void seg_range_add(SegmentTree *s, int l, int r, ll v) { seg_add(s, 1, 0, s->n - 1, l, r, v); }
ll seg_range_sum(SegmentTree *s, int l, int r) { return seg_query(s, 1, 0, s->n - 1, l, r); }
void seg_free(SegmentTree *s) { free(s->sum); free(s->lazy); s->sum = s->lazy = NULL; }

/* ============================== Fenwick tree ============================== */

void fen_init(FenwickTree *f, int n) { f->n = n; f->t = (ll *)calloc((size_t)n + 1, sizeof(ll)); }
void fen_add(FenwickTree *f, int i, ll v) { for (i++; i <= f->n; i += i & -i) f->t[i] += v; }
ll fen_prefix_sum(const FenwickTree *f, int i) { ll s = 0; for (i++; i > 0; i -= i & -i) s += f->t[i]; return s; }
ll fen_range_sum(const FenwickTree *f, int l, int r) { return fen_prefix_sum(f, r) - (l > 0 ? fen_prefix_sum(f, l - 1) : 0); }
void fen_free(FenwickTree *f) { free(f->t); f->t = NULL; }

/* ============================== Sparse table ============================== */

void sparse_init(SparseTable *s, const int *a, int n) {
    int K = 1;
    while ((1 << K) <= n) K++;
    s->n = n; s->levels = K;
    s->lg = (int *)calloc((size_t)n + 2, sizeof(int));
    for (int i = 2; i <= n + 1; i++) s->lg[i] = s->lg[i / 2] + 1;
    s->t = (int **)malloc((size_t)K * sizeof(int *));
    s->t[0] = (int *)malloc((size_t)n * sizeof(int));
    memcpy(s->t[0], a, (size_t)n * sizeof(int));
    for (int k = 1; k < K; k++) {
        s->t[k] = (int *)calloc((size_t)n, sizeof(int));
        for (int i = 0; i + (1 << k) <= n; i++) s->t[k][i] = MIN(s->t[k - 1][i], s->t[k - 1][i + (1 << (k - 1))]);
    }
}
int sparse_min(const SparseTable *s, int l, int r) { int k = s->lg[r - l + 1]; return MIN(s->t[k][l], s->t[k][r - (1 << k) + 1]); }
void sparse_free(SparseTable *s) { for (int k = 0; k < s->levels; k++) free(s->t[k]); free(s->t); free(s->lg); s->t = NULL; s->lg = NULL; }

/* ============================== DSU ============================== */

void dsu_init(DSU *d, int n) {
    d->n = n; d->components = n;
    d->parent = (int *)malloc((size_t)n * sizeof(int));
    d->size = (int *)malloc((size_t)n * sizeof(int));
    for (int i = 0; i < n; i++) { d->parent[i] = i; d->size[i] = 1; }
}
int dsu_find(DSU *d, int x) {
    while (d->parent[x] != x) { d->parent[x] = d->parent[d->parent[x]]; x = d->parent[x]; }   /* path halving */
    return x;
}
bool dsu_union(DSU *d, int a, int b) {
    a = dsu_find(d, a); b = dsu_find(d, b);
    if (a == b) return false;
    if (d->size[a] < d->size[b]) { int t = a; a = b; b = t; }                                 /* union by size */
    d->parent[b] = a; d->size[a] += d->size[b]; d->components--;
    return true;
}
bool dsu_connected(DSU *d, int a, int b) { return dsu_find(d, a) == dsu_find(d, b); }
int dsu_component_size(DSU *d, int x) { return d->size[dsu_find(d, x)]; }
void dsu_free(DSU *d) { free(d->parent); free(d->size); d->parent = d->size = NULL; }

/* ============================== Binary lifting LCA ============================== */

void bl_init(BinaryLiftingLCA *b, const int *parent, const int *depth, int n) {
    int l = 1;
    while ((1 << l) < n) l++;
    b->n = n; b->LOG = l;
    b->depth = (int *)malloc((size_t)n * sizeof(int));
    memcpy(b->depth, depth, (size_t)n * sizeof(int));
    b->up = (int **)malloc((size_t)l * sizeof(int *));
    b->up[0] = (int *)malloc((size_t)n * sizeof(int));
    memcpy(b->up[0], parent, (size_t)n * sizeof(int));
    for (int k = 1; k < l; k++) {
        b->up[k] = (int *)malloc((size_t)n * sizeof(int));
        for (int v = 0; v < n; v++) b->up[k][v] = b->up[k - 1][b->up[k - 1][v]];
    }
}
int bl_lca(const BinaryLiftingLCA *b, int a, int c) {
    if (b->depth[a] < b->depth[c]) { int t = a; a = c; c = t; }
    int diff = b->depth[a] - b->depth[c];
    for (int k = 0; k < b->LOG; k++) if ((diff >> k) & 1) a = b->up[k][a];
    if (a == c) return a;
    for (int k = b->LOG - 1; k >= 0; k--) if (b->up[k][a] != b->up[k][c]) { a = b->up[k][a]; c = b->up[k][c]; }
    return b->up[0][a];
}
void bl_free(BinaryLiftingLCA *b) { for (int k = 0; k < b->LOG; k++) free(b->up[k]); free(b->up); free(b->depth); b->up = NULL; b->depth = NULL; }
