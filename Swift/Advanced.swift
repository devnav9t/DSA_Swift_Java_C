import Foundation

// Advanced structures and techniques: Merkle tree, K-D tree, Quadtree, rollback DSU, weighted DSU,
// Mo's algorithm, sqrt decomposition, Convex Hull Trick, Euler tour, tree helpers, Karger's min cut,
// hill climbing, simulated annealing and two classic approximation algorithms.

// MARK: - Merkle tree

/// Merkle tree: every parent stores a hash of its children, so one root hash summarises all the data.
/// (Uses a 64-bit mixing hash rather than SHA-256 to stay dependency-free.)
struct MerkleTree {
    private var levels: [[UInt64]] = []
    init(_ data: [String]) {
        var cur = data.map { hashString($0) }
        levels.append(cur)
        while cur.count > 1 {
            var next: [UInt64] = []
            var i = 0
            while i < cur.count {
                let right = i + 1 < cur.count ? cur[i + 1] : cur[i]
                next.append(mix(cur[i] &* 31 &+ mix(right)))
                i += 2
            }
            levels.append(next); cur = next
        }
    }
    var root: UInt64 { levels.last![0] }
}

// MARK: - K-D tree

/// 2-D K-D tree with nearest-neighbour search.
final class KdTree {
    private final class N { let x: Double, y: Double; var l: N?, r: N?; init(_ x: Double, _ y: Double) { self.x = x; self.y = y } }
    private var root: N?
    func insert(_ x: Double, _ y: Double) { root = ins(root, x, y, 0) }
    private func ins(_ n: N?, _ x: Double, _ y: Double, _ d: Int) -> N {
        guard let n = n else { return N(x, y) }
        let v = d == 0 ? x : y, nv = d == 0 ? n.x : n.y
        if v < nv { n.l = ins(n.l, x, y, 1 - d) } else { n.r = ins(n.r, x, y, 1 - d) }
        return n
    }
    func nearest(_ x: Double, _ y: Double) -> (x: Double, y: Double)? {
        var best = (d: Double.greatestFiniteMagnitude, x: 0.0, y: 0.0)
        func go(_ n: N?, _ d: Int) {
            guard let n = n else { return }
            let dist = ((n.x - x) * (n.x - x) + (n.y - y) * (n.y - y)).squareRoot()
            if dist < best.d { best = (dist, n.x, n.y) }
            let q = d == 0 ? x : y, nv = d == 0 ? n.x : n.y
            let (first, second) = q < nv ? (n.l, n.r) : (n.r, n.l)
            go(first, 1 - d)
            if abs(q - nv) < best.d { go(second, 1 - d) }
        }
        go(root, 0)
        return best.d == Double.greatestFiniteMagnitude ? nil : (best.x, best.y)
    }
}

// MARK: - Quadtree

/// Point quadtree over a square region; counts the points inside a query rectangle.
final class QuadTree {
    private let x: Double, y: Double, size: Double, cap: Int
    private var pts: [(Double, Double)] = []
    private var kids: [QuadTree]?
    init(x: Double, y: Double, size: Double, cap: Int) { self.x = x; self.y = y; self.size = size; self.cap = cap }

    @discardableResult func insert(_ px: Double, _ py: Double) -> Bool {
        if px < x || py < y || px >= x + size || py >= y + size { return false }
        if kids == nil && pts.count < cap { pts.append((px, py)); return true }
        if kids == nil { split() }
        for k in kids! where k.insert(px, py) { return true }
        return false
    }
    private func split() {
        let h = size / 2
        let k = [QuadTree(x: x, y: y, size: h, cap: cap), QuadTree(x: x + h, y: y, size: h, cap: cap),
                 QuadTree(x: x, y: y + h, size: h, cap: cap), QuadTree(x: x + h, y: y + h, size: h, cap: cap)]
        kids = k
        for p in pts { for q in k where q.insert(p.0, p.1) { break } }
        pts.removeAll()
    }
    func count(_ x1: Double, _ y1: Double, _ x2: Double, _ y2: Double) -> Int {
        if x2 < x || y2 < y || x1 >= x + size || y1 >= y + size { return 0 }
        var c = pts.filter { $0.0 >= x1 && $0.0 <= x2 && $0.1 >= y1 && $0.1 <= y2 }.count
        if let ks = kids { for k in ks { c += k.count(x1, y1, x2, y2) } }
        return c
    }
}

// MARK: - DSU variants

