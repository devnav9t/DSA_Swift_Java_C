import Foundation

// Self-contained test runner (no XCTest needed).
//
// Compile + run from the repository root (PowerShell / bash):
//   swiftc -O Swift/*.swift Test/DSATests.swift -o dsa_swift_tests
//   ./dsa_swift_tests
//
// (The test file uses @main, so it is compiled together with the Swift/ sources.)

final class Tally {
    var passed = 0, failed = 0
    func check(_ name: String, _ ok: Bool) {
        if ok { passed += 1 } else { failed += 1; print("FAIL: \(name)") }
    }
    func eq<T: Equatable>(_ name: String, _ expected: T, _ actual: T) {
        if expected == actual { passed += 1 } else { failed += 1; print("FAIL: \(name)  expected=\(expected)  actual=\(actual)") }
    }
}
let t = Tally()
func check(_ n: String, _ ok: Bool) { t.check(n, ok) }
func eq<T: Equatable>(_ n: String, _ e: T, _ a: T) { t.eq(n, e, a) }
func near(_ a: Double, _ b: Double, _ eps: Double) -> Bool { abs(a - b) <= eps }
func section(_ s: String) { print("== \(s)") }

@main
struct DSATests {
    static func main() {
        linear(); hashing(); trees(); heaps(); graphs(); sorting(); strings(); dp()
        backtracking(); greedy(); math(); advanced()
        print()
        print("Swift tests: \(t.passed) passed, \(t.failed) failed")
        if t.failed > 0 { exit(1) }
    }

    // ------------------------------------------------------------------ Linear
    static func linear() {
        section("Arrays, lists, stacks, queues, caches")
        var da = DynamicArray()
        for i in 1...5 { da.add(i) }
        da.insert(99, at: 0); da.remove(at: 3)
        eq("DynamicArray", [99, 1, 2, 4, 5], da.toArray)

        var rb = RingBuffer(capacity: 3)
        _ = rb.offer(1); _ = rb.offer(2); _ = rb.offer(3)
        check("RingBuffer full rejects", !rb.offer(4))
        _ = rb.poll(); _ = rb.offer(4)
        eq("RingBuffer wraps", 2, rb.poll())

        var ba = BitArray(130)
        ba.set(0); ba.set(64); ba.set(129); ba.clear(0)
        check("BitArray", !ba.get(0) && ba.get(64) && ba.get(129) && ba.count == 2)

        var sm = SparseMatrix(rows: 1000, cols: 1000)
        sm.set(5, 7, 42); sm.set(999, 999, 1); sm.set(5, 7, 0)
        eq("SparseMatrix", 1, sm.nonZeroCount)

        let sl = SinglyLinkedList()
        sl.addLast(1); sl.addLast(2); sl.addLast(3); sl.addFirst(0)
        sl.remove(2)
        eq("SLL ops", [0, 1, 3], sl.toArray)
        sl.reverse()
        eq("SLL reverse", [3, 1, 0], sl.toArray)
        eq("SLL middle", 1, sl.middle()?.val ?? -1)
        let a = ListNode(1), b = ListNode(2)
        a.next = b; b.next = a
        check("cycle detected", SinglyLinkedList.hasCycle(a))
        check("no cycle", !SinglyLinkedList.hasCycle(sl.head))

        let dl = DoublyLinkedList()
        dl.addLast(1); dl.addLast(2); dl.addFirst(0)
        eq("DLL forward", [0, 1, 2], dl.toArray)
        eq("DLL backward", [2, 1, 0], dl.toArrayReversed)
        eq("DLL removeLast", 2, dl.removeLast() ?? -1)

        let sk = SkipList()
        for i in stride(from: 0, to: 200, by: 2) { sk.insert(i) }
        check("SkipList contains", sk.contains(100) && !sk.contains(101))
        let removedOnce = sk.remove(100), removedTwice = sk.remove(100)
        check("SkipList remove", !sk.contains(100) && removedOnce && !removedTwice)

        var st = ArrayStack()
        for i in 0..<10 { st.push(i) }
        eq("ArrayStack LIFO", 9, st.pop() ?? -1)
        var ls = LinkedStack()
        ls.push(1); ls.push(2)
        eq("LinkedStack", 2, ls.pop() ?? -1)
        var ms = MinStack()
        ms.push(5); ms.push(2); ms.push(8)
        eq("MinStack min", 2, ms.min ?? -1)
        _ = ms.pop(); _ = ms.pop()
        eq("MinStack min after pops", 5, ms.min ?? -1)
        let p1 = PersistentStack.push(1, onto: nil), p2 = p1.pushed(2), p3 = p1.pushed(3)
        check("PersistentStack versions", p2.value == 2 && p3.value == 3 && p1.value == 1 && p2.popped() === p1)
        eq("nextGreater", [5, 7, 7, -1], nextGreaterElements([4, 5, 2, 7]))
        check("balanced brackets", balancedBrackets("{[()]}") && !balancedBrackets("([)]") && !balancedBrackets("(("))

        var tq = TwoStackQueue()
        tq.enqueue(1); tq.enqueue(2)
        let f = tq.dequeue() ?? -1
        tq.enqueue(3)
        eq("TwoStackQueue", [1, 2, 3], [f, tq.dequeue() ?? -1, tq.dequeue() ?? -1])
        let lq = LinkedQueue()
        lq.enqueue(7); lq.enqueue(8)
        eq("LinkedQueue", 7, lq.dequeue() ?? -1)
        var dq = CircularDeque()
        for i in 0..<10 { if i % 2 == 0 { dq.addLast(i) } else { dq.addFirst(i) } }
        eq("Deque ends", [9, 8], [dq.first ?? -1, dq.last ?? -1])
        eq("Sliding window max", [3, 3, 5, 5, 6, 7], slidingWindowMax([1, 3, -1, -3, 5, 3, 6, 7], 3))

        let lru = LRUCache(capacity: 2)
        lru.put(1, 1); lru.put(2, 2); _ = lru.get(1); lru.put(3, 3)
        check("LRU evicts least recent", lru.get(2) == nil)
        eq("LRU keeps recent", 1, lru.get(1) ?? -1)
    }

