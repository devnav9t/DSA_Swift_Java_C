import Foundation

// Graph data structures and algorithms. Vertices are 0..<n.

let INF = Int.max / 4

struct Edge {
    let from: Int, to: Int, w: Int
}

/// Graph stored as an adjacency list (also offers a matrix view).
final class Graph {
    let n: Int
    let directed: Bool
    private(set) var adj: [[Edge]]
    private(set) var edges: [Edge] = []

    init(_ n: Int, directed: Bool) {
        self.n = n; self.directed = directed
        adj = Array(repeating: [], count: n)
    }
    func addEdge(_ u: Int, _ v: Int, _ w: Int = 1) {
        adj[u].append(Edge(from: u, to: v, w: w))
        edges.append(Edge(from: u, to: v, w: w))
        if !directed { adj[v].append(Edge(from: v, to: u, w: w)) }
    }
    func adjacencyMatrix() -> [[Int]] {
        var m = Array(repeating: Array(repeating: INF, count: n), count: n)
        for i in 0..<n { m[i][i] = 0 }
        for e in edges {
            m[e.from][e.to] = min(m[e.from][e.to], e.w)
            if !directed { m[e.to][e.from] = min(m[e.to][e.from], e.w) }
        }
        return m
    }
}

// MARK: - Traversals

func bfs(_ g: Graph, _ s: Int) -> [Int] {
    var order: [Int] = [], seen = [Bool](repeating: false, count: g.n)
    var q = [s], i = 0
    seen[s] = true
    while i < q.count {
        let u = q[i]; i += 1
        order.append(u)
        for e in g.adj[u] where !seen[e.to] { seen[e.to] = true; q.append(e.to) }
    }
    return order
}

func dfsRecursive(_ g: Graph, _ s: Int) -> [Int] {
    var order: [Int] = [], seen = [Bool](repeating: false, count: g.n)
    func go(_ u: Int) {
        seen[u] = true; order.append(u)
        for e in g.adj[u] where !seen[e.to] { go(e.to) }
    }
    go(s)
    return order
}

func dfsIterative(_ g: Graph, _ s: Int) -> [Int] {
    var order: [Int] = [], seen = [Bool](repeating: false, count: g.n)
    var st = [s]
    while let u = st.popLast() {
        if seen[u] { continue }
        seen[u] = true; order.append(u)
        for e in g.adj[u].reversed() where !seen[e.to] { st.append(e.to) }   // same order as recursive
    }
    return order
}

/// Shortest path (edge count) from s to every vertex; -1 if unreachable.
func bfsDistances(_ g: Graph, _ s: Int) -> [Int] { multiSourceBfs(g, [s]) }

/// Multi-source BFS.
func multiSourceBfs(_ g: Graph, _ sources: [Int]) -> [Int] {
    var d = [Int](repeating: -1, count: g.n)
    var q: [Int] = [], i = 0
    for s in sources { d[s] = 0; q.append(s) }
    while i < q.count {
        let u = q[i]; i += 1
        for e in g.adj[u] where d[e.to] < 0 { d[e.to] = d[u] + 1; q.append(e.to) }
    }
    return d
}

/// 0-1 BFS: edge weights must be 0 or 1. Uses a deque (here: two stacks via an array of arrays).
func zeroOneBfs(_ g: Graph, _ s: Int) -> [Int] {
    var d = [Int](repeating: INF, count: g.n)
    var dq = CircularDeque()
    d[s] = 0; dq.addLast(s)
    while let u = dq.removeFirst() {
        for e in g.adj[u] where d[u] + e.w < d[e.to] {
            d[e.to] = d[u] + e.w
            if e.w == 0 { dq.addFirst(e.to) } else { dq.addLast(e.to) }
        }
    }
    return d
}

