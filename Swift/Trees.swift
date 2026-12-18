import Foundation

// Tree-based structures and algorithms: BST, AVL, Treap, Heaps, Trie, Segment tree,
// Fenwick tree, Sparse table, Disjoint Set Union, LCA (binary lifting), traversals.

// MARK: - Binary tree node

final class TreeNode {
    var val: Int
    var left: TreeNode?
    var right: TreeNode?
    init(_ v: Int, _ l: TreeNode? = nil, _ r: TreeNode? = nil) { val = v; left = l; right = r }
}

// MARK: - Traversals

func preorder(_ r: TreeNode?) -> [Int] {
    guard let n = r else { return [] }
    return [n.val] + preorder(n.left) + preorder(n.right)
}
func inorder(_ r: TreeNode?) -> [Int] {
    guard let n = r else { return [] }
    return inorder(n.left) + [n.val] + inorder(n.right)
}
func postorder(_ r: TreeNode?) -> [Int] {
    guard let n = r else { return [] }
    return postorder(n.left) + postorder(n.right) + [n.val]
}
/// Iterative inorder with an explicit stack.
func inorderIterative(_ r: TreeNode?) -> [Int] {
    var out: [Int] = [], st: [TreeNode] = [], c = r
    while c != nil || !st.isEmpty {
        while let n = c { st.append(n); c = n.left }
        let n = st.removeLast()
        out.append(n.val); c = n.right
    }
    return out
}
/// Morris traversal: inorder in O(1) extra space using temporary threads.
func morrisInorder(_ r: TreeNode?) -> [Int] {
    var out: [Int] = [], c = r
    while let cur = c {
        if cur.left == nil { out.append(cur.val); c = cur.right }
        else {
            var p = cur.left!
            while let pr = p.right, pr !== cur { p = pr }
            if p.right == nil { p.right = cur; c = cur.left }
            else { p.right = nil; out.append(cur.val); c = cur.right }
        }
    }
    return out
}
func levelOrder(_ r: TreeNode?) -> [[Int]] {
    guard let root = r else { return [] }
    var res: [[Int]] = [], q = [root], i = 0
    while i < q.count {
        let end = q.count
        var lvl: [Int] = []
        while i < end {
            let x = q[i]; i += 1
            lvl.append(x.val)
            if let l = x.left { q.append(l) }
            if let rr = x.right { q.append(rr) }
        }
        res.append(lvl)
    }
    return res
}
func zigzagLevelOrder(_ r: TreeNode?) -> [[Int]] {
    levelOrder(r).enumerated().map { $0.offset % 2 == 1 ? $0.element.reversed() : $0.element }
}

// MARK: - Generic binary-tree algorithms

func height(_ n: TreeNode?) -> Int { n == nil ? 0 : 1 + max(height(n!.left), height(n!.right)) }

