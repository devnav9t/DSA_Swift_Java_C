import Foundation

// String algorithms and text structures.
// Most functions work on `[UInt8]` (the UTF-8 bytes) so indexing is simple and fast.

private func bytes(_ s: String) -> [UInt8] { Array(s.utf8) }
private func text(_ b: ArraySlice<UInt8>) -> String { String(decoding: b, as: UTF8.self) }

// MARK: - Basics

func charFrequency(_ s: String) -> [Int] {
    var f = [Int](repeating: 0, count: 26)
    for c in s.utf8 where c >= 97 && c <= 122 { f[Int(c) - 97] += 1 }
    return f
}
func isAnagram(_ a: String, _ b: String) -> Bool { charFrequency(a) == charFrequency(b) }
func isPalindrome(_ s: String) -> Bool { let b = bytes(s); return b == b.reversed() }
func reverseString(_ s: String) -> String { String(s.reversed()) }

// MARK: - Pattern matching

/// Naive O(n*m) matching. Returns all start indexes.
func naiveSearch(_ t: String, _ p: String) -> [Int] {
    let T = bytes(t), P = bytes(p)
    var r: [Int] = []
    if P.isEmpty || P.count > T.count { return r }
    for i in 0...(T.count - P.count) where Array(T[i..<(i + P.count)]) == P { r.append(i) }
    return r
}

/// KMP failure table: lps[i] = length of the longest proper prefix of p[0...i] that is also a suffix.
func prefixFunction(_ p: String) -> [Int] {
    let P = bytes(p)
    var lps = [Int](repeating: 0, count: P.count)
    var k = 0
    if P.count > 1 {
        for i in 1..<P.count {
            while k > 0 && P[i] != P[k] { k = lps[k - 1] }
            if P[i] == P[k] { k += 1 }
            lps[i] = k
        }
    }
    return lps
}

func kmpSearch(_ t: String, _ p: String) -> [Int] {
    let T = bytes(t), P = bytes(p)
    var r: [Int] = []
    if P.isEmpty { return r }
    let lps = prefixFunction(p)
    var k = 0
    for i in 0..<T.count {
        while k > 0 && T[i] != P[k] { k = lps[k - 1] }
        if T[i] == P[k] { k += 1 }
        if k == P.count { r.append(i - k + 1); k = lps[k - 1] }
    }
    return r
}

/// Rabin-Karp using a rolling hash.
func rabinKarp(_ t: String, _ p: String) -> [Int] {
    let T = bytes(t), P = bytes(p)
    let n = T.count, m = P.count
    var r: [Int] = []
    if m == 0 || m > n { return r }
    let MOD = 1_000_000_007, B = 131
    var hp = 0, ht = 0, pow = 1
    for i in 0..<m {
        hp = (hp * B + Int(P[i])) % MOD
        ht = (ht * B + Int(T[i])) % MOD
        if i > 0 { pow = pow * B % MOD }
    }
    var i = 0
    while true {
        if hp == ht && Array(T[i..<(i + m)]) == P { r.append(i) }   // verify to avoid false positives
        if i + m >= n { break }
        ht = ((ht - Int(T[i]) * pow % MOD + MOD) * B + Int(T[i + m])) % MOD
        i += 1
    }
    return r
}

/// Z-function: z[i] = length of the longest common prefix of s and s[i...].
func zFunction(_ s: String) -> [Int] { zFunctionBytes(bytes(s)) }
private func zFunctionBytes(_ S: [UInt8]) -> [Int] {
    let n = S.count
    var z = [Int](repeating: 0, count: n)
    var l = 0, r = 0
    if n > 1 {
        for i in 1..<n {
            if i < r { z[i] = min(r - i, z[i - l]) }
            while i + z[i] < n && S[z[i]] == S[i + z[i]] { z[i] += 1 }
            if i + z[i] > r { l = i; r = i + z[i] }
        }
    }
    return z
}
func zSearch(_ t: String, _ p: String) -> [Int] {
    let P = bytes(p), T = bytes(t)
    if P.isEmpty { return [] }
    let z = zFunctionBytes(P + [1] + T)
    var r: [Int] = []
    if z.count > P.count + 1 {
        for i in (P.count + 1)..<z.count where z[i] == P.count { r.append(i - P.count - 1) }
    }
    return r
}

