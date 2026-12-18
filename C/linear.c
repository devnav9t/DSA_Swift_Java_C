#include "linear.h"

/* ============================== Dynamic array ============================== */

void da_init(DynamicArray *a) { a->data = (int *)calloc(2, sizeof(int)); a->len = 0; a->cap = 2; }
void da_add(DynamicArray *a, int v) {
    if (a->len == a->cap) {
        a->cap *= 2;
        a->data = (int *)realloc(a->data, (size_t)a->cap * sizeof(int));
    }
    a->data[a->len++] = v;
}
int da_get(const DynamicArray *a, int i) { return a->data[i]; }
void da_set(DynamicArray *a, int i, int v) { a->data[i] = v; }
void da_insert(DynamicArray *a, int i, int v) {
    da_add(a, 0);                                       /* grow if needed */
    for (int j = a->len - 1; j > i; j--) a->data[j] = a->data[j - 1];
    a->data[i] = v;
}
int da_remove_at(DynamicArray *a, int i) {
    int v = a->data[i];
    for (int j = i; j < a->len - 1; j++) a->data[j] = a->data[j + 1];
    a->len--;
    return v;
}
void da_free(DynamicArray *a) { free(a->data); a->data = NULL; a->len = a->cap = 0; }

/* ============================== Ring buffer ============================== */

void rb_init(RingBuffer *r, int capacity) { r->buf = (int *)calloc((size_t)capacity, sizeof(int)); r->cap = capacity; r->head = r->count = 0; }
bool rb_offer(RingBuffer *r, int v) {
    if (r->count == r->cap) return false;
    r->buf[(r->head + r->count) % r->cap] = v;
    r->count++;
    return true;
}
bool rb_poll(RingBuffer *r, int *out) {
    if (r->count == 0) return false;
    if (out) *out = r->buf[r->head];
    r->head = (r->head + 1) % r->cap;
    r->count--;
    return true;
}
void rb_free(RingBuffer *r) { free(r->buf); r->buf = NULL; }

/* ============================== Bit array ============================== */

void ba_init(BitArray *b, int n) { b->length = n; b->nwords = (n + 63) / 64; b->words = (u64 *)calloc((size_t)b->nwords, sizeof(u64)); }
void ba_set(BitArray *b, int i) { b->words[i >> 6] |= 1ULL << (i & 63); }
void ba_clear(BitArray *b, int i) { b->words[i >> 6] &= ~(1ULL << (i & 63)); }
bool ba_get(const BitArray *b, int i) { return (b->words[i >> 6] >> (i & 63)) & 1ULL; }
int ba_count(const BitArray *b) {
    int c = 0;
    for (int i = 0; i < b->nwords; i++) { u64 w = b->words[i]; while (w) { w &= w - 1; c++; } }
    return c;
}
void ba_free(BitArray *b) { free(b->words); b->words = NULL; }

/* ============================== Sparse matrix ============================== */

void sm_init(SparseMatrix *m, int rows, int cols) { m->cells = NULL; m->len = m->cap = 0; m->rows = rows; m->cols = cols; }
static int sm_find(const SparseMatrix *m, int r, int c) {
    for (int i = 0; i < m->len; i++) if (m->cells[i].r == r && m->cells[i].c == c) return i;
    return -1;
}
void sm_set(SparseMatrix *m, int r, int c, int v) {
    int i = sm_find(m, r, c);
    if (v == 0) {                                       /* zero means "not stored" */
        if (i >= 0) m->cells[i] = m->cells[--m->len];
        return;
    }
    if (i >= 0) { m->cells[i].v = v; return; }
    if (m->len == m->cap) {
        m->cap = m->cap ? m->cap * 2 : 8;
        m->cells = (SparseCell *)realloc(m->cells, (size_t)m->cap * sizeof(SparseCell));
    }
    m->cells[m->len++] = (SparseCell){r, c, v};
}
int sm_get(const SparseMatrix *m, int r, int c) { int i = sm_find(m, r, c); return i < 0 ? 0 : m->cells[i].v; }
int sm_nonzero(const SparseMatrix *m) { return m->len; }
void sm_free(SparseMatrix *m) { free(m->cells); m->cells = NULL; m->len = m->cap = 0; }

