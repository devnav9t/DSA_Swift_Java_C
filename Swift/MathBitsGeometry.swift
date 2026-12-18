import Foundation

// Bit manipulation, number theory, combinatorics, numerical methods and computational geometry.

// MARK: - Bits

func setBit(_ x: Int, _ i: Int) -> Int { x | (1 << i) }
func clearBit(_ x: Int, _ i: Int) -> Int { x & ~(1 << i) }
func toggleBit(_ x: Int, _ i: Int) -> Int { x ^ (1 << i) }
func checkBit(_ x: Int, _ i: Int) -> Bool { (x >> i) & 1 == 1 }
/// Brian Kernighan: each loop removes the lowest set bit.
func countSetBits(_ x: Int) -> Int { var x = x, c = 0; while x != 0 { x &= x - 1; c += 1 }; return c }
func isPowerOfTwo(_ x: Int) -> Bool { x > 0 && (x & (x - 1)) == 0 }
/// Reverse the 32 bits of a number.
func reverseBits(_ x: UInt32) -> UInt32 {
    var x = x, r: UInt32 = 0
    for _ in 0..<32 { r = (r << 1) | (x & 1); x >>= 1 }
    return r
}
func grayCode(_ n: Int) -> Int { n ^ (n >> 1) }
/// The one number that appears once while all others appear twice.
func singleNumber(_ a: [Int]) -> Int { a.reduce(0, ^) }
/// All subsets of a set via bitmasks.
func subsetsByMask(_ a: [Int]) -> [[Int]] {
    (0..<(1 << a.count)).map { mask in (0..<a.count).filter { (mask >> $0) & 1 == 1 }.map { a[$0] } }
}
/// XOR (linear) basis: can build any XOR-combination; maxXor gives the largest possible.
struct XorBasis {
    private var b = [Int](repeating: 0, count: 31)
    @discardableResult mutating func insert(_ v: Int) -> Bool {
        var x = v
        for i in stride(from: 30, through: 0, by: -1) {
            if (x >> i) & 1 == 0 { continue }
            if b[i] == 0 { b[i] = x; return true }
            x ^= b[i]
        }
        return false
    }
    func maxXor() -> Int { var r = 0; for i in stride(from: 30, through: 0, by: -1) where (r ^ b[i]) > r { r ^= b[i] }; return r }
}

// MARK: - Number theory

