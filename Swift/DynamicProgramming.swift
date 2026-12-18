import Foundation

// Dynamic programming classics. Each function states the DP "state" in its comment.

// MARK: - Foundations

/// Memoization (top-down).
func fibMemo(_ n: Int, _ memo: inout [Int: Int]) -> Int {
    if n < 2 { return n }
    if let c = memo[n] { return c }
    let r = fibMemo(n - 1, &memo) + fibMemo(n - 2, &memo)
    memo[n] = r
    return r
}
/// Tabulation (bottom-up) with rolling variables: O(1) space.
func fibTab(_ n: Int) -> Int {
    if n < 2 { return n }
    var a = 0, b = 1
    for _ in 2...n { (a, b) = (b, a + b) }
    return b
}

// MARK: - 1-D DP

/// dp[i] = ways to reach step i.
func climbStairs(_ n: Int) -> Int { fibTab(n + 1) }

/// House Robber: dp[i] = best loot using houses 0...i.
func houseRobber(_ a: [Int]) -> Int {
    var prev = 0, cur = 0
    for x in a { (prev, cur) = (cur, max(cur, prev + x)) }
    return cur
}

func minCostClimbingStairs(_ cost: [Int]) -> Int {
    var a = 0, b = 0
    if cost.count >= 2 { for i in 2...cost.count { (a, b) = (b, min(b + cost[i - 1], a + cost[i - 2])) } }
    return b
}

/// Decode Ways: "12" -> 2 (AB or L).
func decodeWays(_ s: String) -> Int {
    let S = Array(s.utf8).map { Int($0) - 48 }
    if S.isEmpty || S[0] == 0 { return 0 }
    var a = 1, b = 1
    if S.count >= 2 {
        for i in 2...S.count {
            var cur = 0
            if S[i - 1] != 0 { cur += b }
            let two = S[i - 2] * 10 + S[i - 1]
            if two >= 10 && two <= 26 { cur += a }
            (a, b) = (b, cur)
        }
    }
    return b
}

func maxProductSubarray(_ a: [Int]) -> Int {
    var mx = a[0], mn = a[0], best = a[0]
    for x in a.dropFirst() {
        let t = mx
        mx = max(x, x * mx, x * mn)
        mn = min(x, x * t, x * mn)
        best = max(best, mx)
    }
    return best
}

// MARK: - Grid DP

func uniquePaths(_ m: Int, _ n: Int) -> Int {
    var dp = [Int](repeating: 1, count: n)
    for _ in 1..<max(m, 1) { for j in 1..<max(n, 1) { dp[j] += dp[j - 1] } }
    return dp[n - 1]
}
/// Grid with obstacles (1 = blocked).
func uniquePathsWithObstacles(_ g: [[Int]]) -> Int {
    let n = g[0].count
    var dp = [Int](repeating: 0, count: n)
    dp[0] = g[0][0] == 1 ? 0 : 1
    for row in g { for j in 0..<n {
        if row[j] == 1 { dp[j] = 0 } else if j > 0 { dp[j] += dp[j - 1] }
    } }
    return dp[n - 1]
}
func minPathSum(_ g: [[Int]]) -> Int {
    let R = g.count, C = g[0].count
    var dp = Array(repeating: Array(repeating: 0, count: C), count: R)
    for i in 0..<R { for j in 0..<C {
        if i == 0 && j == 0 { dp[i][j] = g[0][0] }
        else { dp[i][j] = g[i][j] + min(i > 0 ? dp[i - 1][j] : Int.max, j > 0 ? dp[i][j - 1] : Int.max) }
    } }
    return dp[R - 1][C - 1]
}
func minFallingPathSum(_ g: [[Int]]) -> Int {
    let n = g.count
    var prev = g[0]
    for i in 1..<max(n, 1) {
        var cur = [Int](repeating: 0, count: n)
        for j in 0..<n {
            var best = prev[j]
            if j > 0 { best = min(best, prev[j - 1]) }
            if j < n - 1 { best = min(best, prev[j + 1]) }
            cur[j] = g[i][j] + best
        }
        prev = cur
    }
    return prev.min()!
}

// MARK: - Knapsack family

