import dsa.*;
import dsa.Graphs.Graph;
import dsa.Trees.TreeNode;

import java.util.*;

/**
 * Self-contained test runner (no JUnit needed).
 *
 * Compile + run from the repository root:
 *   javac -d out Java/*.java Test/DSATests.java
 *   java -cp out DSATests
 */
public class DSATests {
    static int passed = 0, failed = 0;

    static void check(String name, boolean ok) {
        if (ok) passed++;
        else { failed++; System.out.println("FAIL: " + name); }
    }
    static void eq(String name, Object expected, Object actual) {
        if (Objects.deepEquals(expected, actual)) passed++;
        else { failed++; System.out.println("FAIL: " + name + "  expected=" + str(expected) + "  actual=" + str(actual)); }
    }
    static String str(Object o) {
        if (o instanceof int[]) return Arrays.toString((int[]) o);
        if (o instanceof long[]) return Arrays.toString((long[]) o);
        return String.valueOf(o);
    }
    static boolean near(double a, double b, double eps) { return Math.abs(a - b) <= eps; }
    @SafeVarargs static <T> List<T> L(T... xs) { List<T> r = new ArrayList<>(); for (T x : xs) r.add(x); return r; }
    static void section(String s) { System.out.println("== " + s); }

    public static void main(String[] args) {
        linear(); hashing(); trees(); heaps(); graphs(); sorting(); strings(); dp(); backtracking(); greedy(); math(); advanced();
        System.out.println();
        System.out.println("Java tests: " + passed + " passed, " + failed + " failed");
        if (failed > 0) System.exit(1);
    }

    // ------------------------------------------------------------------ Linear
    static void linear() {
        section("Arrays, lists, stacks, queues, caches");
        LinearStructures.DynamicArray da = new LinearStructures.DynamicArray();
        for (int i = 1; i <= 5; i++) da.add(i);
        da.insert(0, 99); da.removeAt(3);
        eq("DynamicArray", new int[]{99, 1, 2, 4, 5}, da.toArray());

        LinearStructures.RingBuffer rb = new LinearStructures.RingBuffer(3);
        rb.offer(1); rb.offer(2); rb.offer(3);
        check("RingBuffer full rejects", !rb.offer(4));
        rb.poll(); rb.offer(4);
        eq("RingBuffer wraps", 2, rb.poll());

        LinearStructures.BitArray ba = new LinearStructures.BitArray(130);
        ba.set(0); ba.set(64); ba.set(129); ba.clear(0);
        check("BitArray", !ba.get(0) && ba.get(64) && ba.get(129) && ba.count() == 2);

        LinearStructures.SparseMatrix sm = new LinearStructures.SparseMatrix(1000, 1000);
        sm.set(5, 7, 42); sm.set(999, 999, 1); sm.set(5, 7, 0);
        eq("SparseMatrix", 1, sm.nonZeroCount());

        LinearStructures.SinglyLinkedList sl = new LinearStructures.SinglyLinkedList();
        sl.addLast(1); sl.addLast(2); sl.addLast(3); sl.addFirst(0);
        sl.remove(2);
        eq("SLL ops", new int[]{0, 1, 3}, sl.toArray());
        sl.reverse();
        eq("SLL reverse", new int[]{3, 1, 0}, sl.toArray());
        eq("SLL middle", 1, sl.middle().val);
        LinearStructures.SinglyLinkedList.Node a = new LinearStructures.SinglyLinkedList.Node(1), b = new LinearStructures.SinglyLinkedList.Node(2);
        a.next = b; b.next = a;
        check("cycle detected", LinearStructures.SinglyLinkedList.hasCycle(a));
        check("no cycle", !LinearStructures.SinglyLinkedList.hasCycle(sl.head));

        LinearStructures.DoublyLinkedList dl = new LinearStructures.DoublyLinkedList();
        dl.addLast(1); dl.addLast(2); dl.addFirst(0);
        eq("DLL forward", new int[]{0, 1, 2}, dl.toArray());
        eq("DLL backward", new int[]{2, 1, 0}, dl.toArrayReversed());
        eq("DLL removeLast", 2, dl.removeLast());

        LinearStructures.SkipList sk = new LinearStructures.SkipList();
        for (int i = 0; i < 200; i += 2) sk.insert(i);
        check("SkipList contains", sk.contains(100) && !sk.contains(101));
        sk.remove(100);
        check("SkipList remove", !sk.contains(100) && !sk.remove(100));

        LinearStructures.ArrayStack st = new LinearStructures.ArrayStack();
        for (int i = 0; i < 10; i++) st.push(i);
        eq("ArrayStack LIFO", 9, st.pop());
        LinearStructures.LinkedStack ls = new LinearStructures.LinkedStack();
        ls.push(1); ls.push(2);
        eq("LinkedStack", 2, ls.pop());
        LinearStructures.MinStack ms = new LinearStructures.MinStack();
        ms.push(5); ms.push(2); ms.push(8);
        eq("MinStack min", 2, ms.getMin());
        ms.pop(); ms.pop();
        eq("MinStack min after pops", 5, ms.getMin());
        LinearStructures.PersistentStack p1 = LinearStructures.PersistentStack.EMPTY.push(1), p2 = p1.push(2), p3 = p1.push(3);
        check("PersistentStack versions", p2.peek() == 2 && p3.peek() == 3 && p1.peek() == 1 && p2.pop() == p1);
        eq("nextGreater", new int[]{5, 7, 7, -1}, LinearStructures.nextGreaterElements(new int[]{4, 5, 2, 7}));
        check("balanced brackets", LinearStructures.balancedBrackets("{[()]}") && !LinearStructures.balancedBrackets("([)]") && !LinearStructures.balancedBrackets("(("));

        LinearStructures.TwoStackQueue tq = new LinearStructures.TwoStackQueue();
        tq.enqueue(1); tq.enqueue(2); int f = tq.dequeue(); tq.enqueue(3);
        eq("TwoStackQueue", L(1, 2, 3), L(f, tq.dequeue(), tq.dequeue()));
        LinearStructures.LinkedQueue lq = new LinearStructures.LinkedQueue();
        lq.enqueue(7); lq.enqueue(8);
        eq("LinkedQueue", 7, lq.dequeue());
        LinearStructures.CircularDeque dq = new LinearStructures.CircularDeque();
        for (int i = 0; i < 10; i++) { if (i % 2 == 0) dq.addLast(i); else dq.addFirst(i); }
        eq("Deque ends", L(9, 8), L(dq.peekFirst(), dq.peekLast()));
        eq("Sliding window max", new int[]{3, 3, 5, 5, 6, 7}, LinearStructures.slidingWindowMax(new int[]{1, 3, -1, -3, 5, 3, 6, 7}, 3));

        LinearStructures.LRUCache lru = new LinearStructures.LRUCache(2);
        lru.put(1, 1); lru.put(2, 2); lru.get(1); lru.put(3, 3);
        eq("LRU evicts least recent", -1, lru.get(2));
        eq("LRU keeps recent", 1, lru.get(1));
    }