/// Flood fill on a grid: recolours the connected region and returns its size.
@discardableResult func floodFill(_ grid: inout [[Int]], _ r: Int, _ c: Int, _ newColor: Int) -> Int {
    let old = grid[r][c]
    if old == newColor { return 0 }
    var count = 0
    var st = [(r, c)]
    while let (y, x) = st.popLast() {
        if y < 0 || x < 0 || y >= grid.count || x >= grid[0].count || grid[y][x] != old { continue }
        grid[y][x] = newColor; count += 1
        st.append((y + 1, x)); st.append((y - 1, x)); st.append((y, x + 1)); st.append((y, x - 1))
    }
    return count
}
/// Number of islands (4-directional) in a 0/1 grid.
func countIslands(_ grid: [[Int]]) -> Int {
    var g = grid, n = 0
    for i in 0..<g.count { for j in 0..<g[0].count where g[i][j] == 1 { floodFill(&g, i, j, 2); n += 1 } }
    return n
}
func connectedComponents(_ g: Graph) -> Int {
    var seen = [Bool](repeating: false, count: g.n), c = 0
    func go(_ u: Int) { seen[u] = true; for e in g.adj[u] where !seen[e.to] { go(e.to) } }
    for i in 0..<g.n where !seen[i] { c += 1; go(i) }
    return c
}

// MARK: - Cycle detection

/// Undirected: DFS that ignores the edge we came from. (Assumes no parallel edges.)
func hasCycleUndirected(_ g: Graph) -> Bool {
    var seen = [Bool](repeating: false, count: g.n)
    func go(_ u: Int, _ parent: Int) -> Bool {
        seen[u] = true
        for e in g.adj[u] {
            if !seen[e.to] { if go(e.to, u) { return true } }
            else if e.to != parent { return true }
        }
        return false
    }
    for i in 0..<g.n where !seen[i] { if go(i, -1) { return true } }
    return false
}
/// Directed: DFS with colours (0 = new, 1 = on current path, 2 = done).
func hasCycleDirected(_ g: Graph) -> Bool {
    var color = [Int](repeating: 0, count: g.n)
    func go(_ u: Int) -> Bool {
        color[u] = 1
        for e in g.adj[u] {
            if color[e.to] == 1 { return true }
            if color[e.to] == 0 && go(e.to) { return true }
        }
        color[u] = 2
        return false
    }
    for i in 0..<g.n where color[i] == 0 { if go(i) { return true } }
    return false
}

// MARK: - Shortest paths

