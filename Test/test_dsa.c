/* Self-contained test runner for the C implementations (no test framework needed).
 *
 * Build + run from the repository root (any C11 compiler):
 *   cc -std=c11 -O1 -IC C/[all .c files] Test/test_dsa.c -lm -o test_dsa
 *   ./test_dsa
 */
#include "common.h"
#include "linear.h"
#include "hashing.h"
#include "trees.h"
#include "graphs.h"
#include "searchsort.h"
#include "stralgo.h"
#include "dp.h"
#include "backtracking_greedy.h"
#include "math_geometry.h"
#include "advanced.h"

static int passed = 0, failed = 0;

static void check(const char *name, bool ok) {
    if (ok) passed++;
    else { failed++; printf("FAIL: %s\n", name); }
}
static void eq_ll(const char *name, ll expected, ll actual) {
    if (expected == actual) passed++;
    else { failed++; printf("FAIL: %s  expected=%lld  actual=%lld\n", name, expected, actual); }
}
static void eq_str(const char *name, const char *expected, const char *actual) {
    if (actual != NULL && strcmp(expected, actual) == 0) passed++;
    else { failed++; printf("FAIL: %s  expected=\"%s\"  actual=\"%s\"\n", name, expected, actual ? actual : "(null)"); }
}
static void eq_ints(const char *name, const int *e, int ne, const int *a, int na) {
    bool ok = (ne == na);
    for (int i = 0; ok && i < ne; i++) ok = (e[i] == a[i]);
    if (ok) passed++;
    else {
        failed++;
        printf("FAIL: %s  expected=[", name);
        for (int i = 0; i < ne; i++) printf("%s%d", i ? "," : "", e[i]);
        printf("]  actual=[");
        for (int i = 0; i < na; i++) printf("%s%d", i ? "," : "", a[i]);
        printf("]\n");
    }
}
static void eq_lls(const char *name, const ll *e, int ne, const ll *a, int na) {
    bool ok = (ne == na);
    for (int i = 0; ok && i < ne; i++) ok = (e[i] == a[i]);
    if (ok) passed++;
    else {
        failed++;
        printf("FAIL: %s  expected=[", name);
        for (int i = 0; i < ne; i++) printf("%s%lld", i ? "," : "", e[i]);
        printf("]  actual=[");
        for (int i = 0; i < na; i++) printf("%s%lld", i ? "," : "", a[i]);
        printf("]\n");
    }
}
static bool near_(double a, double b, double eps) { return fabs(a - b) <= eps; }
static void section(const char *s) { printf("== %s\n", s); }

/* EQ_VEC(name, intvec, 1, 2, 3)      compares an IntVec with a literal list
 * EQ_INTS(name, ptr, 1, 2, 3)        compares ptr[0..n) with a literal list
 * EQ_LLS(name, ptr, 1, 2, 3)         same, for long long arrays */
#define EQ_VEC(name, vec, ...) do { int e_[] = {__VA_ARGS__}; \
    eq_ints(name, e_, (int)(sizeof e_ / sizeof e_[0]), (vec).data, (vec).len); } while (0)
#define EQ_INTS(name, ptr, ...) do { int e_[] = {__VA_ARGS__}; int n_ = (int)(sizeof e_ / sizeof e_[0]); \
    eq_ints(name, e_, n_, (ptr), n_); } while (0)
#define EQ_LLS(name, ptr, ...) do { ll e_[] = {__VA_ARGS__}; int n_ = (int)(sizeof e_ / sizeof e_[0]); \
    eq_lls(name, e_, n_, (ptr), n_); } while (0)

static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

/* ============================================================== Linear */
static void test_linear(void) {
    section("Arrays, lists, stacks, queues, caches");
    DynamicArray da; da_init(&da);
    for (int i = 1; i <= 5; i++) da_add(&da, i);
    da_insert(&da, 0, 99); da_remove_at(&da, 3);
    eq_ints("DynamicArray", (int[]){99, 1, 2, 4, 5}, 5, da.data, da.len);
    eq_ll("DynamicArray get/set", 99, da_get(&da, 0));
    da_set(&da, 0, 7);
    eq_ll("DynamicArray set", 7, da_get(&da, 0));
    da_free(&da);

    RingBuffer rb; rb_init(&rb, 3);
    rb_offer(&rb, 1); rb_offer(&rb, 2); rb_offer(&rb, 3);
    check("RingBuffer full rejects", !rb_offer(&rb, 4));
    int x = 0;
    rb_poll(&rb, &x); rb_offer(&rb, 4);
    rb_poll(&rb, &x);
    eq_ll("RingBuffer wraps", 2, x);
    rb_free(&rb);

    BitArray ba; ba_init(&ba, 130);
    ba_set(&ba, 0); ba_set(&ba, 64); ba_set(&ba, 129); ba_clear(&ba, 0);
    check("BitArray", !ba_get(&ba, 0) && ba_get(&ba, 64) && ba_get(&ba, 129) && ba_count(&ba) == 2);
    ba_free(&ba);

    SparseMatrix sm; sm_init(&sm, 1000, 1000);
    sm_set(&sm, 5, 7, 42); sm_set(&sm, 999, 999, 1);
    eq_ll("SparseMatrix get", 42, sm_get(&sm, 5, 7));
    sm_set(&sm, 5, 7, 0);
    eq_ll("SparseMatrix non-zero count", 1, sm_nonzero(&sm));
    sm_free(&sm);

    SinglyLinkedList sl; sll_init(&sl);
    sll_add_last(&sl, 1); sll_add_last(&sl, 2); sll_add_last(&sl, 3); sll_add_first(&sl, 0);
    sll_remove(&sl, 2);
    int buf[16];
    int n = sll_to_array(&sl, buf);
    eq_ints("SLL ops", (int[]){0, 1, 3}, 3, buf, n);
    sll_reverse(&sl);
    n = sll_to_array(&sl, buf);
    eq_ints("SLL reverse", (int[]){3, 1, 0}, 3, buf, n);
    eq_ll("SLL middle", 1, sll_middle(&sl)->val);
    ListNode ca = {1, NULL}, cb = {2, NULL};
    ca.next = &cb; cb.next = &ca;
    check("cycle detected", sll_has_cycle(&ca));
    check("no cycle", !sll_has_cycle(sl.head));
    sll_free(&sl);

    DoublyLinkedList dl; dll_init(&dl);
    dll_add_last(&dl, 1); dll_add_last(&dl, 2); dll_add_first(&dl, 0);
    n = dll_to_array(&dl, buf);
    eq_ints("DLL forward", (int[]){0, 1, 2}, 3, buf, n);
    n = dll_to_array_reversed(&dl, buf);
    eq_ints("DLL backward", (int[]){2, 1, 0}, 3, buf, n);
    dll_remove_last(&dl, &x);
    eq_ll("DLL removeLast", 2, x);
    dll_remove_first(&dl, &x);
    eq_ll("DLL removeFirst", 0, x);
    dll_free(&dl);

    SkipList sk; skip_init(&sk);
    for (int i = 0; i < 200; i += 2) skip_insert(&sk, i);
    check("SkipList contains", skip_contains(&sk, 100) && !skip_contains(&sk, 101));
    skip_remove(&sk, 100);
    check("SkipList remove", !skip_contains(&sk, 100) && !skip_remove(&sk, 100));
    skip_free(&sk);

    ArrayStack as; astack_init(&as);
    for (int i = 0; i < 10; i++) astack_push(&as, i);
    astack_pop(&as, &x);
    eq_ll("ArrayStack LIFO", 9, x);
    astack_peek(&as, &x);
    eq_ll("ArrayStack peek", 8, x);
    iv_free(&as);
    LinkedStack ls; lstack_init(&ls);
    lstack_push(&ls, 1); lstack_push(&ls, 2);
    lstack_pop(&ls, &x);
    eq_ll("LinkedStack", 2, x);
    lstack_free(&ls);
    MinStack ms; minstack_init(&ms);
    minstack_push(&ms, 5); minstack_push(&ms, 2); minstack_push(&ms, 8);
    eq_ll("MinStack min", 2, minstack_min(&ms));
    minstack_pop(&ms, &x); minstack_pop(&ms, &x);
    eq_ll("MinStack min after pops", 5, minstack_min(&ms));
    minstack_free(&ms);
    PStackArena arena; pstack_arena_init(&arena);
    const PNode *p1 = pstack_push(&arena, NULL, 1);
    const PNode *p2 = pstack_push(&arena, p1, 2);
    const PNode *p3 = pstack_push(&arena, p1, 3);
    check("PersistentStack versions", p2->value == 2 && p3->value == 3 && p1->value == 1 && pstack_pop(p2) == p1);
    pstack_free_all(&arena);
    int ng_in[] = {4, 5, 2, 7}, ng_out[4];
    next_greater_elements(ng_in, 4, ng_out);
    EQ_INTS("nextGreater", ng_out, 5, 7, 7, -1);
    check("balanced brackets", balanced_brackets("{[()]}") && !balanced_brackets("([)]") && !balanced_brackets("(("));

    TwoStackQueue tq; tsq_init(&tq);
    tsq_enqueue(&tq, 1); tsq_enqueue(&tq, 2);
    int f, g2, h2;
    tsq_dequeue(&tq, &f); tsq_enqueue(&tq, 3);
    tsq_dequeue(&tq, &g2); tsq_dequeue(&tq, &h2);
    check("TwoStackQueue", f == 1 && g2 == 2 && h2 == 3);
    tsq_free(&tq);
    LinkedQueue lq; lq_init(&lq);
    lq_enqueue(&lq, 7); lq_enqueue(&lq, 8);
    lq_dequeue(&lq, &x);
    eq_ll("LinkedQueue", 7, x);
    lq_free(&lq);
    CircularDeque dq; dq_init(&dq);
    for (int i = 0; i < 10; i++) { if (i % 2 == 0) dq_add_last(&dq, i); else dq_add_first(&dq, i); }
    int first, last;
    dq_first(&dq, &first); dq_last(&dq, &last);
    check("Deque ends", first == 9 && last == 8);
    dq_remove_first(&dq, &x);
    eq_ll("Deque removeFirst", 9, x);
    dq_remove_last(&dq, &x);
    eq_ll("Deque removeLast", 8, x);
    dq_free(&dq);
    int sw_in[] = {1, 3, -1, -3, 5, 3, 6, 7}, sw_out[8];
    int sw_n = sliding_window_max(sw_in, 8, 3, sw_out);
    eq_ints("Sliding window max", (int[]){3, 3, 5, 5, 6, 7}, 6, sw_out, sw_n);

    LRUCache lru; lru_init(&lru, 2);
    lru_put(&lru, 1, 1); lru_put(&lru, 2, 2); lru_get(&lru, 1, &x); lru_put(&lru, 3, 3);
    check("LRU evicts least recent", !lru_get(&lru, 2, &x));
    check("LRU keeps recent", lru_get(&lru, 1, &x) && x == 1);
    lru_free(&lru);
}