    // ----------------------------------------------------------------- Hashing
    static void hashing() {
        section("Hash structures");
        HashStructures.ChainedHashMap cm = new HashStructures.ChainedHashMap();
        for (int i = 0; i < 1000; i++) cm.put(i, i * i);
        cm.put(5, -1); cm.remove(6);
        check("ChainedHashMap", cm.get(5) == -1 && cm.get(6) == null && cm.get(999) == 998001 && cm.size() == 999);
        HashStructures.LinearProbingMap lp = new HashStructures.LinearProbingMap();
        for (int i = 0; i < 1000; i++) lp.put(i, i + 1);
        for (int i = 0; i < 1000; i += 2) lp.remove(i);
        check("LinearProbingMap", lp.get(2) == null && lp.get(3) == 4 && lp.size() == 500);
        lp.put(2, 77);
        check("LinearProbing reinsert after tombstone", lp.get(2) == 77 && lp.size() == 501);

        eq("frequencyMap", 3, HashStructures.frequencyMap(new int[]{1, 2, 2, 3, 3, 3}).get(3));

        HashStructures.BloomFilter bf = new HashStructures.BloomFilter(10000, 4);
        for (int i = 0; i < 500; i++) bf.add(i);
        boolean allIn = true; for (int i = 0; i < 500; i++) allIn &= bf.mightContain(i);
        int falsePos = 0; for (int i = 1000; i < 2000; i++) if (bf.mightContain(i)) falsePos++;
        check("Bloom no false negatives", allIn);
        check("Bloom low false positives", falsePos < 50);
        HashStructures.CountingBloomFilter cb = new HashStructures.CountingBloomFilter(5000, 3);
        cb.add(42); check("CountingBloom add", cb.mightContain(42)); cb.remove(42);
        check("CountingBloom remove", !cb.mightContain(42));

        HashStructures.CountMinSketch cms = new HashStructures.CountMinSketch(2000, 5);
        for (int i = 0; i < 100; i++) cms.add(7, 1);
        for (int i = 0; i < 1000; i++) cms.add(1000 + i, 1);
        check("CountMin never under-counts", cms.estimate(7) >= 100 && cms.estimate(7) < 130);

        HashStructures.HyperLogLog hll = new HashStructures.HyperLogLog(12);
        for (int i = 0; i < 20000; i++) hll.add(i);
        check("HyperLogLog within 10%", near(hll.estimate(), 20000, 2000));

        int[] s1 = new int[500], s2 = new int[500];
        for (int i = 0; i < 500; i++) { s1[i] = i; s2[i] = i + 250; } // Jaccard = 250/750 = 0.333
        double sim = HashStructures.minHashSimilarity(HashStructures.minHashSignature(s1, 256), HashStructures.minHashSignature(s2, 256));
        check("MinHash ~ 1/3", near(sim, 1.0 / 3, 0.1));

        HashStructures.ConsistentHashRing ring = new HashStructures.ConsistentHashRing(50);
        ring.addNode("A"); ring.addNode("B"); ring.addNode("C");
        Map<String, String> before = new HashMap<>();
        for (int i = 0; i < 300; i++) before.put("k" + i, ring.nodeFor("k" + i));
        ring.removeNode("C");
        int moved = 0; boolean noneOnC = true;
        for (Map.Entry<String, String> e : before.entrySet()) {
            String now = ring.nodeFor(e.getKey());
            if (!e.getValue().equals("C") && !e.getValue().equals(now)) moved++;
            noneOnC &= !now.equals("C");
        }
        eq("consistent hashing: only C's keys move", 0, moved);
        check("consistent hashing: nothing left on C", noneOnC);
    }

    // ------------------------------------------------------------------ Trees
    static TreeNode sample() { // 1:(2:(4,5), 3:(null,6))
        return new TreeNode(1, new TreeNode(2, new TreeNode(4), new TreeNode(5)), new TreeNode(3, null, new TreeNode(6)));
    }
    static void trees() {
        section("Trees");
        TreeNode t = sample();
        eq("preorder", L(1, 2, 4, 5, 3, 6), Trees.preorder(t));
        eq("inorder", L(4, 2, 5, 1, 3, 6), Trees.inorder(t));
        eq("postorder", L(4, 5, 2, 6, 3, 1), Trees.postorder(t));
        eq("inorder iterative", Trees.inorder(t), Trees.inorderIterative(t));
        eq("morris", Trees.inorder(t), Trees.morrisInorder(t));
        eq("level order", L(L(1), L(2, 3), L(4, 5, 6)), Trees.levelOrder(t));
        eq("zigzag", L(L(1), L(3, 2), L(4, 5, 6)), Trees.zigzagLevelOrder(t));
        eq("height", 3, Trees.height(t));
        eq("diameter", 4, Trees.diameter(t));
        check("symmetric", Trees.isSymmetric(new TreeNode(1, new TreeNode(2), new TreeNode(2))) && !Trees.isSymmetric(t));
        check("path sum", Trees.hasPathSum(t, 7) && !Trees.hasPathSum(t, 100)); // 1+2+4
        eq("max path sum", 17, Trees.maxPathSum(t)); // 5+2+1+3+6
        eq("serialize round-trip", Trees.serialize(t), Trees.serialize(Trees.deserialize(Trees.serialize(t))));
        TreeNode rebuilt = Trees.buildFromPreIn(new int[]{1, 2, 4, 5, 3, 6}, new int[]{4, 2, 5, 1, 3, 6});
        check("build from pre+in", Trees.isSameTree(t, rebuilt));
        check("subtree", Trees.isSubtree(t, new TreeNode(2, new TreeNode(4), new TreeNode(5))));
        eq("LCA", 2, Trees.lca(t, 4, 5).val);
        eq("invert", L(6, 3, 1, 5, 2, 4), Trees.inorder(Trees.invert(sample())));

        Trees.BST bst = new Trees.BST();
        for (int v : new int[]{50, 30, 70, 20, 40, 60, 80}) bst.insert(v);
        eq("BST inorder sorted", L(20, 30, 40, 50, 60, 70, 80), Trees.inorder(bst.root));
        check("BST contains", bst.contains(60) && !bst.contains(65));
        eq("BST min/max", L(20, 80), L(bst.min(), bst.max()));
        eq("BST successor", 60, bst.successor(50));
        eq("BST predecessor", 40, bst.predecessor(50));
        eq("BST kth", 40, bst.kthSmallest(3));
        eq("BST range", L(40, 50, 60), bst.range(35, 65));
        eq("BST lca", 50, bst.lcaBST(30, 70).val);
        check("isValidBST", Trees.isValidBST(bst.root) && !Trees.isValidBST(t));
        bst.delete(50); bst.delete(20);
        eq("BST after deletes", L(30, 40, 60, 70, 80), Trees.inorder(bst.root));
        eq("BST size", 5, bst.size());
        eq("sorted array -> BST height", 3, Trees.height(Trees.sortedArrayToBST(new int[]{1, 2, 3, 4, 5, 6, 7}, 0, 6)));

        Trees.AVLTree avl = new Trees.AVLTree();
        for (int i = 1; i <= 1000; i++) avl.insert(i); // worst case for a plain BST
        check("AVL stays balanced", avl.isBalanced() && avl.height() <= 11);
        for (int i = 1; i <= 1000; i += 2) avl.delete(i);
        check("AVL delete keeps balance", avl.isBalanced() && avl.contains(2) && !avl.contains(3));
        eq("AVL inorder size", 500, avl.inorder().size());

        Trees.Treap tp = new Trees.Treap();
        for (int i = 0; i < 500; i++) tp.insert(i);
        for (int i = 0; i < 500; i += 3) tp.delete(i);
        check("Treap contents", tp.contains(1) && !tp.contains(0) && tp.heapPropertyHolds());
        List<Integer> tin = tp.inorder(); boolean sorted = true;
        for (int i = 1; i < tin.size(); i++) sorted &= tin.get(i - 1) < tin.get(i);
        check("Treap sorted", sorted);

        Trees.Trie trie = new Trees.Trie();
        for (String w : new String[]{"apple", "app", "apt", "bat"}) trie.insert(w);
        check("Trie contains", trie.contains("app") && !trie.contains("ap") && trie.startsWith("ap"));
        eq("Trie prefix count", 3, trie.countPrefix("ap"));
        eq("Trie autocomplete", L("app", "apple", "apt"), trie.wordsWithPrefix("ap"));
        eq("max XOR pair", 28, Trees.maxXorPair(new int[]{3, 10, 5, 25, 2, 8})); // 5 ^ 25

        int[] arr = {1, 2, 3, 4, 5};
        Trees.SegmentTree seg = new Trees.SegmentTree(arr);
        eq("segment sum", 15L, seg.rangeSum(0, 4));
        seg.rangeAdd(1, 3, 10);
        eq("segment lazy add", 39L, seg.rangeSum(1, 3)); // 12+13+14
        Trees.FenwickTree fw = new Trees.FenwickTree(5);
        for (int i = 0; i < 5; i++) fw.add(i, arr[i]);
        fw.add(2, 7);
        eq("Fenwick range", 16L, fw.rangeSum(1, 3)); // 2+10+4
        Trees.SparseTable sp = new Trees.SparseTable(new int[]{5, 2, 4, 7, 1, 3});
        eq("SparseTable min", L(2, 1, 4), L(sp.min(0, 2), sp.min(0, 5), sp.min(2, 3)));

        Trees.DSU dsu = new Trees.DSU(6);
        dsu.union(0, 1); dsu.union(1, 2); dsu.union(3, 4);
        check("DSU", dsu.connected(0, 2) && !dsu.connected(2, 3) && dsu.components() == 3 && dsu.componentSize(0) == 3);
        check("DSU union same set returns false", !dsu.union(0, 2));

        // tree 0-(1,2); 1-(3,4); 2-(5)
        int[] parent = {0, 0, 0, 1, 1, 2}, depth = {0, 1, 1, 2, 2, 2};
        Trees.BinaryLiftingLCA bl = new Trees.BinaryLiftingLCA(parent, depth);
        eq("binary lifting LCA", L(1, 0, 0), L(bl.lca(3, 4), bl.lca(3, 5), bl.lca(2, 4)));
    }