    // ----------------------------------------------------------------- Hashing
    static func hashing() {
        section("Hash structures")
        var cm = ChainedHashMap()
        for i in 0..<1000 { cm.put(i, i * i) }
        cm.put(5, -1); cm.remove(6)
        check("ChainedHashMap", cm.get(5) == -1 && cm.get(6) == nil && cm.get(999) == 998001 && cm.count == 999)
        var lp = LinearProbingMap()
        for i in 0..<1000 { lp.put(i, i + 1) }
        for i in stride(from: 0, to: 1000, by: 2) { lp.remove(i) }
        check("LinearProbingMap", lp.get(2) == nil && lp.get(3) == 4 && lp.count == 500)
        lp.put(2, 77)
        check("LinearProbing reinsert after tombstone", lp.get(2) == 77 && lp.count == 501)

        eq("frequencyMap", 3, frequencyMap([1, 2, 2, 3, 3, 3])[3] ?? 0)

        var bf = BloomFilter(bits: 10000, hashes: 4)
        for i in 0..<500 { bf.add(i) }
        var allIn = true
        for i in 0..<500 { allIn = allIn && bf.mightContain(i) }
        var falsePos = 0
        for i in 1000..<2000 where bf.mightContain(i) { falsePos += 1 }
        check("Bloom no false negatives", allIn)
        check("Bloom low false positives", falsePos < 50)
        var cb = CountingBloomFilter(size: 5000, hashes: 3)
        cb.add(42); check("CountingBloom add", cb.mightContain(42)); cb.remove(42)
        check("CountingBloom remove", !cb.mightContain(42))

        var cms = CountMinSketch(width: 2000, depth: 5)
        for _ in 0..<100 { cms.add(7, count: 1) }
        for i in 0..<1000 { cms.add(1000 + i, count: 1) }
        check("CountMin never under-counts", cms.estimate(7) >= 100 && cms.estimate(7) < 130)

        var hll = HyperLogLog(precision: 12)
        for i in 0..<20000 { hll.add(i) }
        check("HyperLogLog within 10%", near(hll.estimate(), 20000, 2000))

        let s1 = Array(0..<500), s2 = Array(250..<750)       // Jaccard = 250/750 = 0.333
        let sim = minHashSimilarity(minHashSignature(s1, numHashes: 256), minHashSignature(s2, numHashes: 256))
        check("MinHash ~ 1/3", near(sim, 1.0 / 3, 0.1))

        var ring = ConsistentHashRing(replicas: 50)
        ring.addNode("A"); ring.addNode("B"); ring.addNode("C")
        var before: [String: String] = [:]
        for i in 0..<300 { before["k\(i)"] = ring.nodeFor("k\(i)") }
        ring.removeNode("C")
        var moved = 0, noneOnC = true
        for (k, v) in before {
            let now = ring.nodeFor(k)
            if v != "C" && v != now { moved += 1 }
            if now == "C" { noneOnC = false }
        }
        eq("consistent hashing: only C's keys move", 0, moved)
        check("consistent hashing: nothing left on C", noneOnC)
    }

    // ------------------------------------------------------------------ Trees
    static func sample() -> TreeNode {   // 1:(2:(4,5), 3:(nil,6))
        TreeNode(1, TreeNode(2, TreeNode(4), TreeNode(5)), TreeNode(3, nil, TreeNode(6)))
    }
    static func trees() {
        section("Trees")
        let tr = sample()
        eq("preorder", [1, 2, 4, 5, 3, 6], preorder(tr))
        eq("inorder", [4, 2, 5, 1, 3, 6], inorder(tr))
        eq("postorder", [4, 5, 2, 6, 3, 1], postorder(tr))
        eq("inorder iterative", inorder(tr), inorderIterative(tr))
        eq("morris", inorder(tr), morrisInorder(tr))
        eq("level order", [[1], [2, 3], [4, 5, 6]], levelOrder(tr))
        eq("zigzag", [[1], [3, 2], [4, 5, 6]], zigzagLevelOrder(tr))
        eq("height", 3, height(tr))
        eq("diameter", 4, diameter(tr))
        check("symmetric", isSymmetric(TreeNode(1, TreeNode(2), TreeNode(2))) && !isSymmetric(tr))
        check("path sum", hasPathSum(tr, 7) && !hasPathSum(tr, 100))
        eq("max path sum", 17, maxPathSum(tr))
        eq("serialize round-trip", serialize(tr), serialize(deserialize(serialize(tr))))
        let rebuilt = buildFromPreIn([1, 2, 4, 5, 3, 6], [4, 2, 5, 1, 3, 6])
        check("build from pre+in", isSameTree(tr, rebuilt))
        check("subtree", isSubtree(tr, TreeNode(2, TreeNode(4), TreeNode(5))))
        eq("LCA", 2, lca(tr, 4, 5)?.val ?? -1)
        eq("invert", [6, 3, 1, 5, 2, 4], inorder(invert(sample())))

        let bst = BST()
        for v in [50, 30, 70, 20, 40, 60, 80] { bst.insert(v) }
        eq("BST inorder sorted", [20, 30, 40, 50, 60, 70, 80], inorder(bst.root))
        check("BST contains", bst.contains(60) && !bst.contains(65))
        eq("BST min/max", [20, 80], [bst.min ?? -1, bst.max ?? -1])
        eq("BST successor", 60, bst.successor(50) ?? -1)
        eq("BST predecessor", 40, bst.predecessor(50) ?? -1)
        eq("BST kth", 40, bst.kthSmallest(3) ?? -1)
        eq("BST range", [40, 50, 60], bst.range(35, 65))
        eq("BST lca", 50, bst.lcaBST(30, 70)?.val ?? -1)
        check("isValidBST", isValidBST(bst.root) && !isValidBST(tr))
        bst.delete(50); bst.delete(20)
        eq("BST after deletes", [30, 40, 60, 70, 80], inorder(bst.root))
        eq("BST size", 5, bst.count)
        eq("sorted array -> BST height", 3, height(sortedArrayToBST([1, 2, 3, 4, 5, 6, 7], 0, 6)))

        let avl = AVLTree()
        for i in 1...1000 { avl.insert(i) }     // worst case for a plain BST
        check("AVL stays balanced", avl.isBalanced && avl.treeHeight <= 11)
        for i in stride(from: 1, through: 1000, by: 2) { avl.delete(i) }
        check("AVL delete keeps balance", avl.isBalanced && avl.contains(2) && !avl.contains(3))
        eq("AVL inorder size", 500, avl.inorderKeys.count)

        let tp = Treap()
        for i in 0..<500 { tp.insert(i) }
        for i in stride(from: 0, to: 500, by: 3) { tp.delete(i) }
        check("Treap contents", tp.contains(1) && !tp.contains(0) && tp.heapPropertyHolds)
        let tin = tp.inorderKeys
        var sorted = true
        for i in 1..<tin.count { sorted = sorted && tin[i - 1] < tin[i] }
        check("Treap sorted", sorted)

        let trie = Trie()
        for w in ["apple", "app", "apt", "bat"] { trie.insert(w) }
        check("Trie contains", trie.contains("app") && !trie.contains("ap") && trie.startsWith("ap"))
        eq("Trie prefix count", 3, trie.countPrefix("ap"))
        eq("Trie autocomplete", ["app", "apple", "apt"], trie.wordsWithPrefix("ap"))
        eq("max XOR pair", 28, maxXorPair([3, 10, 5, 25, 2, 8]))

        let arr = [1, 2, 3, 4, 5]
        let seg = SegmentTree(arr)
        eq("segment sum", 15, seg.rangeSum(0, 4))
        seg.rangeAdd(1, 3, 10)
        eq("segment lazy add", 39, seg.rangeSum(1, 3))
        var fw = FenwickTree(5)
        for i in 0..<5 { fw.add(i, arr[i]) }
        fw.add(2, 7)
        eq("Fenwick range", 16, fw.rangeSum(1, 3))
        let sp = SparseTable([5, 2, 4, 7, 1, 3])
        eq("SparseTable min", [2, 1, 4], [sp.min(0, 2), sp.min(0, 5), sp.min(2, 3)])

        var dsu = DSU(6)
        dsu.union(0, 1); dsu.union(1, 2); dsu.union(3, 4)
        check("DSU", dsu.connected(0, 2) && !dsu.connected(2, 3) && dsu.components == 3 && dsu.componentSize(0) == 3)
        check("DSU union same set returns false", !dsu.union(0, 2))

        // tree 0-(1,2); 1-(3,4); 2-(5)
        let bl = BinaryLiftingLCA(parent: [0, 0, 0, 1, 1, 2], depth: [0, 1, 1, 2, 2, 2])
        eq("binary lifting LCA", [1, 0, 0], [bl.lca(3, 4), bl.lca(3, 5), bl.lca(2, 4)])
    }