func diameter(_ r: TreeNode?) -> Int {
    var best = 0
    func depth(_ n: TreeNode?) -> Int {
        guard let n = n else { return 0 }
        let l = depth(n.left), rr = depth(n.right)
        best = max(best, l + rr)
        return 1 + max(l, rr)
    }
    _ = depth(r)
    return best
}
func isSymmetric(_ r: TreeNode?) -> Bool {
    func mirror(_ a: TreeNode?, _ b: TreeNode?) -> Bool {
        guard let a = a, let b = b else { return a == nil && b == nil }
        return a.val == b.val && mirror(a.left, b.right) && mirror(a.right, b.left)
    }
    return mirror(r?.left, r?.right)
}
@discardableResult func invert(_ n: TreeNode?) -> TreeNode? {
    guard let n = n else { return nil }
    let t = n.left
    n.left = invert(n.right)
    n.right = invert(t)
    return n
}
func hasPathSum(_ n: TreeNode?, _ target: Int) -> Bool {
    guard let n = n else { return false }
    if n.left == nil && n.right == nil { return n.val == target }
    return hasPathSum(n.left, target - n.val) || hasPathSum(n.right, target - n.val)
}
/// Maximum sum of any path (can start and end anywhere).
func maxPathSum(_ r: TreeNode?) -> Int {
    var best = Int.min
    func gain(_ n: TreeNode?) -> Int {
        guard let n = n else { return 0 }
        let l = max(0, gain(n.left)), rr = max(0, gain(n.right))
        best = max(best, n.val + l + rr)
        return n.val + max(l, rr)
    }
    _ = gain(r)
    return best
}
func isSameTree(_ a: TreeNode?, _ b: TreeNode?) -> Bool {
    guard let a = a, let b = b else { return a == nil && b == nil }
    return a.val == b.val && isSameTree(a.left, b.left) && isSameTree(a.right, b.right)
}
func isSubtree(_ root: TreeNode?, _ sub: TreeNode?) -> Bool {
    guard let r = root else { return sub == nil }
    return isSameTree(r, sub) || isSubtree(r.left, sub) || isSubtree(r.right, sub)
}
/// Serialise with preorder, "#" for nil.
func serialize(_ n: TreeNode?) -> String {
    guard let n = n else { return "#," }
    return "\(n.val)," + serialize(n.left) + serialize(n.right)
}
func deserialize(_ s: String) -> TreeNode? {
    var tokens = s.split(separator: ",").map(String.init)[...]
    func go() -> TreeNode? {
        guard let t = tokens.popFirst(), t != "#" else { return nil }
        let n = TreeNode(Int(t)!)
        n.left = go(); n.right = go()
        return n
    }
    return go()
}
/// Build a tree from its preorder and inorder traversals.
func buildFromPreIn(_ pre: [Int], _ ino: [Int]) -> TreeNode? {
    var pos: [Int: Int] = [:]
    for (i, v) in ino.enumerated() { pos[v] = i }
    var pi = 0
    func build(_ lo: Int, _ hi: Int) -> TreeNode? {
        if lo > hi { return nil }
        let n = TreeNode(pre[pi]); pi += 1
        let m = pos[n.val]!
        n.left = build(lo, m - 1)
        n.right = build(m + 1, hi)
        return n
    }
    return build(0, ino.count - 1)
}
/// Lowest common ancestor in a plain binary tree.
func lca(_ r: TreeNode?, _ a: Int, _ b: Int) -> TreeNode? {
    guard let r = r else { return nil }
    if r.val == a || r.val == b { return r }
    let l = lca(r.left, a, b), rr = lca(r.right, a, b)
    return (l != nil && rr != nil) ? r : (l ?? rr)
}

// MARK: - Binary Search Tree

final class BST {
    private(set) var root: TreeNode?
    private(set) var count = 0

    func insert(_ v: Int) { root = ins(root, v) }
    private func ins(_ n: TreeNode?, _ v: Int) -> TreeNode {
        guard let n = n else { count += 1; return TreeNode(v) }
        if v < n.val { n.left = ins(n.left, v) } else if v > n.val { n.right = ins(n.right, v) }
        return n
    }
    func contains(_ v: Int) -> Bool {
        var c = root
        while let n = c { if v == n.val { return true }; c = v < n.val ? n.left : n.right }
        return false
    }
    func delete(_ v: Int) { root = del(root, v) }
    private func del(_ n: TreeNode?, _ v: Int) -> TreeNode? {
        guard let n = n else { return nil }
        if v < n.val { n.left = del(n.left, v) }
        else if v > n.val { n.right = del(n.right, v) }
        else {
            if n.left == nil { count -= 1; return n.right }
            if n.right == nil { count -= 1; return n.left }
            var m = n.right!
            while let l = m.left { m = l }
            n.val = m.val
            n.right = del(n.right, m.val)       // this call does the count -= 1
        }
        return n
    }
    var min: Int? { var c = root; while let l = c?.left { c = l }; return c?.val }
    var max: Int? { var c = root; while let r = c?.right { c = r }; return c?.val }
    /// Smallest value strictly greater than v.
    func successor(_ v: Int) -> Int? {
        var best: Int? = nil, c = root
        while let n = c { if n.val > v { best = n.val; c = n.left } else { c = n.right } }
        return best
    }
    func predecessor(_ v: Int) -> Int? {
        var best: Int? = nil, c = root
        while let n = c { if n.val < v { best = n.val; c = n.right } else { c = n.left } }
        return best
    }
    /// k is 1-based.
    func kthSmallest(_ k: Int) -> Int? { let a = inorder(root); return (k >= 1 && k <= a.count) ? a[k - 1] : nil }
    func range(_ lo: Int, _ hi: Int) -> [Int] {
        var out: [Int] = []
        func go(_ n: TreeNode?) {
            guard let n = n else { return }
            if n.val > lo { go(n.left) }
            if n.val >= lo && n.val <= hi { out.append(n.val) }
            if n.val < hi { go(n.right) }
        }
        go(root)
        return out
    }
    func lcaBST(_ a: Int, _ b: Int) -> TreeNode? {
        var c = root
        while let n = c {
            if a < n.val && b < n.val { c = n.left }
            else if a > n.val && b > n.val { c = n.right }
            else { return n }
        }
        return nil
    }
}

