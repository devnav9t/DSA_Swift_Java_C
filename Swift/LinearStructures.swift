import Foundation

// Linear data structures: arrays, linked lists, stacks, queues, deques, caches.

// MARK: - Arrays

/// Dynamic array: doubles its capacity when full. add = O(1) amortised.
struct DynamicArray {
    private var data = [Int](repeating: 0, count: 2)
    private(set) var count = 0

    mutating func add(_ v: Int) {
        if count == data.count { data += [Int](repeating: 0, count: data.count) }
        data[count] = v
        count += 1
    }
    func get(_ i: Int) -> Int { precondition(i >= 0 && i < count, "index out of range"); return data[i] }
    mutating func set(_ i: Int, _ v: Int) { precondition(i >= 0 && i < count); data[i] = v }
    mutating func insert(_ v: Int, at i: Int) {
        precondition(i >= 0 && i <= count)
        add(0)                                  // grow if needed
        var j = count - 1
        while j > i { data[j] = data[j - 1]; j -= 1 }
        data[i] = v
    }
    @discardableResult mutating func remove(at i: Int) -> Int {
        precondition(i >= 0 && i < count)
        let v = data[i]
        for j in i..<(count - 1) { data[j] = data[j + 1] }
        count -= 1
        return v
    }
    var toArray: [Int] { Array(data[0..<count]) }
}

/// Circular array / ring buffer with fixed capacity.
struct RingBuffer {
    private var buf: [Int]
    private var head = 0
    private(set) var count = 0

    init(capacity: Int) { buf = [Int](repeating: 0, count: capacity) }
    var isFull: Bool { count == buf.count }
    var isEmpty: Bool { count == 0 }
    /// Returns false when full.
    mutating func offer(_ v: Int) -> Bool {
        if isFull { return false }
        buf[(head + count) % buf.count] = v
        count += 1
        return true
    }
    mutating func poll() -> Int? {
        if isEmpty { return nil }
        let v = buf[head]
        head = (head + 1) % buf.count
        count -= 1
        return v
    }
    var peek: Int? { isEmpty ? nil : buf[head] }
}

/// Bit array (bit vector): 64 booleans per UInt64.
struct BitArray {
    private var words: [UInt64]
    let length: Int
    init(_ n: Int) { length = n; words = [UInt64](repeating: 0, count: (n + 63) / 64) }
    mutating func set(_ i: Int) { words[i >> 6] |= 1 << UInt64(i & 63) }
    mutating func clear(_ i: Int) { words[i >> 6] &= ~(1 << UInt64(i & 63)) }
    func get(_ i: Int) -> Bool { (words[i >> 6] >> UInt64(i & 63)) & 1 == 1 }
    var count: Int { words.reduce(0) { $0 + $1.nonzeroBitCount } }
}

/// Sparse matrix: only non-zero cells are stored.
struct SparseMatrix {
    private var cells: [Int: Int] = [:]
    let rows: Int, cols: Int
    init(rows: Int, cols: Int) { self.rows = rows; self.cols = cols }
    mutating func set(_ r: Int, _ c: Int, _ v: Int) {
        if v == 0 { cells[r * cols + c] = nil } else { cells[r * cols + c] = v }
    }
    func get(_ r: Int, _ c: Int) -> Int { cells[r * cols + c] ?? 0 }
    var nonZeroCount: Int { cells.count }
}

// MARK: - Linked lists

final class ListNode {
    var val: Int
    var next: ListNode?
    init(_ v: Int) { val = v }
}

/// Singly linked list.
final class SinglyLinkedList {
    private(set) var head: ListNode?
    private(set) var count = 0

    func addFirst(_ v: Int) { let n = ListNode(v); n.next = head; head = n; count += 1 }
    func addLast(_ v: Int) {
        let n = ListNode(v)
        if let h = head {
            var c = h
            while let nx = c.next { c = nx }
            c.next = n
        } else { head = n }
        count += 1
    }
    @discardableResult func remove(_ v: Int) -> Bool {
        guard let h = head else { return false }
        if h.val == v { head = h.next; count -= 1; return true }
        var c = h
        while let nx = c.next, nx.val != v { c = nx }
        guard let target = c.next else { return false }
        c.next = target.next
        count -= 1
        return true
    }
    func reverse() {
        var prev: ListNode? = nil, cur = head
        while let c = cur { let nx = c.next; c.next = prev; prev = c; cur = nx }
        head = prev
    }
    /// Slow/fast pointers: slow ends at the middle.
    func middle() -> ListNode? {
        var s = head, f = head
        while let ff = f, let fn = ff.next { s = s?.next; f = fn.next }
        return s
    }
    /// Floyd's tortoise and hare cycle detection.
    static func hasCycle(_ h: ListNode?) -> Bool {
        var s = h, f = h
        while let ff = f, let fn = ff.next {
            s = s?.next; f = fn.next
            if s === f { return true }
        }
        return false
    }
    var toArray: [Int] {
        var r: [Int] = [], c = head
        while let n = c { r.append(n.val); c = n.next }
        return r
    }
}

