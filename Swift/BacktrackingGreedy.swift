import Foundation

// Backtracking and greedy algorithms.

// MARK: - Backtracking

func subsets(_ a: [Int]) -> [[Int]] {
    var res: [[Int]] = [], cur: [Int] = []
    func go(_ i: Int) {
        if i == a.count { res.append(cur); return }
        go(i + 1)                                   // skip a[i]
        cur.append(a[i]); go(i + 1); cur.removeLast() // take a[i]
    }
    go(0)
    return res
}

func permutations(_ a: [Int]) -> [[Int]] {
    var res: [[Int]] = [], cur: [Int] = [], used = [Bool](repeating: false, count: a.count)
    func go() {
        if cur.count == a.count { res.append(cur); return }
        for i in 0..<a.count where !used[i] {
            used[i] = true; cur.append(a[i])
            go()
            cur.removeLast(); used[i] = false
        }
    }
    go()
    return res
}

/// All k-combinations of 1...n.
func combinations(_ n: Int, _ k: Int) -> [[Int]] {
    var res: [[Int]] = [], cur: [Int] = []
    func go(_ start: Int) {
        if cur.count == k { res.append(cur); return }
        if start > n { return }
        for i in start...n { cur.append(i); go(i + 1); cur.removeLast() }
    }
    go(1)
    return res
}

/// Combination Sum: candidates can be reused.
func combinationSum(_ c: [Int], _ target: Int) -> [[Int]] {
    let a = c.sorted()
    var res: [[Int]] = [], cur: [Int] = []
    func go(_ rem: Int, _ start: Int) {
        if rem == 0 { res.append(cur); return }
        var i = start
        while i < a.count && a[i] <= rem { cur.append(a[i]); go(rem - a[i], i); cur.removeLast(); i += 1 }
    }
    go(target, 0)
    return res
}

/// Number of N-Queens solutions (column / diagonal bitmasks give fast pruning).
func nQueens(_ n: Int) -> Int {
    func go(_ row: Int, _ cols: Int, _ d1: Int, _ d2: Int) -> Int {
        if row == n { return 1 }
        var count = 0
        for c in 0..<n {
            let a = 1 << c, b = 1 << (row + c), d = 1 << (row - c + n - 1)
            if cols & a != 0 || d1 & b != 0 || d2 & d != 0 { continue }
            count += go(row + 1, cols | a, d1 | b, d2 | d)
        }
        return count
    }
    return go(0, 0, 0, 0)
}
/// One N-Queens placement: result[row] = column, or nil.
func nQueensOne(_ n: Int) -> [Int]? {
    var pos = [Int](repeating: 0, count: n)
    func place(_ row: Int) -> Bool {
        if row == n { return true }
        for c in 0..<n {
            var ok = true
            for r in 0..<row where pos[r] == c || abs(pos[r] - c) == row - r { ok = false; break }
            if ok { pos[row] = c; if place(row + 1) { return true } }
        }
        return false
    }
    return place(0) ? pos : nil
}

/// Sudoku solver (0 = empty). Modifies the board; returns true if solved.
func solveSudoku(_ b: inout [[Int]]) -> Bool {
    func ok(_ r: Int, _ c: Int, _ v: Int) -> Bool {
        for i in 0..<9 where b[r][i] == v || b[i][c] == v || b[r / 3 * 3 + i / 3][c / 3 * 3 + i % 3] == v { return false }
        return true
    }
    func go() -> Bool {
        for r in 0..<9 { for c in 0..<9 where b[r][c] == 0 {
            for v in 1...9 where ok(r, c, v) {
                b[r][c] = v
                if go() { return true }
                b[r][c] = 0
            }
            return false
        } }
        return true
    }
    return go()
}

/// Rat in a maze: 1 = open. Returns the path as D/L/R/U letters (first found in D, L, R, U order) or nil.
func ratInMaze(_ m: [[Int]]) -> String? {
    let n = m.count
    if m[0][0] == 0 { return nil }
    let dr = [1, 0, 0, -1], dc = [0, -1, 1, 0], ch: [Character] = ["D", "L", "R", "U"]
    var seen = Array(repeating: Array(repeating: false, count: n), count: n)
    var path: [Character] = []
    func go(_ r: Int, _ c: Int) -> Bool {
        if r == n - 1 && c == n - 1 { return true }
        seen[r][c] = true
        for k in 0..<4 {
            let nr = r + dr[k], nc = c + dc[k]
            if nr < 0 || nc < 0 || nr >= n || nc >= n || m[nr][nc] == 0 || seen[nr][nc] { continue }
            path.append(ch[k])
            if go(nr, nc) { return true }
            path.removeLast()
        }
        seen[r][c] = false
        return false
    }
    return go(0, 0) ? String(path) : nil
}