    // ------------------------------------------------------------------ Heaps
    static func heaps() {
        section("Heaps and priority queues")
        var h = Heap<Int>()
        for x in [5, 3, 8, 1, 9, 2] { h.push(x) }
        var out: [Int] = []
        while let x = h.pop() { out.append(x) }
        eq("MinHeap order", [1, 2, 3, 5, 8, 9], out)
        eq("heapify build", 1, Heap<Int>([9, 4, 7, 1, 8, 2]).peek ?? -1)
        var mh = Heap<Int>(maxFirst: true)
        mh.push(3); mh.push(10); mh.push(7)
        eq("MaxHeap", 10, mh.pop() ?? -1)
        let lh1 = LeftistHeap(), lh2 = LeftistHeap()
        for x in [5, 1, 9] { lh1.push(x) }
        for x in [4, 2, 8] { lh2.push(x) }
        lh1.mergeWith(lh2)
        eq("Leftist merge", [1, 2, 4], [lh1.pop() ?? -1, lh1.pop() ?? -1, lh1.pop() ?? -1])
        var pq = Heap<(Int, Int)>(before: { $0.0 < $1.0 })
        pq.push((5, 100)); pq.push((1, 200)); pq.push((3, 300))
        eq("priority queue", [200, 300, 100], [pq.pop()!.1, pq.pop()!.1, pq.pop()!.1])
        var a = [5, 2, 9, 1, 5, 6, 0, -3]
        heapSort(&a)
        eq("heapSort", [-3, 0, 1, 2, 5, 5, 6, 9], a)
        eq("kth largest", 5, kthLargest([3, 2, 1, 5, 6, 4], 2))
        eq("top K frequent", [1, 2], topKFrequent([1, 1, 1, 2, 2, 3], 2))
        eq("k-way merge", [1, 2, 3, 4, 5, 6, 7, 8, 9], kWayMerge([[1, 4, 7], [2, 5, 8], [3, 6, 9]]))
        var mf = MedianFinder()
        for x in [5, 15, 1, 3] { mf.add(x) }
        check("running median", near(mf.median, 4.0, 1e-9))
    }