func gcd(_ a: Int, _ b: Int) -> Int { var a = a, b = b; while b != 0 { (a, b) = (b, a % b) }; return abs(a) }
func lcm(_ a: Int, _ b: Int) -> Int { a / gcd(a, b) * b }
/// Extended Euclid: returns (g, x, y) with a*x + b*y = g.
func extendedGcd(_ a: Int, _ b: Int) -> (g: Int, x: Int, y: Int) {
    if b == 0 { return (a, 1, 0) }
    let r = extendedGcd(b, a % b)
    return (r.g, r.y, r.x - (a / b) * r.y)
}
/// (a * b) % m without overflow (uses 128-bit intermediate).
func mulmod(_ a: Int, _ b: Int, _ m: Int) -> Int {
    let p = UInt64(a).multipliedFullWidth(by: UInt64(b))
    return Int(UInt64(m).dividingFullWidth(p).remainder)
}
func modPow(_ base: Int, _ exp: Int, _ mod: Int) -> Int {
    var r = 1, b = base % mod, e = exp
    while e > 0 { if e & 1 == 1 { r = mulmod(r, b, mod) }; b = mulmod(b, b, mod); e >>= 1 }
    return r
}
func modInverse(_ a: Int, _ m: Int) -> Int? {
    let r = extendedGcd(a, m)
    if r.g != 1 { return nil }
    return ((r.x % m) + m) % m
}
/// Chinese Remainder Theorem for pairwise coprime moduli: x = r[i] (mod m[i]).
func crt(_ r: [Int], _ m: [Int]) -> Int {
    let M = m.reduce(1, *)
    var res = 0
    for i in 0..<r.count {
        let Mi = M / m[i]
        res = (res + r[i] * Mi % M * modInverse(Mi % m[i], m[i])!) % M
    }
    return res
}
func eulerTotient(_ n: Int) -> Int {
    var n = n, r = n, p = 2
    while p * p <= n {
        if n % p == 0 { while n % p == 0 { n /= p }; r -= r / p }
        p += 1
    }
    if n > 1 { r -= r / n }
    return r
}
func primeFactors(_ n: Int) -> [Int] {
    var n = n, f: [Int] = [], p = 2
    while p * p <= n { while n % p == 0 { f.append(p); n /= p }; p += 1 }
    if n > 1 { f.append(n) }
    return f
}
func sieve(_ n: Int) -> [Bool] {
    var prime = [Bool](repeating: true, count: n + 1)
    prime[0] = false
    if n >= 1 { prime[1] = false }
    var i = 2
    while i * i <= n {
        if prime[i] { var j = i * i; while j <= n { prime[j] = false; j += i } }
        i += 1
    }
    return prime
}
/// Linear sieve: returns the smallest-prime-factor table.
func linearSieveSpf(_ n: Int) -> [Int] {
    var spf = [Int](repeating: 0, count: n + 1), primes: [Int] = []
    if n < 2 { return spf }
    for i in 2...n {
        if spf[i] == 0 { spf[i] = i; primes.append(i) }
        for p in primes { if p > spf[i] || i * p > n { break }; spf[i * p] = p }
    }
    return spf
}
/// Segmented sieve: primes in [lo, hi].
func segmentedSieve(_ lo: Int, _ hi: Int) -> [Int] {
    let lim = Int(Double(hi).squareRoot()) + 1, base = sieve(lim)
    var comp = [Bool](repeating: false, count: hi - lo + 1)
    for p in 2...lim where base[p] {
        var j = max(p * p, (lo + p - 1) / p * p)
        while j <= hi { comp[j - lo] = true; j += p }
    }
    return (max(lo, 2)...hi).filter { !comp[$0 - lo] }
}
/// Deterministic Miller-Rabin for 64-bit numbers.
func isPrime(_ n: Int) -> Bool {
    if n < 2 { return false }
    let bases = [2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37]
    for p in bases where n % p == 0 { return n == p }
    var d = n - 1, r = 0
    while d & 1 == 0 { d >>= 1; r += 1 }
    outer: for a in bases {
        var x = modPow(a, d, n)
        if x == 1 || x == n - 1 { continue }
        for _ in 1..<max(r, 1) { x = mulmod(x, x, n); if x == n - 1 { continue outer } }
        return false
    }
    return true
}
/// Pollard's Rho: finds a non-trivial factor of a composite n.
func pollardRho(_ n: Int) -> Int {
    if n % 2 == 0 { return 2 }
    var rng = SeededRNG(seed: 5)
    while true {
        var x = 2 + Int.random(in: 0..<1000, using: &rng), c = 1 + Int.random(in: 0..<1000, using: &rng)
        var y = x, d = 1
        while d == 1 {
            x = (mulmod(x, x, n) + c) % n
            y = (mulmod(y, y, n) + c) % n; y = (mulmod(y, y, n) + c) % n
            d = gcd(abs(x - y), n)
        }
        if d != n { return d }
        c += 1
    }
}
func divisors(_ n: Int) -> [Int] {
    var d: [Int] = [], i = 1
    while i * i <= n { if n % i == 0 { d.append(i); if i != n / i { d.append(n / i) } }; i += 1 }
    return d.sorted()
}
func mobius(_ n: Int) -> [Int] {
    var mu = [Int](repeating: 0, count: n + 1)
    mu[1] = 1
    let spf = linearSieveSpf(n)
    if n >= 2 { for i in 2...n { let p = spf[i], q = i / p; mu[i] = (q % p == 0) ? 0 : -mu[q] } }
    return mu
}

// MARK: - Combinatorics

func pascal(_ n: Int) -> [[Int]] {
    var t = Array(repeating: Array(repeating: 0, count: n + 1), count: n + 1)
    for i in 0...n {
        t[i][0] = 1
        if i >= 1 { for j in 1...i { t[i][j] = t[i - 1][j - 1] + (j <= i - 1 ? t[i - 1][j] : 0) } }
    }
    return t
}
/// nCr mod p using modular inverse (p prime).
func nCrMod(_ n: Int, _ r: Int, _ p: Int) -> Int {
    if r < 0 || r > n { return 0 }
    var num = 1, den = 1
    for i in 0..<r { num = num * (n - i) % p; den = den * (i + 1) % p }
    return num * modPow(den, p - 2, p) % p
}
func catalan(_ n: Int) -> Int { var c = 1; for i in 0..<n { c = c * 2 * (2 * i + 1) / (i + 2) }; return c }
func derangements(_ n: Int) -> Int {
    if n == 0 { return 1 }
    var a = 1, b = 0
    if n >= 2 { for i in 2...n { (a, b) = (b, (i - 1) * (a + b)) } }
    return b
}
func nCr(_ n: Int, _ r: Int) -> Int {
    if r < 0 || r > n { return 0 }
    let r = min(r, n - r)
    var x = 1
    if r >= 1 { for i in 1...r { x = x * (n - r + i) / i } }
    return x
}
/// Stars and bars: ways to put n identical items into k bins.
func starsAndBars(_ n: Int, _ k: Int) -> Int { nCr(n + k - 1, k - 1) }
func factorial(_ n: Int) -> Int { n < 2 ? 1 : (2...n).reduce(1, *) }