    // ------------------------------------------------------------------ Heaps
    static void heaps() {
        section("Heaps and priority queues");
        Trees.MinHeap h = new Trees.MinHeap();
        for (int x : new int[]{5, 3, 8, 1, 9, 2}) h.push(x);
        List<Integer> out = new ArrayList<>();
        while (!h.isEmpty()) out.add(h.pop());
        eq("MinHeap order", L(1, 2, 3, 5, 8, 9), out);
        eq("heapify build", 1, new Trees.MinHeap(new int[]{9, 4, 7, 1, 8, 2}).peek());
        Trees.MaxHeap mh = new Trees.MaxHeap();
        mh.push(3); mh.push(10); mh.push(7);
        eq("MaxHeap", 10, mh.pop());
        Trees.LeftistHeap lh1 = new Trees.LeftistHeap(), lh2 = new Trees.LeftistHeap();
        for (int x : new int[]{5, 1, 9}) lh1.push(x);
        for (int x : new int[]{4, 2, 8}) lh2.push(x);
        lh1.mergeWith(lh2);
        eq("Leftist merge", L(1, 2, 4), L(lh1.pop(), lh1.pop(), lh1.pop()));
        Trees.PriorityQueueInt pq = new Trees.PriorityQueueInt();
        pq.push(5, 100); pq.push(1, 200); pq.push(3, 300);
        eq("priority queue", L(200, 300, 100), L(pq.pop(), pq.pop(), pq.pop()));
        int[] a = {5, 2, 9, 1, 5, 6, 0, -3};
        Trees.heapSort(a);
        eq("heapSort", new int[]{-3, 0, 1, 2, 5, 5, 6, 9}, a);
        eq("kth largest", 5, Trees.kthLargest(new int[]{3, 2, 1, 5, 6, 4}, 2));
        eq("top K frequent", L(1, 2), Trees.topKFrequent(new int[]{1, 1, 1, 2, 2, 3}, 2));
        eq("k-way merge", new int[]{1, 2, 3, 4, 5, 6, 7, 8, 9}, Trees.kWayMerge(new int[][]{{1, 4, 7}, {2, 5, 8}, {3, 6, 9}}));
        Trees.MedianFinder mf = new Trees.MedianFinder();
        for (int x : new int[]{5, 15, 1, 3}) mf.add(x);
        check("running median", near(mf.median(), 4.0, 1e-9)); // 1,3,5,15
    }

    // ----------------------------------------------------------------- Graphs
    static void graphs() {
        section("Graphs");
        Graph g = new Graph(6, false);
        for (int[] e : new int[][]{{0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 5}, {4, 5}}) g.addEdge(e[0], e[1]);
        eq("BFS order", L(0, 1, 2, 3, 4, 5), Graphs.bfs(g, 0));
        eq("DFS recursive", L(0, 1, 3, 5, 4, 2), Graphs.dfsRecursive(g, 0));
        eq("DFS iterative == recursive", Graphs.dfsRecursive(g, 0), Graphs.dfsIterative(g, 0));
        eq("BFS distances", new int[]{0, 1, 1, 2, 2, 3}, Graphs.bfsDistances(g, 0));
        eq("multi-source BFS", new int[]{0, 1, 1, 1, 1, 0}, Graphs.multiSourceBfs(g, new int[]{0, 5}));
        eq("components", 1, Graphs.connectedComponents(g));
        check("cycle undirected", Graphs.hasCycleUndirected(g));
        Graph tree = new Graph(4, false); tree.addEdge(0, 1); tree.addEdge(1, 2); tree.addEdge(1, 3);
        check("no cycle in tree", !Graphs.hasCycleUndirected(tree));
        check("bipartite", Graphs.isBipartite(g));
        Graph tri = new Graph(3, false); tri.addEdge(0, 1); tri.addEdge(1, 2); tri.addEdge(2, 0);
        check("triangle not bipartite", !Graphs.isBipartite(tri));

        Graph d = new Graph(5, true);
        d.addEdge(0, 1, 4); d.addEdge(0, 2, 1); d.addEdge(2, 1, 2); d.addEdge(1, 3, 1); d.addEdge(2, 3, 5); d.addEdge(3, 4, 3);
        eq("Dijkstra", new long[]{0, 3, 1, 4, 7}, Graphs.dijkstra(d, 0));
        eq("Dijkstra path", L(0, 2, 1, 3, 4), Graphs.shortestPath(d, 0, 4));
        eq("Bellman-Ford", new long[]{0, 3, 1, 4, 7}, Graphs.bellmanFord(d, 0));
        eq("Floyd-Warshall", 7L, Graphs.floydWarshall(d)[0][4]);
        eq("DAG shortest", new long[]{0, 3, 1, 4, 7}, Graphs.dagShortestPath(d, 0));
        check("directed: no cycle", !Graphs.hasCycleDirected(d));
        Graph neg = new Graph(3, true); neg.addEdge(0, 1, 1); neg.addEdge(1, 2, -1); neg.addEdge(2, 0, -1);
        check("negative cycle found", Graphs.bellmanFord(neg, 0) == null);
        check("directed cycle", Graphs.hasCycleDirected(neg));

        check("Kahn valid order", validTopo(d, Graphs.topoSortKahn(d)));
        check("DFS topo valid order", validTopo(d, Graphs.topoSortDfs(d)));
        check("Kahn detects cycle", Graphs.topoSortKahn(neg).isEmpty());

        Graph w = new Graph(4, false);
        w.addEdge(0, 1, 1); w.addEdge(1, 2, 2); w.addEdge(2, 3, 3); w.addEdge(0, 3, 10); w.addEdge(0, 2, 4);
        eq("Kruskal MST", 6L, Graphs.kruskal(w));
        eq("Prim MST", 6L, Graphs.prim(w));

        Graph scc = new Graph(5, true);
        scc.addEdge(0, 1); scc.addEdge(1, 2); scc.addEdge(2, 0); scc.addEdge(1, 3); scc.addEdge(3, 4);
        int[] comp = Graphs.kosarajuScc(scc);
        eq("SCC count", 3, Graphs.sccCount(comp));
        check("SCC grouping", comp[0] == comp[1] && comp[1] == comp[2] && comp[3] != comp[0] && comp[3] != comp[4]);

        Graph br = new Graph(5, false);
        br.addEdge(0, 1); br.addEdge(1, 2); br.addEdge(2, 0); br.addEdge(1, 3); br.addEdge(3, 4);
        eq("bridges count", 2, Graphs.bridges(br).size());
        eq("articulation points", new TreeSet<>(L(1, 3)), Graphs.articulationPoints(br));

        long[][] cap = new long[6][6];
        cap[0][1] = 16; cap[0][2] = 13; cap[1][2] = 10; cap[2][1] = 4; cap[1][3] = 12; cap[3][2] = 9; cap[2][4] = 14; cap[4][3] = 7; cap[3][5] = 20; cap[4][5] = 4;
        eq("max flow (CLRS example)", 23L, Graphs.maxFlow(cap, 0, 5));
        eq("bipartite matching", 3, Graphs.bipartiteMatching(L(L(0, 1), L(0), L(1, 2)), 3));

        Graph eu = new Graph(4, false); // a square with one diagonal -> exactly two odd vertices
        eu.addEdge(0, 1); eu.addEdge(1, 2); eu.addEdge(2, 3); eu.addEdge(3, 0); eu.addEdge(0, 2);
        eq("Euler path vertices (edges+1)", 6, Graphs.eulerianPath(eu).size());
        Graph star = new Graph(4, false); star.addEdge(0, 1); star.addEdge(0, 2); star.addEdge(0, 3);
        check("no Euler path in star", Graphs.eulerianPath(star).isEmpty());

        int[] col = Graphs.greedyColoring(g); boolean ok = true;
        for (Graphs.Edge e : g.edges) ok &= col[e.from] != col[e.to];
        check("greedy colouring proper", ok);
        boolean[][] tc = Graphs.transitiveClosure(scc);
        check("transitive closure", tc[0][4] && !tc[4][0]);

        eq("islands", 3, Graphs.countIslands(new int[][]{{1, 1, 0, 0}, {0, 1, 0, 1}, {0, 0, 0, 1}, {1, 0, 0, 1}}));
        eq("flood fill size", 6, Graphs.floodFill(new int[][]{{1, 1, 0}, {1, 0, 0}, {1, 1, 1}}, 0, 0, 5));
        int[][] maze = {{0, 0, 0, 0}, {1, 1, 0, 1}, {0, 0, 0, 0}, {0, 1, 1, 0}};
        eq("A* length", 6, Graphs.aStarGrid(maze, 0, 0, 3, 3));
        eq("A* blocked", -1, Graphs.aStarGrid(new int[][]{{0, 1}, {1, 0}}, 0, 0, 1, 1));
        Graph zb = new Graph(4, true);
        zb.addEdge(0, 1, 0); zb.addEdge(1, 2, 1); zb.addEdge(0, 2, 1); zb.addEdge(2, 3, 0);
        eq("0-1 BFS", new long[]{0, 0, 1, 1}, Graphs.zeroOneBfs(zb, 0));
    }
    static boolean validTopo(Graph g, List<Integer> order) {
        if (order.size() != g.n) return false;
        int[] pos = new int[g.n];
        for (int i = 0; i < order.size(); i++) pos[order.get(i)] = i;
        for (Graphs.Edge e : g.edges) if (pos[e.from] > pos[e.to]) return false;
        return true;
    }