/* ============================== Singly linked list ============================== */

void sll_init(SinglyLinkedList *l) { l->head = NULL; l->count = 0; }
static ListNode *new_list_node(int v) { ListNode *n = (ListNode *)malloc(sizeof(ListNode)); n->val = v; n->next = NULL; return n; }
void sll_add_first(SinglyLinkedList *l, int v) { ListNode *n = new_list_node(v); n->next = l->head; l->head = n; l->count++; }
void sll_add_last(SinglyLinkedList *l, int v) {
    ListNode *n = new_list_node(v);
    if (!l->head) l->head = n;
    else { ListNode *c = l->head; while (c->next) c = c->next; c->next = n; }
    l->count++;
}
bool sll_remove(SinglyLinkedList *l, int v) {
    ListNode *h = l->head;
    if (!h) return false;
    if (h->val == v) { l->head = h->next; free(h); l->count--; return true; }
    ListNode *c = h;
    while (c->next && c->next->val != v) c = c->next;
    if (!c->next) return false;
    ListNode *t = c->next;
    c->next = t->next;
    free(t);
    l->count--;
    return true;
}
void sll_reverse(SinglyLinkedList *l) {
    ListNode *prev = NULL, *cur = l->head;
    while (cur) { ListNode *nx = cur->next; cur->next = prev; prev = cur; cur = nx; }
    l->head = prev;
}
ListNode *sll_middle(const SinglyLinkedList *l) {
    ListNode *s = l->head, *f = l->head;
    while (f && f->next) { s = s->next; f = f->next->next; }
    return s;
}
bool sll_has_cycle(const ListNode *head) {
    const ListNode *s = head, *f = head;
    while (f && f->next) {
        s = s->next; f = f->next->next;
        if (s == f) return true;
    }
    return false;
}
int sll_to_array(const SinglyLinkedList *l, int *out) {
    int n = 0;
    for (ListNode *c = l->head; c; c = c->next) out[n++] = c->val;
    return n;
}
void sll_free(SinglyLinkedList *l) {
    ListNode *c = l->head;
    while (c) { ListNode *nx = c->next; free(c); c = nx; }
    l->head = NULL; l->count = 0;
}

/* ============================== Doubly linked list ============================== */

void dll_init(DoublyLinkedList *l) {
    l->head = (DNode *)calloc(1, sizeof(DNode));
    l->tail = (DNode *)calloc(1, sizeof(DNode));
    l->head->next = l->tail; l->tail->prev = l->head; l->count = 0;
}
static void dll_insert_after(DoublyLinkedList *l, DNode *p, int v) {
    DNode *n = (DNode *)malloc(sizeof(DNode));
    n->val = v; n->prev = p; n->next = p->next;
    p->next->prev = n; p->next = n;
    l->count++;
}
static int dll_unlink(DoublyLinkedList *l, DNode *n) {
    int v = n->val;
    n->prev->next = n->next; n->next->prev = n->prev;
    free(n);
    l->count--;
    return v;
}
void dll_add_first(DoublyLinkedList *l, int v) { dll_insert_after(l, l->head, v); }
void dll_add_last(DoublyLinkedList *l, int v) { dll_insert_after(l, l->tail->prev, v); }
bool dll_remove_first(DoublyLinkedList *l, int *out) { if (!l->count) return false; int v = dll_unlink(l, l->head->next); if (out) *out = v; return true; }
bool dll_remove_last(DoublyLinkedList *l, int *out) { if (!l->count) return false; int v = dll_unlink(l, l->tail->prev); if (out) *out = v; return true; }
int dll_to_array(const DoublyLinkedList *l, int *out) {
    int n = 0;
    for (DNode *c = l->head->next; c != l->tail; c = c->next) out[n++] = c->val;
    return n;
}
int dll_to_array_reversed(const DoublyLinkedList *l, int *out) {
    int n = 0;
    for (DNode *c = l->tail->prev; c != l->head; c = c->prev) out[n++] = c->val;
    return n;
}
void dll_free(DoublyLinkedList *l) {
    DNode *c = l->head;
    while (c) { DNode *nx = c->next; free(c); c = nx; }
    l->head = l->tail = NULL; l->count = 0;
}