/// Word search: is the word in the grid (adjacent cells, no reuse)?
func wordSearch(_ grid: [[Character]], _ w: String) -> Bool {
    var g = grid
    let W = Array(w)
    func go(_ k: Int, _ r: Int, _ c: Int) -> Bool {
        if k == W.count { return true }
        if r < 0 || c < 0 || r >= g.count || c >= g[0].count || g[r][c] != W[k] { return false }
        let t = g[r][c]; g[r][c] = "#"
        let ok = go(k + 1, r + 1, c) || go(k + 1, r - 1, c) || go(k + 1, r, c + 1) || go(k + 1, r, c - 1)
        g[r][c] = t
        return ok
    }
    for i in 0..<g.count { for j in 0..<g[0].count where go(0, i, j) { return true } }
    return false
}

func generateParentheses(_ n: Int) -> [String] {
    var res: [String] = [], cur: [Character] = []
    func go(_ open: Int, _ close: Int) {
        if cur.count == 2 * n { res.append(String(cur)); return }
        if open < n { cur.append("("); go(open + 1, close); cur.removeLast() }
        if close < open { cur.append(")"); go(open, close + 1); cur.removeLast() }
    }
    go(0, 0)
    return res
}

func palindromePartitions(_ s: String) -> [[String]] {
    let S = Array(s)
    var res: [[String]] = [], cur: [String] = []
    func go(_ start: Int) {
        if start == S.count { res.append(cur); return }
        for e in (start + 1)...S.count {
            let p = String(S[start..<e])
            if isPalindrome(p) { cur.append(p); go(e); cur.removeLast() }
        }
    }
    go(0)
    return res
}

/// Can the graph be coloured with m colours so neighbours differ?
func graphColoring(_ g: Graph, _ m: Int) -> Bool {
    var color = [Int](repeating: 0, count: g.n)
    func go(_ v: Int) -> Bool {
        if v == g.n { return true }
        for c in 1...m where !g.adj[v].contains(where: { color[$0.to] == c }) {
            color[v] = c
            if go(v + 1) { return true }
            color[v] = 0
        }
        return false
    }
    return go(0)
}

/// Does a Hamiltonian path exist? (backtracking from every start vertex)
func hamiltonianPath(_ g: Graph) -> Bool {
    var seen = [Bool](repeating: false, count: g.n)
    func go(_ u: Int, _ count: Int) -> Bool {
        if count == g.n { return true }
        for e in g.adj[u] where !seen[e.to] {
            seen[e.to] = true
            if go(e.to, count + 1) { return true }
            seen[e.to] = false
        }
        return false
    }
    for s in 0..<g.n {
        seen = [Bool](repeating: false, count: g.n); seen[s] = true
        if go(s, 1) { return true }
    }
    return false
}

/// Knight's tour on an n x n board using Warnsdorff's heuristic. Returns move numbers or nil.
func knightsTour(_ n: Int) -> [[Int]]? {
    var b = Array(repeating: Array(repeating: -1, count: n), count: n)
    let dx = [2, 1, -1, -2, -2, -1, 1, 2], dy = [1, 2, 2, 1, -1, -2, -2, -1]
    func degree(_ x: Int, _ y: Int) -> Int {
        var d = 0
        for k in 0..<8 { let nx = x + dx[k], ny = y + dy[k]; if nx >= 0 && ny >= 0 && nx < n && ny < n && b[nx][ny] == -1 { d += 1 } }
        return d
    }
    func go(_ x: Int, _ y: Int, _ step: Int) -> Bool {
        if step == n * n { return true }
        var next: [(x: Int, y: Int, deg: Int)] = []
        for k in 0..<8 {
            let nx = x + dx[k], ny = y + dy[k]
            if nx >= 0 && ny >= 0 && nx < n && ny < n && b[nx][ny] == -1 { next.append((nx, ny, degree(nx, ny))) }
        }
        next.sort { $0.deg < $1.deg }               // Warnsdorff: fewest onward moves first
        for t in next {
            b[t.x][t.y] = step
            if go(t.x, t.y, step + 1) { return true }
            b[t.x][t.y] = -1
        }
        return false
    }
    b[0][0] = 0
    return go(0, 0, 1) ? b : nil
}

// MARK: - Greedy

/// Activity selection: max number of non-overlapping activities {start, end}.
func activitySelection(_ acts: [(Int, Int)]) -> Int {
    var count = 0, end = Int.min
    for a in acts.sorted(by: { $0.1 < $1.1 }) where a.0 >= end { count += 1; end = a.1 }
    return count
}
/// Minimum number of intervals to remove so none overlap.
func eraseOverlapIntervals(_ iv: [(Int, Int)]) -> Int { iv.count - activitySelection(iv) }

/// Fractional knapsack: items can be split.
func fractionalKnapsack(_ wt: [Int], _ val: [Int], _ capacity: Int) -> Double {
    let idx = Array(0..<wt.count).sorted { Double(val[$0]) / Double(wt[$0]) > Double(val[$1]) / Double(wt[$1]) }
    var total = 0.0, cap = capacity
    for i in idx {
        if cap == 0 { break }
        let take = min(cap, wt[i])
        total += Double(val[i]) * Double(take) / Double(wt[i]); cap -= take
    }
    return total
}