    // --------------------------------------------------------------- Sorting
    static void sorting() {
        section("Searching, sorting, array algorithms");
        int[] sorted = {1, 3, 5, 7, 9, 11, 13};
        eq("linear", 2, SearchSort.linearSearch(sorted, 5));
        eq("binary", 4, SearchSort.binarySearch(sorted, 9));
        eq("binary recursive", 6, SearchSort.binarySearchRecursive(sorted, 13, 0, 6));
        eq("binary miss", -1, SearchSort.binarySearch(sorted, 4));
        eq("jump", 5, SearchSort.jumpSearch(sorted, 11));
        eq("interpolation", 3, SearchSort.interpolationSearch(sorted, 7));
        eq("exponential", 1, SearchSort.exponentialSearch(sorted, 3));
        int[] dups = {1, 2, 2, 2, 3, 5};
        eq("lower/upper bound", L(1, 4), L(SearchSort.lowerBound(dups, 2), SearchSort.upperBound(dups, 2)));
        eq("first/last occurrence", L(1, 3), L(SearchSort.firstOccurrence(dups, 2), SearchSort.lastOccurrence(dups, 2)));
        eq("rotated search", 4, SearchSort.searchRotated(new int[]{4, 5, 6, 7, 0, 1, 2}, 0));
        check("matrix search", SearchSort.searchMatrix(new int[][]{{1, 4, 7}, {2, 5, 8}, {3, 6, 9}}, 5) && !SearchSort.searchMatrix(new int[][]{{1, 4}, {2, 5}}, 3));
        eq("ternary peak", 3, SearchSort.ternarySearchMaxIndex(new int[]{1, 3, 7, 9, 6, 2}));
        eq("bitonic peak", 3, SearchSort.bitonicPeak(new int[]{1, 3, 7, 9, 6, 2}));
        eq("intSqrt", 46340L, SearchSort.intSqrt(2147395600L)); // 46340^2
        eq("firstTrue (binary search on answer)", 37L, SearchSort.firstTrue(0, 1000, x -> x * x >= 1369));
        eq("quickselect (3rd smallest)", 7, SearchSort.quickselect(new int[]{7, 10, 4, 3, 20, 15}, 2));

        Random rnd = new Random(11);
        int[] base = new int[300];
        for (int i = 0; i < base.length; i++) base[i] = rnd.nextInt(2000) - 1000;
        int[] expect = base.clone(); Arrays.sort(expect);
        String[] names = {"bubble", "selection", "insertion", "gnome", "comb", "cocktail", "shell", "cycle", "merge", "quick", "heap", "tree", "intro"};
        for (String n : names) {
            int[] a = base.clone();
            switch (n) {
                case "bubble": SearchSort.bubbleSort(a); break;
                case "selection": SearchSort.selectionSort(a); break;
                case "insertion": SearchSort.insertionSort(a); break;
                case "gnome": SearchSort.gnomeSort(a); break;
                case "comb": SearchSort.combSort(a); break;
                case "cocktail": SearchSort.cocktailSort(a); break;
                case "shell": SearchSort.shellSort(a); break;
                case "cycle": SearchSort.cycleSort(a); break;
                case "merge": SearchSort.mergeSort(a); break;
                case "quick": SearchSort.quickSort(a); break;
                case "heap": SearchSort.heapSort(a); break;
                case "tree": SearchSort.treeSort(a); break;
                default: SearchSort.introSort(a);
            }
            eq(n + " sort", expect, a);
        }
        int[] empty = {};
        SearchSort.mergeSort(empty); SearchSort.quickSort(empty);
        int[] one = {5}; SearchSort.quickSort(one); SearchSort.introSort(one);
        eq("sort trivial sizes", 5, one[0]);
        int[] nonNeg = new int[300]; for (int i = 0; i < nonNeg.length; i++) nonNeg[i] = rnd.nextInt(1000);
        int[] nn = nonNeg.clone(); Arrays.sort(nn);
        int[] c1 = nonNeg.clone(); SearchSort.countingSort(c1, 999); eq("counting sort", nn, c1);
        int[] c2 = nonNeg.clone(); SearchSort.radixSort(c2); eq("radix sort", nn, c2);
        int[] c3 = nonNeg.clone(); SearchSort.pigeonholeSort(c3); eq("pigeonhole sort", nn, c3);
        double[] ds = {0.42, 0.32, 0.23, 0.52, 0.25, 0.47, 0.51};
        SearchSort.bucketSort(ds);
        eq("bucket sort", new double[]{0.23, 0.25, 0.32, 0.42, 0.47, 0.51, 0.52}, ds);
        int[] bi = {7, 3, 1, 8, 6, 2, 5, 4}; SearchSort.bitonicSort(bi);
        eq("bitonic sort", new int[]{1, 2, 3, 4, 5, 6, 7, 8}, bi);
        String[] strs = {"pear", "fig", "apple", "kiwi", "date"}; SearchSort.sortStringsByLength(strs);
        eq("comparator sort", L("fig", "date", "kiwi", "pear", "apple"), L(strs));

        int[] rev = {1, 2, 3, 4}; SearchSort.reverseInPlace(rev); eq("reverse", new int[]{4, 3, 2, 1}, rev);
        int[] flag = {2, 0, 1, 2, 1, 0}; SearchSort.dutchFlag(flag); eq("dutch flag", new int[]{0, 0, 1, 1, 2, 2}, flag);
        int[] cyc = {3, 1, 5, 4, 2}; SearchSort.cyclicSort(cyc); eq("cyclic sort", new int[]{1, 2, 3, 4, 5}, cyc);
        eq("first missing positive", L(2, 3, 1), L(SearchSort.firstMissingPositive(new int[]{3, 4, -1, 1}), SearchSort.firstMissingPositive(new int[]{1, 2, 0}), SearchSort.firstMissingPositive(new int[]{7, 8})));
        eq("prefix range sum", 18L, SearchSort.rangeSum(SearchSort.prefixSum(new int[]{2, 4, 6, 8}), 1, 3));
        eq("prefix xor", new int[]{0, 1, 3, 0}, SearchSort.prefixXor(new int[]{1, 2, 3}));
        eq("difference array", new int[]{0, 5, 5, 8, 0, 0}, SearchSort.applyRangeUpdates(6, new int[][]{{1, 3, 5}, {3, 4, 3}, {4, 4, -3}}));
        long[][] p2 = SearchSort.prefixSum2D(new int[][]{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}});
        eq("2D prefix sum", 28L, SearchSort.rectSum(p2, 1, 1, 2, 2));
        eq("kadane", 6L, SearchSort.kadane(new int[]{-2, 1, -3, 4, -1, 2, 1, -5, 4}));
        eq("compress", new int[]{2, 0, 1, 2}, SearchSort.compress(new int[]{100, 5, 20, 100}));
        eq("two-sum sorted", new int[]{0, 3}, SearchSort.twoSumSorted(new int[]{2, 3, 5, 9}, 11));
        eq("merge sorted", new int[]{1, 2, 3, 4, 5, 6}, SearchSort.mergeSorted(new int[]{1, 3, 5}, new int[]{2, 4, 6}));
        eq("max overlap", 3, SearchSort.maxOverlap(new int[][]{{1, 4}, {2, 5}, {3, 6}, {7, 8}}));
        int[] sh = {1, 2, 3, 4, 5, 6}; SearchSort.shuffle(sh, new Random(2));
        Arrays.sort(sh);
        eq("shuffle is a permutation", new int[]{1, 2, 3, 4, 5, 6}, sh);
        int[] rs = SearchSort.reservoirSample(new int[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 4, new Random(5));
        eq("reservoir size", 4, rs.length);
    }

