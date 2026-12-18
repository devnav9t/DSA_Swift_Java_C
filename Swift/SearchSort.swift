import Foundation

// Searching, sorting and array/sequence algorithms.

// MARK: - Searching

func linearSearch(_ a: [Int], _ x: Int) -> Int { a.firstIndex(of: x) ?? -1 }

func binarySearch(_ a: [Int], _ x: Int) -> Int {
    var lo = 0, hi = a.count - 1
    while lo <= hi {
        let mid = lo + (hi - lo) / 2
        if a[mid] == x { return mid }
        if a[mid] < x { lo = mid + 1 } else { hi = mid - 1 }
    }
    return -1
}
func binarySearchRecursive(_ a: [Int], _ x: Int, _ lo: Int, _ hi: Int) -> Int {
    if lo > hi { return -1 }
    let mid = lo + (hi - lo) / 2
    if a[mid] == x { return mid }
    return a[mid] < x ? binarySearchRecursive(a, x, mid + 1, hi) : binarySearchRecursive(a, x, lo, mid - 1)
}
/// First index i with a[i] >= x (a.count if none).
func lowerBound(_ a: [Int], _ x: Int) -> Int {
    var lo = 0, hi = a.count
    while lo < hi { let m = lo + (hi - lo) / 2; if a[m] >= x { hi = m } else { lo = m + 1 } }
    return lo
}
/// First index i with a[i] > x.
func upperBound(_ a: [Int], _ x: Int) -> Int {
    var lo = 0, hi = a.count
    while lo < hi { let m = lo + (hi - lo) / 2; if a[m] > x { hi = m } else { lo = m + 1 } }
    return lo
}
func firstOccurrence(_ a: [Int], _ x: Int) -> Int { let i = lowerBound(a, x); return i < a.count && a[i] == x ? i : -1 }
func lastOccurrence(_ a: [Int], _ x: Int) -> Int { let i = upperBound(a, x) - 1; return i >= 0 && a[i] == x ? i : -1 }

func ternarySearchMaxIndex(_ a: [Int]) -> Int {
    var lo = 0, hi = a.count - 1
    while hi - lo > 2 {
        let m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3
        if a[m1] < a[m2] { lo = m1 } else { hi = m2 }
    }
    var best = lo
    for i in lo...hi where a[i] > a[best] { best = i }
    return best
}
func jumpSearch(_ a: [Int], _ x: Int) -> Int {
    let n = a.count
    if n == 0 { return -1 }
    let jump = Int(Double(n).squareRoot())
    var step = jump, prev = 0
    while a[min(step, n) - 1] < x {
        prev = step; step += jump
        if prev >= n { return -1 }
    }
    for i in prev..<min(step, n) where a[i] == x { return i }
    return -1
}
func interpolationSearch(_ a: [Int], _ x: Int) -> Int {
    var lo = 0, hi = a.count - 1
    while lo <= hi && !a.isEmpty && x >= a[lo] && x <= a[hi] {
        if a[hi] == a[lo] { return a[lo] == x ? lo : -1 }
        let pos = lo + (x - a[lo]) * (hi - lo) / (a[hi] - a[lo])
        if a[pos] == x { return pos }
        if a[pos] < x { lo = pos + 1 } else { hi = pos - 1 }
    }
    return -1
}
func exponentialSearch(_ a: [Int], _ x: Int) -> Int {
    if a.isEmpty { return -1 }
    if a[0] == x { return 0 }
    var i = 1
    while i < a.count && a[i] <= x { i *= 2 }
    var lo = i / 2, hi = min(i, a.count - 1)
    while lo <= hi {
        let m = lo + (hi - lo) / 2
        if a[m] == x { return m }
        if a[m] < x { lo = m + 1 } else { hi = m - 1 }
    }
    return -1
}
func searchRotated(_ a: [Int], _ x: Int) -> Int {
    var lo = 0, hi = a.count - 1
    while lo <= hi {
        let m = lo + (hi - lo) / 2
        if a[m] == x { return m }
        if a[lo] <= a[m] { if a[lo] <= x && x < a[m] { hi = m - 1 } else { lo = m + 1 } }
        else { if a[m] < x && x <= a[hi] { lo = m + 1 } else { hi = m - 1 } }
    }
    return -1
}
/// Search a matrix whose rows and columns are sorted: start top-right and walk.
func searchMatrix(_ m: [[Int]], _ x: Int) -> Bool {
    if m.isEmpty { return false }
    var r = 0, c = m[0].count - 1
    while r < m.count && c >= 0 {
        if m[r][c] == x { return true }
        if m[r][c] > x { c -= 1 } else { r += 1 }
    }
    return false
}
/// Binary search on the answer: smallest x in [lo,hi] where ok(x) is true (false..false true..true).
func firstTrue(_ lo: Int, _ hi: Int, _ ok: (Int) -> Bool) -> Int {
    var lo = lo, hi = hi
    while lo < hi { let m = lo + (hi - lo) / 2; if ok(m) { hi = m } else { lo = m + 1 } }
    return lo
}
/// Integer square root via binary search on the answer.
func intSqrt(_ n: Int) -> Int { firstTrue(0, 3_037_000_500) { $0 * $0 > n } - 1 }

