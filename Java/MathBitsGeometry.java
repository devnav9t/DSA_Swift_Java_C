package dsa;

import java.util.*;

/**
 * Bit manipulation, number theory, combinatorics, numerical methods and computational geometry.
 */
public final class MathBitsGeometry {
    private MathBitsGeometry() {}

    // =============================================================== Bits

    public static int setBit(int x, int i) { return x | (1 << i); }
    public static int clearBit(int x, int i) { return x & ~(1 << i); }
    public static int toggleBit(int x, int i) { return x ^ (1 << i); }
    public static boolean checkBit(int x, int i) { return (x >> i & 1) == 1; }
    /** Brian Kernighan: each loop removes the lowest set bit. */
    public static int countSetBits(int x) { int c = 0; while (x != 0) { x &= x - 1; c++; } return c; }
    public static boolean isPowerOfTwo(int x) { return x > 0 && (x & (x - 1)) == 0; }
    public static int reverseBits(int x) { int r = 0; for (int i = 0; i < 32; i++) { r = (r << 1) | (x & 1); x >>>= 1; } return r; }
    public static int grayCode(int n) { return n ^ (n >> 1); }
    /** The one number that appears once while all others appear twice. */
    public static int singleNumber(int[] a) { int x = 0; for (int v : a) x ^= v; return x; }
    /** All subsets of a set via bitmasks. */
    public static List<List<Integer>> subsetsByMask(int[] a) {
        List<List<Integer>> res = new ArrayList<>();
        for (int mask = 0; mask < 1 << a.length; mask++) {
            List<Integer> s = new ArrayList<>();
            for (int i = 0; i < a.length; i++) if ((mask >> i & 1) == 1) s.add(a[i]);
            res.add(s);
        }
        return res;
    }
    /** XOR (linear) basis: can build any XOR-combination; maxXor gives the largest possible. */
    public static class XorBasis {
        private final int[] b = new int[31];
        public boolean insert(int x) {
            for (int i = 30; i >= 0; i--) {
                if ((x >> i & 1) == 0) continue;
                if (b[i] == 0) { b[i] = x; return true; }
                x ^= b[i];
            }
            return false;
        }
        public int maxXor() { int r = 0; for (int i = 30; i >= 0; i--) if ((r ^ b[i]) > r) r ^= b[i]; return r; }
    }

    // ======================================================== Number theory

