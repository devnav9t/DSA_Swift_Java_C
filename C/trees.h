#ifndef DSA_TREES_H
#define DSA_TREES_H

/* Tree-based structures and algorithms: binary tree traversals, BST, AVL, Treap, heaps, Trie,
 * Segment tree, Fenwick tree, Sparse table, Disjoint Set Union and LCA by binary lifting. */

#include "common.h"

/* ============================== Binary tree ============================== */

typedef struct TreeNode { int val; struct TreeNode *left, *right; } TreeNode;
TreeNode *tn_new(int v, TreeNode *l, TreeNode *r);
void tree_free(TreeNode *t);

void preorder(const TreeNode *r, IntVec *out);
void inorder(const TreeNode *r, IntVec *out);
void postorder(const TreeNode *r, IntVec *out);
void inorder_iterative(const TreeNode *r, IntVec *out);     /* explicit stack */
void morris_inorder(TreeNode *r, IntVec *out);              /* O(1) extra space (threads are removed again) */
void level_order(const TreeNode *r, IntLists *out);         /* one IntVec per level */
void zigzag_level_order(const TreeNode *r, IntLists *out);

int tree_height(const TreeNode *n);
int tree_diameter(const TreeNode *r);                       /* in edges */
bool is_symmetric(const TreeNode *r);
TreeNode *invert_tree(TreeNode *n);
bool has_path_sum(const TreeNode *n, int target);
int max_path_sum(const TreeNode *r);
bool is_same_tree(const TreeNode *a, const TreeNode *b);
bool is_subtree(const TreeNode *root, const TreeNode *sub);
char *serialize_tree(const TreeNode *n);                    /* malloc'd string, e.g. "1,2,#,#,3,#,#," */
TreeNode *deserialize_tree(const char *s);
TreeNode *build_from_pre_in(const int *pre, const int *in, int n);
TreeNode *tree_lca(TreeNode *r, int a, int b);

/* ============================== Binary Search Tree ============================== */

typedef struct { TreeNode *root; int count; } BST;
void bst_init(BST *t);
void bst_insert(BST *t, int v);                             /* duplicates are ignored */
bool bst_contains(const BST *t, int v);
void bst_delete(BST *t, int v);
bool bst_min(const BST *t, int *out);
bool bst_max(const BST *t, int *out);
bool bst_successor(const BST *t, int v, int *out);          /* smallest value > v */
bool bst_predecessor(const BST *t, int v, int *out);        /* largest value < v */
bool bst_kth_smallest(const BST *t, int k, int *out);       /* k is 1-based */
void bst_range(const BST *t, int lo, int hi, IntVec *out);
TreeNode *bst_lca(const BST *t, int a, int b);
bool is_valid_bst(const TreeNode *n);
TreeNode *sorted_array_to_bst(const int *a, int lo, int hi);
void bst_free(BST *t);

/* ============================== AVL tree (self-balancing) ============================== */

typedef struct AvlNode { int k, h; struct AvlNode *l, *r; } AvlNode;
typedef struct { AvlNode *root; } AVLTree;
void avl_init(AVLTree *t);
void avl_insert(AVLTree *t, int k);
void avl_delete(AVLTree *t, int k);
bool avl_contains(const AVLTree *t, int k);
int avl_height(const AVLTree *t);
bool avl_is_balanced(const AVLTree *t);
void avl_inorder(const AVLTree *t, IntVec *out);
void avl_free(AVLTree *t);

/* ============================== Treap (BST + random heap priorities) ============================== */

typedef struct TreapNode { int k; u64 pri; struct TreapNode *l, *r; } TreapNode;
typedef struct { TreapNode *root; u64 counter; } Treap;
void treap_init(Treap *t);
void treap_insert(Treap *t, int k);
void treap_delete(Treap *t, int k);
bool treap_contains(const Treap *t, int k);
bool treap_heap_property_holds(const Treap *t);
void treap_inorder(const Treap *t, IntVec *out);
void treap_free(Treap *t);

/* ============================== Heaps ============================== */