/// Peak element of a bitonic (increasing then decreasing) array.
func bitonicPeak(_ a: [Int]) -> Int {
    var lo = 0, hi = a.count - 1
    while lo < hi { let m = lo + (hi - lo) / 2; if a[m] < a[m + 1] { lo = m + 1 } else { hi = m } }
    return lo
}
/// Quickselect: k-th smallest (k is 0-based), average O(n).
func quickselect(_ src: [Int], _ k: Int) -> Int {
    var a = src, rng = SeededRNG(seed: 1)
    var lo = 0, hi = a.count - 1
    while true {
        if lo == hi { return a[lo] }
        let p = Int.random(in: lo...hi, using: &rng)
        let pivot = a[p]; a.swapAt(p, hi)
        var store = lo
        for i in lo..<hi where a[i] < pivot { a.swapAt(i, store); store += 1 }
        a.swapAt(store, hi)
        if k == store { return a[k] }
        if k < store { hi = store - 1 } else { lo = store + 1 }
    }
}

// MARK: - Sorting

func bubbleSort(_ a: inout [Int]) {
    if a.count < 2 { return }
    for i in 0..<(a.count - 1) {
        var swapped = false
        for j in 0..<(a.count - 1 - i) where a[j] > a[j + 1] { a.swapAt(j, j + 1); swapped = true }
        if !swapped { return }                      // adaptive: already sorted
    }
}
func selectionSort(_ a: inout [Int]) {
    if a.count < 2 { return }
    for i in 0..<(a.count - 1) {
        var m = i
        for j in (i + 1)..<a.count where a[j] < a[m] { m = j }
        a.swapAt(i, m)
    }
}
func insertionSort(_ a: inout [Int]) {
    if a.count < 2 { return }
    for i in 1..<a.count {
        let key = a[i]
        var j = i - 1
        while j >= 0 && a[j] > key { a[j + 1] = a[j]; j -= 1 }
        a[j + 1] = key
    }
}
func gnomeSort(_ a: inout [Int]) {
    var i = 0
    while i < a.count { if i == 0 || a[i - 1] <= a[i] { i += 1 } else { a.swapAt(i, i - 1); i -= 1 } }
}
func combSort(_ a: inout [Int]) {
    var gap = a.count, swapped = true
    while gap > 1 || swapped {
        gap = max(1, Int(Double(gap) / 1.3)); swapped = false
        var i = 0
        while i + gap < a.count { if a[i] > a[i + gap] { a.swapAt(i, i + gap); swapped = true }; i += 1 }
    }
}
func cocktailSort(_ a: inout [Int]) {
    var lo = 0, hi = a.count - 1, swapped = true
    while swapped {
        swapped = false
        var i = lo
        while i < hi { if a[i] > a[i + 1] { a.swapAt(i, i + 1); swapped = true }; i += 1 }
        hi -= 1
        i = hi
        while i > lo { if a[i - 1] > a[i] { a.swapAt(i, i - 1); swapped = true }; i -= 1 }
        lo += 1
    }
}
func shellSort(_ a: inout [Int]) {
    var gap = a.count / 2
    while gap > 0 {
        for i in gap..<max(gap, a.count) {
            let t = a[i]
            var j = i
            while j >= gap && a[j - gap] > t { a[j] = a[j - gap]; j -= gap }
            a[j] = t
        }
        gap /= 2
    }
}
func cycleSort(_ a: inout [Int]) {
    if a.count < 2 { return }
    for start in 0..<(a.count - 1) {
        var item = a[start], pos = start
        for i in (start + 1)..<a.count where a[i] < item { pos += 1 }
        if pos == start { continue }
        while item == a[pos] { pos += 1 }
        swap(&item, &a[pos])
        while pos != start {
            pos = start
            for i in (start + 1)..<a.count where a[i] < item { pos += 1 }
            while item == a[pos] { pos += 1 }
            swap(&item, &a[pos])
        }
    }
}