/* ============================== Skip list ============================== */

static SkipNode *skip_node(int v, int level) {
    SkipNode *n = (SkipNode *)calloc(1, sizeof(SkipNode));
    n->v = v; n->level = level;
    return n;
}
void skip_init(SkipList *s) { s->head = skip_node(INT_MIN, SKIP_MAX_LEVEL); s->level = 1; rng_seed(&s->rng, 42); }
static int skip_random_level(SkipList *s) {
    int l = 1;
    while (l < SKIP_MAX_LEVEL && (rng_next(&s->rng) & 1)) l++;
    return l;
}
/* Fills update[i] with the last node on lane i that is still < v. */
static void skip_find_path(const SkipList *s, int v, SkipNode **update) {
    SkipNode *c = s->head;
    for (int i = SKIP_MAX_LEVEL - 1; i >= 0; i--) update[i] = s->head;
    for (int i = s->level - 1; i >= 0; i--) {
        while (c->next[i] && c->next[i]->v < v) c = c->next[i];
        update[i] = c;
    }
}
bool skip_contains(const SkipList *s, int v) {
    SkipNode *update[SKIP_MAX_LEVEL];
    skip_find_path(s, v, update);
    SkipNode *c = update[0]->next[0];
    return c && c->v == v;
}
void skip_insert(SkipList *s, int v) {
    SkipNode *update[SKIP_MAX_LEVEL];
    skip_find_path(s, v, update);
    int lv = skip_random_level(s);
    if (lv > s->level) s->level = lv;                   /* update[] already points to head for new lanes */
    SkipNode *n = skip_node(v, lv);
    for (int i = 0; i < lv; i++) { n->next[i] = update[i]->next[i]; update[i]->next[i] = n; }
}
bool skip_remove(SkipList *s, int v) {
    SkipNode *update[SKIP_MAX_LEVEL];
    skip_find_path(s, v, update);
    SkipNode *t = update[0]->next[0];
    if (!t || t->v != v) return false;
    for (int i = 0; i < s->level; i++) if (update[i]->next[i] == t) update[i]->next[i] = t->next[i];
    free(t);
    while (s->level > 1 && !s->head->next[s->level - 1]) s->level--;
    return true;
}
void skip_free(SkipList *s) {
    SkipNode *c = s->head;
    while (c) { SkipNode *nx = c->next[0]; free(c); c = nx; }
    s->head = NULL;
}

/* ============================== Stacks ============================== */

void astack_init(ArrayStack *s) { iv_init(s); }
void astack_push(ArrayStack *s, int v) { iv_push(s, v); }
bool astack_pop(ArrayStack *s, int *out) { if (!s->len) return false; int v = iv_pop(s); if (out) *out = v; return true; }
bool astack_peek(const ArrayStack *s, int *out) { if (!s->len) return false; if (out) *out = s->data[s->len - 1]; return true; }

void lstack_init(LinkedStack *s) { s->top = NULL; s->count = 0; }
void lstack_push(LinkedStack *s, int v) { LNode *n = (LNode *)malloc(sizeof(LNode)); n->v = v; n->next = s->top; s->top = n; s->count++; }
bool lstack_pop(LinkedStack *s, int *out) {
    if (!s->top) return false;
    LNode *n = s->top;
    if (out) *out = n->v;
    s->top = n->next; free(n); s->count--;
    return true;
}
void lstack_free(LinkedStack *s) { while (s->top) lstack_pop(s, NULL); }

void minstack_init(MinStack *s) { iv_init(&s->vals); iv_init(&s->mins); }
void minstack_push(MinStack *s, int v) {
    int m = s->mins.len ? MIN(v, s->mins.data[s->mins.len - 1]) : v;
    iv_push(&s->vals, v); iv_push(&s->mins, m);
}
bool minstack_pop(MinStack *s, int *out) {
    if (!s->vals.len) return false;
    iv_pop(&s->mins);
    int v = iv_pop(&s->vals);
    if (out) *out = v;
    return true;
}
int minstack_min(const MinStack *s) { return s->mins.data[s->mins.len - 1]; }
void minstack_free(MinStack *s) { iv_free(&s->vals); iv_free(&s->mins); }