/// Boyer-Moore-Horspool: skip ahead using a bad-character table.
func horspool(_ t: String, _ p: String) -> [Int] {
    let T = bytes(t), P = bytes(p)
    let n = T.count, m = P.count
    var r: [Int] = []
    if m == 0 || m > n { return r }
    var shift = [Int](repeating: m, count: 256)
    if m > 1 { for i in 0..<(m - 1) { shift[Int(P[i])] = m - 1 - i } }
    var i = 0
    while i <= n - m {
        var j = m - 1
        while j >= 0 && T[i + j] == P[j] { j -= 1 }
        if j < 0 { r.append(i) }
        i += shift[Int(T[i + m - 1])]
    }
    return r
}

/// Aho-Corasick: find many patterns in one pass. Returns "pattern@index" strings.
func ahoCorasick(_ textStr: String, _ patterns: [String]) -> [String] {
    var go: [[Int]] = [[Int](repeating: -1, count: 26)]
    var fail = [0]
    var out: [[Int]] = [[]]
    for (pi, pat) in patterns.enumerated() {
        var cur = 0
        for c in pat.utf8 {
            let x = Int(c) - 97
            if go[cur][x] == -1 {
                go[cur][x] = go.count
                go.append([Int](repeating: -1, count: 26)); fail.append(0); out.append([])
            }
            cur = go[cur][x]
        }
        out[cur].append(pi)
    }
    var q: [Int] = [], head = 0
    for c in 0..<26 {
        let v = go[0][c]
        if v == -1 { go[0][c] = 0 } else { fail[v] = 0; q.append(v) }
    }
    while head < q.count {
        let u = q[head]; head += 1
        for c in 0..<26 {
            let v = go[u][c]
            if v == -1 { go[u][c] = go[fail[u]][c] }
            else {
                fail[v] = go[fail[u]][c]
                out[v].append(contentsOf: out[fail[v]])
                q.append(v)
            }
        }
    }
    var res: [String] = []
    var cur = 0
    for (i, ch) in textStr.utf8.enumerated() {
        cur = go[cur][Int(ch) - 97]
        for pi in out[cur] { res.append("\(patterns[pi])@\(i - patterns[pi].utf8.count + 1)") }
    }
    return res
}

// MARK: - Advanced strings

/// Manacher: longest palindromic substring in O(n).
func longestPalindrome(_ s: String) -> String {
    if s.isEmpty { return "" }
    var t: [UInt8] = [94]                                   // '^'
    for c in s.utf8 { t.append(35); t.append(c) }            // '#', c
    t.append(35); t.append(36)                               // '#', '$'
    var p = [Int](repeating: 0, count: t.count)
    var c = 0, r = 0, best = 0, bi = 0
    for i in 1..<(t.count - 1) {
        if i < r { p[i] = min(r - i, p[2 * c - i]) }
        while t[i + 1 + p[i]] == t[i - 1 - p[i]] { p[i] += 1 }
        if i + p[i] > r { c = i; r = i + p[i] }
        if p[i] > best { best = p[i]; bi = i }
    }
    let start = (bi - best) / 2
    return text(bytes(s)[start..<(start + best)])
}

