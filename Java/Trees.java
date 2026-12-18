package dsa;

import java.util.*;

/**
 * Tree-based structures and algorithms: BST, AVL, Treap, Heaps, Trie, Segment tree,
 * Fenwick tree, Sparse table, Disjoint Set Union, LCA (binary lifting), traversals.
 */
public final class Trees {
    private Trees() {}

    // ----------------------------------------------------------- Binary tree node

    public static class TreeNode {
        public int val;
        public TreeNode left, right;
        public TreeNode(int v) { val = v; }
        public TreeNode(int v, TreeNode l, TreeNode r) { val = v; left = l; right = r; }
    }

    // -------------------------------------------------- Traversals (all 4 + more)

    public static List<Integer> preorder(TreeNode r) { List<Integer> o = new ArrayList<>(); pre(r, o); return o; }
    private static void pre(TreeNode n, List<Integer> o) { if (n == null) return; o.add(n.val); pre(n.left, o); pre(n.right, o); }

    public static List<Integer> inorder(TreeNode r) { List<Integer> o = new ArrayList<>(); in(r, o); return o; }
    private static void in(TreeNode n, List<Integer> o) { if (n == null) return; in(n.left, o); o.add(n.val); in(n.right, o); }

    public static List<Integer> postorder(TreeNode r) { List<Integer> o = new ArrayList<>(); post(r, o); return o; }
    private static void post(TreeNode n, List<Integer> o) { if (n == null) return; post(n.left, o); post(n.right, o); o.add(n.val); }

    /** Iterative inorder with an explicit stack. */
    public static List<Integer> inorderIterative(TreeNode r) {
        List<Integer> o = new ArrayList<>();
        Deque<TreeNode> st = new ArrayDeque<>();
        TreeNode c = r;
        while (c != null || !st.isEmpty()) {
            while (c != null) { st.push(c); c = c.left; }
            c = st.pop(); o.add(c.val); c = c.right;
        }
        return o;
    }

    /** Morris traversal: inorder in O(1) extra space using temporary threads. */
    public static List<Integer> morrisInorder(TreeNode r) {
        List<Integer> o = new ArrayList<>();
        TreeNode c = r;
        while (c != null) {
            if (c.left == null) { o.add(c.val); c = c.right; }
            else {
                TreeNode p = c.left;
                while (p.right != null && p.right != c) p = p.right;
                if (p.right == null) { p.right = c; c = c.left; }
                else { p.right = null; o.add(c.val); c = c.right; }
            }
        }
        return o;
    }

    public static List<List<Integer>> levelOrder(TreeNode r) {
        List<List<Integer>> res = new ArrayList<>();
        if (r == null) return res;
        Queue<TreeNode> q = new ArrayDeque<>();
        q.add(r);
        while (!q.isEmpty()) {
            int n = q.size();
            List<Integer> lvl = new ArrayList<>();
            while (n-- > 0) {
                TreeNode x = q.poll();
                lvl.add(x.val);
                if (x.left != null) q.add(x.left);
                if (x.right != null) q.add(x.right);
            }
            res.add(lvl);
        }
        return res;
    }

    public static List<List<Integer>> zigzagLevelOrder(TreeNode r) {
        List<List<Integer>> res = levelOrder(r);
        for (int i = 1; i < res.size(); i += 2) Collections.reverse(res.get(i));
        return res;
    }

    // ------------------------------------------------ Generic binary tree algorithms

    public static int height(TreeNode n) { return n == null ? 0 : 1 + Math.max(height(n.left), height(n.right)); }

    private static int diam;
    public static int diameter(TreeNode r) { diam = 0; depthForDiameter(r); return diam; }
    private static int depthForDiameter(TreeNode n) {
        if (n == null) return 0;
        int l = depthForDiameter(n.left), r = depthForDiameter(n.right);
        diam = Math.max(diam, l + r);
        return 1 + Math.max(l, r);
    }

    public static boolean isSymmetric(TreeNode r) { return r == null || mirror(r.left, r.right); }
    private static boolean mirror(TreeNode a, TreeNode b) {
        if (a == null || b == null) return a == b;
        return a.val == b.val && mirror(a.left, b.right) && mirror(a.right, b.left);
    }