/// Job sequencing: jobs (deadline, profit); each takes 1 time unit. Returns max profit.
func jobSequencing(_ jobs: [(Int, Int)]) -> Int {
    let a = jobs.sorted { $0.1 > $1.1 }
    let maxD = a.map { $0.0 }.max() ?? 0
    var slot = [Bool](repeating: false, count: maxD + 1), profit = 0
    for j in a {
        var t = min(maxD, j.0)
        while t > 0 { if !slot[t] { slot[t] = true; profit += j.1; break }; t -= 1 }
    }
    return profit
}

/// Huffman coding: returns a map character -> code.
func huffman(_ text: String) -> [Character: String] {
    final class Node {
        let ch: Character?, freq: Int, order: Int, l: Node?, r: Node?
        init(_ ch: Character?, _ freq: Int, _ order: Int, _ l: Node? = nil, _ r: Node? = nil) { self.ch = ch; self.freq = freq; self.order = order; self.l = l; self.r = r }
    }
    var f: [Character: Int] = [:]
    for c in text { f[c, default: 0] += 1 }
    var counter = 0
    var pq = Heap<Node>(before: { $0.freq != $1.freq ? $0.freq < $1.freq : $0.order < $1.order })
    for k in f.keys.sorted() { pq.push(Node(k, f[k]!, counter)); counter += 1 }
    var codes: [Character: String] = [:]
    if pq.count == 1 { codes[pq.peek!.ch!] = "0"; return codes }
    while pq.count > 1 {
        let a = pq.pop()!, b = pq.pop()!
        pq.push(Node(nil, a.freq + b.freq, counter, a, b)); counter += 1
    }
    var st: [(Node, String)] = [(pq.pop()!, "")]
    while let (n, code) = st.popLast() {
        if let c = n.ch { codes[c] = code }
        else { st.append((n.r!, code + "1")); st.append((n.l!, code + "0")) }
    }
    return codes
}

/// Optimal merge pattern: minimum total cost to merge files of the given sizes.
func optimalMerge(_ sizes: [Int]) -> Int {
    var pq = Heap<Int>(sizes)
    var cost = 0
    while pq.count > 1 { let x = pq.pop()! + pq.pop()!; cost += x; pq.push(x) }
    return cost
}

/// Gas station: index to start from to finish the circuit, or -1.
func gasStation(_ gas: [Int], _ cost: [Int]) -> Int {
    var total = 0, tank = 0, start = 0
    for i in 0..<gas.count {
        let d = gas[i] - cost[i]
        total += d; tank += d
        if tank < 0 { start = i + 1; tank = 0 }
    }
    return total >= 0 ? start : -1
}

/// Jump Game: can you reach the last index?
func canJump(_ a: [Int]) -> Bool {
    var far = 0
    for i in 0..<a.count { if i > far { return false }; far = max(far, i + a[i]) }
    return true
}

/// Minimum platforms needed so no train waits.
func minPlatforms(_ arr: [Int], _ dep: [Int]) -> Int {
    let a = arr.sorted(), d = dep.sorted()
    var need = 0, best = 0, j = 0
    for i in 0..<a.count {
        while d[j] < a[i] { j += 1; need -= 1 }
        need += 1; best = max(best, need)
    }
    return best
}

/// Minimum arrows to burst balloons (xstart, xend).
func minArrows(_ pts: [(Int, Int)]) -> Int {
    if pts.isEmpty { return 0 }
    let p = pts.sorted { $0.1 < $1.1 }
    var arrows = 1, end = p[0].1
    for q in p where q.0 > end { arrows += 1; end = q.1 }
    return arrows
}

/// Minimum meeting rooms (greedy with a min-heap of end times).
func meetingRooms(_ iv: [(Int, Int)]) -> Int {
    var ends = Heap<Int>()
    for x in iv.sorted(by: { $0.0 < $1.0 }) {
        if let e = ends.peek, e <= x.0 { _ = ends.pop() }
        ends.push(x.1)
    }
    return ends.count
}

/// Minimum CPU time to run tasks (letters A-Z) with a cooldown n between equal tasks.
func taskScheduler(_ tasks: [Character], _ n: Int) -> Int {
    var f = [Int](repeating: 0, count: 26)
    for c in tasks { f[Int(c.asciiValue! - 65)] += 1 }
    let mx = f.max() ?? 0, maxCount = f.filter { $0 == mx }.count
    return max(tasks.count, (mx - 1) * (n + 1) + maxCount)
}

/// Greedy coin change (only correct for canonical coin systems such as 1, 5, 10, 25).
func greedyCoins(_ coinsDesc: [Int], _ amount: Int) -> Int {
    var count = 0, rest = amount
    for c in coinsDesc { count += rest / c; rest %= c }
    return rest == 0 ? count : -1
}