func mergeSort(_ a: inout [Int]) {
    if a.count < 2 { return }
    var tmp = a
    func go(_ lo: Int, _ hi: Int) {
        if lo >= hi { return }
        let mid = (lo + hi) / 2
        go(lo, mid); go(mid + 1, hi)
        var i = lo, j = mid + 1, k = lo
        while i <= mid && j <= hi { if a[i] <= a[j] { tmp[k] = a[i]; i += 1 } else { tmp[k] = a[j]; j += 1 }; k += 1 }  // <= keeps it stable
        while i <= mid { tmp[k] = a[i]; i += 1; k += 1 }
        while j <= hi { tmp[k] = a[j]; j += 1; k += 1 }
        for x in lo...hi { a[x] = tmp[x] }
    }
    go(0, a.count - 1)
}

func quickSort(_ a: inout [Int]) {
    var rng = SeededRNG(seed: 3)
    func go(_ lo0: Int, _ hi0: Int) {
        var lo = lo0, hi = hi0
        while lo < hi {
            let p = Int.random(in: lo...hi, using: &rng)
            a.swapAt(p, hi)
            let pivot = a[hi]
            var i = lo
            for j in lo..<hi where a[j] < pivot { a.swapAt(i, j); i += 1 }
            a.swapAt(i, hi)
            if i - lo < hi - i { go(lo, i - 1); lo = i + 1 } else { go(i + 1, hi); hi = i - 1 }
        }
    }
    if a.count > 1 { go(0, a.count - 1) }
}

/// Tree sort: count duplicates in a sorted dictionary-like structure (here a BST), read back inorder.
func treeSort(_ a: inout [Int]) {
    let t = BST(), counts = frequencyMap(a)
    for x in a { t.insert(x) }
    var out: [Int] = []
    for x in inorder(t.root) { out += [Int](repeating: x, count: counts[x]!) }
    a = out
}

/// Intro-sort: quicksort that switches to heapsort when recursion gets too deep.
func introSort(_ a: inout [Int]) {
    func insertion(_ lo: Int, _ hi: Int) {
        if hi <= lo { return }
        for i in (lo + 1)...hi {
            let k = a[i]; var j = i - 1
            while j >= lo && a[j] > k { a[j + 1] = a[j]; j -= 1 }
            a[j + 1] = k
        }
    }
    func go(_ lo: Int, _ hi: Int, _ depth: Int) {
        if hi - lo < 16 { insertion(lo, hi); return }
        if depth == 0 { var sub = Array(a[lo...hi]); heapSort(&sub); a.replaceSubrange(lo...hi, with: sub); return }
        let mid = (lo + hi) / 2
        if a[mid] < a[lo] { a.swapAt(mid, lo) }
        if a[hi] < a[lo] { a.swapAt(hi, lo) }
        if a[hi] < a[mid] { a.swapAt(hi, mid) }
        let pivot = a[mid]; a.swapAt(mid, hi - 1)
        var i = lo, j = hi - 1
        while true {
            i += 1; while a[i] < pivot { i += 1 }
            j -= 1; while a[j] > pivot && j > lo { j -= 1 }
            if i >= j { break }
            a.swapAt(i, j)
        }
        a.swapAt(i, hi - 1)
        go(lo, i - 1, depth - 1); go(i + 1, hi, depth - 1)
    }
    if a.count > 1 { go(0, a.count - 1, 2 * (Int.bitWidth - a.count.leadingZeroBitCount)) }
}