/// Suffix array by sorting suffixes (simple, O(n^2 log n) worst case).
func suffixArray(_ s: String) -> [Int] {
    let S = bytes(s)
    return Array(0..<S.count).sorted { S[$0...].lexicographicallyPrecedes(S[$1...]) }
}
/// Kasai: lcp[i] = common prefix length of suffix sa[i] and sa[i-1].
func lcpArray(_ s: String, _ sa: [Int]) -> [Int] {
    let S = bytes(s), n = S.count
    var rank = [Int](repeating: 0, count: n), lcp = [Int](repeating: 0, count: n)
    for i in 0..<n { rank[sa[i]] = i }
    var h = 0
    for i in 0..<n {
        if rank[i] > 0 {
            let j = sa[rank[i] - 1]
            while i + h < n && j + h < n && S[i + h] == S[j + h] { h += 1 }
            lcp[rank[i]] = h
            if h > 0 { h -= 1 }
        } else { h = 0 }
    }
    return lcp
}
func longestRepeatedSubstring(_ s: String) -> String {
    let sa = suffixArray(s), lcp = lcpArray(s, sa)
    var best = 0, at = 0
    for i in 1..<max(lcp.count, 1) where lcp[i] > best { best = lcp[i]; at = sa[i] }
    return text(bytes(s)[at..<(at + best)])
}
func longestCommonSubstring(_ a: String, _ b: String) -> String {
    let A = bytes(a), B = bytes(b)
    var best = 0, end = 0
    var dp = Array(repeating: Array(repeating: 0, count: B.count + 1), count: A.count + 1)
    if A.isEmpty || B.isEmpty { return "" }
    for i in 1...A.count { for j in 1...B.count where A[i - 1] == B[j - 1] {
        dp[i][j] = dp[i - 1][j - 1] + 1
        if dp[i][j] > best { best = dp[i][j]; end = i }
    } }
    return text(A[(end - best)..<end])
}

/// Duval's algorithm: Lyndon factorisation.
func lyndonFactorization(_ s: String) -> [String] {
    let S = bytes(s), n = S.count
    var r: [String] = []
    var i = 0
    while i < n {
        var j = i + 1, k = i
        while j < n && S[k] <= S[j] { k = S[k] < S[j] ? i : k + 1; j += 1 }
        while i <= k { r.append(text(S[i..<(i + j - k)])); i += j - k }
    }
    return r
}

/// Burrows-Wheeler transform (a "$" sentinel is appended) and its inverse.
func bwt(_ s: String) -> String {
    let t = bytes(s) + [36], n = t.count
    let rot: (Int) -> [UInt8] = { Array(t[$0...] + t[..<$0]) }
    let idx = Array(0..<n).sorted { rot($0).lexicographicallyPrecedes(rot($1)) }
    return String(decoding: idx.map { t[($0 + n - 1) % n] }, as: UTF8.self)
}
func inverseBwt(_ last: String) -> String {
    let L = bytes(last), n = L.count
    var table = [[UInt8]](repeating: [], count: n)
    for _ in 0..<n {
        for j in 0..<n { table[j].insert(L[j], at: 0) }
        table.sort { $0.lexicographicallyPrecedes($1) }
    }
    for row in table where row.last == 36 { return String(decoding: row.dropLast(), as: UTF8.self) }
    return ""
}

/// Run-length encoding: "aaabbc" -> "a3b2c1".
func rle(_ s: String) -> String {
    let S = Array(s)
    var out = "", i = 0
    while i < S.count {
        var j = i
        while j < S.count && S[j] == S[i] { j += 1 }
        out += "\(S[i])\(j - i)"
        i = j
    }
    return out
}

/// Wildcard matching with '?' (one char) and '*' (any sequence).
func wildcardMatch(_ s: String, _ p: String) -> Bool {
    let S = bytes(s), P = bytes(p)
    var dp = Array(repeating: Array(repeating: false, count: P.count + 1), count: S.count + 1)
    dp[0][0] = true
    for j in stride(from: 1, through: P.count, by: 1) where P[j - 1] == 42 { dp[0][j] = dp[0][j - 1] }
    if S.isEmpty { return dp[0][P.count] }
    for i in 1...S.count { for j in stride(from: 1, through: P.count, by: 1) {
        let c = P[j - 1]
        if c == 42 { dp[i][j] = dp[i - 1][j] || dp[i][j - 1] }
        else if c == 63 || c == S[i - 1] { dp[i][j] = dp[i - 1][j - 1] }
    } }
    return dp[S.count][P.count]
}

// MARK: - Text structures