    public static TreeNode invert(TreeNode n) {
        if (n == null) return null;
        TreeNode t = n.left; n.left = invert(n.right); n.right = invert(t);
        return n;
    }

    public static boolean hasPathSum(TreeNode n, int target) {
        if (n == null) return false;
        if (n.left == null && n.right == null) return n.val == target;
        return hasPathSum(n.left, target - n.val) || hasPathSum(n.right, target - n.val);
    }

    private static int bestPath;
    /** Maximum sum of any path (can start and end anywhere). */
    public static int maxPathSum(TreeNode r) { bestPath = Integer.MIN_VALUE; gain(r); return bestPath; }
    private static int gain(TreeNode n) {
        if (n == null) return 0;
        int l = Math.max(0, gain(n.left)), r = Math.max(0, gain(n.right));
        bestPath = Math.max(bestPath, n.val + l + r);
        return n.val + Math.max(l, r);
    }

    public static boolean isSameTree(TreeNode a, TreeNode b) {
        if (a == null || b == null) return a == b;
        return a.val == b.val && isSameTree(a.left, b.left) && isSameTree(a.right, b.right);
    }
    public static boolean isSubtree(TreeNode root, TreeNode sub) {
        if (root == null) return sub == null;
        return isSameTree(root, sub) || isSubtree(root.left, sub) || isSubtree(root.right, sub);
    }

    /** Serialise with preorder, '#' for null. */
    public static String serialize(TreeNode n) {
        StringBuilder sb = new StringBuilder();
        ser(n, sb);
        return sb.toString();
    }
    private static void ser(TreeNode n, StringBuilder sb) {
        if (n == null) { sb.append("#,"); return; }
        sb.append(n.val).append(',');
        ser(n.left, sb); ser(n.right, sb);
    }
    public static TreeNode deserialize(String s) {
        Queue<String> q = new ArrayDeque<>(Arrays.asList(s.split(",")));
        return des(q);
    }
    private static TreeNode des(Queue<String> q) {
        String t = q.poll();
        if (t == null || t.equals("#")) return null;
        TreeNode n = new TreeNode(Integer.parseInt(t));
        n.left = des(q); n.right = des(q);
        return n;
    }

    /** Build a tree from its preorder and inorder traversals. */
    public static TreeNode buildFromPreIn(int[] pre, int[] in) {
        Map<Integer, Integer> pos = new HashMap<>();
        for (int i = 0; i < in.length; i++) pos.put(in[i], i);
        return build(pre, new int[]{0}, 0, in.length - 1, pos);
    }
    private static TreeNode build(int[] pre, int[] pi, int lo, int hi, Map<Integer, Integer> pos) {
        if (lo > hi) return null;
        TreeNode n = new TreeNode(pre[pi[0]++]);
        int m = pos.get(n.val);
        n.left = build(pre, pi, lo, m - 1, pos);
        n.right = build(pre, pi, m + 1, hi, pos);
        return n;
    }

    /** Lowest common ancestor in a plain binary tree. */
    public static TreeNode lca(TreeNode r, int a, int b) {
        if (r == null || r.val == a || r.val == b) return r;
        TreeNode l = lca(r.left, a, b), rt = lca(r.right, a, b);
        return l != null && rt != null ? r : (l != null ? l : rt);
    }

    // ------------------------------------------------------ Binary Search Tree

    public static class BST {
        public TreeNode root;
        private int size;