/* Integer heap (min-heap, or max-heap when `is_max` is true). */
typedef struct { Heap h; bool is_max; } IntHeap;
void intheap_init(IntHeap *h, bool is_max);
void intheap_from_array(IntHeap *h, const int *a, int n, bool is_max);    /* bottom-up heapify, O(n) */
void intheap_push(IntHeap *h, int v);
bool intheap_pop(IntHeap *h, int *out);
bool intheap_peek(const IntHeap *h, int *out);
int intheap_count(const IntHeap *h);
void intheap_free(IntHeap *h);

/* Leftist heap: a mergeable heap, merge is O(log n). */
typedef struct LeftNode { int k, npl; struct LeftNode *l, *r; } LeftNode;
typedef struct { LeftNode *root; int count; } LeftistHeap;
void leftist_init(LeftistHeap *h);
void leftist_push(LeftistHeap *h, int v);
bool leftist_pop(LeftistHeap *h, int *out);
void leftist_merge_with(LeftistHeap *h, LeftistHeap *other);              /* `other` becomes empty */
void leftist_free(LeftistHeap *h);

void heap_sort(int *a, int n);                              /* in-place */
int kth_largest(const int *a, int n, int k);
int top_k_frequent(const int *a, int n, int k, int *out);   /* ties: smaller value first; returns count written */
int k_way_merge(const int *const *arrays, const int *lens, int k, int *out);   /* returns total length */

typedef struct { IntHeap lo, hi; } MedianFinder;            /* lo = max-heap (small half), hi = min-heap */
void median_init(MedianFinder *m);
void median_add(MedianFinder *m, int v);
double median_get(const MedianFinder *m);
void median_free(MedianFinder *m);

/* ============================== Trie (lowercase a-z) ============================== */

typedef struct TrieNode { struct TrieNode *ch[26]; bool end; int pass; } TrieNode;
typedef struct { TrieNode *root; } Trie;
void trie_init(Trie *t);
void trie_insert(Trie *t, const char *w);
bool trie_contains(const Trie *t, const char *w);
bool trie_starts_with(const Trie *t, const char *p);
int trie_count_prefix(const Trie *t, const char *p);
void trie_words_with_prefix(const Trie *t, const char *p, StrVec *out);   /* alphabetical */
void trie_free(Trie *t);
int max_xor_pair(const int *a, int n);                      /* binary trie */

/* ============================== Range queries ============================== */

/* Segment tree with lazy propagation: range add, range sum. */
typedef struct { int n; ll *sum, *lazy; } SegmentTree;
void seg_init(SegmentTree *s, const int *a, int n);
void seg_range_add(SegmentTree *s, int l, int r, ll v);
ll seg_range_sum(SegmentTree *s, int l, int r);
void seg_free(SegmentTree *s);

/* Fenwick tree (Binary Indexed Tree): point update, prefix sum. */
typedef struct { ll *t; int n; } FenwickTree;
void fen_init(FenwickTree *f, int n);
void fen_add(FenwickTree *f, int i, ll v);
ll fen_prefix_sum(const FenwickTree *f, int i);
ll fen_range_sum(const FenwickTree *f, int l, int r);
void fen_free(FenwickTree *f);

/* Sparse table: O(1) range minimum after O(n log n) preprocessing. */
typedef struct { int **t; int *lg; int n, levels; } SparseTable;
void sparse_init(SparseTable *s, const int *a, int n);
int sparse_min(const SparseTable *s, int l, int r);
void sparse_free(SparseTable *s);

/* ============================== Disjoint Set Union ============================== */

typedef struct { int *parent, *size; int n, components; } DSU;
void dsu_init(DSU *d, int n);
int dsu_find(DSU *d, int x);
bool dsu_union(DSU *d, int a, int b);                       /* false if already in the same set */
bool dsu_connected(DSU *d, int a, int b);
int dsu_component_size(DSU *d, int x);
void dsu_free(DSU *d);

/* ============================== LCA by binary lifting ============================== */

typedef struct { int **up; int *depth; int n, LOG; } BinaryLiftingLCA;
void bl_init(BinaryLiftingLCA *b, const int *parent, const int *depth, int n);   /* parent[root] == root */
int bl_lca(const BinaryLiftingLCA *b, int a, int c);
void bl_free(BinaryLiftingLCA *b);

#endif