/// Doubly linked list using two sentinel (dummy) nodes so edge cases vanish.
final class DoublyLinkedList {
    final class Node {
        var val: Int
        var next: Node?
        weak var prev: Node?        // weak to avoid a retain cycle
        init(_ v: Int) { val = v }
    }
    private let head = Node(0), tail = Node(0)
    private(set) var count = 0

    init() { head.next = tail; tail.prev = head }
    func addFirst(_ v: Int) { insert(after: head, Node(v)) }
    func addLast(_ v: Int) { insert(after: tail.prev!, Node(v)) }
    func removeFirst() -> Int? { count == 0 ? nil : unlink(head.next!) }
    func removeLast() -> Int? { count == 0 ? nil : unlink(tail.prev!) }
    private func insert(after p: Node, _ n: Node) {
        n.prev = p; n.next = p.next; p.next!.prev = n; p.next = n; count += 1
    }
    private func unlink(_ n: Node) -> Int {
        n.prev!.next = n.next; n.next!.prev = n.prev; count -= 1
        return n.val
    }
    var toArray: [Int] {
        var r: [Int] = [], c = head.next
        while let n = c, n !== tail { r.append(n.val); c = n.next }
        return r
    }
    var toArrayReversed: [Int] {
        var r: [Int] = [], c = tail.prev
        while let n = c, n !== head { r.append(n.val); c = n.prev }
        return r
    }
}

/// Skip list: a sorted linked list with random express lanes. Expected O(log n).
final class SkipList {
    private static let maxLevel = 16
    private final class N {
        let v: Int
        var next: [N?]
        init(_ v: Int, _ level: Int) { self.v = v; next = [N?](repeating: nil, count: level) }
    }
    private let head = N(Int.min, SkipList.maxLevel)
    private var level = 1
    private var rng = SeededRNG(seed: 42)

    private func randomLevel() -> Int {
        var l = 1
        while l < SkipList.maxLevel && Bool.random(using: &rng) { l += 1 }
        return l
    }
    /// Fills `update[i]` with the last node on lane i that is still < v.
    private func findPath(_ v: Int) -> [N] {
        var update = [N](repeating: head, count: SkipList.maxLevel)
        var c = head
        for i in stride(from: level - 1, through: 0, by: -1) {
            while let nx = c.next[i], nx.v < v { c = nx }
            update[i] = c
        }
        return update
    }
    func contains(_ v: Int) -> Bool {
        let c = findPath(v)[0].next[0]
        return c?.v == v
    }
    func insert(_ v: Int) {
        var update = findPath(v)
        let lv = randomLevel()
        if lv > level { for i in level..<lv { update[i] = head }; level = lv }
        let n = N(v, lv)
        for i in 0..<lv { n.next[i] = update[i].next[i]; update[i].next[i] = n }
    }
    @discardableResult func remove(_ v: Int) -> Bool {
        let update = findPath(v)
        guard let t = update[0].next[0], t.v == v else { return false }
        for i in 0..<level where update[i].next[i] === t { update[i].next[i] = t.next[i] }
        while level > 1 && head.next[level - 1] == nil { level -= 1 }
        return true
    }
}

// MARK: - Stacks

/// Array-based stack (LIFO).
struct ArrayStack {
    private var a: [Int] = []
    mutating func push(_ v: Int) { a.append(v) }
    mutating func pop() -> Int? { a.popLast() }
    var peek: Int? { a.last }
    var isEmpty: Bool { a.isEmpty }
    var count: Int { a.count }
}

/// Linked-list-based stack.
struct LinkedStack {
    private final class N { let v: Int; let next: N?; init(_ v: Int, _ n: N?) { self.v = v; next = n } }
    private var top: N?
    private(set) var count = 0
    mutating func push(_ v: Int) { top = N(v, top); count += 1 }
    mutating func pop() -> Int? {
        guard let t = top else { return nil }
        top = t.next; count -= 1
        return t.v
    }
    var peek: Int? { top?.v }
    var isEmpty: Bool { top == nil }
}

/// Min stack: getMin() in O(1) by remembering the minimum at every level.
struct MinStack {
    private var vals = ArrayStack(), mins = ArrayStack()
    mutating func push(_ v: Int) { vals.push(v); mins.push(Swift.min(v, mins.peek ?? v)) }
    mutating func pop() -> Int? { _ = mins.pop(); return vals.pop() }
    var top: Int? { vals.peek }
    var min: Int? { mins.peek }
    var isEmpty: Bool { vals.isEmpty }
}

/// Persistent (immutable) stack: push/pop return a NEW stack, old versions stay valid.
final class PersistentStack {
    let value: Int
    let rest: PersistentStack?
    let count: Int
    private init(_ v: Int, _ r: PersistentStack?, _ c: Int) { value = v; rest = r; count = c }
    static func empty() -> PersistentStack? { nil }
    static func push(_ v: Int, onto s: PersistentStack?) -> PersistentStack { PersistentStack(v, s, (s?.count ?? 0) + 1) }
    func pushed(_ v: Int) -> PersistentStack { PersistentStack(v, self, count + 1) }
    func popped() -> PersistentStack? { rest }
}