// MARK: - Non-comparison sorts

/// Counting sort for values in 0...maxValue.
func countingSort(_ a: inout [Int], maxValue: Int) {
    var c = [Int](repeating: 0, count: maxValue + 1)
    for x in a { c[x] += 1 }
    var k = 0
    for v in 0...maxValue { for _ in 0..<c[v] { a[k] = v; k += 1 } }
}
/// LSD radix sort for non-negative ints (base 10).
func radixSort(_ a: inout [Int]) {
    guard let mx = a.max() else { return }
    var exp = 1
    while mx / exp > 0 {
        var c = [Int](repeating: 0, count: 10), out = [Int](repeating: 0, count: a.count)
        for x in a { c[x / exp % 10] += 1 }
        for i in 1..<10 { c[i] += c[i - 1] }
        for i in stride(from: a.count - 1, through: 0, by: -1) { c[a[i] / exp % 10] -= 1; out[c[a[i] / exp % 10]] = a[i] }
        a = out
        exp *= 10
    }
}
/// Bucket sort for doubles in [0, 1).
func bucketSort(_ a: inout [Double]) {
    let n = a.count
    var b = [[Double]](repeating: [], count: n)
    for x in a { b[Int(x * Double(n))].append(x) }
    a = b.flatMap { $0.sorted() }
}
func pigeonholeSort(_ a: inout [Int]) {
    guard let mn = a.min(), let mx = a.max() else { return }
    var holes = [Int](repeating: 0, count: mx - mn + 1)
    for x in a { holes[x - mn] += 1 }
    var k = 0
    for i in 0..<holes.count { for _ in 0..<holes[i] { a[k] = i + mn; k += 1 } }
}
/// Bitonic sort (length must be a power of two).
func bitonicSort(_ a: inout [Int]) {
    let n = a.count
    var k = 2
    while k <= n {
        var j = k >> 1
        while j > 0 {
            for i in 0..<n {
                let l = i ^ j
                if l > i { let asc = (i & k) == 0; if (a[i] > a[l]) == asc { a.swapAt(i, l) } }
            }
            j >>= 1
        }
        k <<= 1
    }
}
/// Custom comparator sorting: by length, then alphabetically.
func sortStringsByLength(_ a: inout [String]) {
    a.sort { $0.count != $1.count ? $0.count < $1.count : $0 < $1 }
}

// MARK: - Array & sequence algorithms

func reverseInPlace(_ a: inout [Int]) {
    var i = 0, j = a.count - 1
    while i < j { a.swapAt(i, j); i += 1; j -= 1 }
}
/// Dutch National Flag: sorts an array of 0,1,2 in one pass.
func dutchFlag(_ a: inout [Int]) {
    var lo = 0, mid = 0, hi = a.count - 1
    while mid <= hi {
        if a[mid] == 0 { a.swapAt(lo, mid); lo += 1; mid += 1 }
        else if a[mid] == 1 { mid += 1 }
        else { a.swapAt(mid, hi); hi -= 1 }
    }
}
/// Cyclic sort for a permutation of 1...n (O(n), O(1) space).
func cyclicSort(_ a: inout [Int]) {
    var i = 0
    while i < a.count { let c = a[i] - 1; if a[i] != a[c] { a.swapAt(i, c) } else { i += 1 } }
}
/// Smallest missing positive integer.
func firstMissingPositive(_ src: [Int]) -> Int {
    var a = src
    let n = a.count
    for i in 0..<n { while a[i] > 0 && a[i] <= n && a[a[i] - 1] != a[i] { a.swapAt(i, a[i] - 1) } }
    for i in 0..<n where a[i] != i + 1 { return i + 1 }
    return n + 1
}
func prefixSum(_ a: [Int]) -> [Int] { var p = [0]; for x in a { p.append(p.last! + x) }; return p }
/// Sum of a[l...r] using a prefix-sum array.
func rangeSum(_ prefix: [Int], _ l: Int, _ r: Int) -> Int { prefix[r + 1] - prefix[l] }
func prefixXor(_ a: [Int]) -> [Int] { var p = [0]; for x in a { p.append(p.last! ^ x) }; return p }