/// 0/1 knapsack: dp[w] = best value with capacity w (iterate w downwards so each item is used once).
func knapsack01(_ wt: [Int], _ val: [Int], _ cap: Int) -> Int {
    var dp = [Int](repeating: 0, count: cap + 1)
    for i in 0..<wt.count where wt[i] <= cap {
        for w in stride(from: cap, through: wt[i], by: -1) { dp[w] = max(dp[w], dp[w - wt[i]] + val[i]) }
    }
    return dp[cap]
}
/// Unbounded knapsack: iterate w upwards so items can repeat.
func unboundedKnapsack(_ wt: [Int], _ val: [Int], _ cap: Int) -> Int {
    var dp = [Int](repeating: 0, count: cap + 1)
    if cap >= 1 { for w in 1...cap { for i in 0..<wt.count where wt[i] <= w { dp[w] = max(dp[w], dp[w - wt[i]] + val[i]) } } }
    return dp[cap]
}
func subsetSum(_ a: [Int], _ target: Int) -> Bool {
    var dp = [Bool](repeating: false, count: target + 1)
    dp[0] = true
    for x in a where x <= target {
        for s in stride(from: target, through: x, by: -1) where dp[s - x] { dp[s] = true }
    }
    return dp[target]
}
func equalPartition(_ a: [Int]) -> Bool {
    let sum = a.reduce(0, +)
    return sum % 2 == 0 && subsetSum(a, sum / 2)
}
/// Number of ways to assign +/- to reach the target.
func targetSum(_ a: [Int], _ target: Int) -> Int {
    let sum = a.reduce(0, +)
    if abs(target) > sum || (sum + target) % 2 != 0 { return 0 }
    let s = (sum + target) / 2
    var dp = [Int](repeating: 0, count: s + 1)
    dp[0] = 1
    for x in a where x <= s { for j in stride(from: s, through: x, by: -1) { dp[j] += dp[j - x] } }
    return dp[s]
}
/// Fewest coins to make the amount (-1 if impossible).
func coinChangeMin(_ coins: [Int], _ amount: Int) -> Int {
    var dp = [Int](repeating: Int.max, count: amount + 1)
    dp[0] = 0
    if amount >= 1 {
        for a in 1...amount { for c in coins where c <= a && dp[a - c] != Int.max { dp[a] = min(dp[a], dp[a - c] + 1) } }
    }
    return dp[amount] == Int.max ? -1 : dp[amount]
}
/// Number of coin combinations (order does not matter).
func coinChangeWays(_ coins: [Int], _ amount: Int) -> Int {
    var dp = [Int](repeating: 0, count: amount + 1)
    dp[0] = 1
    for c in coins where c <= amount { for a in c...amount { dp[a] += dp[a - c] } }
    return dp[amount]
}
/// price[i] = price of a piece of length i+1.
func rodCutting(_ price: [Int], _ n: Int) -> Int {
    var dp = [Int](repeating: 0, count: n + 1)
    if n >= 1 { for len in 1...n { for cut in 1...min(len, price.count) { dp[len] = max(dp[len], price[cut - 1] + dp[len - cut]) } } }
    return dp[n]
}

// MARK: - Subsequence DP

/// LIS in O(n log n) using a "tails" array.
func lis(_ a: [Int]) -> Int {
    var tails: [Int] = []
    for x in a {
        var lo = 0, hi = tails.count
        while lo < hi { let m = (lo + hi) / 2; if tails[m] < x { lo = m + 1 } else { hi = m } }
        if lo == tails.count { tails.append(x) } else { tails[lo] = x }
    }
    return tails.count
}
private func lcsTable(_ A: [UInt8], _ B: [UInt8]) -> [[Int]] {
    var dp = Array(repeating: Array(repeating: 0, count: B.count + 1), count: A.count + 1)
    if A.isEmpty || B.isEmpty { return dp }
    for i in 1...A.count { for j in 1...B.count {
        dp[i][j] = A[i - 1] == B[j - 1] ? dp[i - 1][j - 1] + 1 : max(dp[i - 1][j], dp[i][j - 1])
    } }
    return dp
}
func lcs(_ a: String, _ b: String) -> Int { lcsTable(Array(a.utf8), Array(b.utf8))[a.utf8.count][b.utf8.count] }
/// Rebuild the actual LCS string.
func lcsString(_ a: String, _ b: String) -> String {
    let A = Array(a.utf8), B = Array(b.utf8), dp = lcsTable(A, B)
    var out: [UInt8] = []
    var i = A.count, j = B.count
    while i > 0 && j > 0 {
        if A[i - 1] == B[j - 1] { out.append(A[i - 1]); i -= 1; j -= 1 }
        else if dp[i - 1][j] >= dp[i][j - 1] { i -= 1 } else { j -= 1 }
    }
    return String(decoding: out.reversed(), as: UTF8.self)
}
func longestPalindromicSubsequence(_ s: String) -> Int { lcs(s, String(s.reversed())) }
func shortestCommonSupersequenceLength(_ a: String, _ b: String) -> Int { a.utf8.count + b.utf8.count - lcs(a, b) }
func maxSumIncreasingSubsequence(_ a: [Int]) -> Int {
    var dp = a, best = 0
    for i in 0..<a.count {
        for j in 0..<i where a[j] < a[i] { dp[i] = max(dp[i], dp[j] + a[i]) }
        best = max(best, dp[i])
    }
    return best
}
func longestBitonicSubsequence(_ a: [Int]) -> Int {
    let n = a.count
    var inc = [Int](repeating: 1, count: n), dec = inc
    for i in 0..<n { for j in 0..<i where a[j] < a[i] { inc[i] = max(inc[i], inc[j] + 1) } }
    for i in stride(from: n - 1, through: 0, by: -1) { for j in stride(from: n - 1, to: i, by: -1) where a[j] < a[i] { dec[i] = max(dec[i], dec[j] + 1) } }
    return (0..<n).map { inc[$0] + dec[$0] - 1 }.max() ?? 0
}

