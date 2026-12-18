import Foundation

// Hash-based structures: hash maps (chaining + open addressing), Bloom filters,
// Count-Min Sketch, HyperLogLog, MinHash and consistent hashing.

/// Hash map with separate chaining. Resizes when load factor > 0.75.
struct ChainedHashMap {
    private var table: [[(k: Int, v: Int)]] = Array(repeating: [], count: 8)
    private(set) var count = 0

    mutating func put(_ k: Int, _ v: Int) {
        let b = bucket(hash(k, 0), table.count)
        if let i = table[b].firstIndex(where: { $0.k == k }) { table[b][i].v = v; return }
        table[b].append((k, v))
        count += 1
        if count > table.count * 3 / 4 { resize() }
    }
    func get(_ k: Int) -> Int? { table[bucket(hash(k, 0), table.count)].first(where: { $0.k == k })?.v }
    @discardableResult mutating func remove(_ k: Int) -> Bool {
        let b = bucket(hash(k, 0), table.count)
        guard let i = table[b].firstIndex(where: { $0.k == k }) else { return false }
        table[b].remove(at: i)
        count -= 1
        return true
    }
    func containsKey(_ k: Int) -> Bool { get(k) != nil }
    private mutating func resize() {
        let old = table
        table = Array(repeating: [], count: old.count * 2)
        for chain in old { for e in chain { table[bucket(hash(e.k, 0), table.count)].append(e) } }
    }
}

/// Open addressing with linear probing and tombstones for deletion.
struct LinearProbingMap {
    private enum Slot { case empty, deleted, used(Int, Int) }
    private var slots: [Slot] = Array(repeating: .empty, count: 8)
    private(set) var count = 0
    private var usedOrDeleted = 0

    mutating func put(_ k: Int, _ v: Int) {
        if (usedOrDeleted + 1) * 2 > slots.count { rehash(count * 4 > slots.count ? slots.count * 2 : slots.count) }
        var i = bucket(hash(k, 0), slots.count)
        var firstFree = -1
        while true {
            switch slots[i] {
            case .empty:
                if firstFree >= 0 { i = firstFree } else { usedOrDeleted += 1 }
                slots[i] = .used(k, v); count += 1
                return
            case .deleted:
                if firstFree < 0 { firstFree = i }
            case .used(let key, _):
                if key == k { slots[i] = .used(k, v); return }
            }
            i = (i + 1) % slots.count
        }
    }
    func get(_ k: Int) -> Int? {
        var i = bucket(hash(k, 0), slots.count)
        while true {
            switch slots[i] {
            case .empty: return nil
            case .used(let key, let v): if key == k { return v }
            case .deleted: break
            }
            i = (i + 1) % slots.count
        }
    }
    @discardableResult mutating func remove(_ k: Int) -> Bool {
        var i = bucket(hash(k, 0), slots.count)
        while true {
            switch slots[i] {
            case .empty: return false
            case .used(let key, _): if key == k { slots[i] = .deleted; count -= 1; return true }
            case .deleted: break
            }
            i = (i + 1) % slots.count
        }
    }
    private mutating func rehash(_ cap: Int) {
        let old = slots
        slots = Array(repeating: .empty, count: cap)
        count = 0; usedOrDeleted = 0
        for s in old { if case .used(let k, let v) = s { put(k, v) } }
    }
}

/// Frequency map: count how many times each value appears.
func frequencyMap(_ a: [Int]) -> [Int: Int] {
    var m: [Int: Int] = [:]
    for x in a { m[x, default: 0] += 1 }
    return m
}

/// Bloom filter: "definitely not present" or "probably present".
struct BloomFilter {
    private var bits: [Bool]
    private let m: Int, k: Int
    init(bits m: Int, hashes k: Int) { self.m = m; self.k = k; bits = Array(repeating: false, count: m) }
    mutating func add(_ x: Int) { for i in 0..<k { bits[bucket(hash(x, i), m)] = true } }
    func mightContain(_ x: Int) -> Bool { (0..<k).allSatisfy { bits[bucket(hash(x, $0), m)] } }
}