/* ============================================================== Hashing */
static void test_hashing(void) {
    section("Hash structures");
    ChainedHashMap cm; chm_init(&cm);
    for (int i = 0; i < 1000; i++) chm_put(&cm, i, i * i);
    chm_put(&cm, 5, -1); chm_remove(&cm, 6);
    int v = 0;
    check("ChainedHashMap", chm_get(&cm, 5, &v) && v == -1 && !chm_get(&cm, 6, &v) &&
          chm_get(&cm, 999, &v) && v == 998001 && cm.count == 999);
    chm_free(&cm);
    LinearProbingMap lp; lpm_init(&lp);
    for (int i = 0; i < 1000; i++) lpm_put(&lp, i, i + 1);
    for (int i = 0; i < 1000; i += 2) lpm_remove(&lp, i);
    check("LinearProbingMap", !lpm_get(&lp, 2, &v) && lpm_get(&lp, 3, &v) && v == 4 && lp.count == 500);
    lpm_put(&lp, 2, 77);
    check("LinearProbing reinsert after tombstone", lpm_get(&lp, 2, &v) && v == 77 && lp.count == 501);
    lpm_free(&lp);

    int fa[] = {1, 2, 2, 3, 3, 3}, keys[6], counts[6];
    int nk = frequency_map(fa, 6, keys, counts);
    EQ_INTS("frequencyMap keys", keys, 1, 2, 3);
    EQ_INTS("frequencyMap counts", counts, 1, 2, 3);
    eq_ll("frequencyMap distinct", 3, nk);

    BloomFilter bf; bloom_init(&bf, 10000, 4);
    for (int i = 0; i < 500; i++) bloom_add(&bf, i);
    bool all_in = true;
    for (int i = 0; i < 500; i++) all_in = all_in && bloom_might_contain(&bf, i);
    int fp = 0;
    for (int i = 1000; i < 2000; i++) if (bloom_might_contain(&bf, i)) fp++;
    check("Bloom no false negatives", all_in);
    check("Bloom low false positives", fp < 50);
    bloom_free(&bf);
    CountingBloom cb; cbloom_init(&cb, 5000, 3);
    cbloom_add(&cb, 42);
    check("CountingBloom add", cbloom_might_contain(&cb, 42));
    cbloom_remove(&cb, 42);
    check("CountingBloom remove", !cbloom_might_contain(&cb, 42));
    cbloom_free(&cb);

    CountMinSketch cms; cms_init(&cms, 2000, 5);
    for (int i = 0; i < 100; i++) cms_add(&cms, 7, 1);
    for (int i = 0; i < 1000; i++) cms_add(&cms, 1000 + i, 1);
    check("CountMin never under-counts", cms_estimate(&cms, 7) >= 100 && cms_estimate(&cms, 7) < 130);
    cms_free(&cms);

    HyperLogLog hll; hll_init(&hll, 12);
    for (int i = 0; i < 20000; i++) hll_add(&hll, i);
    check("HyperLogLog within 10%", near_(hll_estimate(&hll), 20000, 2000));
    hll_free(&hll);

    static int s1[500], s2[500];
    for (int i = 0; i < 500; i++) { s1[i] = i; s2[i] = i + 250; }   /* Jaccard = 250/750 = 0.333 */
    u64 sig1[256], sig2[256];
    minhash_signature(s1, 500, 256, sig1);
    minhash_signature(s2, 500, 256, sig2);
    check("MinHash ~ 1/3", near_(minhash_similarity(sig1, sig2, 256), 1.0 / 3, 0.1));

    ConsistentHashRing ring; chr_init(&ring, 50);
    chr_add_node(&ring, "A"); chr_add_node(&ring, "B"); chr_add_node(&ring, "C");
    char key[16];
    const char *before[300];
    for (int i = 0; i < 300; i++) {
        snprintf(key, sizeof key, "k%d", i);
        before[i] = chr_node_for(&ring, key);
    }
    char before_names[300];
    for (int i = 0; i < 300; i++) before_names[i] = before[i][0];
    chr_remove_node(&ring, "C");
    int moved = 0; bool none_on_c = true;
    for (int i = 0; i < 300; i++) {
        snprintf(key, sizeof key, "k%d", i);
        const char *now = chr_node_for(&ring, key);
        if (before_names[i] != 'C' && before_names[i] != now[0]) moved++;
        if (now[0] == 'C') none_on_c = false;
    }
    eq_ll("consistent hashing: only C's keys move", 0, moved);
    check("consistent hashing: nothing left on C", none_on_c);
    chr_free(&ring);
}

/* ============================================================== Trees */
static TreeNode *sample(void) {   /* 1:(2:(4,5), 3:(null,6)) */
    return tn_new(1, tn_new(2, tn_new(4, NULL, NULL), tn_new(5, NULL, NULL)),
                     tn_new(3, NULL, tn_new(6, NULL, NULL)));
}