/// Dijkstra with a priority queue (lazy deletion). Non-negative weights only.
func dijkstra(_ g: Graph, _ s: Int) -> [Int] {
    var d = [Int](repeating: INF, count: g.n)
    var pq = Heap<(Int, Int)>(before: { $0.0 < $1.0 })
    d[s] = 0; pq.push((0, s))
    while let (du, u) = pq.pop() {
        if du > d[u] { continue }
        for e in g.adj[u] where d[u] + e.w < d[e.to] { d[e.to] = d[u] + e.w; pq.push((d[e.to], e.to)) }
    }
    return d
}
/// Dijkstra that also rebuilds the actual path from s to t (empty if unreachable).
func shortestPath(_ g: Graph, _ s: Int, _ t: Int) -> [Int] {
    var d = [Int](repeating: INF, count: g.n), prev = [Int](repeating: -1, count: g.n)
    var pq = Heap<(Int, Int)>(before: { $0.0 < $1.0 })
    d[s] = 0; pq.push((0, s))
    while let (du, u) = pq.pop() {
        if du > d[u] { continue }
        for e in g.adj[u] where d[u] + e.w < d[e.to] { d[e.to] = d[u] + e.w; prev[e.to] = u; pq.push((d[e.to], e.to)) }
    }
    if d[t] >= INF { return [] }
    var path: [Int] = [], v = t
    while v != -1 { path.append(v); v = prev[v] }
    return path.reversed()
}
/// Bellman-Ford. Returns nil if a negative cycle is reachable from s.
func bellmanFord(_ g: Graph, _ s: Int) -> [Int]? {
    var d = [Int](repeating: INF, count: g.n)
    d[s] = 0
    func relax(_ e: Edge) -> Bool {
        var changed = false
        if d[e.from] < INF && d[e.from] + e.w < d[e.to] { d[e.to] = d[e.from] + e.w; changed = true }
        if !g.directed && d[e.to] < INF && d[e.to] + e.w < d[e.from] { d[e.from] = d[e.to] + e.w; changed = true }
        return changed
    }
    for _ in 0..<max(0, g.n - 1) {
        var changed = false
        for e in g.edges { if relax(e) { changed = true } }
        if !changed { break }
    }
    for e in g.edges { if relax(e) { return nil } }
    return d
}
/// Floyd-Warshall: all-pairs shortest paths.
func floydWarshall(_ g: Graph) -> [[Int]] {
    var d = g.adjacencyMatrix()
    for k in 0..<g.n { for i in 0..<g.n { for j in 0..<g.n where d[i][k] < INF && d[k][j] < INF && d[i][k] + d[k][j] < d[i][j] { d[i][j] = d[i][k] + d[k][j] } } }
    return d
}
/// Shortest path in a DAG using topological order (works with negative weights).
func dagShortestPath(_ g: Graph, _ s: Int) -> [Int] {
    var d = [Int](repeating: INF, count: g.n)
    d[s] = 0
    for u in topoSortDfs(g) where d[u] < INF { for e in g.adj[u] { d[e.to] = min(d[e.to], d[u] + e.w) } }
    return d
}
/// A* on a grid (0 = free, 1 = wall), 4 directions, Manhattan heuristic. Returns path length or -1.
func aStarGrid(_ grid: [[Int]], _ sr: Int, _ sc: Int, _ tr: Int, _ tc: Int) -> Int {
    let R = grid.count, C = grid[0].count
    if grid[sr][sc] == 1 || grid[tr][tc] == 1 { return -1 }
    var best = Array(repeating: Array(repeating: Int.max, count: C), count: R)
    struct Item { let f: Int, g: Int, r: Int, c: Int }
    var pq = Heap<Item>(before: { $0.f < $1.f })
    best[sr][sc] = 0
    pq.push(Item(f: abs(sr - tr) + abs(sc - tc), g: 0, r: sr, c: sc))
    let dr = [1, -1, 0, 0], dc = [0, 0, 1, -1]
    while let t = pq.pop() {
        if t.r == tr && t.c == tc { return t.g }
        if t.g > best[t.r][t.c] { continue }
        for k in 0..<4 {
            let nr = t.r + dr[k], nc = t.c + dc[k]
            if nr < 0 || nc < 0 || nr >= R || nc >= C || grid[nr][nc] == 1 { continue }
            let ng = t.g + 1
            if ng < best[nr][nc] { best[nr][nc] = ng; pq.push(Item(f: ng + abs(nr - tr) + abs(nc - tc), g: ng, r: nr, c: nc)) }
        }
    }
    return -1
}

// MARK: - Topological sort

/// Kahn's algorithm (BFS). Returns [] if the graph has a cycle.
func topoSortKahn(_ g: Graph) -> [Int] {
    var indeg = [Int](repeating: 0, count: g.n)
    for e in g.edges { indeg[e.to] += 1 }
    var q = (0..<g.n).filter { indeg[$0] == 0 }, i = 0
    var out: [Int] = []
    while i < q.count {
        let u = q[i]; i += 1
        out.append(u)
        for e in g.adj[u] { indeg[e.to] -= 1; if indeg[e.to] == 0 { q.append(e.to) } }
    }
    return out.count == g.n ? out : []
}
/// DFS-based topological sort (reverse post-order). Assumes a DAG.
func topoSortDfs(_ g: Graph) -> [Int] {
    var seen = [Bool](repeating: false, count: g.n), post: [Int] = []
    func go(_ u: Int) { seen[u] = true; for e in g.adj[u] where !seen[e.to] { go(e.to) }; post.append(u) }
    for i in 0..<g.n where !seen[i] { go(i) }
    return post.reversed()
}