    // ----------------------------------------------------------------- Graphs
    static func validTopo(_ g: Graph, _ order: [Int]) -> Bool {
        if order.count != g.n { return false }
        var pos = [Int](repeating: 0, count: g.n)
        for (i, v) in order.enumerated() { pos[v] = i }
        for e in g.edges where pos[e.from] > pos[e.to] { return false }
        return true
    }
    static func graphs() {
        section("Graphs")
        let g = Graph(6, directed: false)
        for e in [(0, 1), (0, 2), (1, 3), (2, 4), (3, 5), (4, 5)] { g.addEdge(e.0, e.1) }
        eq("BFS order", [0, 1, 2, 3, 4, 5], bfs(g, 0))
        eq("DFS recursive", [0, 1, 3, 5, 4, 2], dfsRecursive(g, 0))
        eq("DFS iterative == recursive", dfsRecursive(g, 0), dfsIterative(g, 0))
        eq("BFS distances", [0, 1, 1, 2, 2, 3], bfsDistances(g, 0))
        eq("multi-source BFS", [0, 1, 1, 1, 1, 0], multiSourceBfs(g, [0, 5]))
        eq("components", 1, connectedComponents(g))
        check("cycle undirected", hasCycleUndirected(g))
        let tree = Graph(4, directed: false); tree.addEdge(0, 1); tree.addEdge(1, 2); tree.addEdge(1, 3)
        check("no cycle in tree", !hasCycleUndirected(tree))
        check("bipartite", isBipartite(g))
        let tri = Graph(3, directed: false); tri.addEdge(0, 1); tri.addEdge(1, 2); tri.addEdge(2, 0)
        check("triangle not bipartite", !isBipartite(tri))

        let d = Graph(5, directed: true)
        d.addEdge(0, 1, 4); d.addEdge(0, 2, 1); d.addEdge(2, 1, 2); d.addEdge(1, 3, 1); d.addEdge(2, 3, 5); d.addEdge(3, 4, 3)
        eq("Dijkstra", [0, 3, 1, 4, 7], dijkstra(d, 0))
        eq("Dijkstra path", [0, 2, 1, 3, 4], shortestPath(d, 0, 4))
        eq("Bellman-Ford", [0, 3, 1, 4, 7], bellmanFord(d, 0) ?? [])
        eq("Floyd-Warshall", 7, floydWarshall(d)[0][4])
        eq("DAG shortest", [0, 3, 1, 4, 7], dagShortestPath(d, 0))
        check("directed: no cycle", !hasCycleDirected(d))
        let neg = Graph(3, directed: true); neg.addEdge(0, 1, 1); neg.addEdge(1, 2, -1); neg.addEdge(2, 0, -1)
        check("negative cycle found", bellmanFord(neg, 0) == nil)
        check("directed cycle", hasCycleDirected(neg))

        check("Kahn valid order", validTopo(d, topoSortKahn(d)))
        check("DFS topo valid order", validTopo(d, topoSortDfs(d)))
        check("Kahn detects cycle", topoSortKahn(neg).isEmpty)

        let w = Graph(4, directed: false)
        w.addEdge(0, 1, 1); w.addEdge(1, 2, 2); w.addEdge(2, 3, 3); w.addEdge(0, 3, 10); w.addEdge(0, 2, 4)
        eq("Kruskal MST", 6, kruskal(w))
        eq("Prim MST", 6, prim(w))

        let scc = Graph(5, directed: true)
        scc.addEdge(0, 1); scc.addEdge(1, 2); scc.addEdge(2, 0); scc.addEdge(1, 3); scc.addEdge(3, 4)
        let comp = kosarajuScc(scc)
        eq("SCC count", 3, sccCount(comp))
        check("SCC grouping", comp[0] == comp[1] && comp[1] == comp[2] && comp[3] != comp[0] && comp[3] != comp[4])

        let br = Graph(5, directed: false)
        br.addEdge(0, 1); br.addEdge(1, 2); br.addEdge(2, 0); br.addEdge(1, 3); br.addEdge(3, 4)
        eq("bridges count", 2, bridges(br).count)
        eq("articulation points", Set([1, 3]), articulationPoints(br))

        var cap = Array(repeating: Array(repeating: 0, count: 6), count: 6)
        cap[0][1] = 16; cap[0][2] = 13; cap[1][2] = 10; cap[2][1] = 4; cap[1][3] = 12; cap[3][2] = 9
        cap[2][4] = 14; cap[4][3] = 7; cap[3][5] = 20; cap[4][5] = 4
        eq("max flow (CLRS example)", 23, maxFlow(cap, 0, 5))
        eq("bipartite matching", 3, bipartiteMatching([[0, 1], [0], [1, 2]], rightSize: 3))

        let eu = Graph(4, directed: false)   // a square with one diagonal -> exactly two odd vertices
        eu.addEdge(0, 1); eu.addEdge(1, 2); eu.addEdge(2, 3); eu.addEdge(3, 0); eu.addEdge(0, 2)
        eq("Euler path vertices (edges+1)", 6, eulerianPath(eu).count)
        let star = Graph(4, directed: false); star.addEdge(0, 1); star.addEdge(0, 2); star.addEdge(0, 3)
        check("no Euler path in star", eulerianPath(star).isEmpty)

        let col = greedyColoring(g)
        var ok = true
        for e in g.edges where col[e.from] == col[e.to] { ok = false }
        check("greedy colouring proper", ok)
        let tc = transitiveClosure(scc)
        check("transitive closure", tc[0][4] && !tc[4][0])

        eq("islands", 3, countIslands([[1, 1, 0, 0], [0, 1, 0, 1], [0, 0, 0, 1], [1, 0, 0, 1]]))
        var fg = [[1, 1, 0], [1, 0, 0], [1, 1, 1]]
        eq("flood fill size", 6, floodFill(&fg, 0, 0, 5))
        let maze = [[0, 0, 0, 0], [1, 1, 0, 1], [0, 0, 0, 0], [0, 1, 1, 0]]
        eq("A* length", 6, aStarGrid(maze, 0, 0, 3, 3))
        eq("A* blocked", -1, aStarGrid([[0, 1], [1, 0]], 0, 0, 1, 1))
        let zb = Graph(4, directed: true)
        zb.addEdge(0, 1, 0); zb.addEdge(1, 2, 1); zb.addEdge(0, 2, 1); zb.addEdge(2, 3, 0)
        eq("0-1 BFS", [0, 0, 1, 1], zeroOneBfs(zb, 0))
    }