// MARK: - Numerical

typealias Matrix = [[Int]]
/// Matrix exponentiation (square matrices, mod m).
func matMul(_ a: Matrix, _ b: Matrix, _ mod: Int) -> Matrix {
    let n = a.count
    var c = Array(repeating: Array(repeating: 0, count: n), count: n)
    for i in 0..<n { for k in 0..<n where a[i][k] != 0 { for j in 0..<n { c[i][j] = (c[i][j] + a[i][k] * b[k][j]) % mod } } }
    return c
}
func matPow(_ a: Matrix, _ e: Int, _ mod: Int) -> Matrix {
    let n = a.count
    var r = Array(repeating: Array(repeating: 0, count: n), count: n), base = a, e = e
    for i in 0..<n { r[i][i] = 1 }
    while e > 0 { if e & 1 == 1 { r = matMul(r, base, mod) }; base = matMul(base, base, mod); e >>= 1 }
    return r
}
/// nth Fibonacci number by matrix exponentiation in O(log n).
func fibMatrix(_ n: Int, _ mod: Int) -> Int { n == 0 ? 0 : matPow([[1, 1], [1, 0]], n - 1, mod)[0][0] }

func newtonSqrt(_ x: Double) -> Double {
    var g = x < 1 ? 1.0 : x
    for _ in 0..<60 { g = 0.5 * (g + x / g) }
    return g
}
/// Gaussian elimination with partial pivoting: solves A x = b.
func gaussianSolve(_ A: [[Double]], _ b: [Double]) -> [Double] {
    let n = b.count
    var m = (0..<n).map { A[$0] + [b[$0]] }
    for c in 0..<n {
        var piv = c
        for r in (c + 1)..<max(n, c + 1) where abs(m[r][c]) > abs(m[piv][c]) { piv = r }
        m.swapAt(c, piv)
        for r in (c + 1)..<max(n, c + 1) {
            let f = m[r][c] / m[c][c]
            for k in c...n { m[r][k] -= f * m[c][k] }
        }
    }
    var x = [Double](repeating: 0, count: n)
    for i in stride(from: n - 1, through: 0, by: -1) {
        var s = m[i][n]
        for j in (i + 1)..<max(n, i + 1) { s -= m[i][j] * x[j] }
        x[i] = s / m[i][i]
    }
    return x
}
/// Trapezoid rule numerical integration.
func integrate(_ f: (Double) -> Double, _ a: Double, _ b: Double, _ steps: Int) -> Double {
    let h = (b - a) / Double(steps)
    var s = 0.5 * (f(a) + f(b))
    for i in 1..<steps { s += f(a + Double(i) * h) }
    return s * h
}

private func fft(_ re: inout [Double], _ im: inout [Double], inverse: Bool) {
    let n = re.count
    var j = 0
    for i in 1..<n {
        var bit = n >> 1
        while j & bit != 0 { j ^= bit; bit >>= 1 }
        j ^= bit
        if i < j { re.swapAt(i, j); im.swapAt(i, j) }
    }
    var len = 2
    while len <= n {
        let ang = 2 * Double.pi / Double(len) * (inverse ? -1 : 1), wr = cos(ang), wi = sin(ang)
        var i = 0
        while i < n {
            var cr = 1.0, ci = 0.0
            for k in 0..<(len / 2) {
                let u = i + k, v = i + k + len / 2
                let xr = re[v] * cr - im[v] * ci, xi = re[v] * ci + im[v] * cr
                re[v] = re[u] - xr; im[v] = im[u] - xi; re[u] += xr; im[u] += xi
                let ncr = cr * wr - ci * wi; ci = cr * wi + ci * wr; cr = ncr
            }
            i += len
        }
        len <<= 1
    }
    if inverse { for i in 0..<n { re[i] /= Double(n); im[i] /= Double(n) } }
}
/// Polynomial multiplication via FFT.
func polyMultiplyFft(_ a: [Int], _ b: [Int]) -> [Int] {
    let need = a.count + b.count - 1
    var n = 1
    while n < need { n <<= 1 }
    var ar = [Double](repeating: 0, count: n), ai = ar, br = ar, bi = ar
    for i in 0..<a.count { ar[i] = Double(a[i]) }
    for i in 0..<b.count { br[i] = Double(b[i]) }
    fft(&ar, &ai, inverse: false); fft(&br, &bi, inverse: false)
    for i in 0..<n {
        let r = ar[i] * br[i] - ai[i] * bi[i], im = ar[i] * bi[i] + ai[i] * br[i]
        ar[i] = r; ai[i] = im
    }
    fft(&ar, &ai, inverse: true)
    return (0..<need).map { Int(ar[$0].rounded()) }
}