// MARK: - Minimum spanning tree

/// Kruskal: sort edges, add the cheapest that does not form a cycle (uses DSU). Returns total weight.
func kruskal(_ g: Graph) -> Int {
    var dsu = DSU(g.n), total = 0
    for e in g.edges.sorted(by: { $0.w < $1.w }) where dsu.union(e.from, e.to) { total += e.w }
    return total
}
/// Prim with a priority queue, starting at vertex 0. Graph must be undirected and connected.
func prim(_ g: Graph) -> Int {
    var inTree = [Bool](repeating: false, count: g.n), total = 0
    var pq = Heap<(Int, Int)>(before: { $0.0 < $1.0 })
    pq.push((0, 0))
    while let (w, u) = pq.pop() {
        if inTree[u] { continue }
        inTree[u] = true; total += w
        for e in g.adj[u] where !inTree[e.to] { pq.push((e.w, e.to)) }
    }
    return total
}

// MARK: - Connectivity

/// Kosaraju's algorithm. Returns a component id for each vertex.
func kosarajuScc(_ g: Graph) -> [Int] {
    let order = topoSortDfs(g)                       // decreasing finish time
    var rev = [[Int]](repeating: [], count: g.n)
    for e in g.edges { rev[e.to].append(e.from) }
    var comp = [Int](repeating: -1, count: g.n), c = 0
    for s in order where comp[s] == -1 {
        var st = [s]; comp[s] = c
        while let u = st.popLast() { for v in rev[u] where comp[v] == -1 { comp[v] = c; st.append(v) } }
        c += 1
    }
    return comp
}
func sccCount(_ comp: [Int]) -> Int { (comp.max() ?? -1) + 1 }

/// Bridges in an undirected graph (Tarjan low-link). Each bridge is (u, v).
func bridges(_ g: Graph) -> [(Int, Int)] {
    var tin = [Int](repeating: -1, count: g.n), low = tin, timer = 0
    var out: [(Int, Int)] = []
    func go(_ u: Int, _ p: Int) {
        tin[u] = timer; low[u] = timer; timer += 1
        for e in g.adj[u] where e.to != p {
            if tin[e.to] != -1 { low[u] = min(low[u], tin[e.to]) }
            else {
                go(e.to, u)
                low[u] = min(low[u], low[e.to])
                if low[e.to] > tin[u] { out.append((u, e.to)) }
            }
        }
    }
    for i in 0..<g.n where tin[i] == -1 { go(i, -1) }
    return out
}
/// Articulation points (cut vertices) of an undirected graph.
func articulationPoints(_ g: Graph) -> Set<Int> {
    var tin = [Int](repeating: -1, count: g.n), low = tin, timer = 0
    var out = Set<Int>()
    func go(_ u: Int, _ p: Int) {
        tin[u] = timer; low[u] = timer; timer += 1
        var children = 0
        for e in g.adj[u] where e.to != p {
            if tin[e.to] != -1 { low[u] = min(low[u], tin[e.to]) }
            else {
                go(e.to, u)
                low[u] = min(low[u], low[e.to])
                if low[e.to] >= tin[u] && p != -1 { out.insert(u) }
                children += 1
            }
        }
        if p == -1 && children > 1 { out.insert(u) }
    }
    for i in 0..<g.n where tin[i] == -1 { go(i, -1) }
    return out
}
func isBipartite(_ g: Graph) -> Bool {
    var color = [Int](repeating: -1, count: g.n)
    for s in 0..<g.n where color[s] == -1 {
        var q = [s], i = 0
        color[s] = 0
        while i < q.count {
            let u = q[i]; i += 1
            for e in g.adj[u] {
                if color[e.to] == -1 { color[e.to] = 1 - color[u]; q.append(e.to) }
                else if color[e.to] == color[u] { return false }
            }
        }
    }
    return true
}