    // --------------------------------------------------------------- Sorting
    static func sorting() {
        section("Searching, sorting, array algorithms")
        let sorted = [1, 3, 5, 7, 9, 11, 13]
        eq("linear", 2, linearSearch(sorted, 5))
        eq("binary", 4, binarySearch(sorted, 9))
        eq("binary recursive", 6, binarySearchRecursive(sorted, 13, 0, 6))
        eq("binary miss", -1, binarySearch(sorted, 4))
        eq("jump", 5, jumpSearch(sorted, 11))
        eq("interpolation", 3, interpolationSearch(sorted, 7))
        eq("exponential", 1, exponentialSearch(sorted, 3))
        let dups = [1, 2, 2, 2, 3, 5]
        eq("lower/upper bound", [1, 4], [lowerBound(dups, 2), upperBound(dups, 2)])
        eq("first/last occurrence", [1, 3], [firstOccurrence(dups, 2), lastOccurrence(dups, 2)])
        eq("rotated search", 4, searchRotated([4, 5, 6, 7, 0, 1, 2], 0))
        check("matrix search", searchMatrix([[1, 4, 7], [2, 5, 8], [3, 6, 9]], 5) && !searchMatrix([[1, 4], [2, 5]], 3))
        eq("ternary peak", 3, ternarySearchMaxIndex([1, 3, 7, 9, 6, 2]))
        eq("bitonic peak", 3, bitonicPeak([1, 3, 7, 9, 6, 2]))
        eq("intSqrt", 46340, intSqrt(2147395600))
        eq("firstTrue (binary search on answer)", 37, firstTrue(0, 1000) { $0 * $0 >= 1369 })
        eq("quickselect (3rd smallest)", 7, quickselect([7, 10, 4, 3, 20, 15], 2))

        var rng = SeededRNG(seed: 11)
        let base = (0..<300).map { _ in Int.random(in: -1000..<1000, using: &rng) }
        let expect = base.sorted()
        let algos: [(String, (inout [Int]) -> Void)] = [
            ("bubble", bubbleSort), ("selection", selectionSort), ("insertion", insertionSort),
            ("gnome", gnomeSort), ("comb", combSort), ("cocktail", cocktailSort), ("shell", shellSort),
            ("cycle", cycleSort), ("merge", mergeSort), ("quick", quickSort), ("heap", heapSort),
            ("tree", treeSort), ("intro", introSort),
        ]
        for (name, fn) in algos { var a = base; fn(&a); eq("\(name) sort", expect, a) }
        var empty: [Int] = []; mergeSort(&empty); quickSort(&empty)
        var one = [5]; quickSort(&one); introSort(&one)
        eq("sort trivial sizes", 5, one[0])
        let nonNeg = (0..<300).map { _ in Int.random(in: 0..<1000, using: &rng) }
        let nn = nonNeg.sorted()
        var c1 = nonNeg; countingSort(&c1, maxValue: 999); eq("counting sort", nn, c1)
        var c2 = nonNeg; radixSort(&c2); eq("radix sort", nn, c2)
        var c3 = nonNeg; pigeonholeSort(&c3); eq("pigeonhole sort", nn, c3)
        var ds = [0.42, 0.32, 0.23, 0.52, 0.25, 0.47, 0.51]
        bucketSort(&ds)
        eq("bucket sort", [0.23, 0.25, 0.32, 0.42, 0.47, 0.51, 0.52], ds)
        var bi = [7, 3, 1, 8, 6, 2, 5, 4]; bitonicSort(&bi)
        eq("bitonic sort", [1, 2, 3, 4, 5, 6, 7, 8], bi)
        var strs = ["pear", "fig", "apple", "kiwi", "date"]; sortStringsByLength(&strs)
        eq("comparator sort", ["fig", "date", "kiwi", "pear", "apple"], strs)

        var rev = [1, 2, 3, 4]; reverseInPlace(&rev); eq("reverse", [4, 3, 2, 1], rev)
        var flag = [2, 0, 1, 2, 1, 0]; dutchFlag(&flag); eq("dutch flag", [0, 0, 1, 1, 2, 2], flag)
        var cyc = [3, 1, 5, 4, 2]; cyclicSort(&cyc); eq("cyclic sort", [1, 2, 3, 4, 5], cyc)
        eq("first missing positive", [2, 3, 1], [firstMissingPositive([3, 4, -1, 1]), firstMissingPositive([1, 2, 0]), firstMissingPositive([7, 8])])
        eq("prefix range sum", 18, rangeSum(prefixSum([2, 4, 6, 8]), 1, 3))
        eq("prefix xor", [0, 1, 3, 0], prefixXor([1, 2, 3]))
        eq("difference array", [0, 5, 5, 8, 0, 0], applyRangeUpdates(6, [(1, 3, 5), (3, 4, 3), (4, 4, -3)]))
        let p2 = prefixSum2D([[1, 2, 3], [4, 5, 6], [7, 8, 9]])
        eq("2D prefix sum", 28, rectSum(p2, 1, 1, 2, 2))
        eq("kadane", 6, kadane([-2, 1, -3, 4, -1, 2, 1, -5, 4]))
        eq("compress", [2, 0, 1, 2], compress([100, 5, 20, 100]))
        let ts = twoSumSorted([2, 3, 5, 9], 11)
        eq("two-sum sorted", [0, 3], [ts?.0 ?? -1, ts?.1 ?? -1])
        eq("merge sorted", [1, 2, 3, 4, 5, 6], mergeSorted([1, 3, 5], [2, 4, 6]))
        eq("max overlap", 3, maxOverlap([(1, 4), (2, 5), (3, 6), (7, 8)]))
        var sh = [1, 2, 3, 4, 5, 6]; var r2 = SeededRNG(seed: 2); fisherYates(&sh, &r2)
        sh.sort()
        eq("shuffle is a permutation", [1, 2, 3, 4, 5, 6], sh)
        var r3 = SeededRNG(seed: 5)
        eq("reservoir size", 4, reservoirSample(Array(1...10), 4, &r3).count)
    }

    // ---------------------------------------------------------------- Strings
    static func strings() {
        section("Strings")
        check("anagram", isAnagram("listen", "silent") && !isAnagram("abc", "abd"))
        check("palindrome", isPalindrome("racecar") && !isPalindrome("abca"))
        eq("reverse", "dcba", reverseString("abcd"))
        let text = "abracadabra"
        eq("naive", [0, 7], naiveSearch(text, "abra"))
        eq("KMP", [0, 7], kmpSearch(text, "abra"))
        eq("Rabin-Karp", [0, 7], rabinKarp(text, "abra"))
        eq("Z search", [0, 7], zSearch(text, "abra"))
        eq("Horspool", [0, 7], horspool(text, "abra"))
        eq("KMP overlapping matches", [0, 1, 2, 3, 4], kmpSearch("aaaaaa", "aa"))
        eq("prefix function", [0, 1, 0, 1, 2, 3], prefixFunction("aabaab"))
        eq("Z function", [0, 1, 0, 3, 1, 0], zFunction("aabaab"))
        eq("Aho-Corasick", Set(["she@1", "he@2", "hers@2"]), Set(ahoCorasick("ushers", ["he", "she", "his", "hers"])))
        eq("Manacher", "racecar", longestPalindrome("xxracecaryy"))
        let sa = suffixArray("banana")
        eq("suffix array", [5, 3, 1, 0, 4, 2], sa)
        eq("LCP array", [0, 1, 3, 0, 0, 2], lcpArray("banana", sa))
        eq("longest repeated substring", "ana", longestRepeatedSubstring("banana"))
        eq("longest common substring", "abc", longestCommonSubstring("xabcy", "zabcw"))
        eq("Lyndon factorization", ["b", "an", "an", "a"], lyndonFactorization("banana"))
        let bw = bwt("banana")
        eq("BWT", "annb$aa", bw)
        eq("inverse BWT", "banana", inverseBwt(bw))
        eq("RLE", "a3b2c1", rle("aaabbc"))
        check("wildcard", wildcardMatch("adceb", "*a*b") && !wildcardMatch("acdcb", "a*c?b") && wildcardMatch("cb", "?b"))

        var gb = GapBuffer()
        for c in "hello" { gb.insert(c) }
        gb.moveCursor(2); gb.insert("X"); gb.moveCursor(6); gb.insert("!")
        eq("GapBuffer", "heXllo!", gb.text)
        let rope = Rope.concat(Rope("Hello, "), Rope("World"))
        check("Rope", rope.string == "Hello, World" && rope.length == 12 && rope.charAt(7) == "W")
        let pt = PieceTable("Hello World")
        pt.insert(5, ","); pt.insert(0, ">> ")
        eq("PieceTable", ">> Hello, World", pt.text)
        let sv = StringView("0123456789", 3, 7)
        check("StringView", sv.string == "3456" && sv.length == 4 && sv.charAt(0) == "3" && sv.sub(1, 3).string == "45")
    }