void pstack_arena_init(PStackArena *a) { a->allocated = NULL; }
const PNode *pstack_push(PStackArena *a, const PNode *s, int v) {
    PNode *n = (PNode *)malloc(sizeof(PNode));
    n->value = v; n->rest = s; n->allocNext = a->allocated; a->allocated = n;
    return n;
}
const PNode *pstack_pop(const PNode *s) { return s ? s->rest : NULL; }
void pstack_free_all(PStackArena *a) {
    PNode *c = a->allocated;
    while (c) { PNode *nx = c->allocNext; free(c); c = nx; }
    a->allocated = NULL;
}

void next_greater_elements(const int *a, int n, int *out) {
    IntVec st; iv_init(&st);                            /* indices whose values are decreasing */
    for (int i = 0; i < n; i++) out[i] = -1;
    for (int i = 0; i < n; i++) {
        while (st.len && a[st.data[st.len - 1]] < a[i]) out[iv_pop(&st)] = a[i];
        iv_push(&st, i);
    }
    iv_free(&st);
}
bool balanced_brackets(const char *s) {
    IntVec st; iv_init(&st);
    bool ok = true;
    for (; *s && ok; s++) {
        char c = *s;
        if (c == '(' || c == '[' || c == '{') iv_push(&st, c);
        else if (c == ')' || c == ']' || c == '}') {
            if (!st.len) { ok = false; break; }
            int o = iv_pop(&st);
            if (!((o == '(' && c == ')') || (o == '[' && c == ']') || (o == '{' && c == '}'))) ok = false;
        }
    }
    if (st.len) ok = false;
    iv_free(&st);
    return ok;
}

/* ============================== Queues ============================== */

void tsq_init(TwoStackQueue *q) { iv_init(&q->inbox); iv_init(&q->outbox); }
void tsq_enqueue(TwoStackQueue *q, int v) { iv_push(&q->inbox, v); }
bool tsq_dequeue(TwoStackQueue *q, int *out) {
    if (!q->outbox.len) while (q->inbox.len) iv_push(&q->outbox, iv_pop(&q->inbox));   /* reverse the order once */
    if (!q->outbox.len) return false;
    int v = iv_pop(&q->outbox);
    if (out) *out = v;
    return true;
}
void tsq_free(TwoStackQueue *q) { iv_free(&q->inbox); iv_free(&q->outbox); }

void lq_init(LinkedQueue *q) { q->head = q->tail = NULL; q->count = 0; }
void lq_enqueue(LinkedQueue *q, int v) {
    LNode *n = (LNode *)malloc(sizeof(LNode)); n->v = v; n->next = NULL;
    if (q->tail) q->tail->next = n; else q->head = n;
    q->tail = n; q->count++;
}
bool lq_dequeue(LinkedQueue *q, int *out) {
    if (!q->head) return false;
    LNode *n = q->head;
    if (out) *out = n->v;
    q->head = n->next; if (!q->head) q->tail = NULL;
    free(n); q->count--;
    return true;
}
void lq_free(LinkedQueue *q) { while (lq_dequeue(q, NULL)) {} }