// MARK: - Network flow and matching

/// Edmonds-Karp (Ford-Fulkerson with BFS) max-flow on a capacity matrix.
func maxFlow(_ capacity: [[Int]], _ s: Int, _ t: Int) -> Int {
    let n = capacity.count
    var res = capacity, flow = 0
    while true {
        var prev = [Int](repeating: -1, count: n)
        prev[s] = s
        var q = [s], i = 0
        while i < q.count && prev[t] == -1 {
            let u = q[i]; i += 1
            for v in 0..<n where prev[v] == -1 && res[u][v] > 0 { prev[v] = u; q.append(v) }
        }
        if prev[t] == -1 { return flow }
        var push = Int.max, v = t
        while v != s { push = min(push, res[prev[v]][v]); v = prev[v] }
        v = t
        while v != s { res[prev[v]][v] -= push; res[v][prev[v]] += push; v = prev[v] }
        flow += push
    }
}
/// Maximum bipartite matching with augmenting paths (Kuhn). adj[left] = list of right vertices.
func bipartiteMatching(_ adj: [[Int]], rightSize: Int) -> Int {
    var matchR = [Int](repeating: -1, count: rightSize)
    func augment(_ u: Int, _ seen: inout [Bool]) -> Bool {
        for v in adj[u] where !seen[v] {
            seen[v] = true
            if matchR[v] == -1 || augment(matchR[v], &seen) { matchR[v] = u; return true }
        }
        return false
    }
    var result = 0
    for u in 0..<adj.count { var seen = [Bool](repeating: false, count: rightSize); if augment(u, &seen) { result += 1 } }
    return result
}

// MARK: - Euler path (Hierholzer)

/// Eulerian path/circuit of an undirected graph; empty if none exists.
func eulerianPath(_ g: Graph) -> [Int] {
    var odd = 0, start = 0
    for i in 0..<g.n where g.adj[i].count % 2 == 1 { odd += 1; start = i }
    if odd != 0 && odd != 2 { return [] }
    if odd == 0 { if let s = (0..<g.n).first(where: { !g.adj[$0].isEmpty }) { start = s } }
    var a = [[(to: Int, id: Int)]](repeating: [], count: g.n)
    for (id, e) in g.edges.enumerated() { a[e.from].append((e.to, id)); a[e.to].append((e.from, id)) }
    var used = [Bool](repeating: false, count: g.edges.count)
    var ptr = [Int](repeating: 0, count: g.n)
    var path: [Int] = [], st = [start]
    while let u = st.last {
        while ptr[u] < a[u].count && used[a[u][ptr[u]].id] { ptr[u] += 1 }
        if ptr[u] == a[u].count { path.append(u); st.removeLast() }
        else { let e = a[u][ptr[u]]; used[e.id] = true; st.append(e.to) }
    }
    return path.count == g.edges.count + 1 ? path.reversed() : []
}

// MARK: - Colouring and closure

/// Greedy colouring: each vertex gets the smallest colour not used by its neighbours.
func greedyColoring(_ g: Graph) -> [Int] {
    var color = [Int](repeating: -1, count: g.n)
    for u in 0..<g.n {
        let used = Set(g.adj[u].compactMap { color[$0.to] >= 0 ? color[$0.to] : nil })
        var c = 0
        while used.contains(c) { c += 1 }
        color[u] = c
    }
    return color
}
func transitiveClosure(_ g: Graph) -> [[Bool]] {
    var r = Array(repeating: Array(repeating: false, count: g.n), count: g.n)
    for i in 0..<g.n { r[i][i] = true }
    for e in g.edges { r[e.from][e.to] = true; if !g.directed { r[e.to][e.from] = true } }
    for k in 0..<g.n { for i in 0..<g.n where r[i][k] { for j in 0..<g.n where r[k][j] { r[i][j] = true } } }
    return r
}
