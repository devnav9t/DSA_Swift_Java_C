import Foundation

// Shared helpers used by the other Swift files.

/// SplitMix64: a tiny, good 64-bit mixer. Used as the hash function everywhere.
func mix(_ x: UInt64) -> UInt64 {
    var z = x &+ 0x9E37_79B9_7F4A_7C15
    z = (z ^ (z >> 30)) &* 0xBF58_476D_1CE4_E5B9
    z = (z ^ (z >> 27)) &* 0x94D0_49BB_1331_11EB
    return z ^ (z >> 31)
}

/// Hash an Int together with a "seed" number (so we can make many different hash functions).
func hash(_ x: Int, _ seed: Int, mult: UInt64 = 31) -> UInt64 {
    mix(UInt64(bitPattern: Int64(x)) &* mult &+ UInt64(bitPattern: Int64(seed)))
}

func hashString(_ s: String) -> UInt64 {
    var h: UInt64 = 1_125_899_906_842_597
    for u in s.unicodeScalars { h = mix(h &* 31 &+ UInt64(u.value)) }
    return h >> 1
}

func bucket(_ h: UInt64, _ m: Int) -> Int { Int(h % UInt64(m)) }

/// Deterministic random numbers so tests give the same answer every run.
struct SeededRNG: RandomNumberGenerator {
    private var state: UInt64
    init(seed: UInt64) { state = seed }
    mutating func next() -> UInt64 {
        state &+= 1
        return mix(state)
    }
}

/// A generic binary heap. `before(a, b) == true` means a should come out first.
struct Heap<T> {
    private var a: [T] = []
    private let before: (T, T) -> Bool

    init(before: @escaping (T, T) -> Bool) { self.before = before }
    /// Build from an array in O(n) (bottom-up heapify).
    init(_ items: [T], before: @escaping (T, T) -> Bool) {
        self.before = before
        a = items
        var i = a.count / 2 - 1
        while i >= 0 { down(i); i -= 1 }
    }

    var count: Int { a.count }
    var isEmpty: Bool { a.isEmpty }
    var peek: T? { a.first }

    mutating func push(_ v: T) {
        a.append(v)
        var i = a.count - 1
        while i > 0, before(a[i], a[(i - 1) / 2]) { a.swapAt(i, (i - 1) / 2); i = (i - 1) / 2 }
    }

    mutating func pop() -> T? {
        guard !a.isEmpty else { return nil }
        a.swapAt(0, a.count - 1)
        let top = a.removeLast()
        if !a.isEmpty { down(0) }
        return top
    }

    private mutating func down(_ start: Int) {
        var i = start
        while true {
            let l = 2 * i + 1, r = l + 1
            var s = i
            if l < a.count, before(a[l], a[s]) { s = l }
            if r < a.count, before(a[r], a[s]) { s = r }
            if s == i { return }
            a.swapAt(i, s)
            i = s
        }
    }
}

extension Heap where T: Comparable {
    /// Min-heap by default; pass `maxFirst: true` for a max-heap.
    init(maxFirst: Bool = false) { self.init(before: maxFirst ? { $0 > $1 } : { $0 < $1 }) }
    init(_ items: [T], maxFirst: Bool = false) { self.init(items, before: maxFirst ? { $0 > $1 } : { $0 < $1 }) }
}