        public void insert(int v) { root = ins(root, v); }
        private TreeNode ins(TreeNode n, int v) {
            if (n == null) { size++; return new TreeNode(v); }
            if (v < n.val) n.left = ins(n.left, v);
            else if (v > n.val) n.right = ins(n.right, v);
            return n;
        }
        public boolean contains(int v) {
            TreeNode c = root;
            while (c != null) { if (v == c.val) return true; c = v < c.val ? c.left : c.right; }
            return false;
        }
        public void delete(int v) { root = del(root, v); }
        private TreeNode del(TreeNode n, int v) {
            if (n == null) return null;
            if (v < n.val) n.left = del(n.left, v);
            else if (v > n.val) n.right = del(n.right, v);
            else {
                size--;
                if (n.left == null) return n.right;
                if (n.right == null) return n.left;
                TreeNode m = n.right;
                while (m.left != null) m = m.left;
                n.val = m.val;
                size++; // the recursive delete below will decrement again
                n.right = del(n.right, m.val);
            }
            return n;
        }
        public Integer min() { if (root == null) return null; TreeNode c = root; while (c.left != null) c = c.left; return c.val; }
        public Integer max() { if (root == null) return null; TreeNode c = root; while (c.right != null) c = c.right; return c.val; }
        /** Smallest value strictly greater than v, or null. */
        public Integer successor(int v) {
            Integer best = null; TreeNode c = root;
            while (c != null) { if (c.val > v) { best = c.val; c = c.left; } else c = c.right; }
            return best;
        }
        public Integer predecessor(int v) {
            Integer best = null; TreeNode c = root;
            while (c != null) { if (c.val < v) { best = c.val; c = c.right; } else c = c.left; }
            return best;
        }
        /** k is 1-based. */
        public int kthSmallest(int k) {
            List<Integer> in = inorder(root);
            if (k < 1 || k > in.size()) throw new IllegalArgumentException("k out of range");
            return in.get(k - 1);
        }
        public List<Integer> range(int lo, int hi) {
            List<Integer> o = new ArrayList<>();
            rng(root, lo, hi, o);
            return o;
        }
        private void rng(TreeNode n, int lo, int hi, List<Integer> o) {
            if (n == null) return;
            if (n.val > lo) rng(n.left, lo, hi, o);
            if (n.val >= lo && n.val <= hi) o.add(n.val);
            if (n.val < hi) rng(n.right, lo, hi, o);
        }
        public TreeNode lcaBST(int a, int b) {
            TreeNode c = root;
            while (c != null) {
                if (a < c.val && b < c.val) c = c.left;
                else if (a > c.val && b > c.val) c = c.right;
                else return c;
            }
            return null;
        }
        public int size() { return size; }
    }

    public static boolean isValidBST(TreeNode n) { return valid(n, Long.MIN_VALUE, Long.MAX_VALUE); }
    private static boolean valid(TreeNode n, long lo, long hi) {
        if (n == null) return true;
        if (n.val <= lo || n.val >= hi) return false;
        return valid(n.left, lo, n.val) && valid(n.right, n.val, hi);
    }

    /** Build a height-balanced BST from a sorted array. */
    public static TreeNode sortedArrayToBST(int[] a, int lo, int hi) {
        if (lo > hi) return null;
        int m = (lo + hi) >>> 1;
        return new TreeNode(a[m], sortedArrayToBST(a, lo, m - 1), sortedArrayToBST(a, m + 1, hi));
    }

    // ---------------------------------------------------------------- AVL tree

    public static class AVLTree {
        private static class N { int k, h = 1; N l, r; N(int k) { this.k = k; } }
        private N root;

        private static int h(N n) { return n == null ? 0 : n.h; }
        private static void upd(N n) { n.h = 1 + Math.max(h(n.l), h(n.r)); }
        private static int bal(N n) { return n == null ? 0 : h(n.l) - h(n.r); }
        private static N rotR(N y) { N x = y.l; y.l = x.r; x.r = y; upd(y); upd(x); return x; }
        private static N rotL(N x) { N y = x.r; x.r = y.l; y.l = x; upd(x); upd(y); return y; }
        private static N rebalance(N n) {
            upd(n);
            int b = bal(n);
            if (b > 1) { if (bal(n.l) < 0) n.l = rotL(n.l); return rotR(n); }
            if (b < -1) { if (bal(n.r) > 0) n.r = rotR(n.r); return rotL(n); }
            return n;
        }
        public void insert(int k) { root = ins(root, k); }
        private N ins(N n, int k) {
            if (n == null) return new N(k);
            if (k < n.k) n.l = ins(n.l, k); else if (k > n.k) n.r = ins(n.r, k); else return n;
            return rebalance(n);
        }
        public void delete(int k) { root = del(root, k); }
        private N del(N n, int k) {
            if (n == null) return null;
            if (k < n.k) n.l = del(n.l, k);
            else if (k > n.k) n.r = del(n.r, k);
            else {
                if (n.l == null) return n.r;
                if (n.r == null) return n.l;
                N m = n.r; while (m.l != null) m = m.l;
                n.k = m.k; n.r = del(n.r, m.k);
            }
            return rebalance(n);
        }
        public boolean contains(int k) { N c = root; while (c != null) { if (k == c.k) return true; c = k < c.k ? c.l : c.r; } return false; }
        public int height() { return h(root); }
        public boolean isBalanced() { return balanced(root); }
        private boolean balanced(N n) { return n == null || (Math.abs(bal(n)) <= 1 && balanced(n.l) && balanced(n.r)); }
        public List<Integer> inorder() { List<Integer> o = new ArrayList<>(); io(root, o); return o; }
        private void io(N n, List<Integer> o) { if (n == null) return; io(n.l, o); o.add(n.k); io(n.r, o); }
    }