// MARK: - Geometry

struct Pt: Hashable { let x: Int, y: Int }
func cross(_ o: Pt, _ a: Pt, _ b: Pt) -> Int { (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x) }
func dot(_ a: Pt, _ b: Pt) -> Int { a.x * b.x + a.y * b.y }
/// +1 counter-clockwise, -1 clockwise, 0 collinear.
func orientation(_ a: Pt, _ b: Pt, _ c: Pt) -> Int { let v = cross(a, b, c); return v > 0 ? 1 : (v < 0 ? -1 : 0) }
func distance(_ a: Pt, _ b: Pt) -> Double { Double((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y)).squareRoot() }
func pointLineDistance(_ p: Pt, _ a: Pt, _ b: Pt) -> Double { Double(abs(cross(a, b, p))) / distance(a, b) }

private func onSegment(_ a: Pt, _ b: Pt, _ p: Pt) -> Bool {
    min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) && min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y)
}
func segmentsIntersect(_ a: Pt, _ b: Pt, _ c: Pt, _ d: Pt) -> Bool {
    let o1 = orientation(a, b, c), o2 = orientation(a, b, d), o3 = orientation(c, d, a), o4 = orientation(c, d, b)
    if o1 != o2 && o3 != o4 { return true }
    return (o1 == 0 && onSegment(a, b, c)) || (o2 == 0 && onSegment(a, b, d)) || (o3 == 0 && onSegment(c, d, a)) || (o4 == 0 && onSegment(c, d, b))
}
/// Shoelace formula: polygon area (absolute value).
func polygonArea(_ p: [Pt]) -> Double {
    var s = 0
    for i in 0..<p.count { let a = p[i], b = p[(i + 1) % p.count]; s += a.x * b.y - b.x * a.y }
    return Double(abs(s)) / 2.0
}
/// Ray casting point-in-polygon.
func pointInPolygon(_ poly: [Pt], _ px: Double, _ py: Double) -> Bool {
    var inside = false
    var j = poly.count - 1
    for i in 0..<poly.count {
        let pi = poly[i], pj = poly[j]
        if (Double(pi.y) > py) != (Double(pj.y) > py),
           px < Double(pj.x - pi.x) * (py - Double(pi.y)) / Double(pj.y - pi.y) + Double(pi.x) { inside.toggle() }
        j = i
    }
    return inside
}
/// Andrew's monotone chain convex hull (counter-clockwise).
func convexHull(_ pts: [Pt]) -> [Pt] {
    let p = Array(Set(pts)).sorted { $0.x != $1.x ? $0.x < $1.x : $0.y < $1.y }
    if p.count < 3 { return p }
    var h: [Pt] = []
    for q in p {
        while h.count >= 2 && cross(h[h.count - 2], h[h.count - 1], q) <= 0 { h.removeLast() }
        h.append(q)
    }
    let lower = h.count + 1
    for q in p.dropLast().reversed() {
        while h.count >= lower && cross(h[h.count - 2], h[h.count - 1], q) <= 0 { h.removeLast() }
        h.append(q)
    }
    h.removeLast()
    return h
}
/// Closest pair of points (divide and conquer). Returns the distance.
func closestPair(_ pts: [Pt]) -> Double {
    let p = pts.sorted { $0.x < $1.x }
    func go(_ lo: Int, _ hi: Int) -> Double {
        if hi - lo < 3 {
            var best = Double.greatestFiniteMagnitude
            for i in lo...hi { for j in (i + 1)..<max(hi + 1, i + 1) { best = min(best, distance(p[i], p[j])) } }
            return best
        }
        let mid = (lo + hi) / 2, midX = p[mid].x
        var d = min(go(lo, mid), go(mid + 1, hi))
        let strip = p[lo...hi].filter { Double(abs($0.x - midX)) < d }.sorted { $0.y < $1.y }
        for i in 0..<strip.count {
            var j = i + 1
            while j < strip.count && Double(strip[j].y - strip[i].y) < d { d = min(d, distance(strip[i], strip[j])); j += 1 }
        }
        return d
    }
    return go(0, p.count - 1)
}