static void test_trees(void) {
    section("Trees");
    TreeNode *t = sample();
    IntVec o; iv_init(&o);
    preorder(t, &o);  EQ_VEC("preorder", o, 1, 2, 4, 5, 3, 6);  iv_clear(&o);
    inorder(t, &o);   EQ_VEC("inorder", o, 4, 2, 5, 1, 3, 6);   iv_clear(&o);
    postorder(t, &o); EQ_VEC("postorder", o, 4, 5, 2, 6, 3, 1); iv_clear(&o);
    inorder_iterative(t, &o); EQ_VEC("inorder iterative", o, 4, 2, 5, 1, 3, 6); iv_clear(&o);
    morris_inorder(t, &o);    EQ_VEC("morris", o, 4, 2, 5, 1, 3, 6);            iv_clear(&o);
    IntLists ll_; il_init(&ll_);
    level_order(t, &ll_);
    eq_ll("level order levels", 3, ll_.len);
    EQ_VEC("level 0", ll_.items[0], 1);
    EQ_VEC("level 1", ll_.items[1], 2, 3);
    EQ_VEC("level 2", ll_.items[2], 4, 5, 6);
    il_free(&ll_); il_init(&ll_);
    zigzag_level_order(t, &ll_);
    EQ_VEC("zigzag level 1", ll_.items[1], 3, 2);
    EQ_VEC("zigzag level 2", ll_.items[2], 4, 5, 6);
    il_free(&ll_);
    eq_ll("height", 3, tree_height(t));
    eq_ll("diameter", 4, tree_diameter(t));
    TreeNode *sym = tn_new(1, tn_new(2, NULL, NULL), tn_new(2, NULL, NULL));
    check("symmetric", is_symmetric(sym) && !is_symmetric(t));
    tree_free(sym);
    check("path sum", has_path_sum(t, 7) && !has_path_sum(t, 100));
    eq_ll("max path sum", 17, max_path_sum(t));
    char *s1 = serialize_tree(t);
    TreeNode *d = deserialize_tree(s1);
    char *s2 = serialize_tree(d);
    eq_str("serialize round-trip", s1, s2);
    free(s1); free(s2); tree_free(d);
    int pre[] = {1, 2, 4, 5, 3, 6}, in[] = {4, 2, 5, 1, 3, 6};
    TreeNode *rebuilt = build_from_pre_in(pre, in, 6);
    check("build from pre+in", is_same_tree(t, rebuilt));
    tree_free(rebuilt);
    TreeNode *sub = tn_new(2, tn_new(4, NULL, NULL), tn_new(5, NULL, NULL));
    check("subtree", is_subtree(t, sub));
    tree_free(sub);
    eq_ll("LCA", 2, tree_lca(t, 4, 5)->val);
    TreeNode *inv = invert_tree(sample());
    inorder(inv, &o);
    EQ_VEC("invert", o, 6, 3, 1, 5, 2, 4); iv_clear(&o);
    tree_free(inv);
    tree_free(t);

    BST bst; bst_init(&bst);
    int bvals[] = {50, 30, 70, 20, 40, 60, 80};
    for (int i = 0; i < 7; i++) bst_insert(&bst, bvals[i]);
    inorder(bst.root, &o);
    EQ_VEC("BST inorder sorted", o, 20, 30, 40, 50, 60, 70, 80); iv_clear(&o);
    check("BST contains", bst_contains(&bst, 60) && !bst_contains(&bst, 65));
    int mn, mx, r;
    bst_min(&bst, &mn); bst_max(&bst, &mx);
    check("BST min/max", mn == 20 && mx == 80);
    bst_successor(&bst, 50, &r);   eq_ll("BST successor", 60, r);
    bst_predecessor(&bst, 50, &r); eq_ll("BST predecessor", 40, r);
    bst_kth_smallest(&bst, 3, &r); eq_ll("BST kth", 40, r);
    bst_range(&bst, 35, 65, &o);   EQ_VEC("BST range", o, 40, 50, 60); iv_clear(&o);
    eq_ll("BST lca", 50, bst_lca(&bst, 30, 70)->val);
    TreeNode *not_bst = sample();
    check("isValidBST", is_valid_bst(bst.root) && !is_valid_bst(not_bst));
    tree_free(not_bst);
    bst_delete(&bst, 50); bst_delete(&bst, 20);
    inorder(bst.root, &o);
    EQ_VEC("BST after deletes", o, 30, 40, 60, 70, 80); iv_clear(&o);
    eq_ll("BST size", 5, bst.count);
    bst_free(&bst);
    int sorted7[] = {1, 2, 3, 4, 5, 6, 7};
    TreeNode *bal = sorted_array_to_bst(sorted7, 0, 6);
    eq_ll("sorted array -> BST height", 3, tree_height(bal));
    tree_free(bal);

    AVLTree avl; avl_init(&avl);
    for (int i = 1; i <= 1000; i++) avl_insert(&avl, i);   /* worst case for a plain BST */
    check("AVL stays balanced", avl_is_balanced(&avl) && avl_height(&avl) <= 11);
    for (int i = 1; i <= 1000; i += 2) avl_delete(&avl, i);
    check("AVL delete keeps balance", avl_is_balanced(&avl) && avl_contains(&avl, 2) && !avl_contains(&avl, 3));
    avl_inorder(&avl, &o);
    eq_ll("AVL inorder size", 500, o.len); iv_clear(&o);
    avl_free(&avl);

    Treap tp; treap_init(&tp);
    for (int i = 0; i < 500; i++) treap_insert(&tp, i);
    for (int i = 0; i < 500; i += 3) treap_delete(&tp, i);
    check("Treap contents", treap_contains(&tp, 1) && !treap_contains(&tp, 0) && treap_heap_property_holds(&tp));
    treap_inorder(&tp, &o);
    bool sorted = true;
    for (int i = 1; i < o.len; i++) sorted = sorted && o.data[i - 1] < o.data[i];
    check("Treap sorted", sorted);
    iv_clear(&o);
    treap_free(&tp);

    Trie trie; trie_init(&trie);
    const char *words[] = {"apple", "app", "apt", "bat"};
    for (int i = 0; i < 4; i++) trie_insert(&trie, words[i]);
    check("Trie contains", trie_contains(&trie, "app") && !trie_contains(&trie, "ap") && trie_starts_with(&trie, "ap"));
    eq_ll("Trie prefix count", 3, trie_count_prefix(&trie, "ap"));
    StrVec sv; sv_init(&sv);
    trie_words_with_prefix(&trie, "ap", &sv);
    check("Trie autocomplete", sv.len == 3 && strcmp(sv.data[0], "app") == 0 &&
          strcmp(sv.data[1], "apple") == 0 && strcmp(sv.data[2], "apt") == 0);
    sv_free(&sv);
    trie_free(&trie);
    int xor_in[] = {3, 10, 5, 25, 2, 8};
    eq_ll("max XOR pair", 28, max_xor_pair(xor_in, 6));

    int arr[] = {1, 2, 3, 4, 5};
    SegmentTree seg; seg_init(&seg, arr, 5);
    eq_ll("segment sum", 15, seg_range_sum(&seg, 0, 4));
    seg_range_add(&seg, 1, 3, 10);
    eq_ll("segment lazy add", 39, seg_range_sum(&seg, 1, 3));
    seg_free(&seg);
    FenwickTree fw; fen_init(&fw, 5);
    for (int i = 0; i < 5; i++) fen_add(&fw, i, arr[i]);
    fen_add(&fw, 2, 7);
    eq_ll("Fenwick range", 16, fen_range_sum(&fw, 1, 3));
    fen_free(&fw);
    int sp_in[] = {5, 2, 4, 7, 1, 3};
    SparseTable sp; sparse_init(&sp, sp_in, 6);
    check("SparseTable min", sparse_min(&sp, 0, 2) == 2 && sparse_min(&sp, 0, 5) == 1 && sparse_min(&sp, 2, 3) == 4);
    sparse_free(&sp);

    DSU dsu; dsu_init(&dsu, 6);
    dsu_union(&dsu, 0, 1); dsu_union(&dsu, 1, 2); dsu_union(&dsu, 3, 4);
    check("DSU", dsu_connected(&dsu, 0, 2) && !dsu_connected(&dsu, 2, 3) &&
          dsu.components == 3 && dsu_component_size(&dsu, 0) == 3);
    check("DSU union same set returns false", !dsu_union(&dsu, 0, 2));
    dsu_free(&dsu);

    /* tree 0-(1,2); 1-(3,4); 2-(5) */
    int parent[] = {0, 0, 0, 1, 1, 2}, depth[] = {0, 1, 1, 2, 2, 2};
    BinaryLiftingLCA bl; bl_init(&bl, parent, depth, 6);
    check("binary lifting LCA", bl_lca(&bl, 3, 4) == 1 && bl_lca(&bl, 3, 5) == 0 && bl_lca(&bl, 2, 4) == 0);
    bl_free(&bl);
    iv_free(&o);
}

/* ============================================================== Heaps */
static void test_heaps(void) {
    section("Heaps and priority queues");
    IntHeap h; intheap_init(&h, false);
    int hv[] = {5, 3, 8, 1, 9, 2};
    for (int i = 0; i < 6; i++) intheap_push(&h, hv[i]);
    IntVec out; iv_init(&out);
    int x;
    while (intheap_pop(&h, &x)) iv_push(&out, x);
    EQ_VEC("MinHeap order", out, 1, 2, 3, 5, 8, 9);
    iv_free(&out); intheap_free(&h);
    int hb[] = {9, 4, 7, 1, 8, 2};
    IntHeap hf; intheap_from_array(&hf, hb, 6, false);
    intheap_peek(&hf, &x);
    eq_ll("heapify build", 1, x);
    intheap_free(&hf);
    IntHeap mh; intheap_init(&mh, true);
    intheap_push(&mh, 3); intheap_push(&mh, 10); intheap_push(&mh, 7);
    intheap_pop(&mh, &x);
    eq_ll("MaxHeap", 10, x);
    intheap_free(&mh);

    LeftistHeap l1, l2; leftist_init(&l1); leftist_init(&l2);
    int la[] = {5, 1, 9}, lb[] = {4, 2, 8};
    for (int i = 0; i < 3; i++) { leftist_push(&l1, la[i]); leftist_push(&l2, lb[i]); }
    leftist_merge_with(&l1, &l2);
    int p1, p2, p3;
    leftist_pop(&l1, &p1); leftist_pop(&l1, &p2); leftist_pop(&l1, &p3);
    check("Leftist merge", p1 == 1 && p2 == 2 && p3 == 4);
    leftist_free(&l1); leftist_free(&l2);

    Heap pq; heap_init(&pq);
    heap_push(&pq, 5, 100, 0); heap_push(&pq, 1, 200, 0); heap_push(&pq, 3, 300, 0);
    HeapItem it; ll got[3];
    for (int i = 0; i < 3; i++) { heap_pop(&pq, &it); got[i] = it.a; }
    EQ_LLS("priority queue", got, 200, 300, 100);
    heap_free(&pq);

    int a[] = {5, 2, 9, 1, 5, 6, 0, -3};
    heap_sort(a, 8);
    EQ_INTS("heapSort", a, -3, 0, 1, 2, 5, 5, 6, 9);
    int kl[] = {3, 2, 1, 5, 6, 4};
    eq_ll("kth largest", 5, kth_largest(kl, 6, 2));
    int tk_in[] = {1, 1, 1, 2, 2, 3}, tk[2];
    int tkn = top_k_frequent(tk_in, 6, 2, tk);
    eq_ints("top K frequent", (int[]){1, 2}, 2, tk, tkn);
    int m1[] = {1, 4, 7}, m2[] = {2, 5, 8}, m3[] = {3, 6, 9};
    const int *arrays[] = {m1, m2, m3};
    int lens[] = {3, 3, 3}, merged[9];
    int mn = k_way_merge(arrays, lens, 3, merged);
    eq_ints("k-way merge", (int[]){1, 2, 3, 4, 5, 6, 7, 8, 9}, 9, merged, mn);
    MedianFinder mf; median_init(&mf);
    int mv[] = {5, 15, 1, 3};
    for (int i = 0; i < 4; i++) median_add(&mf, mv[i]);
    check("running median", near_(median_get(&mf), 4.0, 1e-9));   /* 1,3,5,15 */
    median_free(&mf);
}

/* ============================================================== Graphs */
static bool valid_topo(const Graph *g, const IntVec *order) {
    if (order->len != g->n) return false;
    int pos[64];
    for (int i = 0; i < order->len; i++) pos[order->data[i]] = i;
    for (int i = 0; i < g->edges.len; i++)
        if (pos[g->edges.e[i].from] > pos[g->edges.e[i].to]) return false;
    return true;
}