    // ------------------------------------------------------------------- Treap

    /** Treap: BST on keys + heap on random priorities (randomised balancing). */
    public static class Treap {
        private static class N { int k, pri; N l, r; N(int k, int p) { this.k = k; pri = p; } }
        private N root;
        private final Random rnd = new Random(7);

        private N rotR(N y) { N x = y.l; y.l = x.r; x.r = y; return x; }
        private N rotL(N x) { N y = x.r; x.r = y.l; y.l = x; return y; }
        public void insert(int k) { root = ins(root, k); }
        private N ins(N n, int k) {
            if (n == null) return new N(k, rnd.nextInt());
            if (k < n.k) { n.l = ins(n.l, k); if (n.l.pri > n.pri) n = rotR(n); }
            else if (k > n.k) { n.r = ins(n.r, k); if (n.r.pri > n.pri) n = rotL(n); }
            return n;
        }
        public void delete(int k) { root = del(root, k); }
        private N del(N n, int k) {
            if (n == null) return null;
            if (k < n.k) n.l = del(n.l, k);
            else if (k > n.k) n.r = del(n.r, k);
            else {
                if (n.l == null) return n.r;
                if (n.r == null) return n.l;
                if (n.l.pri > n.r.pri) { n = rotR(n); n.r = del(n.r, k); }
                else { n = rotL(n); n.l = del(n.l, k); }
            }
            return n;
        }
        public boolean contains(int k) { N c = root; while (c != null) { if (k == c.k) return true; c = k < c.k ? c.l : c.r; } return false; }
        public List<Integer> inorder() { List<Integer> o = new ArrayList<>(); io(root, o); return o; }
        private void io(N n, List<Integer> o) { if (n == null) return; io(n.l, o); o.add(n.k); io(n.r, o); }
        public boolean heapPropertyHolds() { return chk(root); }
        private boolean chk(N n) {
            if (n == null) return true;
            if (n.l != null && n.l.pri > n.pri) return false;
            if (n.r != null && n.r.pri > n.pri) return false;
            return chk(n.l) && chk(n.r);
        }
    }

    // ------------------------------------------------------------------- Heaps

    /** Binary min-heap stored in an array. */
    public static class MinHeap {
        private int[] a = new int[8];
        private int size;

        public MinHeap() {}
        /** Build in O(n) using bottom-up heapify. */
        public MinHeap(int[] src) {
            a = Arrays.copyOf(src, Math.max(8, src.length)); size = src.length;
            for (int i = size / 2 - 1; i >= 0; i--) down(i);
        }
        public void push(int v) {
            if (size == a.length) a = Arrays.copyOf(a, size * 2);
            a[size] = v; up(size++);
        }
        public int peek() { if (size == 0) throw new NoSuchElementException(); return a[0]; }
        public int pop() {
            if (size == 0) throw new NoSuchElementException();
            int top = a[0];
            a[0] = a[--size];
            if (size > 0) down(0);
            return top;
        }
        public int size() { return size; }
        public boolean isEmpty() { return size == 0; }
        private void up(int i) { while (i > 0 && a[(i - 1) / 2] > a[i]) { swap(i, (i - 1) / 2); i = (i - 1) / 2; } }
        private void down(int i) {
            while (true) {
                int l = 2 * i + 1, r = l + 1, s = i;
                if (l < size && a[l] < a[s]) s = l;
                if (r < size && a[r] < a[s]) s = r;
                if (s == i) return;
                swap(i, s); i = s;
            }
        }
        private void swap(int i, int j) { int t = a[i]; a[i] = a[j]; a[j] = t; }
    }