void dq_init(CircularDeque *d) { d->cap = 4; d->a = (int *)calloc(4, sizeof(int)); d->head = d->count = 0; }
static void dq_grow(CircularDeque *d) {
    int *b = (int *)calloc((size_t)d->cap * 2, sizeof(int));
    for (int i = 0; i < d->count; i++) b[i] = d->a[(d->head + i) % d->cap];
    free(d->a);
    d->a = b; d->cap *= 2; d->head = 0;
}
void dq_add_first(CircularDeque *d, int v) {
    if (d->count == d->cap) dq_grow(d);
    d->head = (d->head - 1 + d->cap) % d->cap;
    d->a[d->head] = v; d->count++;
}
void dq_add_last(CircularDeque *d, int v) {
    if (d->count == d->cap) dq_grow(d);
    d->a[(d->head + d->count) % d->cap] = v; d->count++;
}
bool dq_remove_first(CircularDeque *d, int *out) {
    if (!d->count) return false;
    if (out) *out = d->a[d->head];
    d->head = (d->head + 1) % d->cap; d->count--;
    return true;
}
bool dq_remove_last(CircularDeque *d, int *out) {
    if (!d->count) return false;
    if (out) *out = d->a[(d->head + d->count - 1) % d->cap];
    d->count--;
    return true;
}
bool dq_first(const CircularDeque *d, int *out) { if (!d->count) return false; *out = d->a[d->head]; return true; }
bool dq_last(const CircularDeque *d, int *out) { if (!d->count) return false; *out = d->a[(d->head + d->count - 1) % d->cap]; return true; }
void dq_free(CircularDeque *d) { free(d->a); d->a = NULL; d->count = 0; }

int sliding_window_max(const int *a, int n, int k, int *out) {
    CircularDeque dq; dq_init(&dq);                     /* holds indices, values decreasing */
    int m = 0, x;
    for (int i = 0; i < n; i++) {
        while (dq_last(&dq, &x) && a[x] <= a[i]) dq_remove_last(&dq, NULL);
        dq_add_last(&dq, i);
        if (dq_first(&dq, &x) && x <= i - k) dq_remove_first(&dq, NULL);
        if (i >= k - 1) { dq_first(&dq, &x); out[m++] = a[x]; }
    }
    dq_free(&dq);
    return m;
}

/* ============================== LRU cache ============================== */

void lru_init(LRUCache *c, int capacity) {
    c->cap = capacity; c->count = 0; c->nb = capacity * 2 + 1;
    c->buckets = (CNode **)calloc((size_t)c->nb, sizeof(CNode *));
    c->head = (CNode *)calloc(1, sizeof(CNode));
    c->tail = (CNode *)calloc(1, sizeof(CNode));
    c->head->next = c->tail; c->tail->prev = c->head;
}
static CNode *lru_find(const LRUCache *c, int key) {
    for (CNode *n = c->buckets[(unsigned)key % (unsigned)c->nb]; n; n = n->hnext) if (n->k == key) return n;
    return NULL;
}
static void lru_unlink(CNode *n) { n->prev->next = n->next; n->next->prev = n->prev; }
static void lru_push_front(LRUCache *c, CNode *n) {
    n->next = c->head->next; n->prev = c->head;
    c->head->next->prev = n; c->head->next = n;
}
bool lru_get(LRUCache *c, int key, int *out) {
    CNode *n = lru_find(c, key);
    if (!n) return false;
    lru_unlink(n); lru_push_front(c, n);                /* now the most recently used */
    if (out) *out = n->v;
    return true;
}
static void lru_hash_remove(LRUCache *c, CNode *n) {
    CNode **p = &c->buckets[(unsigned)n->k % (unsigned)c->nb];
    while (*p != n) p = &(*p)->hnext;
    *p = n->hnext;
}
void lru_put(LRUCache *c, int key, int value) {
    CNode *n = lru_find(c, key);
    if (n) { n->v = value; lru_unlink(n); lru_push_front(c, n); return; }
    if (c->count == c->cap) {                           /* evict the least recently used */
        CNode *old = c->tail->prev;
        lru_unlink(old); lru_hash_remove(c, old); free(old); c->count--;
    }
    n = (CNode *)calloc(1, sizeof(CNode));
    n->k = key; n->v = value;
    unsigned b = (unsigned)key % (unsigned)c->nb;
    n->hnext = c->buckets[b]; c->buckets[b] = n;
    lru_push_front(c, n); c->count++;
}
void lru_free(LRUCache *c) {
    CNode *n = c->head;
    while (n) { CNode *nx = n->next; free(n); n = nx; }
    free(c->buckets);
    c->head = c->tail = NULL; c->buckets = NULL; c->count = 0;
}