    // -------------------------------------------------------------------- DP
    static func dp() {
        section("Dynamic programming")
        var memo: [Int: Int] = [:]
        eq("fib memo", 55, fibMemo(10, &memo))
        eq("fib tab", 12586269025, fibTab(50))
        eq("climb stairs", 8, climbStairs(5))
        eq("house robber", 12, houseRobber([2, 7, 9, 3, 1]))
        eq("min cost stairs", 15, minCostClimbingStairs([10, 15, 20]))
        eq("decode ways", 3, decodeWays("226"))
        eq("max product subarray", 6, maxProductSubarray([2, 3, -2, 4]))
        eq("unique paths", 28, uniquePaths(3, 7))
        eq("unique paths obstacles", 2, uniquePathsWithObstacles([[0, 0, 0], [0, 1, 0], [0, 0, 0]]))
        eq("min path sum", 7, minPathSum([[1, 3, 1], [1, 5, 1], [4, 2, 1]]))
        eq("min falling path", 13, minFallingPathSum([[2, 1, 3], [6, 5, 4], [7, 8, 9]]))
        eq("0/1 knapsack", 220, knapsack01([10, 20, 30], [60, 100, 120], 50))
        eq("unbounded knapsack", 80, unboundedKnapsack([1, 3, 4], [10, 40, 50], 6))
        check("subset sum", subsetSum([3, 34, 4, 12, 5, 2], 9) && !subsetSum([3, 34, 4], 8))
        check("equal partition", equalPartition([1, 5, 11, 5]) && !equalPartition([1, 2, 3, 5]))
        eq("target sum", 5, targetSum([1, 1, 1, 1, 1], 3))
        eq("coin change min", 3, coinChangeMin([1, 2, 5], 11))
        eq("coin change impossible", -1, coinChangeMin([2], 3))
        eq("coin change ways", 4, coinChangeWays([1, 2, 5], 5))
        eq("rod cutting", 22, rodCutting([1, 5, 8, 9, 10, 17, 17, 20], 8))
        eq("LIS", 4, lis([10, 9, 2, 5, 3, 7, 101, 18]))
        eq("LCS", 4, lcs("AGGTAB", "GXTXAYB"))
        eq("LCS string", "GTAB", lcsString("AGGTAB", "GXTXAYB"))
        eq("longest palindromic subsequence", 4, longestPalindromicSubsequence("bbbab"))
        eq("shortest common supersequence", 9, shortestCommonSupersequenceLength("AGGTAB", "GXTXAYB"))
        eq("max sum increasing subsequence", 106, maxSumIncreasingSubsequence([1, 101, 2, 3, 100, 4, 5]))
        eq("longest bitonic subsequence", 6, longestBitonicSubsequence([1, 11, 2, 10, 4, 5, 2, 1]))
        eq("edit distance", 3, editDistance("kitten", "sitting"))
        eq("distinct subsequences", 3, distinctSubsequences("rabbbit", "rabbit"))
        check("interleave", isInterleave("aabcc", "dbbca", "aadbbcbcac") && !isInterleave("aabcc", "dbbca", "aadbbbaccc"))
        check("word break", wordBreak("leetcode", ["leet", "code"]) && !wordBreak("leetcodes", ["leet", "code"]))
        eq("min insertions to palindrome", 2, minInsertionsToPalindrome("abcda"))
        eq("palindrome partition min cuts", 1, palindromePartitionMinCuts("aab"))
        eq("matrix chain", 4500, matrixChain([10, 30, 5, 60]))
        eq("burst balloons", 167, burstBalloons([3, 1, 5, 8]))
        eq("cut stick", 16, minCostToCutStick(7, [1, 3, 4, 5]))
        eq("boolean parenthesization", 2, booleanParenthesization("TFT", "^&"))
        let robT = TreeNode(3, TreeNode(2, nil, TreeNode(3)), TreeNode(3, nil, TreeNode(1)))
        eq("house robber III", 7, houseRobberTree(robT))
        let dist = [[0, 10, 15, 20], [10, 0, 35, 25], [15, 35, 0, 30], [20, 25, 30, 0]]
        eq("TSP bitmask DP", 80, tsp(dist))
        eq("digit DP (numbers 1..n without digit 4)", [9, 36], [countWithoutDigit4(10), countWithoutDigit4(50)])
        eq("SOS DP", 36, sosDp([1, 2, 3, 4, 5, 6, 7, 8], 3)[7])
        let dag = Graph(5, directed: true)
        dag.addEdge(0, 1); dag.addEdge(1, 2); dag.addEdge(2, 3); dag.addEdge(0, 3); dag.addEdge(3, 4)
        eq("longest path DAG", 4, longestPathDag(dag))
    }