/// Gap buffer: a text-editor buffer with a movable gap.
struct GapBuffer {
    private var buf = [Character](repeating: " ", count: 8)
    private var gapStart = 0, gapEnd = 8

    private mutating func grow() {
        var nb = [Character](repeating: " ", count: buf.count * 2)
        for i in 0..<gapStart { nb[i] = buf[i] }
        let tail = buf.count - gapEnd
        for i in 0..<tail { nb[nb.count - tail + i] = buf[gapEnd + i] }
        gapEnd = nb.count - tail
        buf = nb
    }
    mutating func moveCursor(_ pos: Int) {
        while gapStart > pos { gapEnd -= 1; gapStart -= 1; buf[gapEnd] = buf[gapStart] }
        while gapStart < pos { buf[gapStart] = buf[gapEnd]; gapStart += 1; gapEnd += 1 }
    }
    mutating func insert(_ c: Character) {
        if gapStart == gapEnd { grow() }
        buf[gapStart] = c; gapStart += 1
    }
    mutating func backspace() { if gapStart > 0 { gapStart -= 1 } }
    var text: String { String(buf[0..<gapStart]) + String(buf[gapEnd...]) }
}

/// Rope: a concatenation tree for cheap joining of big strings.
final class Rope {
    private let left: Rope?, right: Rope?, leaf: [Character]?
    private let weight: Int                                  // length of the left subtree
    init(_ s: String) { leaf = Array(s); left = nil; right = nil; weight = leaf!.count }
    private init(_ l: Rope, _ r: Rope) { left = l; right = r; leaf = nil; weight = l.length }
    var length: Int { leaf?.count ?? (weight + right!.length) }
    static func concat(_ a: Rope, _ b: Rope) -> Rope { Rope(a, b) }
    func charAt(_ i: Int) -> Character {
        if let l = leaf { return l[i] }
        return i < weight ? left!.charAt(i) : right!.charAt(i - weight)
    }
    var string: String { leaf != nil ? String(leaf!) : left!.string + right!.string }
}

/// Piece table: original text + append-only "added" buffer; edits only change a list of pieces.
final class PieceTable {
    private struct Piece { var fromAdded: Bool; var start: Int; var len: Int }
    private let original: [Character]
    private var added: [Character] = []
    private var pieces: [Piece] = []
    init(_ original: String) {
        self.original = Array(original)
        if !self.original.isEmpty { pieces.append(Piece(fromAdded: false, start: 0, len: self.original.count)) }
    }
    func insert(_ pos: Int, _ s: String) {
        let start = added.count
        added.append(contentsOf: Array(s))
        let np = Piece(fromAdded: true, start: start, len: s.count)
        var offset = 0
        for i in 0..<pieces.count {
            let p = pieces[i]
            if pos <= offset + p.len {
                let cut = pos - offset
                if cut == 0 { pieces.insert(np, at: i) }
                else if cut == p.len { pieces.insert(np, at: i + 1) }
                else {
                    let right = Piece(fromAdded: p.fromAdded, start: p.start + cut, len: p.len - cut)
                    pieces[i].len = cut
                    pieces.insert(np, at: i + 1); pieces.insert(right, at: i + 2)
                }
                return
            }
            offset += p.len
        }
        pieces.append(np)
    }
    var text: String {
        var out = ""
        for p in pieces { out += String((p.fromAdded ? added : original)[p.start..<(p.start + p.len)]) }
        return out
    }
}

/// A view of part of a string (no copying of the big string's content).
struct StringView {
    private let base: [Character]
    private let from: Int, to: Int
    init(_ base: String, _ from: Int, _ to: Int) { self.base = Array(base); self.from = from; self.to = to }
    private init(base: [Character], from: Int, to: Int) { self.base = base; self.from = from; self.to = to }
    var length: Int { to - from }
    func charAt(_ i: Int) -> Character { base[from + i] }
    func sub(_ s: Int, _ e: Int) -> StringView { StringView(base: base, from: from + s, to: from + e) }
    var string: String { String(base[from..<to]) }
}