func isValidBST(_ n: TreeNode?) -> Bool {
    func valid(_ n: TreeNode?, _ lo: Int, _ hi: Int) -> Bool {
        guard let n = n else { return true }
        if n.val <= lo || n.val >= hi { return false }
        return valid(n.left, lo, n.val) && valid(n.right, n.val, hi)
    }
    return valid(n, Int.min, Int.max)
}
/// Build a height-balanced BST from a sorted array.
func sortedArrayToBST(_ a: [Int], _ lo: Int, _ hi: Int) -> TreeNode? {
    if lo > hi { return nil }
    let m = (lo + hi) / 2
    return TreeNode(a[m], sortedArrayToBST(a, lo, m - 1), sortedArrayToBST(a, m + 1, hi))
}

// MARK: - AVL tree

final class AVLTree {
    private final class N { var k: Int; var h = 1; var l: N?; var r: N?; init(_ k: Int) { self.k = k } }
    private var root: N?

    private func h(_ n: N?) -> Int { n?.h ?? 0 }
    private func upd(_ n: N) { n.h = 1 + max(h(n.l), h(n.r)) }
    private func bal(_ n: N?) -> Int { n == nil ? 0 : h(n!.l) - h(n!.r) }
    private func rotR(_ y: N) -> N { let x = y.l!; y.l = x.r; x.r = y; upd(y); upd(x); return x }
    private func rotL(_ x: N) -> N { let y = x.r!; x.r = y.l; y.l = x; upd(x); upd(y); return y }
    private func rebalance(_ n: N) -> N {
        upd(n)
        let b = bal(n)
        if b > 1 { if bal(n.l) < 0 { n.l = rotL(n.l!) }; return rotR(n) }
        if b < -1 { if bal(n.r) > 0 { n.r = rotR(n.r!) }; return rotL(n) }
        return n
    }
    func insert(_ k: Int) { root = ins(root, k) }
    private func ins(_ n: N?, _ k: Int) -> N {
        guard let n = n else { return N(k) }
        if k < n.k { n.l = ins(n.l, k) } else if k > n.k { n.r = ins(n.r, k) } else { return n }
        return rebalance(n)
    }
    func delete(_ k: Int) { root = del(root, k) }
    private func del(_ n: N?, _ k: Int) -> N? {
        guard let n = n else { return nil }
        if k < n.k { n.l = del(n.l, k) }
        else if k > n.k { n.r = del(n.r, k) }
        else {
            if n.l == nil { return n.r }
            if n.r == nil { return n.l }
            var m = n.r!
            while let l = m.l { m = l }
            n.k = m.k
            n.r = del(n.r, m.k)
        }
        return rebalance(n)
    }
    func contains(_ k: Int) -> Bool {
        var c = root
        while let n = c { if k == n.k { return true }; c = k < n.k ? n.l : n.r }
        return false
    }
    var treeHeight: Int { h(root) }
    var isBalanced: Bool {
        func ok(_ n: N?) -> Bool { n == nil || (abs(bal(n)) <= 1 && ok(n!.l) && ok(n!.r)) }
        return ok(root)
    }
    var inorderKeys: [Int] {
        var out: [Int] = []
        func go(_ n: N?) { guard let n = n else { return }; go(n.l); out.append(n.k); go(n.r) }
        go(root)
        return out
    }
}

// MARK: - Treap

/// Treap: BST on keys + heap on random priorities (randomised balancing).
final class Treap {
    private final class N { var k: Int; var pri: UInt64; var l: N?; var r: N?; init(_ k: Int, _ p: UInt64) { self.k = k; pri = p } }
    private var root: N?
    private var rng = SeededRNG(seed: 7)