    // ------------------------------------------------------------ Backtracking
    static func backtracking() {
        section("Backtracking")
        eq("subsets count", 8, subsets([1, 2, 3]).count)
        eq("permutations count", 24, permutations([1, 2, 3, 4]).count)
        eq("combinations", 6, combinations(4, 2).count)
        eq("combination sum", [[2, 2, 3], [7]], combinationSum([2, 3, 6, 7], 7))
        eq("N-Queens 6", 4, nQueens(6))
        eq("N-Queens 8", 92, nQueens(8))
        let q = nQueensOne(8)
        var qok = q != nil
        if let q = q { for i in 0..<8 { for j in (i + 1)..<8 where q[i] == q[j] || abs(q[i] - q[j]) == j - i { qok = false } } }
        check("N-Queens one valid placement", qok)
        var sud = [
            [5, 3, 0, 0, 7, 0, 0, 0, 0], [6, 0, 0, 1, 9, 5, 0, 0, 0], [0, 9, 8, 0, 0, 0, 0, 6, 0],
            [8, 0, 0, 0, 6, 0, 0, 0, 3], [4, 0, 0, 8, 0, 3, 0, 0, 1], [7, 0, 0, 0, 2, 0, 0, 0, 6],
            [0, 6, 0, 0, 0, 0, 2, 8, 0], [0, 0, 0, 4, 1, 9, 0, 0, 5], [0, 0, 0, 0, 8, 0, 0, 7, 9]]
        let solved = solveSudoku(&sud)
        check("Sudoku solved", solved && sud[0][2] == 4 && sud[8][0] == 3)
        eq("rat in maze", "DRDDRR", ratInMaze([[1, 0, 0, 0], [1, 1, 0, 1], [0, 1, 0, 0], [1, 1, 1, 1]]) ?? "")
        let board: [[Character]] = [["A", "B", "C", "E"], ["S", "F", "C", "S"], ["A", "D", "E", "E"]]
        check("word search", wordSearch(board, "ABCCED") && !wordSearch(board, "ABCB"))
        eq("parentheses", ["((()))", "(()())", "(())()", "()(())", "()()()"], generateParentheses(3))
        eq("palindrome partitions", 2, palindromePartitions("aab").count)
        let sq = Graph(4, directed: false); sq.addEdge(0, 1); sq.addEdge(1, 2); sq.addEdge(2, 3); sq.addEdge(3, 0)
        check("graph colouring m=2 yes / m=1 no", graphColoring(sq, 2) && !graphColoring(sq, 1))
        check("Hamiltonian path", hamiltonianPath(sq))
        let kt = knightsTour(5)
        var seen = Set<Int>()
        if let kt = kt { for r in kt { for v in r { seen.insert(v) } } }
        check("Knight's tour visits all 25 squares once", kt != nil && seen.count == 25)
    }

    // ------------------------------------------------------------------ Greedy
    static func greedy() {
        section("Greedy")
        eq("activity selection", 4, activitySelection([(1, 4), (3, 5), (0, 6), (5, 7), (3, 9), (5, 9), (6, 10), (8, 11), (8, 12), (2, 14), (12, 16)]))
        eq("erase overlaps", 1, eraseOverlapIntervals([(1, 2), (2, 3), (3, 4), (1, 3)]))
        check("fractional knapsack", near(fractionalKnapsack([10, 20, 30], [60, 100, 120], 50), 240.0, 1e-9))
        eq("job sequencing", 60, jobSequencing([(4, 20), (1, 10), (1, 40), (1, 30)]))
        let codes = huffman("aaaabbc")
        var bits = 0
        for c in "aaaabbc" { bits += codes[c]!.count }
        eq("Huffman optimal total bits", 10, bits)
        var prefixFree = true
        for (ka, a) in codes { for (kb, b) in codes where ka != kb && b.hasPrefix(a) { prefixFree = false } }
        check("Huffman prefix-free", prefixFree)
        eq("optimal merge", 28, optimalMerge([2, 3, 4, 5]))
        eq("gas station", 3, gasStation([1, 2, 3, 4, 5], [3, 4, 5, 1, 2]))
        check("jump game", canJump([2, 3, 1, 1, 4]) && !canJump([3, 2, 1, 0, 4]))
        eq("min platforms", 3, minPlatforms([900, 940, 950, 1100, 1500, 1800], [910, 1200, 1120, 1130, 1900, 2000]))
        eq("min arrows", 2, minArrows([(10, 16), (2, 8), (1, 6), (7, 12)]))
        eq("meeting rooms", 2, meetingRooms([(0, 30), (5, 10), (15, 20)]))
        eq("task scheduler", 8, taskScheduler(Array("AAABBB"), 2))
        eq("greedy coins (25+10+5+1)", 4, greedyCoins([25, 10, 5, 1], 41))
    }

    // -------------------------------------------------------------------- Math
    static func math() {
        section("Bits, number theory, combinatorics, numerics, geometry")
        eq("set/clear/toggle/check", [5, 1, 7, 1], [setBit(1, 2), clearBit(5, 2), toggleBit(5, 1), checkBit(5, 2) ? 1 : 0])
        eq("count set bits", 3, countSetBits(0b10110))
        check("power of two", isPowerOfTwo(64) && !isPowerOfTwo(66))
        eq("reverse bits", UInt32(0x8000_0000), reverseBits(1))
        eq("gray code", [0, 1, 3, 2], [grayCode(0), grayCode(1), grayCode(2), grayCode(3)])
        eq("single number", 4, singleNumber([2, 2, 1, 1, 4]))
        eq("subsets by mask", 16, subsetsByMask([1, 2, 3, 4]).count)
        var xb = XorBasis()
        for x in [3, 10, 5, 25, 2, 8] { xb.insert(x) }
        eq("XOR basis max", 31, xb.maxXor())

        eq("gcd/lcm", [6, 36], [gcd(48, 18), lcm(12, 18)])
        let eg = extendedGcd(30, 18)
        eq("extended gcd (a*x+b*y=g)", 6, 30 * eg.x + 18 * eg.y)
        eq("mod pow", 24, modPow(2, 10, 1000))
        eq("mod inverse", 4, modInverse(3, 11) ?? -1)
        eq("CRT", 23, crt([2, 3, 2], [3, 5, 7]))
        eq("Euler totient", 12, eulerTotient(36))
        eq("prime factors", [2, 2, 3, 5], primeFactors(60))
        eq("sieve: primes <= 50", 15, sieve(50).filter { $0 }.count)
        let spf = linearSieveSpf(100)
        eq("linear sieve spf", [2, 3, 7], [spf[64], spf[27], spf[91]])
        eq("segmented sieve", [101, 103, 107, 109], segmentedSieve(100, 110))
        check("Miller-Rabin", isPrime(1_000_000_007) && !isPrime(1_000_000_007 * 3) && isPrime(2305843009213693951))
        let f = pollardRho(10403)   // 101 * 103
        check("Pollard rho", f == 101 || f == 103)
        eq("divisors", [1, 2, 3, 4, 6, 12], divisors(12))
        let mu = mobius(12)
        eq("mobius", [1, -1, -1, 0, -1, 0], [mu[1], mu[2], mu[3], mu[4], mu[5], mu[12]])

        eq("pascal", 10, pascal(5)[5][2])
        eq("nCr mod", 10, nCrMod(5, 2, 1_000_000_007))
        eq("catalan", 42, catalan(5))
        eq("derangements", 44, derangements(5))
        eq("stars and bars", 21, starsAndBars(5, 3))
        eq("factorial", 120, factorial(5))
        eq("fib matrix", 55, fibMatrix(10, 1_000_000_007))
        check("newton sqrt", near(newtonSqrt(2), 2.0.squareRoot(), 1e-12))
        let sol = gaussianSolve([[2, 1, -1], [-3, -1, 2], [-2, 1, 2]], [8, -11, -3])
        check("gaussian elimination", near(sol[0], 2, 1e-9) && near(sol[1], 3, 1e-9) && near(sol[2], -1, 1e-9))
        check("integrate x^2 on [0,3]", near(integrate({ $0 * $0 }, 0, 3, 3000), 9.0, 1e-3))
        eq("FFT polynomial multiply", [3, 8, 8, 8], polyMultiplyFft([1, 2], [3, 2, 4]))

        let A = Pt(x: 0, y: 0), B = Pt(x: 4, y: 0), C = Pt(x: 4, y: 3), D = Pt(x: 0, y: 3)
        eq("orientation", [1, -1, 0], [orientation(A, B, C), orientation(A, C, B), orientation(A, B, Pt(x: 8, y: 0))])
        eq("dot", 0, dot(Pt(x: 1, y: 0), Pt(x: 0, y: 5)))
        check("distance", near(distance(A, C), 5.0, 1e-9))
        check("point-line distance", near(pointLineDistance(C, A, B), 3.0, 1e-9))
        check("segments intersect", segmentsIntersect(A, C, B, D) && !segmentsIntersect(A, B, D, C))
        let sqr = [A, B, C, D]
        check("polygon area (shoelace)", near(polygonArea(sqr), 12.0, 1e-9))
        check("point in polygon", pointInPolygon(sqr, 2, 1) && !pointInPolygon(sqr, 5, 1))
        eq("convex hull size", 4, convexHull([A, B, C, D, Pt(x: 2, y: 1), Pt(x: 1, y: 2), Pt(x: 2, y: 0)]).count)
        let cp = [Pt(x: 0, y: 0), Pt(x: 10, y: 10), Pt(x: 3, y: 4), Pt(x: 7, y: 7), Pt(x: 3, y: 5), Pt(x: 20, y: 1)]
        check("closest pair", near(closestPair(cp), 1.0, 1e-9))
    }