    public static long gcd(long a, long b) { while (b != 0) { long t = a % b; a = b; b = t; } return Math.abs(a); }
    public static long lcm(long a, long b) { return a / gcd(a, b) * b; }
    /** Extended Euclid: returns {g, x, y} with a*x + b*y = g. */
    public static long[] extendedGcd(long a, long b) {
        if (b == 0) return new long[]{a, 1, 0};
        long[] r = extendedGcd(b, a % b);
        return new long[]{r[0], r[2], r[1] - (a / b) * r[2]};
    }
    public static long modPow(long base, long exp, long mod) {
        long r = 1; base %= mod;
        while (exp > 0) { if ((exp & 1) == 1) r = mulmod(r, base, mod); base = mulmod(base, base, mod); exp >>= 1; }
        return r;
    }
    private static long mulmod(long a, long b, long m) { return java.math.BigInteger.valueOf(a).multiply(java.math.BigInteger.valueOf(b)).mod(java.math.BigInteger.valueOf(m)).longValue(); }
    public static long modInverse(long a, long m) { long[] r = extendedGcd(a, m); if (r[0] != 1) throw new ArithmeticException("no inverse"); return ((r[1] % m) + m) % m; }
    /** Chinese Remainder Theorem for pairwise coprime moduli: x = r[i] (mod m[i]). */
    public static long crt(long[] r, long[] m) {
        long M = 1; for (long x : m) M *= x;
        long res = 0;
        for (int i = 0; i < r.length; i++) { long Mi = M / m[i]; res = (res + r[i] * Mi % M * modInverse(Mi % m[i], m[i])) % M; }
        return res;
    }
    public static long eulerTotient(long n) {
        long r = n;
        for (long p = 2; p * p <= n; p++) if (n % p == 0) { while (n % p == 0) n /= p; r -= r / p; }
        if (n > 1) r -= r / n;
        return r;
    }
    public static List<Long> primeFactors(long n) {
        List<Long> f = new ArrayList<>();
        for (long p = 2; p * p <= n; p++) while (n % p == 0) { f.add(p); n /= p; }
        if (n > 1) f.add(n);
        return f;
    }
    public static boolean[] sieve(int n) {
        boolean[] comp = new boolean[n + 1];
        for (long i = 2; i * i <= n; i++) if (!comp[(int) i]) for (long j = i * i; j <= n; j += i) comp[(int) j] = true;
        boolean[] prime = new boolean[n + 1];
        for (int i = 2; i <= n; i++) prime[i] = !comp[i];
        return prime;
    }
    /** Linear sieve returns smallest prime factor table. */
    public static int[] linearSieveSpf(int n) {
        int[] spf = new int[n + 1]; List<Integer> primes = new ArrayList<>();
        for (int i = 2; i <= n; i++) {
            if (spf[i] == 0) { spf[i] = i; primes.add(i); }
            for (int p : primes) { if (p > spf[i] || (long) i * p > n) break; spf[i * p] = p; }
        }
        return spf;
    }
    /** Segmented sieve: primes in [lo, hi]. */
    public static List<Long> segmentedSieve(long lo, long hi) {
        int lim = (int) Math.sqrt(hi) + 1; boolean[] base = sieve(lim);
        boolean[] comp = new boolean[(int) (hi - lo + 1)];
        for (int p = 2; p <= lim; p++) if (base[p]) {
            long start = Math.max((long) p * p, (lo + p - 1) / p * p);
            for (long j = start; j <= hi; j += p) comp[(int) (j - lo)] = true;
        }
        List<Long> r = new ArrayList<>();
        for (long i = Math.max(lo, 2); i <= hi; i++) if (!comp[(int) (i - lo)]) r.add(i);
        return r;
    }
    /** Deterministic Miller-Rabin for 64-bit numbers. */
    public static boolean isPrime(long n) {
        if (n < 2) return false;
        for (long p : new long[]{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) { if (n % p == 0) return n == p; }
        long d = n - 1; int r = 0;
        while ((d & 1) == 0) { d >>= 1; r++; }
        outer:
        for (long a : new long[]{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
            long x = modPow(a, d, n);
            if (x == 1 || x == n - 1) continue;
            for (int i = 1; i < r; i++) { x = mulmod(x, x, n); if (x == n - 1) continue outer; }
            return false;
        }
        return true;
    }
    /** Pollard's Rho: finds a non-trivial factor of a composite n. */
    public static long pollardRho(long n) {
        if (n % 2 == 0) return 2;
        Random rnd = new Random(5);
        while (true) {
            long x = 2 + rnd.nextInt(1000), y = x, c = 1 + rnd.nextInt(1000), d = 1;
            while (d == 1) {
                x = (mulmod(x, x, n) + c) % n; y = (mulmod(y, y, n) + c) % n; y = (mulmod(y, y, n) + c) % n;
                d = gcd(Math.abs(x - y), n);
            }
            if (d != n) return d;
        }
    }
    public static List<Long> divisors(long n) {
        List<Long> d = new ArrayList<>();
        for (long i = 1; i * i <= n; i++) if (n % i == 0) { d.add(i); if (i != n / i) d.add(n / i); }
        Collections.sort(d);
        return d;
    }
    public static int[] mobius(int n) {
        int[] mu = new int[n + 1]; mu[1] = 1;
        int[] spf = linearSieveSpf(n);
        for (int i = 2; i <= n; i++) { int p = spf[i], q = i / p; mu[i] = (q % p == 0) ? 0 : -mu[q]; }
        return mu;
    }

    // ========================================================== Combinatorics

    public static long[][] pascal(int n) {
        long[][] t = new long[n + 1][n + 1];
        for (int i = 0; i <= n; i++) { t[i][0] = 1; for (int j = 1; j <= i; j++) t[i][j] = t[i - 1][j - 1] + (j <= i - 1 ? t[i - 1][j] : 0); }
        return t;
    }
    /** nCr mod p using factorials and modular inverse (p prime). */
    public static long nCrMod(int n, int r, long p) {
        if (r < 0 || r > n) return 0;
        long num = 1, den = 1;
        for (int i = 0; i < r; i++) { num = num * (n - i) % p; den = den * (i + 1) % p; }
        return num * modPow(den, p - 2, p) % p;
    }
    public static long catalan(int n) { long c = 1; for (int i = 0; i < n; i++) c = c * 2 * (2 * i + 1) / (i + 2); return c; }
    public static long derangements(int n) { long a = 1, b = 0; if (n == 0) return 1; for (int i = 2; i <= n; i++) { long t = (i - 1) * (a + b); a = b; b = t; } return b; }
    /** Stars and bars: ways to put n identical items into k bins. */
    public static long starsAndBars(int n, int k) { return nCr(n + k - 1, k - 1); }
    public static long nCr(int n, int r) { if (r < 0 || r > n) return 0; r = Math.min(r, n - r); long x = 1; for (int i = 1; i <= r; i++) x = x * (n - r + i) / i; return x; }
    public static long factorial(int n) { long f = 1; for (int i = 2; i <= n; i++) f *= i; return f; }

    // ============================================================= Numerical

    /** Matrix exponentiation (square matrices mod m). */
    public static long[][] matPow(long[][] a, long e, long mod) {
        int n = a.length; long[][] r = new long[n][n];
        for (int i = 0; i < n; i++) r[i][i] = 1;
        while (e > 0) { if ((e & 1) == 1) r = matMul(r, a, mod); a = matMul(a, a, mod); e >>= 1; }
        return r;
    }
    private static long[][] matMul(long[][] a, long[][] b, long mod) {
        int n = a.length; long[][] c = new long[n][n];
        for (int i = 0; i < n; i++) for (int k = 0; k < n; k++) if (a[i][k] != 0) for (int j = 0; j < n; j++) c[i][j] = (c[i][j] + a[i][k] * b[k][j]) % mod;
        return c;
    }
    /** nth Fibonacci number by matrix exponentiation in O(log n). */
    public static long fibMatrix(long n, long mod) { return n == 0 ? 0 : matPow(new long[][]{{1, 1}, {1, 0}}, n - 1, mod)[0][0]; }

    public static double newtonSqrt(double x) { double g = x < 1 ? 1 : x; for (int i = 0; i < 60; i++) g = 0.5 * (g + x / g); return g; }
    /** Gaussian elimination with partial pivoting: solves A x = b. */
    public static double[] gaussianSolve(double[][] A, double[] b) {
        int n = b.length; double[][] m = new double[n][n + 1];
        for (int i = 0; i < n; i++) { System.arraycopy(A[i], 0, m[i], 0, n); m[i][n] = b[i]; }
        for (int c = 0; c < n; c++) {
            int piv = c;
            for (int r = c + 1; r < n; r++) if (Math.abs(m[r][c]) > Math.abs(m[piv][c])) piv = r;
            double[] t = m[c]; m[c] = m[piv]; m[piv] = t;
            for (int r = c + 1; r < n; r++) { double f = m[r][c] / m[c][c]; for (int k = c; k <= n; k++) m[r][k] -= f * m[c][k]; }
        }
        double[] x = new double[n];
        for (int i = n - 1; i >= 0; i--) { double s = m[i][n]; for (int j = i + 1; j < n; j++) s -= m[i][j] * x[j]; x[i] = s / m[i][i]; }
        return x;
    }
    /** Trapezoid rule numerical integration. */
    public static double integrate(java.util.function.DoubleUnaryOperator f, double a, double b, int steps) {
        double h = (b - a) / steps, s = 0.5 * (f.applyAsDouble(a) + f.applyAsDouble(b));
        for (int i = 1; i < steps; i++) s += f.applyAsDouble(a + i * h);
        return s * h;
    }
    /** Polynomial multiplication via FFT (complex arrays are plain double pairs). */
    public static long[] polyMultiplyFft(long[] a, long[] b) {
        int need = a.length + b.length - 1, n = 1;
        while (n < need) n <<= 1;
        double[] ar = new double[n], ai = new double[n], br = new double[n], bi = new double[n];
        for (int i = 0; i < a.length; i++) ar[i] = a[i];
        for (int i = 0; i < b.length; i++) br[i] = b[i];
        fft(ar, ai, false); fft(br, bi, false);
        for (int i = 0; i < n; i++) { double r = ar[i] * br[i] - ai[i] * bi[i], im = ar[i] * bi[i] + ai[i] * br[i]; ar[i] = r; ai[i] = im; }
        fft(ar, ai, true);
        long[] res = new long[need];
        for (int i = 0; i < need; i++) res[i] = Math.round(ar[i]);
        return res;
    }
    private static void fft(double[] re, double[] im, boolean inverse) {
        int n = re.length;
        for (int i = 1, j = 0; i < n; i++) {
            int bit = n >> 1;
            for (; (j & bit) != 0; bit >>= 1) j ^= bit;
            j ^= bit;
            if (i < j) { double t = re[i]; re[i] = re[j]; re[j] = t; t = im[i]; im[i] = im[j]; im[j] = t; }
        }
        for (int len = 2; len <= n; len <<= 1) {
            double ang = 2 * Math.PI / len * (inverse ? -1 : 1), wr = Math.cos(ang), wi = Math.sin(ang);
            for (int i = 0; i < n; i += len) {
                double cr = 1, ci = 0;
                for (int j = 0; j < len / 2; j++) {
                    int u = i + j, v = i + j + len / 2;
                    double xr = re[v] * cr - im[v] * ci, xi = re[v] * ci + im[v] * cr;
                    re[v] = re[u] - xr; im[v] = im[u] - xi; re[u] += xr; im[u] += xi;
                    double ncr = cr * wr - ci * wi; ci = cr * wi + ci * wr; cr = ncr;
                }
            }
        }
        if (inverse) for (int i = 0; i < n; i++) { re[i] /= n; im[i] /= n; }
    }

    // ============================================================== Geometry

    public static class Pt {
        public final long x, y;
        public Pt(long x, long y) { this.x = x; this.y = y; }
        @Override public boolean equals(Object o) { return o instanceof Pt && ((Pt) o).x == x && ((Pt) o).y == y; }
        @Override public int hashCode() { return Long.hashCode(x * 31 + y); }
        @Override public String toString() { return "(" + x + "," + y + ")"; }
    }
    public static long cross(Pt o, Pt a, Pt b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); }
    public static long dot(Pt a, Pt b) { return a.x * b.x + a.y * b.y; }
    /** +1 counter-clockwise, -1 clockwise, 0 collinear. */
    public static int orientation(Pt a, Pt b, Pt c) { return Long.signum(cross(a, b, c)); }
    public static double distance(Pt a, Pt b) { return Math.hypot(a.x - b.x, a.y - b.y); }
    public static double pointLineDistance(Pt p, Pt a, Pt b) { return Math.abs((double) cross(a, b, p)) / distance(a, b); }

    private static boolean onSegment(Pt a, Pt b, Pt p) { return Math.min(a.x, b.x) <= p.x && p.x <= Math.max(a.x, b.x) && Math.min(a.y, b.y) <= p.y && p.y <= Math.max(a.y, b.y); }
    public static boolean segmentsIntersect(Pt a, Pt b, Pt c, Pt d) {
        int o1 = orientation(a, b, c), o2 = orientation(a, b, d), o3 = orientation(c, d, a), o4 = orientation(c, d, b);
        if (o1 != o2 && o3 != o4) return true;
        return (o1 == 0 && onSegment(a, b, c)) || (o2 == 0 && onSegment(a, b, d)) || (o3 == 0 && onSegment(c, d, a)) || (o4 == 0 && onSegment(c, d, b));
    }
    /** Shoelace formula: polygon area (absolute). */
    public static double polygonArea(Pt[] p) { long s = 0; for (int i = 0; i < p.length; i++) { Pt a = p[i], b = p[(i + 1) % p.length]; s += a.x * b.y - b.x * a.y; } return Math.abs(s) / 2.0; }
    /** Ray casting point-in-polygon (boundary counts as inside only for vertices/edges handled loosely). */
    public static boolean pointInPolygon(Pt[] poly, double px, double py) {
        boolean in = false;
        for (int i = 0, j = poly.length - 1; i < poly.length; j = i++) {
            if ((poly[i].y > py) != (poly[j].y > py) && px < (double) (poly[j].x - poly[i].x) * (py - poly[i].y) / (poly[j].y - poly[i].y) + poly[i].x) in = !in;
        }
        return in;
    }
    /** Andrew's monotone chain convex hull (counter-clockwise, no repeated first point). */
    public static List<Pt> convexHull(List<Pt> pts) {
        List<Pt> p = new ArrayList<>(new TreeSet<>(Comparator.<Pt>comparingLong(a -> a.x).thenComparingLong(a -> a.y)) {{ addAll(pts); }});
        if (p.size() < 3) return p;
        List<Pt> h = new ArrayList<>();
        for (Pt q : p) { while (h.size() >= 2 && cross(h.get(h.size() - 2), h.get(h.size() - 1), q) <= 0) h.remove(h.size() - 1); h.add(q); }
        int lower = h.size() + 1;
        for (int i = p.size() - 2; i >= 0; i--) { Pt q = p.get(i); while (h.size() >= lower && cross(h.get(h.size() - 2), h.get(h.size() - 1), q) <= 0) h.remove(h.size() - 1); h.add(q); }
        h.remove(h.size() - 1);
        return h;
    }
    /** Closest pair of points (divide and conquer). Returns the distance. */
    public static double closestPair(Pt[] pts) {
        Pt[] byX = pts.clone();
        Arrays.sort(byX, Comparator.comparingLong(a -> a.x));
        return closest(byX, 0, byX.length - 1);
    }
    private static double closest(Pt[] p, int lo, int hi) {
        if (hi - lo < 3) { double best = Double.MAX_VALUE; for (int i = lo; i <= hi; i++) for (int j = i + 1; j <= hi; j++) best = Math.min(best, distance(p[i], p[j])); return best; }
        int mid = (lo + hi) >>> 1; long midX = p[mid].x;
        double d = Math.min(closest(p, lo, mid), closest(p, mid + 1, hi));
        List<Pt> strip = new ArrayList<>();
        for (int i = lo; i <= hi; i++) if (Math.abs(p[i].x - midX) < d) strip.add(p[i]);
        strip.sort(Comparator.comparingLong(a -> a.y));
        for (int i = 0; i < strip.size(); i++) for (int j = i + 1; j < strip.size() && strip.get(j).y - strip.get(i).y < d; j++) d = Math.min(d, distance(strip.get(i), strip.get(j)));
        return d;
    }
}