static void test_graphs(void) {
    section("Graphs");
    Graph g; graph_init(&g, 6, false);
    int ge[][2] = {{0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 5}, {4, 5}};
    for (int i = 0; i < 6; i++) graph_add_edge(&g, ge[i][0], ge[i][1], 1);
    IntVec o; iv_init(&o);
    g_bfs(&g, 0, &o);            EQ_VEC("BFS order", o, 0, 1, 2, 3, 4, 5);     iv_clear(&o);
    g_dfs_recursive(&g, 0, &o);  EQ_VEC("DFS recursive", o, 0, 1, 3, 5, 4, 2); iv_clear(&o);
    g_dfs_iterative(&g, 0, &o);  EQ_VEC("DFS iterative == recursive", o, 0, 1, 3, 5, 4, 2); iv_clear(&o);
    int *dist = g_bfs_distances(&g, 0);
    EQ_INTS("BFS distances", dist, 0, 1, 1, 2, 2, 3); free(dist);
    int srcs[] = {0, 5};
    int *msb = g_multi_source_bfs(&g, srcs, 2);
    EQ_INTS("multi-source BFS", msb, 0, 1, 1, 1, 1, 0); free(msb);
    eq_ll("components", 1, g_connected_components(&g));
    check("cycle undirected", g_has_cycle_undirected(&g));
    Graph tree; graph_init(&tree, 4, false);
    graph_add_edge(&tree, 0, 1, 1); graph_add_edge(&tree, 1, 2, 1); graph_add_edge(&tree, 1, 3, 1);
    check("no cycle in tree", !g_has_cycle_undirected(&tree));
    graph_free(&tree);
    check("bipartite", g_is_bipartite(&g));
    Graph tri; graph_init(&tri, 3, false);
    graph_add_edge(&tri, 0, 1, 1); graph_add_edge(&tri, 1, 2, 1); graph_add_edge(&tri, 2, 0, 1);
    check("triangle not bipartite", !g_is_bipartite(&tri));
    graph_free(&tri);

    Graph d; graph_init(&d, 5, true);
    graph_add_edge(&d, 0, 1, 4); graph_add_edge(&d, 0, 2, 1); graph_add_edge(&d, 2, 1, 2);
    graph_add_edge(&d, 1, 3, 1); graph_add_edge(&d, 2, 3, 5); graph_add_edge(&d, 3, 4, 3);
    ll *dj = g_dijkstra(&d, 0);
    EQ_LLS("Dijkstra", dj, 0, 3, 1, 4, 7); free(dj);
    g_shortest_path(&d, 0, 4, &o);
    EQ_VEC("Dijkstra path", o, 0, 2, 1, 3, 4); iv_clear(&o);
    ll *bf = g_bellman_ford(&d, 0);
    check("Bellman-Ford", bf != NULL);
    if (bf) { EQ_LLS("Bellman-Ford distances", bf, 0, 3, 1, 4, 7); free(bf); }
    ll *fw = g_floyd_warshall(&d);
    eq_ll("Floyd-Warshall", 7, fw[0 * 5 + 4]); free(fw);
    ll *dag = g_dag_shortest_path(&d, 0);
    EQ_LLS("DAG shortest", dag, 0, 3, 1, 4, 7); free(dag);
    check("directed: no cycle", !g_has_cycle_directed(&d));
    Graph neg; graph_init(&neg, 3, true);
    graph_add_edge(&neg, 0, 1, 1); graph_add_edge(&neg, 1, 2, -1); graph_add_edge(&neg, 2, 0, -1);
    check("negative cycle found", g_bellman_ford(&neg, 0) == NULL);
    check("directed cycle", g_has_cycle_directed(&neg));

    g_topo_sort_kahn(&d, &o);
    check("Kahn valid order", valid_topo(&d, &o)); iv_clear(&o);
    g_topo_sort_dfs(&d, &o);
    check("DFS topo valid order", valid_topo(&d, &o)); iv_clear(&o);
    g_topo_sort_kahn(&neg, &o);
    check("Kahn detects cycle", o.len == 0); iv_clear(&o);
    graph_free(&neg);

    Graph w; graph_init(&w, 4, false);
    graph_add_edge(&w, 0, 1, 1); graph_add_edge(&w, 1, 2, 2); graph_add_edge(&w, 2, 3, 3);
    graph_add_edge(&w, 0, 3, 10); graph_add_edge(&w, 0, 2, 4);
    eq_ll("Kruskal MST", 6, g_kruskal(&w));
    eq_ll("Prim MST", 6, g_prim(&w));
    graph_free(&w);

    Graph scc; graph_init(&scc, 5, true);
    graph_add_edge(&scc, 0, 1, 1); graph_add_edge(&scc, 1, 2, 1); graph_add_edge(&scc, 2, 0, 1);
    graph_add_edge(&scc, 1, 3, 1); graph_add_edge(&scc, 3, 4, 1);
    int *comp = g_kosaraju_scc(&scc);
    eq_ll("SCC count", 3, g_scc_count(comp, 5));
    check("SCC grouping", comp[0] == comp[1] && comp[1] == comp[2] && comp[3] != comp[0] && comp[3] != comp[4]);
    free(comp);
    bool *tc = g_transitive_closure(&scc);
    check("transitive closure", tc[0 * 5 + 4] && !tc[4 * 5 + 0]);
    free(tc);
    graph_free(&scc);

    Graph br; graph_init(&br, 5, false);
    graph_add_edge(&br, 0, 1, 1); graph_add_edge(&br, 1, 2, 1); graph_add_edge(&br, 2, 0, 1);
    graph_add_edge(&br, 1, 3, 1); graph_add_edge(&br, 3, 4, 1);
    g_bridges(&br, &o);
    eq_ll("bridges count", 2, o.len / 2); iv_clear(&o);
    g_articulation_points(&br, &o);
    EQ_VEC("articulation points", o, 1, 3); iv_clear(&o);
    graph_free(&br);

    ll cap[36] = {0};
    cap[0 * 6 + 1] = 16; cap[0 * 6 + 2] = 13; cap[1 * 6 + 2] = 10; cap[2 * 6 + 1] = 4;
    cap[1 * 6 + 3] = 12; cap[3 * 6 + 2] = 9;  cap[2 * 6 + 4] = 14; cap[4 * 6 + 3] = 7;
    cap[3 * 6 + 5] = 20; cap[4 * 6 + 5] = 4;
    eq_ll("max flow (CLRS example)", 23, g_max_flow(cap, 6, 0, 5));
    IntLists madj; il_init(&madj);
    int r0[] = {0, 1}, r1[] = {0}, r2[] = {1, 2};
    il_push(&madj, r0, 2); il_push(&madj, r1, 1); il_push(&madj, r2, 2);
    eq_ll("bipartite matching", 3, g_bipartite_matching(&madj, 3));
    il_free(&madj);

    Graph eu; graph_init(&eu, 4, false);   /* a square with one diagonal -> exactly two odd vertices */
    graph_add_edge(&eu, 0, 1, 1); graph_add_edge(&eu, 1, 2, 1); graph_add_edge(&eu, 2, 3, 1);
    graph_add_edge(&eu, 3, 0, 1); graph_add_edge(&eu, 0, 2, 1);
    g_eulerian_path(&eu, &o);
    eq_ll("Euler path vertices (edges+1)", 6, o.len); iv_clear(&o);
    graph_free(&eu);
    Graph star; graph_init(&star, 4, false);
    graph_add_edge(&star, 0, 1, 1); graph_add_edge(&star, 0, 2, 1); graph_add_edge(&star, 0, 3, 1);
    g_eulerian_path(&star, &o);
    check("no Euler path in star", o.len == 0); iv_clear(&o);
    graph_free(&star);

    int *col = g_greedy_coloring(&g);
    bool ok = true;
    for (int i = 0; i < g.edges.len; i++) ok = ok && col[g.edges.e[i].from] != col[g.edges.e[i].to];
    check("greedy colouring proper", ok);
    free(col);

    int isl[] = {1, 1, 0, 0,  0, 1, 0, 1,  0, 0, 0, 1,  1, 0, 0, 1};
    eq_ll("islands", 3, g_count_islands(isl, 4, 4));
    int ff[] = {1, 1, 0,  1, 0, 0,  1, 1, 1};
    eq_ll("flood fill size", 6, g_flood_fill(ff, 3, 3, 0, 0, 5));
    int maze[] = {0, 0, 0, 0,  1, 1, 0, 1,  0, 0, 0, 0,  0, 1, 1, 0};
    eq_ll("A* length", 6, g_astar_grid(maze, 4, 4, 0, 0, 3, 3));
    int blocked[] = {0, 1, 1, 0};
    eq_ll("A* blocked", -1, g_astar_grid(blocked, 2, 2, 0, 0, 1, 1));
    Graph zb; graph_init(&zb, 4, true);
    graph_add_edge(&zb, 0, 1, 0); graph_add_edge(&zb, 1, 2, 1); graph_add_edge(&zb, 0, 2, 1); graph_add_edge(&zb, 2, 3, 0);
    ll *z = g_zero_one_bfs(&zb, 0);
    EQ_LLS("0-1 BFS", z, 0, 0, 1, 1); free(z);
    graph_free(&zb);
    graph_free(&d);
    graph_free(&g);
    iv_free(&o);
}

/* ============================================================== Sorting */
static bool is_even_(ll x, void *ctx) { (void)ctx; return x * x >= 1369; }