/// Counting Bloom filter: counters instead of bits so removal is possible.
struct CountingBloomFilter {
    private var c: [Int]
    private let m: Int, k: Int
    init(size m: Int, hashes k: Int) { self.m = m; self.k = k; c = Array(repeating: 0, count: m) }
    mutating func add(_ x: Int) { for i in 0..<k { c[bucket(hash(x, i), m)] += 1 } }
    mutating func remove(_ x: Int) {
        guard mightContain(x) else { return }
        for i in 0..<k { c[bucket(hash(x, i), m)] -= 1 }
    }
    func mightContain(_ x: Int) -> Bool { (0..<k).allSatisfy { c[bucket(hash(x, $0), m)] > 0 } }
}

/// Count-Min Sketch: approximate frequencies (never under-counts).
struct CountMinSketch {
    private var t: [[Int]]
    private let w: Int, d: Int
    init(width: Int, depth: Int) { w = width; d = depth; t = Array(repeating: Array(repeating: 0, count: width), count: depth) }
    mutating func add(_ x: Int, count: Int = 1) { for r in 0..<d { t[r][bucket(hash(x, r, mult: 131), w)] += count } }
    func estimate(_ x: Int) -> Int { (0..<d).map { t[$0][bucket(hash(x, $0, mult: 131), w)] }.min() ?? 0 }
}

/// HyperLogLog: estimates the number of DISTINCT items using tiny memory.
struct HyperLogLog {
    private let p: Int, m: Int
    private var reg: [UInt8]
    init(precision p: Int) { self.p = p; m = 1 << p; reg = Array(repeating: 0, count: 1 << p) }
    mutating func add(_ x: Int) {
        let h = mix(UInt64(bitPattern: Int64(x)))
        let idx = Int(h >> UInt64(64 - p))
        let rest = h << UInt64(p)
        let rank = rest == 0 ? 64 - p + 1 : rest.leadingZeroBitCount + 1
        if rank > Int(reg[idx]) { reg[idx] = UInt8(rank) }
    }
    func estimate() -> Double {
        var sum = 0.0, zeros = 0
        for r in reg { sum += pow(2.0, -Double(r)); if r == 0 { zeros += 1 } }
        let md = Double(m)
        let alpha = 0.7213 / (1 + 1.079 / md)
        var e = alpha * md * md / sum
        if e <= 2.5 * md && zeros > 0 { e = md * log(md / Double(zeros)) }   // small-range correction
        return e
    }
}

/// MinHash signature: estimate Jaccard similarity of two sets.
func minHashSignature(_ set: [Int], numHashes: Int) -> [UInt64] {
    var sig = [UInt64](repeating: UInt64.max, count: numHashes)
    for x in set { for i in 0..<numHashes { sig[i] = Swift.min(sig[i], hash(x, i, mult: 1_000_003)) } }
    return sig
}
func minHashSimilarity(_ a: [UInt64], _ b: [UInt64]) -> Double {
    Double(zip(a, b).filter { $0 == $1 }.count) / Double(a.count)
}

/// Consistent hashing ring: adding/removing a server only moves a few keys.
struct ConsistentHashRing {
    private var ring: [(hash: UInt64, node: String)] = []   // kept sorted by hash
    private let replicas: Int
    init(replicas: Int) { self.replicas = replicas }

    mutating func addNode(_ node: String) {
        for i in 0..<replicas { ring.append((hashString("\(node)#\(i)"), node)) }
        ring.sort { $0.hash < $1.hash }
    }
    mutating func removeNode(_ node: String) { ring.removeAll { $0.node == node } }
    func nodeFor(_ key: String) -> String? {
        if ring.isEmpty { return nil }
        let h = hashString(key)
        // binary search for the first entry with hash >= h; wrap to the start if none
        var lo = 0, hi = ring.count
        while lo < hi { let m = (lo + hi) / 2; if ring[m].hash >= h { hi = m } else { lo = m + 1 } }
        return ring[lo == ring.count ? 0 : lo].node
    }
}