// MARK: - String DP

func editDistance(_ a: String, _ b: String) -> Int {
    let A = Array(a.utf8), B = Array(b.utf8)
    var dp = Array(repeating: Array(repeating: 0, count: B.count + 1), count: A.count + 1)
    for i in 0...A.count { dp[i][0] = i }
    for j in 0...B.count { dp[0][j] = j }
    if A.isEmpty || B.isEmpty { return dp[A.count][B.count] }
    for i in 1...A.count { for j in 1...B.count {
        dp[i][j] = A[i - 1] == B[j - 1] ? dp[i - 1][j - 1] : 1 + min(dp[i - 1][j - 1], dp[i - 1][j], dp[i][j - 1])
    } }
    return dp[A.count][B.count]
}
func distinctSubsequences(_ s: String, _ t: String) -> Int {
    let T = Array(t.utf8)
    var dp = [Int](repeating: 0, count: T.count + 1)
    dp[0] = 1
    for c in s.utf8 { for j in stride(from: T.count, through: 1, by: -1) where T[j - 1] == c { dp[j] += dp[j - 1] } }
    return dp[T.count]
}
func isInterleave(_ a: String, _ b: String, _ c: String) -> Bool {
    let A = Array(a.utf8), B = Array(b.utf8), C = Array(c.utf8)
    if A.count + B.count != C.count { return false }
    var dp = Array(repeating: Array(repeating: false, count: B.count + 1), count: A.count + 1)
    dp[0][0] = true
    for i in 0...A.count { for j in 0...B.count {
        if i > 0 && dp[i - 1][j] && A[i - 1] == C[i + j - 1] { dp[i][j] = true }
        if j > 0 && dp[i][j - 1] && B[j - 1] == C[i + j - 1] { dp[i][j] = true }
    } }
    return dp[A.count][B.count]
}
func wordBreak(_ s: String, _ dict: Set<String>) -> Bool {
    let S = Array(s)
    var dp = [Bool](repeating: false, count: S.count + 1)
    dp[0] = true
    if S.isEmpty { return true }
    for i in 1...S.count {
        for j in 0..<i where dp[j] && dict.contains(String(S[j..<i])) { dp[i] = true; break }
    }
    return dp[S.count]
}
func minInsertionsToPalindrome(_ s: String) -> Int { s.utf8.count - longestPalindromicSubsequence(s) }
/// Fewest cuts so every piece is a palindrome.
func palindromePartitionMinCuts(_ s: String) -> Int {
    let S = Array(s.utf8), n = S.count
    var pal = Array(repeating: Array(repeating: false, count: n), count: n)
    var cut = [Int](repeating: 0, count: n)
    for i in 0..<n {
        cut[i] = i
        for j in 0...i where S[i] == S[j] && (i - j < 2 || pal[j + 1][i - 1]) {
            pal[j][i] = true
            cut[i] = j == 0 ? 0 : min(cut[i], cut[j - 1] + 1)
        }
    }
    return cut[n - 1]
}

// MARK: - Interval / partition DP