    /** Max-heap = min-heap with negated values (keeps the code tiny). */
    public static class MaxHeap {
        private final MinHeap h = new MinHeap();
        public void push(int v) { h.push(-v); }
        public int pop() { return -h.pop(); }
        public int peek() { return -h.peek(); }
        public int size() { return h.size(); }
        public boolean isEmpty() { return h.isEmpty(); }
    }

    /** Leftist heap: a mergeable heap – merge is O(log n). */
    public static class LeftistHeap {
        private static class N { int k, npl = 1; N l, r; N(int k) { this.k = k; } }
        private N root;
        private int size;
        private static N merge(N a, N b) {
            if (a == null) return b;
            if (b == null) return a;
            if (b.k < a.k) { N t = a; a = b; b = t; }
            a.r = merge(a.r, b);
            if (a.l == null || (a.r != null && a.l.npl < a.r.npl)) { N t = a.l; a.l = a.r; a.r = t; }
            a.npl = a.r == null ? 1 : a.r.npl + 1;
            return a;
        }
        public void push(int v) { root = merge(root, new N(v)); size++; }
        public int pop() { if (root == null) throw new NoSuchElementException(); int v = root.k; root = merge(root.l, root.r); size--; return v; }
        public int peek() { if (root == null) throw new NoSuchElementException(); return root.k; }
        public void mergeWith(LeftistHeap o) { root = merge(root, o.root); size += o.size; o.root = null; o.size = 0; }
        public int size() { return size; }
    }

    /** Priority queue of (priority, value) pairs: the smallest priority number comes out first. */
    public static class PriorityQueueInt {
        private final PriorityQueue<long[]> pq = new PriorityQueue<>((x, y) -> Long.compare(x[0], y[0]));
        public void push(long priority, int value) { pq.add(new long[]{priority, value}); }
        public int pop() { return (int) pq.poll()[1]; }
        public boolean isEmpty() { return pq.isEmpty(); }
    }

    /** Heap sort (in-place, builds a max-heap then repeatedly extracts the max). */
    public static void heapSort(int[] a) {
        int n = a.length;
        for (int i = n / 2 - 1; i >= 0; i--) siftDown(a, i, n);
        for (int end = n - 1; end > 0; end--) {
            int t = a[0]; a[0] = a[end]; a[end] = t;
            siftDown(a, 0, end);
        }
    }
    private static void siftDown(int[] a, int i, int n) {
        while (true) {
            int l = 2 * i + 1, r = l + 1, m = i;
            if (l < n && a[l] > a[m]) m = l;
            if (r < n && a[r] > a[m]) m = r;
            if (m == i) return;
            int t = a[i]; a[i] = a[m]; a[m] = t; i = m;
        }
    }

    /** K-th largest using a size-k min-heap. */
    public static int kthLargest(int[] a, int k) {
        MinHeap h = new MinHeap();
        for (int x : a) { h.push(x); if (h.size() > k) h.pop(); }
        return h.peek();
    }

    /** Top K most frequent values. */
    public static List<Integer> topKFrequent(int[] a, int k) {
        Map<Integer, Integer> f = new HashMap<>();
        for (int x : a) f.merge(x, 1, Integer::sum);
        List<Integer> keys = new ArrayList<>(f.keySet());
        keys.sort((x, y) -> f.get(y) != f.get(x) ? f.get(y) - f.get(x) : x - y);
        return keys.subList(0, Math.min(k, keys.size()));
    }

    /** Merge k sorted arrays with a heap. */
    public static int[] kWayMerge(int[][] arrays) {
        PriorityQueue<int[]> pq = new PriorityQueue<>((x, y) -> Integer.compare(x[0], y[0])); // {value, array, index}
        int total = 0;
        for (int i = 0; i < arrays.length; i++) { total += arrays[i].length; if (arrays[i].length > 0) pq.add(new int[]{arrays[i][0], i, 0}); }
        int[] out = new int[total]; int p = 0;
        while (!pq.isEmpty()) {
            int[] t = pq.poll();
            out[p++] = t[0];
            if (t[2] + 1 < arrays[t[1]].length) pq.add(new int[]{arrays[t[1]][t[2] + 1], t[1], t[2] + 1});
        }
        return out;
    }