    private func rotR(_ y: N) -> N { let x = y.l!; y.l = x.r; x.r = y; return x }
    private func rotL(_ x: N) -> N { let y = x.r!; x.r = y.l; y.l = x; return y }
    func insert(_ k: Int) { root = ins(root, k) }
    private func ins(_ n: N?, _ k: Int) -> N {
        guard var n = n else { return N(k, rng.next()) }
        if k < n.k { n.l = ins(n.l, k); if n.l!.pri > n.pri { n = rotR(n) } }
        else if k > n.k { n.r = ins(n.r, k); if n.r!.pri > n.pri { n = rotL(n) } }
        return n
    }
    func delete(_ k: Int) { root = del(root, k) }
    private func del(_ n: N?, _ k: Int) -> N? {
        guard var n = n else { return nil }
        if k < n.k { n.l = del(n.l, k) }
        else if k > n.k { n.r = del(n.r, k) }
        else {
            if n.l == nil { return n.r }
            if n.r == nil { return n.l }
            if n.l!.pri > n.r!.pri { n = rotR(n); n.r = del(n.r, k) }
            else { n = rotL(n); n.l = del(n.l, k) }
        }
        return n
    }
    func contains(_ k: Int) -> Bool {
        var c = root
        while let n = c { if k == n.k { return true }; c = k < n.k ? n.l : n.r }
        return false
    }
    var inorderKeys: [Int] {
        var out: [Int] = []
        func go(_ n: N?) { guard let n = n else { return }; go(n.l); out.append(n.k); go(n.r) }
        go(root)
        return out
    }
    var heapPropertyHolds: Bool {
        func chk(_ n: N?) -> Bool {
            guard let n = n else { return true }
            if let l = n.l, l.pri > n.pri { return false }
            if let r = n.r, r.pri > n.pri { return false }
            return chk(n.l) && chk(n.r)
        }
        return chk(root)
    }
}

// MARK: - Heaps (the generic Heap<T> lives in Common.swift)

/// Leftist heap: a mergeable heap – merge is O(log n).
final class LeftistHeap {
    private final class N { let k: Int; var npl = 1; var l: N?; var r: N?; init(_ k: Int) { self.k = k } }
    private var root: N?
    private(set) var count = 0

    private static func merge(_ a: N?, _ b: N?) -> N? {
        guard var a = a else { return b }
        guard var b = b else { return a }
        if b.k < a.k { swap(&a, &b) }
        a.r = merge(a.r, b)
        if a.l == nil || (a.r != nil && a.l!.npl < a.r!.npl) { swap(&a.l, &a.r) }
        a.npl = (a.r?.npl ?? 0) + 1
        return a
    }
    func push(_ v: Int) { root = LeftistHeap.merge(root, N(v)); count += 1 }
    func pop() -> Int? {
        guard let r = root else { return nil }
        root = LeftistHeap.merge(r.l, r.r); count -= 1
        return r.k
    }
    var peek: Int? { root?.k }
    func mergeWith(_ o: LeftistHeap) { root = LeftistHeap.merge(root, o.root); count += o.count; o.root = nil; o.count = 0 }
}

/// Heap sort (in-place: build a max-heap, then repeatedly move the max to the end).
func heapSort(_ a: inout [Int]) {
    let n = a.count
    func siftDown(_ start: Int, _ end: Int) {
        var i = start
        while true {
            let l = 2 * i + 1, r = l + 1
            var m = i
            if l < end, a[l] > a[m] { m = l }
            if r < end, a[r] > a[m] { m = r }
            if m == i { return }
            a.swapAt(i, m); i = m
        }
    }
    var i = n / 2 - 1
    while i >= 0 { siftDown(i, n); i -= 1 }
    var end = n - 1
    while end > 0 { a.swapAt(0, end); siftDown(0, end); end -= 1 }
}