    // ---------------------------------------------------------------- Advanced
    static func advanced() {
        section("Advanced structures and techniques")
        let m1 = MerkleTree(["a", "b", "c", "d"]), m2 = MerkleTree(["a", "b", "c", "d"]), m3 = MerkleTree(["a", "b", "X", "d"])
        check("Merkle root deterministic", m1.root == m2.root)
        check("Merkle detects change", m1.root != m3.root)

        let kd = KdTree()
        for p in [(2.0, 3.0), (5.0, 4.0), (9.0, 6.0), (4.0, 7.0), (8.0, 1.0), (7.0, 2.0)] { kd.insert(p.0, p.1) }
        let nn = kd.nearest(9, 2)
        eq("KD-tree nearest", [8.0, 1.0], [nn?.x ?? -1, nn?.y ?? -1])
        let qt = QuadTree(x: 0, y: 0, size: 100, cap: 2)
        for i in 0..<50 { qt.insert(Double(i * 2 % 100), Double(i * 3 % 100)) }
        eq("Quadtree count all", 50, qt.count(0, 0, 99.9, 99.9))
        var brute = 0
        for i in 0..<50 { let x = i * 2 % 100, y = i * 3 % 100; if x >= 10 && x <= 40 && y >= 10 && y <= 40 { brute += 1 } }
        eq("Quadtree range count", brute, qt.count(10, 10, 40, 40))

        var rd = RollbackDSU(4)
        rd.union(0, 1); rd.union(2, 3); rd.union(1, 2)
        check("rollback DSU joined", rd.connected(0, 3))
        rd.rollback()
        check("rollback DSU undone", !rd.connected(0, 3) && rd.connected(0, 1))
        let wd = WeightedDSU(4)
        wd.union(0, 1, 5); wd.union(1, 2, 3)
        eq("weighted DSU", 8, wd.difference(0, 2))

        eq("Mo's algorithm", [2, 4, 2, 1], distinctInRanges([1, 2, 1, 3, 2, 2, 4], [(0, 2), (0, 6), (3, 5), (4, 4)]))
        var sq = SqrtDecomposition([1, 2, 3, 4, 5, 6, 7, 8, 9, 10])
        sq.update(4, 50)
        eq("sqrt decomposition", 75, sq.sum(3, 7))
        var cht = ConvexHullTrick()
        cht.addLine(3, 0); cht.addLine(2, 4); cht.addLine(1, 9); cht.addLine(0, 15)
        eq("convex hull trick", [0, 3, 12, 15], [cht.query(0), cht.query(1), cht.query(4), cht.query(100)])
        let tr = Graph(6, directed: false)
        tr.addEdge(0, 1); tr.addEdge(0, 2); tr.addEdge(1, 3); tr.addEdge(1, 4); tr.addEdge(2, 5)
        let et = EulerTour(tr, root: 0)
        check("Euler tour ancestor", et.isAncestor(0, 5) && et.isAncestor(1, 4) && !et.isAncestor(1, 5))
        eq("subtree sizes", [6, 3, 2, 1, 1, 1], subtreeSizes(tr, 0))
        eq("tree diameter", 4, treeDiameter(tr))
        eq("centroid", 0, centroid(tr))
        let ke = [(0, 1), (1, 2), (2, 0), (2, 3), (3, 4), (4, 5), (5, 3)]   // two triangles joined by one edge
        var rng = SeededRNG(seed: 9)
        eq("Karger min cut", 1, kargerMinCut(6, ke, trials: 200, &rng))
        var rng2 = SeededRNG(seed: 3)
        eq("hill climbing", 7, hillClimb({ x in -Double((x - 7) * (x - 7)) }, 0, 20, &rng2))
        check("simulated annealing finds minimum", near(simulatedAnnealing({ ($0 - 3) * ($0 - 3) }, start: 20, seed: 1), 3, 0.3))
        let vcEdges = [(0, 1), (1, 2), (2, 3)]
        let vc = vertexCoverApprox(vcEdges)
        var covers = true
        for e in vcEdges where !(vc.contains(e.0) || vc.contains(e.1)) { covers = false }
        check("vertex cover approx valid and <= 2*optimal", covers && vc.count <= 4)
        let sc = setCoverGreedy([1, 2, 3, 4, 5], [[1, 2, 3], [2, 4], [4, 5]])
        eq("set cover greedy", 2, sc.count)
    }
}