/// Union-Find with rollback (no path compression, so unions can be undone).
struct RollbackDSU {
    private var parent: [Int], size: [Int]
    private var history: [(child: Int, root: Int)] = []     // (-1, -1) = a union that did nothing
    init(_ n: Int) { parent = Array(0..<n); size = [Int](repeating: 1, count: n) }
    func find(_ x: Int) -> Int { var x = x; while parent[x] != x { x = parent[x] }; return x }
    @discardableResult mutating func union(_ a: Int, _ b: Int) -> Bool {
        var a = find(a), b = find(b)
        if a == b { history.append((-1, -1)); return false }
        if size[a] < size[b] { swap(&a, &b) }
        parent[b] = a; size[a] += size[b]; history.append((b, a))
        return true
    }
    mutating func rollback() {
        guard let h = history.popLast(), h.child != -1 else { return }
        size[h.root] -= size[h.child]; parent[h.child] = h.child
    }
    func connected(_ a: Int, _ b: Int) -> Bool { find(a) == find(b) }
}

/// Weighted DSU: tracks the difference value[x] - value[root].
final class WeightedDSU {
    private var p: [Int], diff: [Int]
    init(_ n: Int) { p = Array(0..<n); diff = [Int](repeating: 0, count: n) }
    func find(_ x: Int) -> Int {
        if p[x] == x { return x }
        let parent = p[x]
        let r = find(parent)
        diff[x] += diff[parent]; p[x] = r
        return r
    }
    /// Record that value[b] - value[a] = w.
    func union(_ a: Int, _ b: Int, _ w: Int) {
        let ra = find(a), rb = find(b)
        if ra == rb { return }
        p[rb] = ra; diff[rb] = diff[a] + w - diff[b]
    }
    /// Returns value[b] - value[a] (they must be connected).
    func difference(_ a: Int, _ b: Int) -> Int { _ = find(a); _ = find(b); return diff[b] - diff[a] }
}

// MARK: - Mo's algorithm and sqrt decomposition

/// Mo's algorithm: answers "number of distinct values in a[l...r]" for many offline queries.
func distinctInRanges(_ a: [Int], _ queries: [(Int, Int)]) -> [Int] {
    let n = a.count, block = max(1, Int(Double(n).squareRoot()))
    let order = Array(0..<queries.count).sorted { x, y in
        let bx = queries[x].0 / block, by = queries[y].0 / block
        if bx != by { return bx < by }
        return bx % 2 == 0 ? queries[x].1 < queries[y].1 : queries[x].1 > queries[y].1
    }
    var cnt = [Int](repeating: 0, count: (a.max() ?? 0) + 1), ans = [Int](repeating: 0, count: queries.count)
    var L = 0, R = -1, distinct = 0
    for qi in order {
        let (l, r) = queries[qi]
        while L > l { L -= 1; cnt[a[L]] += 1; if cnt[a[L]] == 1 { distinct += 1 } }
        while R < r { R += 1; cnt[a[R]] += 1; if cnt[a[R]] == 1 { distinct += 1 } }
        while L < l { cnt[a[L]] -= 1; if cnt[a[L]] == 0 { distinct -= 1 }; L += 1 }
        while R > r { cnt[a[R]] -= 1; if cnt[a[R]] == 0 { distinct -= 1 }; R -= 1 }
        ans[qi] = distinct
    }
    return ans
}

/// Square-root decomposition: point update, range sum in O(sqrt n).
struct SqrtDecomposition {
    private var a: [Int], blocks: [Int]
    private let bs: Int
    init(_ src: [Int]) {
        a = src; bs = max(1, Int(Double(src.count).squareRoot()))
        blocks = [Int](repeating: 0, count: (src.count + bs - 1) / bs)
        for i in 0..<src.count { blocks[i / bs] += src[i] }
    }
    mutating func update(_ i: Int, _ v: Int) { blocks[i / bs] += v - a[i]; a[i] = v }
    func sum(_ l: Int, _ r: Int) -> Int {
        var l = l, s = 0
        while l <= r && l % bs != 0 { s += a[l]; l += 1 }
        while l + bs - 1 <= r { s += blocks[l / bs]; l += bs }
        while l <= r { s += a[l]; l += 1 }
        return s
    }
}

// MARK: - Convex Hull Trick

/// Convex Hull Trick for MIN queries, with lines added in decreasing slope order.
struct ConvexHullTrick {
    private var lines: [(m: Int, b: Int)] = []
    private func bad(_ l1: (m: Int, b: Int), _ l2: (m: Int, b: Int), _ l3: (m: Int, b: Int)) -> Bool {
        Double(l3.b - l1.b) * Double(l1.m - l2.m) <= Double(l2.b - l1.b) * Double(l1.m - l3.m)
    }
    mutating func addLine(_ m: Int, _ b: Int) {
        let nl = (m: m, b: b)
        while lines.count >= 2 && bad(lines[lines.count - 2], lines[lines.count - 1], nl) { lines.removeLast() }
        lines.append(nl)
    }
    func query(_ x: Int) -> Int {
        var lo = 0, hi = lines.count - 1
        while lo < hi {
            let m = (lo + hi) / 2
            if lines[m].m * x + lines[m].b >= lines[m + 1].m * x + lines[m + 1].b { lo = m + 1 } else { hi = m }
        }
        return lines[lo].m * x + lines[lo].b
    }
}