    /** Running median using two heaps (max-heap for the low half, min-heap for the high half). */
    public static class MedianFinder {
        private final MaxHeap lo = new MaxHeap();
        private final MinHeap hi = new MinHeap();
        public void add(int v) {
            if (lo.isEmpty() || v <= lo.peek()) lo.push(v); else hi.push(v);
            if (lo.size() > hi.size() + 1) hi.push(lo.pop());
            else if (hi.size() > lo.size()) lo.push(hi.pop());
        }
        public double median() { return lo.size() > hi.size() ? lo.peek() : (lo.peek() + hi.peek()) / 2.0; }
    }

    // -------------------------------------------------------------------- Trie

    public static class Trie {
        private static class N { N[] ch = new N[26]; boolean end; int pass; }
        private final N root = new N();
        public void insert(String w) {
            N c = root;
            for (char x : w.toCharArray()) { int i = x - 'a'; if (c.ch[i] == null) c.ch[i] = new N(); c = c.ch[i]; c.pass++; }
            c.end = true;
        }
        private N find(String p) { N c = root; for (char x : p.toCharArray()) { c = c.ch[x - 'a']; if (c == null) return null; } return c; }
        public boolean contains(String w) { N n = find(w); return n != null && n.end; }
        public boolean startsWith(String p) { return find(p) != null; }
        public int countPrefix(String p) { N n = find(p); return n == null ? 0 : n.pass; }
        public List<String> wordsWithPrefix(String p) {
            List<String> out = new ArrayList<>();
            N n = find(p);
            if (n != null) collect(n, new StringBuilder(p), out);
            return out;
        }
        private void collect(N n, StringBuilder sb, List<String> out) {
            if (n.end) out.add(sb.toString());
            for (int i = 0; i < 26; i++) if (n.ch[i] != null) { sb.append((char) ('a' + i)); collect(n.ch[i], sb, out); sb.deleteCharAt(sb.length() - 1); }
        }
    }

    /** Binary trie for the maximum XOR of any two numbers. */
    public static int maxXorPair(int[] a) {
        int[][] ch = new int[a.length * 32 + 2][2];
        int cnt = 1, best = 0;
        for (int x : a) {
            int c = 0;
            for (int b = 30; b >= 0; b--) { int bit = x >> b & 1; if (ch[c][bit] == 0) ch[c][bit] = cnt++; c = ch[c][bit]; }
        }
        for (int x : a) {
            int c = 0, cur = 0;
            for (int b = 30; b >= 0; b--) {
                int bit = x >> b & 1, want = bit ^ 1;
                if (ch[c][want] != 0) { cur |= 1 << b; c = ch[c][want]; } else c = ch[c][bit];
            }
            best = Math.max(best, cur);
        }
        return best;
    }

    // ----------------------------------------------------------- Range queries

    /** Segment tree with lazy propagation: range add, range sum. */
    public static class SegmentTree {
        private final int n; private final long[] sum, lazy;
        public SegmentTree(int[] a) { n = a.length; sum = new long[4 * n]; lazy = new long[4 * n]; build(a, 1, 0, n - 1); }
        private void build(int[] a, int node, int l, int r) {
            if (l == r) { sum[node] = a[l]; return; }
            int m = (l + r) / 2;
            build(a, node * 2, l, m); build(a, node * 2 + 1, m + 1, r);
            sum[node] = sum[node * 2] + sum[node * 2 + 1];
        }
        private void push(int node, int l, int r) {
            if (lazy[node] == 0) return;
            int m = (l + r) / 2;
            apply(node * 2, l, m, lazy[node]); apply(node * 2 + 1, m + 1, r, lazy[node]);
            lazy[node] = 0;
        }
        private void apply(int node, int l, int r, long v) { sum[node] += v * (r - l + 1); lazy[node] += v; }
        public void rangeAdd(int ql, int qr, long v) { add(1, 0, n - 1, ql, qr, v); }
        private void add(int node, int l, int r, int ql, int qr, long v) {
            if (qr < l || r < ql) return;
            if (ql <= l && r <= qr) { apply(node, l, r, v); return; }
            push(node, l, r);
            int m = (l + r) / 2;
            add(node * 2, l, m, ql, qr, v); add(node * 2 + 1, m + 1, r, ql, qr, v);
            sum[node] = sum[node * 2] + sum[node * 2 + 1];
        }
        public long rangeSum(int ql, int qr) { return query(1, 0, n - 1, ql, qr); }
        private long query(int node, int l, int r, int ql, int qr) {
            if (qr < l || r < ql) return 0;
            if (ql <= l && r <= qr) return sum[node];
            push(node, l, r);
            int m = (l + r) / 2;
            return query(node * 2, l, m, ql, qr) + query(node * 2 + 1, m + 1, r, ql, qr);
        }
    }