    // ---------------------------------------------------------------- Strings
    static void strings() {
        section("Strings");
        check("anagram", Strings.isAnagram("listen", "silent") && !Strings.isAnagram("abc", "abd"));
        check("palindrome", Strings.isPalindrome("racecar") && !Strings.isPalindrome("abca"));
        eq("reverse", "dcba", Strings.reverse("abcd"));
        String text = "abracadabra";
        eq("naive", L(0, 7), Strings.naiveSearch(text, "abra"));
        eq("KMP", L(0, 7), Strings.kmpSearch(text, "abra"));
        eq("Rabin-Karp", L(0, 7), Strings.rabinKarp(text, "abra"));
        eq("Z search", L(0, 7), Strings.zSearch(text, "abra"));
        eq("Horspool", L(0, 7), Strings.horspool(text, "abra"));
        eq("KMP overlapping matches", L(0, 1, 2, 3, 4), Strings.kmpSearch("aaaaaa", "aa"));
        eq("prefix function", new int[]{0, 1, 0, 1, 2, 3}, Strings.prefixFunction("aabaab"));
        eq("Z function", new int[]{0, 1, 0, 3, 1, 0}, Strings.zFunction("aabaab"));
        eq("Aho-Corasick", new TreeSet<>(L("she@1", "he@2", "hers@2")), new TreeSet<>(Strings.ahoCorasick("ushers", new String[]{"he", "she", "his", "hers"})));
        eq("Manacher", "racecar", Strings.longestPalindrome("xxracecaryy"));
        int[] sa = Strings.suffixArray("banana");
        eq("suffix array", new int[]{5, 3, 1, 0, 4, 2}, sa);
        eq("LCP array", new int[]{0, 1, 3, 0, 0, 2}, Strings.lcpArray("banana", sa));
        eq("longest repeated substring", "ana", Strings.longestRepeatedSubstring("banana"));
        eq("longest common substring", "abc", Strings.longestCommonSubstring("xabcy", "zabcw"));
        eq("Lyndon factorization", L("b", "an", "an", "a"), Strings.lyndonFactorization("banana"));
        String bw = Strings.bwt("banana");
        eq("BWT", "annb$aa", bw);
        eq("inverse BWT", "banana", Strings.inverseBwt(bw));
        eq("RLE", "a3b2c1", Strings.rle("aaabbc"));
        check("wildcard", Strings.wildcardMatch("adceb", "*a*b") && !Strings.wildcardMatch("acdcb", "a*c?b") && Strings.wildcardMatch("cb", "?b"));

        Strings.GapBuffer gb = new Strings.GapBuffer();
        for (char c : "hello".toCharArray()) gb.insert(c);
        gb.moveCursor(2); gb.insert('X'); gb.moveCursor(6); gb.insert('!');
        eq("GapBuffer", "heXllo!", gb.text());
        Strings.Rope rope = Strings.Rope.concat(new Strings.Rope("Hello, "), new Strings.Rope("World"));
        check("Rope", rope.toString().equals("Hello, World") && rope.length() == 12 && rope.charAt(7) == 'W');
        Strings.PieceTable pt = new Strings.PieceTable("Hello World");
        pt.insert(5, ","); pt.insert(0, ">> ");
        eq("PieceTable", ">> Hello, World", pt.text());
        Strings.StringView sv = new Strings.StringView("0123456789", 3, 7);
        check("StringView", sv.toString().equals("3456") && sv.length() == 4 && sv.charAt(0) == '3' && sv.subSequence(1, 3).toString().equals("45"));
    }