/// K-th largest using a size-k min-heap.
func kthLargest(_ a: [Int], _ k: Int) -> Int {
    var h = Heap<Int>()
    for x in a { h.push(x); if h.count > k { _ = h.pop() } }
    return h.peek!
}
/// Top K most frequent values (ties broken by smaller value).
func topKFrequent(_ a: [Int], _ k: Int) -> [Int] {
    let f = frequencyMap(a)
    let keys = f.keys.sorted { f[$0]! != f[$1]! ? f[$0]! > f[$1]! : $0 < $1 }
    return Array(keys.prefix(k))
}
/// Merge k sorted arrays with a heap.
func kWayMerge(_ arrays: [[Int]]) -> [Int] {
    struct Item { let v: Int, arr: Int, idx: Int }
    var h = Heap<Item>(before: { $0.v < $1.v })
    for (i, a) in arrays.enumerated() where !a.isEmpty { h.push(Item(v: a[0], arr: i, idx: 0)) }
    var out: [Int] = []
    while let t = h.pop() {
        out.append(t.v)
        if t.idx + 1 < arrays[t.arr].count { h.push(Item(v: arrays[t.arr][t.idx + 1], arr: t.arr, idx: t.idx + 1)) }
    }
    return out
}
/// Running median using two heaps (max-heap for the low half, min-heap for the high half).
struct MedianFinder {
    private var lo = Heap<Int>(maxFirst: true)
    private var hi = Heap<Int>()
    mutating func add(_ v: Int) {
        if lo.isEmpty || v <= lo.peek! { lo.push(v) } else { hi.push(v) }
        if lo.count > hi.count + 1 { hi.push(lo.pop()!) }
        else if hi.count > lo.count { lo.push(hi.pop()!) }
    }
    var median: Double { lo.count > hi.count ? Double(lo.peek!) : Double(lo.peek! + hi.peek!) / 2.0 }
}

// MARK: - Trie

final class Trie {
    private final class N { var ch: [Character: N] = [:]; var end = false; var pass = 0 }
    private let root = N()

    func insert(_ w: String) {
        var c = root
        for x in w {
            if c.ch[x] == nil { c.ch[x] = N() }
            c = c.ch[x]!; c.pass += 1
        }
        c.end = true
    }
    private func find(_ p: String) -> N? {
        var c = root
        for x in p { guard let nx = c.ch[x] else { return nil }; c = nx }
        return c
    }
    func contains(_ w: String) -> Bool { find(w)?.end ?? false }
    func startsWith(_ p: String) -> Bool { find(p) != nil }
    func countPrefix(_ p: String) -> Int { find(p)?.pass ?? 0 }
    func wordsWithPrefix(_ p: String) -> [String] {
        var out: [String] = []
        func collect(_ n: N, _ s: String) {
            if n.end { out.append(s) }
            for k in n.ch.keys.sorted() { collect(n.ch[k]!, s + String(k)) }
        }
        if let n = find(p) { collect(n, p) }
        return out
    }
}

/// Binary trie for the maximum XOR of any two numbers in the array.
func maxXorPair(_ a: [Int]) -> Int {
    var ch: [[Int]] = [[0, 0]]
    for x in a {
        var c = 0
        for b in stride(from: 30, through: 0, by: -1) {
            let bit = (x >> b) & 1
            if ch[c][bit] == 0 { ch.append([0, 0]); ch[c][bit] = ch.count - 1 }
            c = ch[c][bit]
        }
    }
    var best = 0
    for x in a {
        var c = 0, cur = 0
        for b in stride(from: 30, through: 0, by: -1) {
            let bit = (x >> b) & 1, want = bit ^ 1
            if ch[c][want] != 0 { cur |= 1 << b; c = ch[c][want] } else { c = ch[c][bit] }
        }
        best = max(best, cur)
    }
    return best
}

// MARK: - Range queries

/// Segment tree with lazy propagation: range add, range sum.
final class SegmentTree {
    private let n: Int
    private var sum: [Int], lazy: [Int]
    init(_ a: [Int]) {
        n = a.count; sum = [Int](repeating: 0, count: 4 * n); lazy = sum
        build(a, 1, 0, n - 1)
    }
    private func build(_ a: [Int], _ node: Int, _ l: Int, _ r: Int) {
        if l == r { sum[node] = a[l]; return }
        let m = (l + r) / 2
        build(a, node * 2, l, m); build(a, node * 2 + 1, m + 1, r)
        sum[node] = sum[node * 2] + sum[node * 2 + 1]
    }
    private func apply(_ node: Int, _ l: Int, _ r: Int, _ v: Int) { sum[node] += v * (r - l + 1); lazy[node] += v }
    private func push(_ node: Int, _ l: Int, _ r: Int) {
        if lazy[node] == 0 { return }
        let m = (l + r) / 2
        apply(node * 2, l, m, lazy[node]); apply(node * 2 + 1, m + 1, r, lazy[node])
        lazy[node] = 0
    }
    func rangeAdd(_ ql: Int, _ qr: Int, _ v: Int) { add(1, 0, n - 1, ql, qr, v) }
    private func add(_ node: Int, _ l: Int, _ r: Int, _ ql: Int, _ qr: Int, _ v: Int) {
        if qr < l || r < ql { return }
        if ql <= l && r <= qr { apply(node, l, r, v); return }
        push(node, l, r)
        let m = (l + r) / 2
        add(node * 2, l, m, ql, qr, v); add(node * 2 + 1, m + 1, r, ql, qr, v)
        sum[node] = sum[node * 2] + sum[node * 2 + 1]
    }
    func rangeSum(_ ql: Int, _ qr: Int) -> Int { query(1, 0, n - 1, ql, qr) }
    private func query(_ node: Int, _ l: Int, _ r: Int, _ ql: Int, _ qr: Int) -> Int {
        if qr < l || r < ql { return 0 }
        if ql <= l && r <= qr { return sum[node] }
        push(node, l, r)
        let m = (l + r) / 2
        return query(node * 2, l, m, ql, qr) + query(node * 2 + 1, m + 1, r, ql, qr)
    }
}