/// dims[i-1] x dims[i] is matrix i. Returns the fewest scalar multiplications.
func matrixChain(_ dims: [Int]) -> Int {
    let n = dims.count - 1
    var dp = Array(repeating: Array(repeating: 0, count: n), count: n)
    if n >= 2 {
        for len in 2...n { for i in 0...(n - len) {
            let j = i + len - 1
            dp[i][j] = Int.max
            for k in i..<j { dp[i][j] = min(dp[i][j], dp[i][k] + dp[k + 1][j] + dims[i] * dims[k + 1] * dims[j + 1]) }
        } }
    }
    return dp[0][n - 1]
}
func burstBalloons(_ nums: [Int]) -> Int {
    let n = nums.count
    let a = [1] + nums + [1]
    var dp = Array(repeating: Array(repeating: 0, count: n + 2), count: n + 2)
    for len in 1...n { for l in 1...(n - len + 1) {
        let r = l + len - 1
        for k in l...r { dp[l][r] = max(dp[l][r], dp[l][k - 1] + a[l - 1] * a[k] * a[r + 1] + dp[k + 1][r]) }
    } }
    return dp[1][n]
}
/// Minimum cost to cut a stick of length n at the given positions.
func minCostToCutStick(_ n: Int, _ cuts: [Int]) -> Int {
    let c = [0] + cuts.sorted() + [n], m = c.count
    var dp = Array(repeating: Array(repeating: 0, count: m), count: m)
    if m > 2 {
        for len in 2..<m { for i in 0..<(m - len) {
            let j = i + len
            dp[i][j] = Int.max
            for k in (i + 1)..<j { dp[i][j] = min(dp[i][j], dp[i][k] + dp[k][j] + c[j] - c[i]) }
        } }
    }
    return dp[0][m - 1]
}
/// Boolean parenthesization: ways the expression evaluates to true. Symbols "TFT", operators "&|^".
func booleanParenthesization(_ sym: String, _ ops: String) -> Int {
    let S = Array(sym.utf8), O = Array(ops.utf8), n = S.count
    var t = Array(repeating: Array(repeating: 0, count: n), count: n), f = t
    for i in 0..<n { t[i][i] = S[i] == 84 ? 1 : 0; f[i][i] = 1 - t[i][i] }
    if n >= 2 {
        for len in 2...n { for i in 0...(n - len) {
            let j = i + len - 1
            for k in i..<j {
                let lt = t[i][k], lf = f[i][k], rt = t[k + 1][j], rf = f[k + 1][j], total = (lt + lf) * (rt + rf)
                switch O[k] {
                case 38: t[i][j] += lt * rt; f[i][j] += total - lt * rt                  // &
                case 124: f[i][j] += lf * rf; t[i][j] += total - lf * rf                 // |
                default: t[i][j] += lt * rf + lf * rt; f[i][j] += lt * rt + lf * rf      // ^
                }
            }
        } }
    }
    return t[0][n - 1]
}

// MARK: - Tree DP

/// House Robber III: best loot where adjacent tree nodes cannot both be robbed.
func houseRobberTree(_ r: TreeNode?) -> Int { let x = rob(r); return max(x.skip, x.take) }
private func rob(_ n: TreeNode?) -> (skip: Int, take: Int) {
    guard let n = n else { return (0, 0) }
    let l = rob(n.left), r = rob(n.right)
    return (max(l.skip, l.take) + max(r.skip, r.take), n.val + l.skip + r.skip)
}

// MARK: - Graph / bitmask / digit DP

/// Travelling Salesperson with bitmask DP: O(2^n * n^2). dist is an n x n matrix.
func tsp(_ dist: [[Int]]) -> Int {
    let n = dist.count, full = 1 << n, big = Int.max / 2
    var dp = Array(repeating: Array(repeating: big, count: n), count: full)
    dp[1][0] = 0
    for mask in 1..<full { for last in 0..<n {
        if dp[mask][last] >= big || (mask >> last) & 1 == 0 { continue }
        for nx in 0..<n where (mask >> nx) & 1 == 0 {
            let m2 = mask | (1 << nx)
            dp[m2][nx] = min(dp[m2][nx], dp[mask][last] + dist[last][nx])
        }
    } }
    var best = big
    for last in 1..<n { best = min(best, dp[full - 1][last] + dist[last][0]) }
    return best
}

/// Count numbers in 1...n that do NOT contain the digit 4 (simple digit DP).
func countWithoutDigit4(_ n: Int) -> Int {
    let s = Array(String(n).utf8).map { Int($0) - 48 }
    var memo: [Int: Int] = [:]
    func go(_ pos: Int, _ tight: Bool) -> Int {
        if pos == s.count { return 1 }
        let key = pos * 2 + (tight ? 1 : 0)
        if let m = memo[key] { return m }
        let lim = tight ? s[pos] : 9
        var total = 0
        for d in 0...lim where d != 4 { total += go(pos + 1, tight && d == lim) }
        memo[key] = total
        return total
    }
    return go(0, true) - 1          // -1 removes the number 0
}

/// Sum-over-subsets: f[mask] = sum of a[sub] for every sub that is a subset of mask.
func sosDp(_ a: [Int], _ bits: Int) -> [Int] {
    var f = a
    for b in 0..<bits { for mask in 0..<(1 << bits) where (mask >> b) & 1 != 0 { f[mask] += f[mask ^ (1 << b)] } }
    return f
}

/// Longest path (in edges) in a DAG.
func longestPathDag(_ g: Graph) -> Int {
    var d = [Int](repeating: 0, count: g.n), best = 0
    for u in topoSortDfs(g) { for e in g.adj[u] { d[e.to] = max(d[e.to], d[u] + 1); best = max(best, d[e.to]) } }
    return best
}