    // -------------------------------------------------------------------- DP
    static void dp() {
        section("Dynamic programming");
        eq("fib memo", 55L, DynamicProgramming.fibMemo(10, new HashMap<>()));
        eq("fib tab", 12586269025L, DynamicProgramming.fibTab(50));
        eq("climb stairs", 8L, DynamicProgramming.climbStairs(5));
        eq("house robber", 12, DynamicProgramming.houseRobber(new int[]{2, 7, 9, 3, 1}));
        eq("min cost stairs", 15, DynamicProgramming.minCostClimbingStairs(new int[]{10, 15, 20}));
        eq("decode ways", 3, DynamicProgramming.decodeWays("226"));
        eq("max product subarray", 6, DynamicProgramming.maxProductSubarray(new int[]{2, 3, -2, 4}));
        eq("unique paths", 28L, DynamicProgramming.uniquePaths(3, 7));
        eq("unique paths obstacles", 2L, DynamicProgramming.uniquePathsWithObstacles(new int[][]{{0, 0, 0}, {0, 1, 0}, {0, 0, 0}}));
        eq("min path sum", 7, DynamicProgramming.minPathSum(new int[][]{{1, 3, 1}, {1, 5, 1}, {4, 2, 1}}));
        eq("min falling path", 13, DynamicProgramming.minFallingPathSum(new int[][]{{2, 1, 3}, {6, 5, 4}, {7, 8, 9}}));
        eq("0/1 knapsack", 220, DynamicProgramming.knapsack01(new int[]{10, 20, 30}, new int[]{60, 100, 120}, 50));
        eq("unbounded knapsack", 80, DynamicProgramming.unboundedKnapsack(new int[]{1, 3, 4}, new int[]{10, 40, 50}, 6)); // 3+3
        check("subset sum", DynamicProgramming.subsetSum(new int[]{3, 34, 4, 12, 5, 2}, 9) && !DynamicProgramming.subsetSum(new int[]{3, 34, 4}, 8));
        check("equal partition", DynamicProgramming.equalPartition(new int[]{1, 5, 11, 5}) && !DynamicProgramming.equalPartition(new int[]{1, 2, 3, 5}));
        eq("target sum", 5, DynamicProgramming.targetSum(new int[]{1, 1, 1, 1, 1}, 3));
        eq("coin change min", 3, DynamicProgramming.coinChangeMin(new int[]{1, 2, 5}, 11));
        eq("coin change impossible", -1, DynamicProgramming.coinChangeMin(new int[]{2}, 3));
        eq("coin change ways", 4L, DynamicProgramming.coinChangeWays(new int[]{1, 2, 5}, 5));
        eq("rod cutting", 22, DynamicProgramming.rodCutting(new int[]{1, 5, 8, 9, 10, 17, 17, 20}, 8));
        eq("LIS", 4, DynamicProgramming.lis(new int[]{10, 9, 2, 5, 3, 7, 101, 18}));
        eq("LCS", 4, DynamicProgramming.lcs("AGGTAB", "GXTXAYB"));
        eq("LCS string", "GTAB", DynamicProgramming.lcsString("AGGTAB", "GXTXAYB"));
        eq("longest palindromic subsequence", 4, DynamicProgramming.longestPalindromicSubsequence("bbbab"));
        eq("shortest common supersequence", 9, DynamicProgramming.shortestCommonSupersequenceLength("AGGTAB", "GXTXAYB"));
        eq("max sum increasing subsequence", 106, DynamicProgramming.maxSumIncreasingSubsequence(new int[]{1, 101, 2, 3, 100, 4, 5}));
        eq("longest bitonic subsequence", 6, DynamicProgramming.longestBitonicSubsequence(new int[]{1, 11, 2, 10, 4, 5, 2, 1}));
        eq("edit distance", 3, DynamicProgramming.editDistance("kitten", "sitting"));
        eq("distinct subsequences", 3, DynamicProgramming.distinctSubsequences("rabbbit", "rabbit"));
        check("interleave", DynamicProgramming.isInterleave("aabcc", "dbbca", "aadbbcbcac") && !DynamicProgramming.isInterleave("aabcc", "dbbca", "aadbbbaccc"));
        check("word break", DynamicProgramming.wordBreak("leetcode", new HashSet<>(L("leet", "code"))) && !DynamicProgramming.wordBreak("leetcodes", new HashSet<>(L("leet", "code"))));
        eq("min insertions to palindrome", 2, DynamicProgramming.minInsertionsToPalindrome("abcda"));
        eq("palindrome partition min cuts", 1, DynamicProgramming.palindromePartitionMinCuts("aab"));
        eq("matrix chain", 4500, DynamicProgramming.matrixChain(new int[]{10, 30, 5, 60}));
        eq("burst balloons", 167, DynamicProgramming.burstBalloons(new int[]{3, 1, 5, 8}));
        eq("cut stick", 16, DynamicProgramming.minCostToCutStick(7, new int[]{1, 3, 4, 5}));
        eq("boolean parenthesization", 2, DynamicProgramming.booleanParenthesization("TFT", "^&"));
        TreeNode robT = new TreeNode(3, new TreeNode(2, null, new TreeNode(3)), new TreeNode(3, null, new TreeNode(1)));
        eq("house robber III", 7, DynamicProgramming.houseRobberTree(robT));
        int[][] dist = {{0, 10, 15, 20}, {10, 0, 35, 25}, {15, 35, 0, 30}, {20, 25, 30, 0}};
        eq("TSP bitmask DP", 80, DynamicProgramming.tsp(dist));
        eq("digit DP (numbers 1..n without digit 4)", L(9, 36), L(DynamicProgramming.countWithoutDigit4(10), DynamicProgramming.countWithoutDigit4(50)));
        eq("SOS DP", 36L, DynamicProgramming.sosDp(new long[]{1, 2, 3, 4, 5, 6, 7, 8}, 3)[7]);
        Graphs.Graph dag = new Graphs.Graph(5, true);
        dag.addEdge(0, 1); dag.addEdge(1, 2); dag.addEdge(2, 3); dag.addEdge(0, 3); dag.addEdge(3, 4);
        eq("longest path DAG", 4, DynamicProgramming.longestPathDag(dag));
    }

    // ------------------------------------------------------------ Backtracking
    static void backtracking() {
        section("Backtracking");
        eq("subsets count", 8, BacktrackingGreedy.subsets(new int[]{1, 2, 3}).size());
        eq("permutations count", 24, BacktrackingGreedy.permutations(new int[]{1, 2, 3, 4}).size());
        eq("combinations", 6, BacktrackingGreedy.combinations(4, 2).size());
        eq("combination sum", L(L(2, 2, 3), L(7)), BacktrackingGreedy.combinationSum(new int[]{2, 3, 6, 7}, 7));
        eq("N-Queens 6", 4, BacktrackingGreedy.nQueens(6));
        eq("N-Queens 8", 92, BacktrackingGreedy.nQueens(8));
        int[] q = BacktrackingGreedy.nQueensOne(8);
        boolean qok = q != null;
        for (int i = 0; qok && i < 8; i++) for (int j = i + 1; j < 8; j++) if (q[i] == q[j] || Math.abs(q[i] - q[j]) == j - i) qok = false;
        check("N-Queens one valid placement", qok);
        int[][] sud = {
            {5, 3, 0, 0, 7, 0, 0, 0, 0}, {6, 0, 0, 1, 9, 5, 0, 0, 0}, {0, 9, 8, 0, 0, 0, 0, 6, 0},
            {8, 0, 0, 0, 6, 0, 0, 0, 3}, {4, 0, 0, 8, 0, 3, 0, 0, 1}, {7, 0, 0, 0, 2, 0, 0, 0, 6},
            {0, 6, 0, 0, 0, 0, 2, 8, 0}, {0, 0, 0, 4, 1, 9, 0, 0, 5}, {0, 0, 0, 0, 8, 0, 0, 7, 9}};
        check("Sudoku solved", BacktrackingGreedy.solveSudoku(sud) && sud[0][2] == 4 && sud[8][0] == 3);
        eq("rat in maze", "DRDDRR", BacktrackingGreedy.ratInMaze(new int[][]{{1, 0, 0, 0}, {1, 1, 0, 1}, {0, 1, 0, 0}, {1, 1, 1, 1}}));
        char[][] board = {{'A', 'B', 'C', 'E'}, {'S', 'F', 'C', 'S'}, {'A', 'D', 'E', 'E'}};
        check("word search", BacktrackingGreedy.wordSearch(board, "ABCCED") && !BacktrackingGreedy.wordSearch(board, "ABCB"));
        eq("parentheses", L("((()))", "(()())", "(())()", "()(())", "()()()"), BacktrackingGreedy.generateParentheses(3));
        eq("palindrome partitions", 2, BacktrackingGreedy.palindromePartitions("aab").size());
        Graph sq = new Graph(4, false); sq.addEdge(0, 1); sq.addEdge(1, 2); sq.addEdge(2, 3); sq.addEdge(3, 0);
        check("graph colouring m=2 yes / m=1 no", BacktrackingGreedy.graphColoring(sq, 2) && !BacktrackingGreedy.graphColoring(sq, 1));
        check("Hamiltonian path", BacktrackingGreedy.hamiltonianPath(sq));
        int[][] kt = BacktrackingGreedy.knightsTour(5);
        Set<Integer> seen = new HashSet<>();
        if (kt != null) for (int[] r : kt) for (int v : r) seen.add(v);
        check("Knight's tour visits all 25 squares once", kt != null && seen.size() == 25);
    }