/// Fenwick tree / Binary Indexed Tree: point update, prefix sum.
struct FenwickTree {
    private var t: [Int]
    init(_ n: Int) { t = [Int](repeating: 0, count: n + 1) }
    mutating func add(_ i: Int, _ v: Int) { var i = i + 1; while i < t.count { t[i] += v; i += i & -i } }
    func prefixSum(_ i: Int) -> Int { var i = i + 1, s = 0; while i > 0 { s += t[i]; i -= i & -i }; return s }
    func rangeSum(_ l: Int, _ r: Int) -> Int { prefixSum(r) - (l > 0 ? prefixSum(l - 1) : 0) }
}

/// Sparse table: O(1) range-minimum after O(n log n) preprocessing.
struct SparseTable {
    private var t: [[Int]]
    private var lg: [Int]
    init(_ a: [Int]) {
        let n = a.count
        var K = 1
        while (1 << K) <= n { K += 1 }
        t = [a]
        lg = [Int](repeating: 0, count: n + 2)
        if n >= 1 { for i in 2...(n + 1) { lg[i] = lg[i / 2] + 1 } }
        for k in 1..<K {
            var row = [Int](repeating: 0, count: n)
            var i = 0
            while i + (1 << k) <= n { row[i] = Swift.min(t[k - 1][i], t[k - 1][i + (1 << (k - 1))]); i += 1 }
            t.append(row)
        }
    }
    func min(_ l: Int, _ r: Int) -> Int { let k = lg[r - l + 1]; return Swift.min(t[k][l], t[k][r - (1 << k) + 1]) }
}

// MARK: - Disjoint Set Union

/// Union-Find with path halving and union by size.
struct DSU {
    private var parent: [Int], size: [Int]
    private(set) var components: Int
    init(_ n: Int) { parent = Array(0..<n); size = [Int](repeating: 1, count: n); components = n }
    mutating func find(_ x: Int) -> Int {
        var x = x
        while parent[x] != x { parent[x] = parent[parent[x]]; x = parent[x] }
        return x
    }
    @discardableResult mutating func union(_ a: Int, _ b: Int) -> Bool {
        var a = find(a), b = find(b)
        if a == b { return false }
        if size[a] < size[b] { swap(&a, &b) }
        parent[b] = a; size[a] += size[b]; components -= 1
        return true
    }
    mutating func connected(_ a: Int, _ b: Int) -> Bool { find(a) == find(b) }
    mutating func componentSize(_ x: Int) -> Int { size[find(x)] }
}

// MARK: - LCA by binary lifting

struct BinaryLiftingLCA {
    private var up: [[Int]]
    private let depth: [Int]
    private let LOG: Int
    /// parent[root] must be root itself.
    init(parent: [Int], depth: [Int]) {
        let n = parent.count
        var l = 1
        while (1 << l) < n { l += 1 }
        LOG = l; self.depth = depth
        up = [parent]
        for k in 1..<LOG { up.append((0..<n).map { up[k - 1][up[k - 1][$0]] }) }
    }
    func lca(_ a: Int, _ b: Int) -> Int {
        var a = a, b = b
        if depth[a] < depth[b] { swap(&a, &b) }
        let diff = depth[a] - depth[b]
        for k in 0..<LOG where (diff >> k) & 1 == 1 { a = up[k][a] }
        if a == b { return a }
        for k in stride(from: LOG - 1, through: 0, by: -1) where up[k][a] != up[k][b] { a = up[k][a]; b = up[k][b] }
        return up[0][a]
    }
}