/// Monotonic stack: for each element, the next element to its right that is greater (or -1).
func nextGreaterElements(_ a: [Int]) -> [Int] {
    var res = [Int](repeating: -1, count: a.count)
    var st: [Int] = []                          // indices with decreasing values
    for i in 0..<a.count {
        while let t = st.last, a[t] < a[i] { res[t] = a[i]; st.removeLast() }
        st.append(i)
    }
    return res
}

/// Classic stack use: are brackets balanced?
func balancedBrackets(_ s: String) -> Bool {
    var st: [Character] = []
    for c in s {
        switch c {
        case "(", "[", "{": st.append(c)
        case ")", "]", "}":
            guard let o = st.popLast() else { return false }
            if (c == ")" && o != "(") || (c == "]" && o != "[") || (c == "}" && o != "{") { return false }
        default: break
        }
    }
    return st.isEmpty
}

// MARK: - Queues

/// Queue built from two stacks (amortised O(1)).
struct TwoStackQueue {
    private var inbox = ArrayStack(), outbox = ArrayStack()
    mutating func enqueue(_ v: Int) { inbox.push(v) }
    mutating func dequeue() -> Int? {
        if outbox.isEmpty { while let x = inbox.pop() { outbox.push(x) } }
        return outbox.pop()
    }
    var isEmpty: Bool { inbox.isEmpty && outbox.isEmpty }
}

/// Linked-list-based queue (FIFO).
final class LinkedQueue {
    private final class N { let v: Int; var next: N?; init(_ v: Int) { self.v = v } }
    private var head: N?, tail: N?
    private(set) var count = 0
    func enqueue(_ v: Int) {
        let n = N(v)
        if let t = tail { t.next = n } else { head = n }
        tail = n; count += 1
    }
    func dequeue() -> Int? {
        guard let h = head else { return nil }
        head = h.next
        if head == nil { tail = nil }
        count -= 1
        return h.v
    }
    var peek: Int? { head?.v }
    var isEmpty: Bool { count == 0 }
}

/// Double-ended queue on a circular array.
struct CircularDeque {
    private var a = [Int](repeating: 0, count: 4)
    private var head = 0
    private(set) var count = 0

    private mutating func grow() {
        var b = [Int](repeating: 0, count: a.count * 2)
        for i in 0..<count { b[i] = a[(head + i) % a.count] }
        a = b; head = 0
    }
    mutating func addFirst(_ v: Int) {
        if count == a.count { grow() }
        head = (head - 1 + a.count) % a.count
        a[head] = v; count += 1
    }
    mutating func addLast(_ v: Int) {
        if count == a.count { grow() }
        a[(head + count) % a.count] = v; count += 1
    }
    mutating func removeFirst() -> Int? {
        if count == 0 { return nil }
        let v = a[head]; head = (head + 1) % a.count; count -= 1
        return v
    }
    mutating func removeLast() -> Int? {
        if count == 0 { return nil }
        let v = a[(head + count - 1) % a.count]; count -= 1
        return v
    }
    var first: Int? { count == 0 ? nil : a[head] }
    var last: Int? { count == 0 ? nil : a[(head + count - 1) % a.count] }
    var isEmpty: Bool { count == 0 }
}

/// Monotonic deque: maximum of every window of size k.
func slidingWindowMax(_ a: [Int], _ k: Int) -> [Int] {
    if a.isEmpty || k <= 0 { return [] }
    var res: [Int] = []
    var dq = CircularDeque()                    // indices, values decreasing
    for i in 0..<a.count {
        while let f = dq.first, f <= i - k { _ = dq.removeFirst() }
        while let l = dq.last, a[l] <= a[i] { _ = dq.removeLast() }
        dq.addLast(i)
        if i >= k - 1 { res.append(a[dq.first!]) }
    }
    return res
}

// MARK: - Caches

/// LRU cache: dictionary for O(1) lookup + doubly linked list for recency order.
final class LRUCache {
    private final class N {
        let k: Int
        var v: Int
        var next: N?
        weak var prev: N?
        init(_ k: Int, _ v: Int) { self.k = k; self.v = v }
    }
    private let cap: Int
    private var map: [Int: N] = [:]
    private let head = N(0, 0), tail = N(0, 0)

    init(capacity: Int) { cap = capacity; head.next = tail; tail.prev = head }
    private func unlink(_ n: N) { n.prev!.next = n.next; n.next!.prev = n.prev }
    private func pushFront(_ n: N) {
        n.next = head.next; n.prev = head; head.next!.prev = n; head.next = n
    }
    /// Returns nil if absent.
    func get(_ key: Int) -> Int? {
        guard let n = map[key] else { return nil }
        unlink(n); pushFront(n)
        return n.v
    }
    func put(_ key: Int, _ value: Int) {
        if let n = map[key] { n.v = value; unlink(n); pushFront(n); return }
        if map.count == cap, let lru = tail.prev, lru !== head { unlink(lru); map[lru.k] = nil }
        let n = N(key, value)
        map[key] = n; pushFront(n)
    }
    var count: Int { map.count }
}