/// Difference array: apply many range additions (l, r, v) then rebuild.
func applyRangeUpdates(_ n: Int, _ updates: [(Int, Int, Int)]) -> [Int] {
    var d = [Int](repeating: 0, count: n + 1)
    for (l, r, v) in updates { d[l] += v; d[r + 1] -= v }
    var res = [Int](repeating: 0, count: n), run = 0
    for i in 0..<n { run += d[i]; res[i] = run }
    return res
}
/// 2-D prefix sums.
func prefixSum2D(_ m: [[Int]]) -> [[Int]] {
    let R = m.count, C = m[0].count
    var p = Array(repeating: Array(repeating: 0, count: C + 1), count: R + 1)
    for i in 0..<R { for j in 0..<C { p[i + 1][j + 1] = m[i][j] + p[i][j + 1] + p[i + 1][j] - p[i][j] } }
    return p
}
func rectSum(_ p: [[Int]], _ r1: Int, _ c1: Int, _ r2: Int, _ c2: Int) -> Int { p[r2 + 1][c2 + 1] - p[r1][c2 + 1] - p[r2 + 1][c1] + p[r1][c1] }

/// Kadane: maximum subarray sum.
func kadane(_ a: [Int]) -> Int {
    var best = a[0], cur = a[0]
    for x in a.dropFirst() { cur = max(x, cur + x); best = max(best, cur) }
    return best
}
/// Coordinate compression: replace values by their rank (0-based).
func compress(_ a: [Int]) -> [Int] {
    let s = Array(Set(a)).sorted()
    return a.map { lowerBound(s, $0) }
}
/// Two-sum on a sorted array with two pointers.
func twoSumSorted(_ a: [Int], _ target: Int) -> (Int, Int)? {
    var i = 0, j = a.count - 1
    while i < j {
        let s = a[i] + a[j]
        if s == target { return (i, j) }
        if s < target { i += 1 } else { j -= 1 }
    }
    return nil
}
func mergeSorted(_ a: [Int], _ b: [Int]) -> [Int] {
    var r: [Int] = [], i = 0, j = 0
    while i < a.count && j < b.count { if a[i] <= b[j] { r.append(a[i]); i += 1 } else { r.append(b[j]); j += 1 } }
    r += a[i...]; r += b[j...]
    return r
}
/// Sweep line: maximum number of overlapping intervals.
func maxOverlap(_ intervals: [(Int, Int)]) -> Int {
    let s = intervals.map { $0.0 }.sorted(), e = intervals.map { $0.1 }.sorted()
    var rooms = 0, best = 0, j = 0
    for i in 0..<s.count {
        while e[j] <= s[i] { j += 1; rooms -= 1 }
        rooms += 1; best = max(best, rooms)
    }
    return best
}
/// Fisher-Yates shuffle.
func fisherYates(_ a: inout [Int], _ rng: inout SeededRNG) {
    var i = a.count - 1
    while i > 0 { a.swapAt(i, Int.random(in: 0...i, using: &rng)); i -= 1 }
}
/// Reservoir sampling: pick k items uniformly from a stream of unknown length.
func reservoirSample(_ stream: [Int], _ k: Int, _ rng: inout SeededRNG) -> [Int] {
    var res = Array(stream.prefix(k))
    if stream.count > k { for i in k..<stream.count { let j = Int.random(in: 0...i, using: &rng); if j < k { res[j] = stream[i] } } }
    return res
}