static void test_sorting(void) {
    section("Searching, sorting, array algorithms");
    int sorted[] = {1, 3, 5, 7, 9, 11, 13};
    eq_ll("linear", 2, linear_search(sorted, 7, 5));
    eq_ll("binary", 4, binary_search(sorted, 7, 9));
    eq_ll("binary recursive", 6, binary_search_recursive(sorted, 13, 0, 6));
    eq_ll("binary miss", -1, binary_search(sorted, 7, 4));
    eq_ll("jump", 5, jump_search(sorted, 7, 11));
    eq_ll("interpolation", 3, interpolation_search(sorted, 7, 7));
    eq_ll("exponential", 1, exponential_search(sorted, 7, 3));
    int dups[] = {1, 2, 2, 2, 3, 5};
    check("lower/upper bound", lower_bound(dups, 6, 2) == 1 && upper_bound(dups, 6, 2) == 4);
    check("first/last occurrence", first_occurrence(dups, 6, 2) == 1 && last_occurrence(dups, 6, 2) == 3);
    int rot[] = {4, 5, 6, 7, 0, 1, 2};
    eq_ll("rotated search", 4, search_rotated(rot, 7, 0));
    int mat[] = {1, 4, 7,  2, 5, 8,  3, 6, 9};
    int mat2[] = {1, 4, 2, 5};
    check("matrix search", search_matrix(mat, 3, 3, 5) && !search_matrix(mat2, 2, 2, 3));
    int bit[] = {1, 3, 7, 9, 6, 2};
    eq_ll("ternary peak", 3, ternary_search_max_index(bit, 6));
    eq_ll("bitonic peak", 3, bitonic_peak(bit, 6));
    eq_ll("intSqrt", 46340, int_sqrt(2147395600LL));
    eq_ll("firstTrue (binary search on answer)", 37, first_true(0, 1000, is_even_, NULL));
    int qs[] = {7, 10, 4, 3, 20, 15};
    eq_ll("quickselect (3rd smallest)", 7, quickselect(qs, 6, 2));

    Rng rng; rng_seed(&rng, 11);
    int base[300], expect[300], a[300];
    for (int i = 0; i < 300; i++) base[i] = rng_range(&rng, -1000, 999);
    memcpy(expect, base, sizeof base);
    qsort(expect, 300, sizeof(int), cmp_int);
    struct { const char *name; void (*fn)(int *, int); } sorts[] = {
        {"bubble", bubble_sort}, {"selection", selection_sort}, {"insertion", insertion_sort},
        {"gnome", gnome_sort}, {"comb", comb_sort}, {"cocktail", cocktail_sort}, {"shell", shell_sort},
        {"cycle", cycle_sort}, {"merge", merge_sort}, {"quick", quick_sort}, {"heap", heap_sort},
        {"tree", tree_sort}, {"intro", intro_sort}};
    for (size_t i = 0; i < sizeof sorts / sizeof sorts[0]; i++) {
        memcpy(a, base, sizeof base);
        sorts[i].fn(a, 300);
        char name[32];
        snprintf(name, sizeof name, "%s sort", sorts[i].name);
        eq_ints(name, expect, 300, a, 300);
    }
    int none[1] = {0};
    merge_sort(none, 0); quick_sort(none, 0);
    int one[] = {5}; quick_sort(one, 1); intro_sort(one, 1);
    eq_ll("sort trivial sizes", 5, one[0]);

    int nonneg[300], nn[300];
    for (int i = 0; i < 300; i++) nonneg[i] = rng_range(&rng, 0, 999);
    memcpy(nn, nonneg, sizeof nn);
    qsort(nn, 300, sizeof(int), cmp_int);
    memcpy(a, nonneg, sizeof nn); counting_sort(a, 300, 999);  eq_ints("counting sort", nn, 300, a, 300);
    memcpy(a, nonneg, sizeof nn); radix_sort(a, 300);          eq_ints("radix sort", nn, 300, a, 300);
    memcpy(a, nonneg, sizeof nn); pigeonhole_sort(a, 300);     eq_ints("pigeonhole sort", nn, 300, a, 300);
    double ds[] = {0.42, 0.32, 0.23, 0.52, 0.25, 0.47, 0.51};
    bucket_sort(ds, 7);
    double dexp[] = {0.23, 0.25, 0.32, 0.42, 0.47, 0.51, 0.52};
    bool dok = true;
    for (int i = 0; i < 7; i++) dok = dok && near_(ds[i], dexp[i], 1e-12);
    check("bucket sort", dok);
    int bi[] = {7, 3, 1, 8, 6, 2, 5, 4};
    bitonic_sort(bi, 8);
    EQ_INTS("bitonic sort", bi, 1, 2, 3, 4, 5, 6, 7, 8);
    const char *strs[] = {"pear", "fig", "apple", "kiwi", "date"};
    sort_strings_by_length(strs, 5);
    check("comparator sort", !strcmp(strs[0], "fig") && !strcmp(strs[1], "date") && !strcmp(strs[2], "kiwi") &&
          !strcmp(strs[3], "pear") && !strcmp(strs[4], "apple"));

    int rev[] = {1, 2, 3, 4}; reverse_in_place(rev, 4); EQ_INTS("reverse", rev, 4, 3, 2, 1);
    int flag[] = {2, 0, 1, 2, 1, 0}; dutch_flag(flag, 6); EQ_INTS("dutch flag", flag, 0, 0, 1, 1, 2, 2);
    int cyc[] = {3, 1, 5, 4, 2}; cyclic_sort(cyc, 5); EQ_INTS("cyclic sort", cyc, 1, 2, 3, 4, 5);
    int fm1[] = {3, 4, -1, 1}, fm2[] = {1, 2, 0}, fm3[] = {7, 8};
    check("first missing positive", first_missing_positive(fm1, 4) == 2 && first_missing_positive(fm2, 3) == 3 &&
          first_missing_positive(fm3, 2) == 1);
    int ps_in[] = {2, 4, 6, 8};
    ll *ps = prefix_sum(ps_in, 4);
    eq_ll("prefix range sum", 18, range_sum(ps, 1, 3)); free(ps);
    int px_in[] = {1, 2, 3};
    int *px = prefix_xor(px_in, 3);
    EQ_INTS("prefix xor", px, 0, 1, 3, 0); free(px);
    int upd[] = {1, 3, 5,  3, 4, 3,  4, 4, -3};
    int *da = apply_range_updates(6, upd, 3);
    EQ_INTS("difference array", da, 0, 5, 5, 8, 0, 0); free(da);
    int m2d[] = {1, 2, 3,  4, 5, 6,  7, 8, 9};
    ll *p2 = prefix_sum_2d(m2d, 3, 3);
    eq_ll("2D prefix sum", 28, rect_sum(p2, 3, 1, 1, 2, 2)); free(p2);
    int kd[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    eq_ll("kadane", 6, kadane(kd, 9));
    int cp_in[] = {100, 5, 20, 100};
    int *cp = compress(cp_in, 4);
    EQ_INTS("compress", cp, 2, 0, 1, 2); free(cp);
    int ts[] = {2, 3, 5, 9}, ti, tj;
    check("two-sum sorted", two_sum_sorted(ts, 4, 11, &ti, &tj) && ti == 0 && tj == 3);
    int ma[] = {1, 3, 5}, mb[] = {2, 4, 6};
    int *mg = merge_sorted(ma, 3, mb, 3);
    EQ_INTS("merge sorted", mg, 1, 2, 3, 4, 5, 6); free(mg);
    int iv[] = {1, 4,  2, 5,  3, 6,  7, 8};
    eq_ll("max overlap", 3, max_overlap(iv, 4));
    int sh[] = {1, 2, 3, 4, 5, 6};
    Rng r2; rng_seed(&r2, 2);
    shuffle(sh, 6, &r2);
    qsort(sh, 6, sizeof(int), cmp_int);
    EQ_INTS("shuffle is a permutation", sh, 1, 2, 3, 4, 5, 6);
    int stream[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, rs[4];
    Rng r3; rng_seed(&r3, 5);
    reservoir_sample(stream, 10, 4, &r3, rs);
    bool in_range = true;
    for (int i = 0; i < 4; i++) in_range = in_range && rs[i] >= 1 && rs[i] <= 10;
    check("reservoir sample values come from the stream", in_range);
    check("is_sorted", is_sorted(sorted, 7) && !is_sorted(rev, 4));
    int part[] = {5, 1, 6, 2, 7};
    eq_ll("partition_by", 2, partition_by(part, 5, 5));
}

/* ============================================================== Strings */
static bool sv_has(const StrVec *v, const char *s) {
    for (int i = 0; i < v->len; i++) if (strcmp(v->data[i], s) == 0) return true;
    return false;
}

static void test_strings(void) {
    section("Strings");
    check("anagram", is_anagram("listen", "silent") && !is_anagram("abc", "abd"));
    check("palindrome", is_palindrome("racecar") && !is_palindrome("abca"));
    char *rv = str_reverse("abcd");
    eq_str("reverse", "dcba", rv); free(rv);
    int freq[26];
    char_frequency("banana", freq);
    check("char frequency", freq['a' - 'a'] == 3 && freq['b' - 'a'] == 1 && freq['n' - 'a'] == 2);

    const char *text = "abracadabra";
    IntVec o; iv_init(&o);
    naive_search(text, "abra", &o);  EQ_VEC("naive", o, 0, 7);        iv_clear(&o);
    kmp_search(text, "abra", &o);    EQ_VEC("KMP", o, 0, 7);          iv_clear(&o);
    rabin_karp(text, "abra", &o);    EQ_VEC("Rabin-Karp", o, 0, 7);   iv_clear(&o);
    z_search(text, "abra", &o);      EQ_VEC("Z search", o, 0, 7);     iv_clear(&o);
    horspool(text, "abra", &o);      EQ_VEC("Horspool", o, 0, 7);     iv_clear(&o);
    kmp_search("aaaaaa", "aa", &o);  EQ_VEC("KMP overlapping matches", o, 0, 1, 2, 3, 4); iv_clear(&o);
    int *pf = prefix_function("aabaab");
    EQ_INTS("prefix function", pf, 0, 1, 0, 1, 2, 3); free(pf);
    int *zf = z_function("aabaab");
    EQ_INTS("Z function", zf, 0, 1, 0, 3, 1, 0); free(zf);

    const char *pats[] = {"he", "she", "his", "hers"};
    StrVec sv; sv_init(&sv);
    aho_corasick("ushers", pats, 4, &sv);
    check("Aho-Corasick", sv.len == 3 && sv_has(&sv, "she@1") && sv_has(&sv, "he@2") && sv_has(&sv, "hers@2"));
    sv_free(&sv);

    char *lp = longest_palindrome("xxracecaryy");
    eq_str("Manacher", "racecar", lp); free(lp);
    int *sa = suffix_array("banana");
    EQ_INTS("suffix array", sa, 5, 3, 1, 0, 4, 2);
    int *lcp = lcp_array("banana", sa);
    EQ_INTS("LCP array", lcp, 0, 1, 3, 0, 0, 2);
    free(lcp); free(sa);
    char *lrs = longest_repeated_substring("banana");
    eq_str("longest repeated substring", "ana", lrs); free(lrs);
    char *lcs = longest_common_substring("xabcy", "zabcw");
    eq_str("longest common substring", "abc", lcs); free(lcs);
    sv_init(&sv);
    lyndon_factorization("banana", &sv);
    check("Lyndon factorization", sv.len == 4 && !strcmp(sv.data[0], "b") && !strcmp(sv.data[1], "an") &&
          !strcmp(sv.data[2], "an") && !strcmp(sv.data[3], "a"));
    sv_free(&sv);
    char *bw = bwt("banana");
    eq_str("BWT", "annb$aa", bw);
    char *ib = inverse_bwt(bw);
    eq_str("inverse BWT", "banana", ib);
    free(bw); free(ib);
    char *rl = rle("aaabbc");
    eq_str("RLE", "a3b2c1", rl); free(rl);
    check("wildcard", wildcard_match("adceb", "*a*b") && !wildcard_match("acdcb", "a*c?b") && wildcard_match("cb", "?b"));

    GapBuffer gb; gap_init(&gb);
    for (const char *c = "hello"; *c; c++) gap_insert(&gb, *c);
    gap_move_cursor(&gb, 2); gap_insert(&gb, 'X');
    gap_move_cursor(&gb, 6); gap_insert(&gb, '!');
    char *gt = gap_text(&gb);
    eq_str("GapBuffer", "heXllo!", gt); free(gt);
    gap_backspace(&gb);
    gt = gap_text(&gb);
    eq_str("GapBuffer backspace", "heXllo", gt); free(gt);
    gap_free(&gb);

    Rope *rope = rope_concat(rope_new("Hello, "), rope_new("World"));
    char *rs = rope_to_string(rope);
    check("Rope", !strcmp(rs, "Hello, World") && rope_length(rope) == 12 && rope_char_at(rope, 7) == 'W');
    free(rs); rope_free(rope);

    PieceTable pt; pt_init(&pt, "Hello World");
    pt_insert(&pt, 5, ","); pt_insert(&pt, 0, ">> ");
    char *ptt = pt_text(&pt);
    eq_str("PieceTable", ">> Hello, World", ptt); free(ptt);
    pt_free(&pt);

    StringView view = view_make("0123456789", 3, 7);
    char *vs = sview_to_string(view);
    StringView sub = sview_sub(view, 1, 3);
    char *subs = sview_to_string(sub);
    check("StringView", !strcmp(vs, "3456") && sview_length(view) == 4 && sview_char_at(view, 0) == '3' && !strcmp(subs, "45"));
    free(vs); free(subs);
    iv_free(&o);
}

/* ============================================================== DP */
static void test_dp(void) {
    section("Dynamic programming");
    ll memo[11];
    for (int i = 0; i <= 10; i++) memo[i] = -1;
    eq_ll("fib memo", 55, fib_memo(10, memo));
    eq_ll("fib tab", 12586269025LL, fib_tab(50));
    eq_ll("climb stairs", 8, climb_stairs(5));
    int hr[] = {2, 7, 9, 3, 1};
    eq_ll("house robber", 12, house_robber(hr, 5));
    int mc[] = {10, 15, 20};
    eq_ll("min cost stairs", 15, min_cost_climbing_stairs(mc, 3));
    eq_ll("decode ways", 3, decode_ways("226"));
    int mp[] = {2, 3, -2, 4};
    eq_ll("max product subarray", 6, max_product_subarray(mp, 4));
    eq_ll("unique paths", 28, unique_paths(3, 7));
    int obs[] = {0, 0, 0,  0, 1, 0,  0, 0, 0};
    eq_ll("unique paths obstacles", 2, unique_paths_with_obstacles(obs, 3, 3));
    int mps[] = {1, 3, 1,  1, 5, 1,  4, 2, 1};
    eq_ll("min path sum", 7, min_path_sum(mps, 3, 3));
    int fall[] = {2, 1, 3,  6, 5, 4,  7, 8, 9};
    eq_ll("min falling path", 13, min_falling_path_sum(fall, 3));
    int wt[] = {10, 20, 30}, val[] = {60, 100, 120};
    eq_ll("0/1 knapsack", 220, knapsack01(wt, val, 3, 50));
    int uw[] = {1, 3, 4}, uv[] = {10, 40, 50};
    eq_ll("unbounded knapsack", 80, unbounded_knapsack(uw, uv, 3, 6));
    int ss1[] = {3, 34, 4, 12, 5, 2}, ss2[] = {3, 34, 4};
    check("subset sum", subset_sum(ss1, 6, 9) && !subset_sum(ss2, 3, 8));
    int ep1[] = {1, 5, 11, 5}, ep2[] = {1, 2, 3, 5};
    check("equal partition", equal_partition(ep1, 4) && !equal_partition(ep2, 4));
    int ts[] = {1, 1, 1, 1, 1};
    eq_ll("target sum", 5, target_sum(ts, 5, 3));
    int coins[] = {1, 2, 5}, coin2[] = {2};
    eq_ll("coin change min", 3, coin_change_min(coins, 3, 11));
    eq_ll("coin change impossible", -1, coin_change_min(coin2, 1, 3));
    eq_ll("coin change ways", 4, coin_change_ways(coins, 3, 5));
    int price[] = {1, 5, 8, 9, 10, 17, 17, 20};
    eq_ll("rod cutting", 22, rod_cutting(price, 8, 8));
    int lis_in[] = {10, 9, 2, 5, 3, 7, 101, 18};
    eq_ll("LIS", 4, lis(lis_in, 8));
    eq_ll("LCS", 4, lcs("AGGTAB", "GXTXAYB"));
    char *ls = lcs_string("AGGTAB", "GXTXAYB");
    eq_str("LCS string", "GTAB", ls); free(ls);
    eq_ll("longest palindromic subsequence", 4, longest_palindromic_subsequence("bbbab"));
    eq_ll("shortest common supersequence", 9, shortest_common_supersequence_length("AGGTAB", "GXTXAYB"));
    int msis[] = {1, 101, 2, 3, 100, 4, 5};
    eq_ll("max sum increasing subsequence", 106, max_sum_increasing_subsequence(msis, 7));
    int lbs[] = {1, 11, 2, 10, 4, 5, 2, 1};
    eq_ll("longest bitonic subsequence", 6, longest_bitonic_subsequence(lbs, 8));
    eq_ll("edit distance", 3, edit_distance("kitten", "sitting"));
    eq_ll("distinct subsequences", 3, distinct_subsequences("rabbbit", "rabbit"));
    check("interleave", is_interleave("aabcc", "dbbca", "aadbbcbcac") && !is_interleave("aabcc", "dbbca", "aadbbbaccc"));
    const char *dict[] = {"leet", "code"};
    check("word break", word_break("leetcode", dict, 2) && !word_break("leetcodes", dict, 2));
    eq_ll("min insertions to palindrome", 2, min_insertions_to_palindrome("abcda"));
    eq_ll("palindrome partition min cuts", 1, palindrome_partition_min_cuts("aab"));
    int dims[] = {10, 30, 5, 60};
    eq_ll("matrix chain", 4500, matrix_chain(dims, 4));
    int balloons[] = {3, 1, 5, 8};
    eq_ll("burst balloons", 167, burst_balloons(balloons, 4));
    int cuts[] = {1, 3, 4, 5};
    eq_ll("cut stick", 16, min_cost_to_cut_stick(7, cuts, 4));
    eq_ll("boolean parenthesization", 2, boolean_parenthesization("TFT", "^&"));
    TreeNode *rob = tn_new(3, tn_new(2, NULL, tn_new(3, NULL, NULL)), tn_new(3, NULL, tn_new(1, NULL, NULL)));
    eq_ll("house robber III", 7, house_robber_tree(rob));
    tree_free(rob);
    int dist[] = {0, 10, 15, 20,  10, 0, 35, 25,  15, 35, 0, 30,  20, 25, 30, 0};
    eq_ll("TSP bitmask DP", 80, tsp(dist, 4));
    check("digit DP (numbers 1..n without digit 4)", count_without_digit4(10) == 9 && count_without_digit4(50) == 36);
    ll sos_in[] = {1, 2, 3, 4, 5, 6, 7, 8};
    ll *sos = sos_dp(sos_in, 3);
    eq_ll("SOS DP", 36, sos[7]); free(sos);
    Graph dag; graph_init(&dag, 5, true);
    graph_add_edge(&dag, 0, 1, 1); graph_add_edge(&dag, 1, 2, 1); graph_add_edge(&dag, 2, 3, 1);
    graph_add_edge(&dag, 0, 3, 1); graph_add_edge(&dag, 3, 4, 1);
    eq_ll("longest path DAG", 4, longest_path_dag(&dag));
    graph_free(&dag);
}

/* ============================================================== Backtracking */
static void test_backtracking(void) {
    section("Backtracking");
    int s3[] = {1, 2, 3}, p4[] = {1, 2, 3, 4};
    IntLists l; il_init(&l);
    bt_subsets(s3, 3, &l);          eq_ll("subsets count", 8, l.len);  il_free(&l); il_init(&l);
    bt_permutations(p4, 4, &l);     eq_ll("permutations count", 24, l.len); il_free(&l); il_init(&l);
    bt_combinations(4, 2, &l);      eq_ll("combinations", 6, l.len);   il_free(&l); il_init(&l);
    int cs[] = {2, 3, 6, 7};
    bt_combination_sum(cs, 4, 7, &l);
    check("combination sum", l.len == 2);
    EQ_VEC("combination sum [2,2,3]", l.items[0], 2, 2, 3);
    EQ_VEC("combination sum [7]", l.items[1], 7);
    il_free(&l);
    eq_ll("N-Queens 6", 4, n_queens(6));
    eq_ll("N-Queens 8", 92, n_queens(8));
    int q[8];
    bool qok = n_queens_one(8, q);
    for (int i = 0; qok && i < 8; i++)
        for (int j = i + 1; j < 8; j++)
            if (q[i] == q[j] || abs(q[i] - q[j]) == j - i) qok = false;
    check("N-Queens one valid placement", qok);
    int sud[81] = {
        5, 3, 0, 0, 7, 0, 0, 0, 0,  6, 0, 0, 1, 9, 5, 0, 0, 0,  0, 9, 8, 0, 0, 0, 0, 6, 0,
        8, 0, 0, 0, 6, 0, 0, 0, 3,  4, 0, 0, 8, 0, 3, 0, 0, 1,  7, 0, 0, 0, 2, 0, 0, 0, 6,
        0, 6, 0, 0, 0, 0, 2, 8, 0,  0, 0, 0, 4, 1, 9, 0, 0, 5,  0, 0, 0, 0, 8, 0, 0, 7, 9};
    check("Sudoku solved", solve_sudoku(sud) && sud[0 * 9 + 2] == 4 && sud[8 * 9 + 0] == 3);
    int maze[] = {1, 0, 0, 0,  1, 1, 0, 1,  0, 1, 0, 0,  1, 1, 1, 1};
    char path[32];
    check("rat in maze found", rat_in_maze(maze, 4, path));
    eq_str("rat in maze", "DRDDRR", path);
    char board[] = {'A', 'B', 'C', 'E',  'S', 'F', 'C', 'S',  'A', 'D', 'E', 'E'};
    check("word search", word_search(board, 3, 4, "ABCCED") && !word_search(board, 3, 4, "ABCB"));
    StrVec sv; sv_init(&sv);
    generate_parentheses(3, &sv);
    check("parentheses", sv.len == 5 && !strcmp(sv.data[0], "((()))") && !strcmp(sv.data[1], "(()())") &&
          !strcmp(sv.data[2], "(())()") && !strcmp(sv.data[3], "()(())") && !strcmp(sv.data[4], "()()()"));
    sv_free(&sv); sv_init(&sv);
    palindrome_partitions("aab", &sv);
    eq_ll("palindrome partitions", 2, sv.len);
    sv_free(&sv);
    Graph sq; graph_init(&sq, 4, false);
    graph_add_edge(&sq, 0, 1, 1); graph_add_edge(&sq, 1, 2, 1); graph_add_edge(&sq, 2, 3, 1); graph_add_edge(&sq, 3, 0, 1);
    check("graph colouring m=2 yes / m=1 no", graph_coloring(&sq, 2) && !graph_coloring(&sq, 1));
    check("Hamiltonian path", hamiltonian_path(&sq));
    graph_free(&sq);
    int kt[25];
    bool kok = knights_tour(5, kt);
    bool seen[26] = {false};
    int distinct = 0;
    if (kok) for (int i = 0; i < 25; i++) {
        int v = kt[i];
        if (v >= 0 && v <= 25 && !seen[v]) { seen[v] = true; distinct++; }
    }
    check("Knight's tour visits all 25 squares once", kok && distinct == 25);
}

/* ============================================================== Greedy */
static bool prefix_free(char *codes[256]) {
    for (int a = 0; a < 256; a++) {
        if (!codes[a]) continue;
        for (int b = 0; b < 256; b++) {
            if (a == b || !codes[b]) continue;
            size_t la = strlen(codes[a]);
            if (strncmp(codes[a], codes[b], la) == 0) return false;
        }
    }
    return true;
}

static void test_greedy(void) {
    section("Greedy");
    int acts[] = {1, 4,  3, 5,  0, 6,  5, 7,  3, 9,  5, 9,  6, 10,  8, 11,  8, 12,  2, 14,  12, 16};
    eq_ll("activity selection", 4, activity_selection(acts, 11));
    int eo[] = {1, 2,  2, 3,  3, 4,  1, 3};
    eq_ll("erase overlaps", 1, erase_overlap_intervals(eo, 4));
    int wt[] = {10, 20, 30}, val[] = {60, 100, 120};
    check("fractional knapsack", near_(fractional_knapsack(wt, val, 3, 50), 240.0, 1e-9));
    int jobs[] = {4, 20,  1, 10,  1, 40,  1, 30};
    eq_ll("job sequencing", 60, job_sequencing(jobs, 4));
    char *codes[256];
    huffman("aaaabbc", codes);
    int bits = 0;
    for (const char *c = "aaaabbc"; *c; c++) bits += (int)strlen(codes[(unsigned char)*c]);
    eq_ll("Huffman optimal total bits", 10, bits);
    check("Huffman prefix-free", prefix_free(codes));
    huffman_free(codes);
    int om[] = {2, 3, 4, 5};
    eq_ll("optimal merge", 28, optimal_merge(om, 4));
    int gas[] = {1, 2, 3, 4, 5}, cost[] = {3, 4, 5, 1, 2};
    eq_ll("gas station", 3, gas_station(gas, cost, 5));
    int j1[] = {2, 3, 1, 1, 4}, j2[] = {3, 2, 1, 0, 4};
    check("jump game", can_jump(j1, 5) && !can_jump(j2, 5));
    int arr[] = {900, 940, 950, 1100, 1500, 1800}, dep[] = {910, 1200, 1120, 1130, 1900, 2000};
    eq_ll("min platforms", 3, min_platforms(arr, dep, 6));
    int balloons[] = {10, 16,  2, 8,  1, 6,  7, 12};
    eq_ll("min arrows", 2, min_arrows(balloons, 4));
    int meet[] = {0, 30,  5, 10,  15, 20};
    eq_ll("meeting rooms", 2, meeting_rooms(meet, 3));
    eq_ll("task scheduler", 8, task_scheduler("AAABBB", 2));
    int coins[] = {25, 10, 5, 1};
    eq_ll("greedy coins (25+10+5+1)", 4, greedy_coins(coins, 4, 41));
}

/* ============================================================== Math */
static double square_(double x) { return x * x; }

static void test_math(void) {
    section("Bits, number theory, combinatorics, numerics, geometry");
    check("set/clear/toggle/check", set_bit(1, 2) == 5 && clear_bit(5, 2) == 1 && toggle_bit(5, 1) == 7 && check_bit(5, 2));
    eq_ll("count set bits", 3, count_set_bits(22));    /* 0b10110 */
    check("power of two", is_power_of_two(64) && !is_power_of_two(66));
    eq_ll("reverse bits", (ll)0x80000000u, (ll)reverse_bits(1));
    check("gray code", gray_code(0) == 0 && gray_code(1) == 1 && gray_code(2) == 3 && gray_code(3) == 2);
    int sn[] = {2, 2, 1, 1, 4};
    eq_ll("single number", 4, single_number(sn, 5));
    int sm4[] = {1, 2, 3, 4};
    IntLists l; il_init(&l);
    subsets_by_mask(sm4, 4, &l);
    eq_ll("subsets by mask", 16, l.len);
    il_free(&l);
    XorBasis xb; xb_init(&xb);
    int xs[] = {3, 10, 5, 25, 2, 8};
    for (int i = 0; i < 6; i++) xb_insert(&xb, xs[i]);
    eq_ll("XOR basis max", 31, xb_max_xor(&xb));

    check("gcd/lcm", gcd_ll(48, 18) == 6 && lcm_ll(12, 18) == 36);
    ll ex, ey;
    ll g = extended_gcd(30, 18, &ex, &ey);
    eq_ll("extended gcd (a*x+b*y=g)", 6, 30 * ex + 18 * ey);
    eq_ll("extended gcd g", 6, g);
    eq_ll("mod pow", 24, mod_pow(2, 10, 1000));
    eq_ll("mod inverse", 4, mod_inverse(3, 11));
    ll cr[] = {2, 3, 2}, cm[] = {3, 5, 7};
    eq_ll("CRT", 23, crt(cr, cm, 3));
    eq_ll("Euler totient", 12, euler_totient(36));
    ll pf[64];
    int npf = prime_factors(60, pf);
    check("prime factors", npf == 4 && pf[0] == 2 && pf[1] == 2 && pf[2] == 3 && pf[3] == 5);
    bool *sv = sieve(50);
    int pc = 0;
    for (int i = 0; i <= 50; i++) if (sv[i]) pc++;
    eq_ll("sieve: primes <= 50", 15, pc); free(sv);
    int *spf = linear_sieve_spf(100);
    check("linear sieve spf", spf[64] == 2 && spf[27] == 3 && spf[91] == 7); free(spf);
    int sc;
    ll *seg = segmented_sieve(100, 110, &sc);
    eq_ll("segmented sieve count", 4, sc);
    EQ_LLS("segmented sieve", seg, 101, 103, 107, 109); free(seg);
    check("Miller-Rabin", is_prime(1000000007LL) && !is_prime(1000000007LL * 3) && is_prime(2305843009213693951LL));
    ll f = pollard_rho(10403);   /* 101 * 103 */
    check("Pollard rho", f == 101 || f == 103);
    int dc;
    ll *dv = divisors(12, &dc);
    eq_ll("divisors count", 6, dc);
    EQ_LLS("divisors", dv, 1, 2, 3, 4, 6, 12); free(dv);
    int *mu = mobius(12);
    check("mobius", mu[1] == 1 && mu[2] == -1 && mu[3] == -1 && mu[4] == 0 && mu[5] == -1 && mu[12] == 0);
    free(mu);

    ll *pas = pascal(5);
    eq_ll("pascal", 10, pas[5 * 6 + 2]); free(pas);
    eq_ll("nCr mod", 10, ncr_mod(5, 2, 1000000007LL));
    eq_ll("nCr", 10, ncr(5, 2));
    eq_ll("catalan", 42, catalan(5));
    eq_ll("derangements", 44, derangements(5));
    eq_ll("stars and bars", 21, stars_and_bars(5, 3));
    eq_ll("factorial", 120, factorial(5));
    eq_ll("fib matrix", 55, fib_matrix(10, 1000000007LL));
    ll fm[] = {1, 1, 1, 0};
    ll *mp = mat_pow(fm, 2, 10, 1000000007LL);
    eq_ll("matrix power (Fibonacci)", 55, mp[0 * 2 + 1]); free(mp);
    check("newton sqrt", near_(newton_sqrt(2), sqrt(2.0), 1e-12));
    double A[] = {2, 1, -1,  -3, -1, 2,  -2, 1, 2}, b[] = {8, -11, -3}, sol[3];
    check("gaussian elimination", gaussian_solve(A, b, 3, sol) && near_(sol[0], 2, 1e-9) &&
          near_(sol[1], 3, 1e-9) && near_(sol[2], -1, 1e-9));
    check("integrate x^2 on [0,3]", near_(integrate(square_, 0, 3, 3000), 9.0, 1e-3));
    ll pa[] = {1, 2}, pb[] = {3, 2, 4};
    ll *fft = poly_multiply_fft(pa, 2, pb, 3);
    EQ_LLS("FFT polynomial multiply", fft, 3, 8, 8, 8); free(fft);

    Pt PA = {0, 0}, PB = {4, 0}, PC = {4, 3}, PD = {0, 3};
    check("orientation", orientation(PA, PB, PC) == 1 && orientation(PA, PC, PB) == -1 &&
          orientation(PA, PB, (Pt){8, 0}) == 0);
    eq_ll("dot", 0, dot((Pt){1, 0}, (Pt){0, 5}));
    eq_ll("cross", 12, cross(PA, PB, PC));
    check("distance", near_(distance_pts(PA, PC), 5.0, 1e-9));
    check("point-line distance", near_(point_line_distance(PC, PA, PB), 3.0, 1e-9));
    check("segments intersect", segments_intersect(PA, PC, PB, PD) && !segments_intersect(PA, PB, PD, PC));
    Pt sqr[] = {PA, PB, PC, PD};
    check("polygon area (shoelace)", near_(polygon_area(sqr, 4), 12.0, 1e-9));
    check("point in polygon", point_in_polygon(sqr, 4, 2, 1) && !point_in_polygon(sqr, 4, 5, 1));
    Pt pts[] = {PA, PB, PC, PD, {2, 1}, {1, 2}, {2, 0}}, hull[14];
    eq_ll("convex hull size", 4, convex_hull(pts, 7, hull));
    Pt cp[] = {{0, 0}, {10, 10}, {3, 4}, {7, 7}, {3, 5}, {20, 1}};
    check("closest pair", near_(closest_pair(cp, 6), 1.0, 1e-9));
}

/* ============================================================== Advanced */
static double neg_sq7(int x) { return -(double)((x - 7) * (x - 7)); }
static double sq3(double x) { return (x - 3) * (x - 3); }

static void test_advanced(void) {
    section("Advanced structures and techniques");
    const char *d1[] = {"a", "b", "c", "d"}, *d3[] = {"a", "b", "X", "d"};
    MerkleTree m1, m2, m3;
    merkle_init(&m1, d1, 4); merkle_init(&m2, d1, 4); merkle_init(&m3, d3, 4);
    check("Merkle root deterministic", merkle_root(&m1) == merkle_root(&m2));
    check("Merkle detects change", merkle_root(&m1) != merkle_root(&m3));
    merkle_free(&m1); merkle_free(&m2); merkle_free(&m3);

    KdTree kd; kd_init(&kd);
    double kp[][2] = {{2, 3}, {5, 4}, {9, 6}, {4, 7}, {8, 1}, {7, 2}};
    for (int i = 0; i < 6; i++) kd_insert(&kd, kp[i][0], kp[i][1]);
    double nx, ny;
    kd_nearest(&kd, 9, 2, &nx, &ny);
    check("KD-tree nearest", near_(nx, 8, 1e-9) && near_(ny, 1, 1e-9));
    kd_free(&kd);
    QuadTree *qt = qt_new(0, 0, 100, 2);
    for (int i = 0; i < 50; i++) qt_insert(qt, (i * 2) % 100, (i * 3) % 100);
    eq_ll("Quadtree count all", 50, qt_count(qt, 0, 0, 99.9, 99.9));
    int brute = 0;
    for (int i = 0; i < 50; i++) {
        int x = (i * 2) % 100, y = (i * 3) % 100;
        if (x >= 10 && x <= 40 && y >= 10 && y <= 40) brute++;
    }
    eq_ll("Quadtree range count", brute, qt_count(qt, 10, 10, 40, 40));
    qt_free(qt);

    RollbackDSU rd; rdsu_init(&rd, 4);
    rdsu_union(&rd, 0, 1); rdsu_union(&rd, 2, 3); rdsu_union(&rd, 1, 2);
    check("rollback DSU joined", rdsu_connected(&rd, 0, 3));
    rdsu_rollback(&rd);
    check("rollback DSU undone", !rdsu_connected(&rd, 0, 3) && rdsu_connected(&rd, 0, 1));
    rdsu_free(&rd);
    WeightedDSU wd; wdsu_init(&wd, 4);
    wdsu_union(&wd, 0, 1, 5); wdsu_union(&wd, 1, 2, 3);
    eq_ll("weighted DSU", 8, wdsu_difference(&wd, 0, 2));
    wdsu_free(&wd);

    int mo_a[] = {1, 2, 1, 3, 2, 2, 4};
    int mo_q[] = {0, 2,  0, 6,  3, 5,  4, 4};
    int *mo = distinct_in_ranges(mo_a, 7, mo_q, 4);
    EQ_INTS("Mo's algorithm", mo, 2, 4, 2, 1); free(mo);
    int sq_in[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    SqrtDecomposition sd; sqrtd_init(&sd, sq_in, 10);
    sqrtd_update(&sd, 4, 50);
    eq_ll("sqrt decomposition", 75, sqrtd_sum(&sd, 3, 7));   /* 4+50+6+7+8 */
    sqrtd_free(&sd);
    ConvexHullTrick cht; cht_init(&cht);
    cht_add_line(&cht, 3, 0); cht_add_line(&cht, 2, 4); cht_add_line(&cht, 1, 9); cht_add_line(&cht, 0, 15);
    check("convex hull trick", cht_query(&cht, 0) == 0 && cht_query(&cht, 1) == 3 &&
          cht_query(&cht, 4) == 12 && cht_query(&cht, 100) == 15);
    cht_free(&cht);

    Graph t; graph_init(&t, 6, false);
    graph_add_edge(&t, 0, 1, 1); graph_add_edge(&t, 0, 2, 1); graph_add_edge(&t, 1, 3, 1);
    graph_add_edge(&t, 1, 4, 1); graph_add_edge(&t, 2, 5, 1);
    EulerTour et; euler_init(&et, &t, 0);
    check("Euler tour ancestor", euler_is_ancestor(&et, 0, 5) && euler_is_ancestor(&et, 1, 4) && !euler_is_ancestor(&et, 1, 5));
    euler_free(&et);
    int *ss = subtree_sizes(&t, 0);
    EQ_INTS("subtree sizes", ss, 6, 3, 2, 1, 1, 1); free(ss);
    eq_ll("tree diameter", 4, tree_diameter_edges(&t));
    eq_ll("centroid", 0, tree_centroid(&t));
    graph_free(&t);

    int ke[] = {0, 1,  1, 2,  2, 0,  2, 3,  3, 4,  4, 5,  5, 3};   /* two triangles joined by one edge */
    Rng r; rng_seed(&r, 9);
    eq_ll("Karger min cut", 1, karger_min_cut(6, ke, 7, 200, &r));
    Rng r2; rng_seed(&r2, 3);
    eq_ll("hill climbing", 7, hill_climb(neg_sq7, 0, 20, &r2));
    check("simulated annealing finds minimum", near_(simulated_annealing(sq3, 20, 1), 3, 0.3));
    int vc_edges[] = {0, 1,  1, 2,  2, 3}, cover[4];
    int vcn = vertex_cover_approx(vc_edges, 3, 4, cover);
    bool in_cover[4] = {false};
    for (int i = 0; i < vcn; i++) in_cover[cover[i]] = true;
    bool covers = true;
    for (int i = 0; i < 3; i++) covers = covers && (in_cover[vc_edges[2 * i]] || in_cover[vc_edges[2 * i + 1]]);
    check("vertex cover approx valid and <= 2*optimal", covers && vcn <= 4);
    int universe[] = {1, 2, 3, 4, 5};
    IntLists sets; il_init(&sets);
    int s0[] = {1, 2, 3}, s1[] = {2, 4}, s2[] = {4, 5};
    il_push(&sets, s0, 3); il_push(&sets, s1, 2); il_push(&sets, s2, 2);
    int chosen[3];
    eq_ll("set cover greedy", 2, set_cover_greedy(universe, 5, &sets, chosen));
    il_free(&sets);
}

int main(void) {
    test_linear(); test_hashing(); test_trees(); test_heaps(); test_graphs(); test_sorting();
    test_strings(); test_dp(); test_backtracking(); test_greedy(); test_math(); test_advanced();
    printf("\nC tests: %d passed, %d failed\n", passed, failed);
    return failed > 0 ? 1 : 0;
}