// MARK: - Euler tour and tree helpers

/// Euler tour: tin/tout for every vertex, so "is u in the subtree of v?" is an O(1) check.
struct EulerTour {
    private(set) var tin: [Int], tout: [Int]
    init(_ tree: Graph, root: Int) {
        tin = [Int](repeating: 0, count: tree.n); tout = tin
        var timer = 0
        func dfs(_ u: Int, _ p: Int) {
            tin[u] = timer; timer += 1
            for e in tree.adj[u] where e.to != p { dfs(e.to, u) }
            tout[u] = timer; timer += 1
        }
        dfs(root, -1)
    }
    func isAncestor(_ v: Int, _ u: Int) -> Bool { tin[v] <= tin[u] && tout[u] <= tout[v] }
}

/// Subtree sizes by DFS.
func subtreeSizes(_ tree: Graph, _ root: Int) -> [Int] {
    var sz = [Int](repeating: 0, count: tree.n)
    func dfs(_ u: Int, _ p: Int) {
        sz[u] = 1
        for e in tree.adj[u] where e.to != p { dfs(e.to, u); sz[u] += sz[e.to] }
    }
    dfs(root, -1)
    return sz
}

/// Tree diameter (in edges) with two BFS passes.
func treeDiameter(_ tree: Graph) -> Int {
    let d0 = bfsDistances(tree, 0)
    var far = 0
    for i in 0..<d0.count where d0[i] > d0[far] { far = i }
    return bfsDistances(tree, far).max()!
}

/// Centroid: removing it leaves no component larger than n/2.
func centroid(_ tree: Graph) -> Int {
    let sz = subtreeSizes(tree, 0), n = tree.n
    var u = 0, parent = -1, moved = true
    while moved {
        moved = false
        for e in tree.adj[u] where e.to != parent && sz[e.to] > n / 2 { parent = u; u = e.to; moved = true; break }
    }
    return u
}

// MARK: - Randomised / optimisation techniques

/// Karger's randomised contraction, repeated many times. Edges are (u, v).
func kargerMinCut(_ n: Int, _ edges: [(Int, Int)], trials: Int, _ rng: inout SeededRNG) -> Int {
    var best = Int.max
    for _ in 0..<trials {
        var d = DSU(n)
        var comps = n
        for e in edges.shuffled(using: &rng) {
            if comps == 2 { break }
            if d.union(e.0, e.1) { comps -= 1 }
        }
        var cut = 0
        for e in edges where !d.connected(e.0, e.1) { cut += 1 }
        best = min(best, cut)
    }
    return best
}

/// Hill climbing on f(x) over integers in [lo, hi]; returns the best x found.
func hillClimb(_ f: (Int) -> Double, _ lo: Int, _ hi: Int, _ rng: inout SeededRNG) -> Int {
    var x = Int.random(in: lo...hi, using: &rng)
    while true {
        var best = x
        if x > lo && f(x - 1) > f(best) { best = x - 1 }
        if x < hi && f(x + 1) > f(best) { best = x + 1 }
        if best == x { return x }
        x = best
    }
}

/// Simulated annealing to minimise f(x); accepts worse moves with probability exp(-delta / T).
func simulatedAnnealing(_ f: (Double) -> Double, start: Double, seed: UInt64) -> Double {
    var rng = SeededRNG(seed: seed)
    var x = start, best = x, T = 10.0
    while T > 1e-4 {
        let nx = x + (Double.random(in: 0..<1, using: &rng) - 0.5) * 2
        let delta = f(nx) - f(x)
        if delta < 0 || Double.random(in: 0..<1, using: &rng) < exp(-delta / T) { x = nx }
        if f(x) < f(best) { best = x }
        T *= 0.999
    }
    return best
}

/// 2-approximation for vertex cover: take both ends of any uncovered edge.
func vertexCoverApprox(_ edges: [(Int, Int)]) -> Set<Int> {
    var cover = Set<Int>()
    for e in edges where !cover.contains(e.0) && !cover.contains(e.1) { cover.insert(e.0); cover.insert(e.1) }
    return cover
}

/// Greedy set-cover approximation: repeatedly pick the set that covers the most uncovered items.
func setCoverGreedy(_ universe: Set<Int>, _ sets: [Set<Int>]) -> [Int] {
    var left = universe, chosen: [Int] = []
    while !left.isEmpty {
        var bestI = -1, bestGain = 0
        for i in 0..<sets.count { let g = sets[i].intersection(left).count; if g > bestGain { bestGain = g; bestI = i } }
        if bestI < 0 { break }
        chosen.append(bestI); left.subtract(sets[bestI])
    }
    return chosen
}