    /** Fenwick tree / Binary Indexed Tree: point update, prefix sum. */
    public static class FenwickTree {
        private final long[] t;
        public FenwickTree(int n) { t = new long[n + 1]; }
        public void add(int i, long v) { for (i++; i < t.length; i += i & -i) t[i] += v; }
        public long prefixSum(int i) { long s = 0; for (i++; i > 0; i -= i & -i) s += t[i]; return s; }
        public long rangeSum(int l, int r) { return prefixSum(r) - (l > 0 ? prefixSum(l - 1) : 0); }
    }

    /** Sparse table: O(1) range-minimum after O(n log n) preprocessing. */
    public static class SparseTable {
        private final int[][] t; private final int[] lg;
        public SparseTable(int[] a) {
            int n = a.length, K = 1;
            while ((1 << K) <= n) K++;
            t = new int[K][n]; lg = new int[n + 2];
            for (int i = 2; i <= n + 1; i++) lg[i] = lg[i / 2] + 1;
            t[0] = a.clone();
            for (int k = 1; k < K; k++) for (int i = 0; i + (1 << k) <= n; i++) t[k][i] = Math.min(t[k - 1][i], t[k - 1][i + (1 << (k - 1))]);
        }
        public int min(int l, int r) { int k = lg[r - l + 1]; return Math.min(t[k][l], t[k][r - (1 << k) + 1]); }
    }

    // -------------------------------------------------------- Disjoint Set Union

    /** Union-Find with path compression and union by size. */
    public static class DSU {
        private final int[] parent, size; private int components;
        public DSU(int n) { parent = new int[n]; size = new int[n]; components = n; for (int i = 0; i < n; i++) { parent[i] = i; size[i] = 1; } }
        public int find(int x) { while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; } return x; } // path halving
        public boolean union(int a, int b) {
            a = find(a); b = find(b);
            if (a == b) return false;
            if (size[a] < size[b]) { int t = a; a = b; b = t; }
            parent[b] = a; size[a] += size[b]; components--;
            return true;
        }
        public boolean connected(int a, int b) { return find(a) == find(b); }
        public int componentSize(int x) { return size[find(x)]; }
        public int components() { return components; }
    }

    // ----------------------------------------------------- LCA by binary lifting

    public static class BinaryLiftingLCA {
        private final int[][] up; private final int[] depth; private final int LOG;
        /** parent[root] must be root itself. */
        public BinaryLiftingLCA(int[] parent, int[] depth) {
            int n = parent.length, l = 1;
            while ((1 << l) < n) l++;
            LOG = l; this.depth = depth; up = new int[LOG][n];
            up[0] = parent.clone();
            for (int k = 1; k < LOG; k++) for (int v = 0; v < n; v++) up[k][v] = up[k - 1][up[k - 1][v]];
        }
        public int lca(int a, int b) {
            if (depth[a] < depth[b]) { int t = a; a = b; b = t; }
            int diff = depth[a] - depth[b];
            for (int k = 0; k < LOG; k++) if ((diff >> k & 1) != 0) a = up[k][a];
            if (a == b) return a;
            for (int k = LOG - 1; k >= 0; k--) if (up[k][a] != up[k][b]) { a = up[k][a]; b = up[k][b]; }
            return up[0][a];
        }
    }
}