    // ------------------------------------------------------------------ Greedy
    static void greedy() {
        section("Greedy");
        eq("activity selection", 4, BacktrackingGreedy.activitySelection(new int[][]{{1, 4}, {3, 5}, {0, 6}, {5, 7}, {3, 9}, {5, 9}, {6, 10}, {8, 11}, {8, 12}, {2, 14}, {12, 16}}));
        eq("erase overlaps", 1, BacktrackingGreedy.eraseOverlapIntervals(new int[][]{{1, 2}, {2, 3}, {3, 4}, {1, 3}}));
        check("fractional knapsack", near(BacktrackingGreedy.fractionalKnapsack(new int[]{10, 20, 30}, new int[]{60, 100, 120}, 50), 240.0, 1e-9));
        eq("job sequencing", 60, BacktrackingGreedy.jobSequencing(new int[][]{{4, 20}, {1, 10}, {1, 40}, {1, 30}}));
        Map<Character, String> codes = BacktrackingGreedy.huffman("aaaabbc");
        int bits = 0; for (char c : "aaaabbc".toCharArray()) bits += codes.get(c).length();
        eq("Huffman optimal total bits", 10, bits);
        check("Huffman prefix-free", prefixFree(codes.values()));
        eq("optimal merge", 28, BacktrackingGreedy.optimalMerge(new int[]{2, 3, 4, 5}));
        eq("gas station", 3, BacktrackingGreedy.gasStation(new int[]{1, 2, 3, 4, 5}, new int[]{3, 4, 5, 1, 2}));
        check("jump game", BacktrackingGreedy.canJump(new int[]{2, 3, 1, 1, 4}) && !BacktrackingGreedy.canJump(new int[]{3, 2, 1, 0, 4}));
        eq("min platforms", 3, BacktrackingGreedy.minPlatforms(new int[]{900, 940, 950, 1100, 1500, 1800}, new int[]{910, 1200, 1120, 1130, 1900, 2000}));
        eq("min arrows", 2, BacktrackingGreedy.minArrows(new int[][]{{10, 16}, {2, 8}, {1, 6}, {7, 12}}));
        eq("meeting rooms", 2, BacktrackingGreedy.meetingRooms(new int[][]{{0, 30}, {5, 10}, {15, 20}}));
        eq("task scheduler", 8, BacktrackingGreedy.taskScheduler("AAABBB".toCharArray(), 2));
        eq("greedy coins (25+10+5+1)", 4, BacktrackingGreedy.greedyCoins(new int[]{25, 10, 5, 1}, 41));
    }
    static boolean prefixFree(Collection<String> codes) {
        for (String a : codes) for (String b : codes) if (a != b && b.startsWith(a)) return false;
        return true;
    }

    // -------------------------------------------------------------------- Math
    static void math() {
        section("Bits, number theory, combinatorics, numerics, geometry");
        eq("set/clear/toggle/check", L(5, 1, 7, 1), L(MathBitsGeometry.setBit(1, 2), MathBitsGeometry.clearBit(5, 2), MathBitsGeometry.toggleBit(5, 1), MathBitsGeometry.checkBit(5, 2) ? 1 : 0));
        eq("count set bits", 3, MathBitsGeometry.countSetBits(0b10110));
        check("power of two", MathBitsGeometry.isPowerOfTwo(64) && !MathBitsGeometry.isPowerOfTwo(66));
        eq("reverse bits", Integer.MIN_VALUE, MathBitsGeometry.reverseBits(1));
        eq("gray code", L(0, 1, 3, 2), L(MathBitsGeometry.grayCode(0), MathBitsGeometry.grayCode(1), MathBitsGeometry.grayCode(2), MathBitsGeometry.grayCode(3)));
        eq("single number", 4, MathBitsGeometry.singleNumber(new int[]{2, 2, 1, 1, 4}));
        eq("subsets by mask", 16, MathBitsGeometry.subsetsByMask(new int[]{1, 2, 3, 4}).size());
        MathBitsGeometry.XorBasis xb = new MathBitsGeometry.XorBasis();
        for (int x : new int[]{3, 10, 5, 25, 2, 8}) xb.insert(x);
        eq("XOR basis max", 31, xb.maxXor());

        eq("gcd/lcm", L(6L, 36L), L(MathBitsGeometry.gcd(48, 18), MathBitsGeometry.lcm(12, 18)));
        long[] eg = MathBitsGeometry.extendedGcd(30, 18);
        eq("extended gcd (a*x+b*y=g)", 6L, 30 * eg[1] + 18 * eg[2]);
        eq("mod pow", 24L, MathBitsGeometry.modPow(2, 10, 1000));
        eq("mod inverse", 4L, MathBitsGeometry.modInverse(3, 11));
        eq("CRT", 23L, MathBitsGeometry.crt(new long[]{2, 3, 2}, new long[]{3, 5, 7}));
        eq("Euler totient", 12L, MathBitsGeometry.eulerTotient(36));
        eq("prime factors", L(2L, 2L, 3L, 5L), MathBitsGeometry.primeFactors(60));
        int pc = 0; for (boolean b : MathBitsGeometry.sieve(50)) if (b) pc++;
        eq("sieve: primes <= 50", 15, pc);
        int[] spf = MathBitsGeometry.linearSieveSpf(100);
        eq("linear sieve spf", L(2, 3, 7), L(spf[64], spf[27], spf[91]));
        eq("segmented sieve", L(101L, 103L, 107L, 109L), MathBitsGeometry.segmentedSieve(100, 110));
        check("Miller-Rabin", MathBitsGeometry.isPrime(1_000_000_007L) && !MathBitsGeometry.isPrime(1_000_000_007L * 3) && MathBitsGeometry.isPrime(2305843009213693951L));
        long f = MathBitsGeometry.pollardRho(10403); // 101 * 103
        check("Pollard rho", f == 101 || f == 103);
        eq("divisors", L(1L, 2L, 3L, 4L, 6L, 12L), MathBitsGeometry.divisors(12));
        int[] mu = MathBitsGeometry.mobius(12);
        eq("mobius", L(1, -1, -1, 0, -1, 0), L(mu[1], mu[2], mu[3], mu[4], mu[5], mu[12]));

        eq("pascal", 10L, MathBitsGeometry.pascal(5)[5][2]);
        eq("nCr mod", 10L, MathBitsGeometry.nCrMod(5, 2, 1_000_000_007L));
        eq("catalan", 42L, MathBitsGeometry.catalan(5));
        eq("derangements", 44L, MathBitsGeometry.derangements(5));
        eq("stars and bars", 21L, MathBitsGeometry.starsAndBars(5, 3));
        eq("factorial", 120L, MathBitsGeometry.factorial(5));
        eq("fib matrix", 55L, MathBitsGeometry.fibMatrix(10, 1_000_000_007L));
        check("newton sqrt", near(MathBitsGeometry.newtonSqrt(2), Math.sqrt(2), 1e-12));
        double[] sol = MathBitsGeometry.gaussianSolve(new double[][]{{2, 1, -1}, {-3, -1, 2}, {-2, 1, 2}}, new double[]{8, -11, -3});
        check("gaussian elimination", near(sol[0], 2, 1e-9) && near(sol[1], 3, 1e-9) && near(sol[2], -1, 1e-9));
        check("integrate x^2 on [0,3]", near(MathBitsGeometry.integrate(x -> x * x, 0, 3, 3000), 9.0, 1e-3));
        eq("FFT polynomial multiply", new long[]{3, 8, 8, 8}, MathBitsGeometry.polyMultiplyFft(new long[]{1, 2}, new long[]{3, 2, 4}));

        MathBitsGeometry.Pt A = new MathBitsGeometry.Pt(0, 0), B = new MathBitsGeometry.Pt(4, 0), C = new MathBitsGeometry.Pt(4, 3), D = new MathBitsGeometry.Pt(0, 3);
        eq("orientation", L(1, -1, 0), L(MathBitsGeometry.orientation(A, B, C), MathBitsGeometry.orientation(A, C, B), MathBitsGeometry.orientation(A, B, new MathBitsGeometry.Pt(8, 0))));
        eq("dot", 0L, MathBitsGeometry.dot(new MathBitsGeometry.Pt(1, 0), new MathBitsGeometry.Pt(0, 5)));
        check("distance", near(MathBitsGeometry.distance(A, C), 5.0, 1e-9));
        check("point-line distance", near(MathBitsGeometry.pointLineDistance(C, A, B), 3.0, 1e-9));
        check("segments intersect", MathBitsGeometry.segmentsIntersect(A, C, B, D) && !MathBitsGeometry.segmentsIntersect(A, B, D, C));
        MathBitsGeometry.Pt[] sqr = {A, B, C, D};
        check("polygon area (shoelace)", near(MathBitsGeometry.polygonArea(sqr), 12.0, 1e-9));
        check("point in polygon", MathBitsGeometry.pointInPolygon(sqr, 2, 1) && !MathBitsGeometry.pointInPolygon(sqr, 5, 1));
        List<MathBitsGeometry.Pt> pts = new ArrayList<>(L(A, B, C, D, new MathBitsGeometry.Pt(2, 1), new MathBitsGeometry.Pt(1, 2), new MathBitsGeometry.Pt(2, 0)));
        eq("convex hull size", 4, MathBitsGeometry.convexHull(pts).size());
        MathBitsGeometry.Pt[] cp = {new MathBitsGeometry.Pt(0, 0), new MathBitsGeometry.Pt(10, 10), new MathBitsGeometry.Pt(3, 4), new MathBitsGeometry.Pt(7, 7), new MathBitsGeometry.Pt(3, 5), new MathBitsGeometry.Pt(20, 1)};
        check("closest pair", near(MathBitsGeometry.closestPair(cp), 1.0, 1e-9));
    }

