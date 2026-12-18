#ifndef DSA_LINEAR_H
#define DSA_LINEAR_H

/* Linear data structures: arrays, linked lists, stacks, queues, deques, caches. */

#include "common.h"

/* ---------- Dynamic array: doubles its capacity when full. ---------- */
typedef struct { int *data; int len, cap; } DynamicArray;
void da_init(DynamicArray *a);
void da_add(DynamicArray *a, int v);
int da_get(const DynamicArray *a, int i);
void da_set(DynamicArray *a, int i, int v);
void da_insert(DynamicArray *a, int i, int v);
int da_remove_at(DynamicArray *a, int i);
void da_free(DynamicArray *a);

/* ---------- Ring buffer (fixed size circular queue) ---------- */
typedef struct { int *buf; int cap, head, count; } RingBuffer;
void rb_init(RingBuffer *r, int capacity);
bool rb_offer(RingBuffer *r, int v);            /* false when full */
bool rb_poll(RingBuffer *r, int *out);          /* false when empty */
void rb_free(RingBuffer *r);

/* ---------- Bit array: 64 flags per machine word ---------- */
typedef struct { u64 *words; int nwords, length; } BitArray;
void ba_init(BitArray *b, int n);
void ba_set(BitArray *b, int i);
void ba_clear(BitArray *b, int i);
bool ba_get(const BitArray *b, int i);
int ba_count(const BitArray *b);
void ba_free(BitArray *b);

/* ---------- Sparse matrix: stores only the non-zero cells (coordinate list) ---------- */
typedef struct { int r, c, v; } SparseCell;
typedef struct { SparseCell *cells; int len, cap, rows, cols; } SparseMatrix;
void sm_init(SparseMatrix *m, int rows, int cols);
void sm_set(SparseMatrix *m, int r, int c, int v);
int sm_get(const SparseMatrix *m, int r, int c);
int sm_nonzero(const SparseMatrix *m);
void sm_free(SparseMatrix *m);

/* ---------- Singly linked list ---------- */
typedef struct ListNode { int val; struct ListNode *next; } ListNode;
typedef struct { ListNode *head; int count; } SinglyLinkedList;
void sll_init(SinglyLinkedList *l);
void sll_add_first(SinglyLinkedList *l, int v);
void sll_add_last(SinglyLinkedList *l, int v);
bool sll_remove(SinglyLinkedList *l, int v);    /* removes the first node holding v */
void sll_reverse(SinglyLinkedList *l);
ListNode *sll_middle(const SinglyLinkedList *l);        /* slow / fast pointers */
bool sll_has_cycle(const ListNode *head);               /* Floyd's tortoise and hare */
int sll_to_array(const SinglyLinkedList *l, int *out);  /* returns the length */
void sll_free(SinglyLinkedList *l);

/* ---------- Doubly linked list with two sentinel nodes ---------- */
typedef struct DNode { int val; struct DNode *prev, *next; } DNode;
typedef struct { DNode *head, *tail; int count; } DoublyLinkedList;
void dll_init(DoublyLinkedList *l);
void dll_add_first(DoublyLinkedList *l, int v);
void dll_add_last(DoublyLinkedList *l, int v);
bool dll_remove_first(DoublyLinkedList *l, int *out);
bool dll_remove_last(DoublyLinkedList *l, int *out);
int dll_to_array(const DoublyLinkedList *l, int *out);
int dll_to_array_reversed(const DoublyLinkedList *l, int *out);
void dll_free(DoublyLinkedList *l);

/* ---------- Skip list (sorted set with "express lanes") ---------- */
#define SKIP_MAX_LEVEL 16
typedef struct SkipNode { int v; int level; struct SkipNode *next[SKIP_MAX_LEVEL]; } SkipNode;
typedef struct { SkipNode *head; int level; Rng rng; } SkipList;
void skip_init(SkipList *s);
bool skip_contains(const SkipList *s, int v);
void skip_insert(SkipList *s, int v);
bool skip_remove(SkipList *s, int v);
void skip_free(SkipList *s);

/* ---------- Stacks ---------- */
typedef IntVec ArrayStack;                      /* array-based stack: just an IntVec */
void astack_init(ArrayStack *s);
void astack_push(ArrayStack *s, int v);
bool astack_pop(ArrayStack *s, int *out);
bool astack_peek(const ArrayStack *s, int *out);

typedef struct LNode { int v; struct LNode *next; } LNode;
typedef struct { LNode *top; int count; } LinkedStack;
void lstack_init(LinkedStack *s);
void lstack_push(LinkedStack *s, int v);
bool lstack_pop(LinkedStack *s, int *out);
void lstack_free(LinkedStack *s);

typedef struct { IntVec vals, mins; } MinStack;
void minstack_init(MinStack *s);
void minstack_push(MinStack *s, int v);
bool minstack_pop(MinStack *s, int *out);
int minstack_min(const MinStack *s);            /* O(1) minimum (stack must not be empty) */
void minstack_free(MinStack *s);

/* Persistent (immutable) stack: push returns a NEW version and old versions stay valid.
 * An empty stack is NULL. Nodes are shared between versions; free them with pstack_free_all. */
typedef struct PNode { int value; const struct PNode *rest; struct PNode *allocNext; } PNode;
typedef struct { PNode *allocated; } PStackArena;
void pstack_arena_init(PStackArena *a);
const PNode *pstack_push(PStackArena *a, const PNode *s, int v);
const PNode *pstack_pop(const PNode *s);
void pstack_free_all(PStackArena *a);

/* Monotonic stack: next element to the right that is greater (or -1). */
void next_greater_elements(const int *a, int n, int *out);
bool balanced_brackets(const char *s);

/* ---------- Queues ---------- */
typedef struct { IntVec inbox, outbox; } TwoStackQueue;
void tsq_init(TwoStackQueue *q);
void tsq_enqueue(TwoStackQueue *q, int v);
bool tsq_dequeue(TwoStackQueue *q, int *out);
void tsq_free(TwoStackQueue *q);

typedef struct { LNode *head, *tail; int count; } LinkedQueue;
void lq_init(LinkedQueue *q);
void lq_enqueue(LinkedQueue *q, int v);
bool lq_dequeue(LinkedQueue *q, int *out);
void lq_free(LinkedQueue *q);

/* Circular deque: add / remove at both ends in O(1). */
typedef struct { int *a; int cap, head, count; } CircularDeque;
void dq_init(CircularDeque *d);
void dq_add_first(CircularDeque *d, int v);
void dq_add_last(CircularDeque *d, int v);
bool dq_remove_first(CircularDeque *d, int *out);
bool dq_remove_last(CircularDeque *d, int *out);
bool dq_first(const CircularDeque *d, int *out);
bool dq_last(const CircularDeque *d, int *out);
void dq_free(CircularDeque *d);

/* Sliding window maximum; writes n-k+1 values to out and returns that count. */
int sliding_window_max(const int *a, int n, int k, int *out);

/* ---------- LRU cache: hash table + doubly linked list ---------- */
typedef struct CNode { int k, v; struct CNode *prev, *next, *hnext; } CNode;
typedef struct { int cap, count, nb; CNode *head, *tail, **buckets; } LRUCache;
void lru_init(LRUCache *c, int capacity);
bool lru_get(LRUCache *c, int key, int *out);
void lru_put(LRUCache *c, int key, int value);
void lru_free(LRUCache *c);

#endif