    // ---------------------------------------------------------------- Advanced
    static void advanced() {
        section("Advanced structures and techniques");
        Advanced.MerkleTree m1 = new Advanced.MerkleTree(L("a", "b", "c", "d"));
        Advanced.MerkleTree m2 = new Advanced.MerkleTree(L("a", "b", "c", "d"));
        Advanced.MerkleTree m3 = new Advanced.MerkleTree(L("a", "b", "X", "d"));
        check("Merkle root deterministic", m1.root().equals(m2.root()));
        check("Merkle detects change", !m1.root().equals(m3.root()));

        Advanced.KdTree kd = new Advanced.KdTree();
        for (double[] p : new double[][]{{2, 3}, {5, 4}, {9, 6}, {4, 7}, {8, 1}, {7, 2}}) kd.insert(p[0], p[1]);
        double[] nn = kd.nearest(9, 2);
        eq("KD-tree nearest", L(8.0, 1.0), L(nn[0], nn[1]));
        Advanced.QuadTree qt = new Advanced.QuadTree(0, 0, 100, 2);
        for (int i = 0; i < 50; i++) qt.insert(i * 2 % 100, i * 3 % 100);
        eq("Quadtree count all", 50, qt.count(0, 0, 99.9, 99.9));
        int brute = 0; for (int i = 0; i < 50; i++) { int x = i * 2 % 100, y = i * 3 % 100; if (x >= 10 && x <= 40 && y >= 10 && y <= 40) brute++; }
        eq("Quadtree range count", brute, qt.count(10, 10, 40, 40));

        Advanced.RollbackDSU rd = new Advanced.RollbackDSU(4);
        rd.union(0, 1); rd.union(2, 3); rd.union(1, 2);
        check("rollback DSU joined", rd.connected(0, 3));
        rd.rollback();
        check("rollback DSU undone", !rd.connected(0, 3) && rd.connected(0, 1));
        Advanced.WeightedDSU wd = new Advanced.WeightedDSU(4);
        wd.union(0, 1, 5); wd.union(1, 2, 3);
        eq("weighted DSU", 8L, wd.difference(0, 2));

        eq("Mo's algorithm", new int[]{2, 4, 2, 1}, Advanced.distinctInRanges(new int[]{1, 2, 1, 3, 2, 2, 4}, new int[][]{{0, 2}, {0, 6}, {3, 5}, {4, 4}}));
        Advanced.SqrtDecomposition sq = new Advanced.SqrtDecomposition(new int[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10});
        sq.update(4, 50);
        eq("sqrt decomposition", 75L, sq.sum(3, 7)); // 4+50+6+7+8
        Advanced.ConvexHullTrick cht = new Advanced.ConvexHullTrick();
        cht.addLine(3, 0); cht.addLine(2, 4); cht.addLine(1, 9); cht.addLine(0, 15);
        eq("convex hull trick", L(0L, 3L, 12L, 15L), L(cht.query(0), cht.query(1), cht.query(4), cht.query(100)));
        Graphs.Graph t = new Graphs.Graph(6, false);
        t.addEdge(0, 1); t.addEdge(0, 2); t.addEdge(1, 3); t.addEdge(1, 4); t.addEdge(2, 5);
        Advanced.EulerTour et = new Advanced.EulerTour(t, 0);
        check("Euler tour ancestor", et.isAncestor(0, 5) && et.isAncestor(1, 4) && !et.isAncestor(1, 5));
        eq("subtree sizes", new int[]{6, 3, 2, 1, 1, 1}, Advanced.subtreeSizes(t, 0));
        eq("tree diameter", 4, Advanced.treeDiameter(t));
        eq("centroid", 0, Advanced.centroid(t));
        int[][] ke = {{0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 4}, {4, 5}, {5, 3}}; // two triangles joined by one edge
        eq("Karger min cut", 1, Advanced.kargerMinCut(6, ke, 200, new Random(9)));
        eq("hill climbing", 7, Advanced.hillClimb(x -> -(x - 7) * (x - 7), 0, 20, new Random(3)));
        check("simulated annealing finds minimum", near(Advanced.simulatedAnnealing(x -> (x - 3) * (x - 3), 20, 1), 3, 0.3));
        int[][] vcEdges = {{0, 1}, {1, 2}, {2, 3}};
        Set<Integer> vc = Advanced.vertexCoverApprox(vcEdges);
        boolean covers = true; for (int[] e : vcEdges) covers &= vc.contains(e[0]) || vc.contains(e[1]);
        check("vertex cover approx valid and <= 2*optimal", covers && vc.size() <= 4);
        List<Integer> sc = Advanced.setCoverGreedy(new HashSet<>(L(1, 2, 3, 4, 5)), L(new HashSet<>(L(1, 2, 3)), new HashSet<>(L(2, 4)), new HashSet<>(L(4, 5))));
        eq("set cover greedy", 2, sc.size());
    }
}
