package dsa;

import java.util.*;

/**
 * Hash-based structures: hash maps (chaining + open addressing), Bloom filters,
 * Count-Min Sketch, HyperLogLog, MinHash and consistent hashing.
 */
public final class HashStructures {
    private HashStructures() {}

    /** SplitMix64 – a tiny, good 64-bit integer mixer used by all structures below. */
    public static long mix(long x) {
        x += 0x9E3779B97F4A7C15L;
        x = (x ^ (x >>> 30)) * 0xBF58476D1CE4E5B9L;
        x = (x ^ (x >>> 27)) * 0x94D049BB133111EBL;
        return x ^ (x >>> 31);
    }
    private static int bucket(long h, int m) { return (int) Long.remainderUnsigned(h, m); }

    /** Hash map with separate chaining. Resizes when load factor > 0.75. */
    public static class ChainedHashMap {
        private static class E { int k, v; E next; E(int k, int v, E n) { this.k = k; this.v = v; next = n; } }
        private E[] table = newTable(8);
        private int size;

        private static E[] newTable(int n) { return new E[n]; }

        public void put(int k, int v) {
            int b = bucket(mix(k), table.length);
            for (E e = table[b]; e != null; e = e.next) if (e.k == k) { e.v = v; return; }
            table[b] = new E(k, v, table[b]);
            if (++size > table.length * 3 / 4) resize();
        }
        /** Returns null when absent. */
        public Integer get(int k) {
            for (E e = table[bucket(mix(k), table.length)]; e != null; e = e.next) if (e.k == k) return e.v;
            return null;
        }
        public boolean remove(int k) {
            int b = bucket(mix(k), table.length);
            E prev = null;
            for (E e = table[b]; e != null; prev = e, e = e.next) {
                if (e.k == k) { if (prev == null) table[b] = e.next; else prev.next = e.next; size--; return true; }
            }
            return false;
        }
        public boolean containsKey(int k) { return get(k) != null; }
        public int size() { return size; }
        private void resize() {
            E[] old = table;
            table = newTable(old.length * 2);
            for (E head : old) for (E e = head; e != null; e = e.next) {
                int b = bucket(mix(e.k), table.length);
                table[b] = new E(e.k, e.v, table[b]);
            }
        }
    }

    /** Open addressing with linear probing and tombstones for deletion. */
    public static class LinearProbingMap {
        private int[] keys = new int[8], vals = new int[8];
        private byte[] state = new byte[8]; // 0 empty, 1 used, 2 deleted
        private int size, used; // used counts used+deleted

        public void put(int k, int v) {
            if ((used + 1) * 2 > keys.length) rehash(size * 4 > keys.length ? keys.length * 2 : keys.length);
            int i = bucket(mix(k), keys.length), firstFree = -1;
            while (state[i] != 0) {
                if (state[i] == 1 && keys[i] == k) { vals[i] = v; return; }
                if (state[i] == 2 && firstFree < 0) firstFree = i;
                i = (i + 1) % keys.length;
            }
            if (firstFree >= 0) i = firstFree; else used++;
            keys[i] = k; vals[i] = v; state[i] = 1; size++;
        }
        public Integer get(int k) {
            int i = bucket(mix(k), keys.length);
            while (state[i] != 0) {
                if (state[i] == 1 && keys[i] == k) return vals[i];
                i = (i + 1) % keys.length;
            }
            return null;
        }
        public boolean remove(int k) {
            int i = bucket(mix(k), keys.length);
            while (state[i] != 0) {
                if (state[i] == 1 && keys[i] == k) { state[i] = 2; size--; return true; }
                i = (i + 1) % keys.length;
            }
            return false;
        }
        public int size() { return size; }
        private void rehash(int cap) {
            int[] ok = keys, ov = vals; byte[] os = state;
            keys = new int[cap]; vals = new int[cap]; state = new byte[cap]; size = used = 0;
            for (int i = 0; i < ok.length; i++) if (os[i] == 1) put(ok[i], ov[i]);
        }
    }

    /** Frequency map: count how many times each value appears. */
    public static Map<Integer, Integer> frequencyMap(int[] a) {
        Map<Integer, Integer> m = new HashMap<>();
        for (int x : a) m.merge(x, 1, Integer::sum);
        return m;
    }

    /** Bloom filter: "definitely not present" or "probably present". */
    public static class BloomFilter {
        private final BitSet bits;
        private final int m, k;
        public BloomFilter(int m, int k) { this.m = m; this.k = k; bits = new BitSet(m); }
        public void add(long x) { for (int i = 0; i < k; i++) bits.set(bucket(mix(x * 31 + i), m)); }
        public boolean mightContain(long x) {
            for (int i = 0; i < k; i++) if (!bits.get(bucket(mix(x * 31 + i), m))) return false;
            return true;
        }
    }

    /** Counting Bloom filter: counters instead of bits so removal is possible. */
    public static class CountingBloomFilter {
        private final int[] c; private final int m, k;
        public CountingBloomFilter(int m, int k) { this.m = m; this.k = k; c = new int[m]; }
        public void add(long x) { for (int i = 0; i < k; i++) c[bucket(mix(x * 31 + i), m)]++; }
        public void remove(long x) {
            if (!mightContain(x)) return;
            for (int i = 0; i < k; i++) c[bucket(mix(x * 31 + i), m)]--;
        }
        public boolean mightContain(long x) {
            for (int i = 0; i < k; i++) if (c[bucket(mix(x * 31 + i), m)] == 0) return false;
            return true;
        }
    }

    /** Count-Min Sketch: approximate frequencies (never under-counts). */
    public static class CountMinSketch {
        private final int[][] t; private final int w, d;
        public CountMinSketch(int width, int depth) { w = width; d = depth; t = new int[d][w]; }
        public void add(long x, int count) { for (int r = 0; r < d; r++) t[r][bucket(mix(x * 131 + r), w)] += count; }
        public int estimate(long x) {
            int best = Integer.MAX_VALUE;
            for (int r = 0; r < d; r++) best = Math.min(best, t[r][bucket(mix(x * 131 + r), w)]);
            return best;
        }
    }

    /** HyperLogLog: estimates the number of DISTINCT items using tiny memory. */
    public static class HyperLogLog {
        private final int p, m; private final byte[] reg;
        public HyperLogLog(int p) { this.p = p; m = 1 << p; reg = new byte[m]; }
        public void add(long x) {
            long h = mix(x);
            int idx = (int) (h >>> (64 - p));
            long rest = h << p;
            int rank = rest == 0 ? 64 - p + 1 : Long.numberOfLeadingZeros(rest) + 1;
            if (rank > reg[idx]) reg[idx] = (byte) rank;
        }
        public double estimate() {
            double sum = 0; int zeros = 0;
            for (byte r : reg) { sum += Math.pow(2, -r); if (r == 0) zeros++; }
            double alpha = 0.7213 / (1 + 1.079 / m);
            double e = alpha * m * m / sum;
            if (e <= 2.5 * m && zeros > 0) e = m * Math.log((double) m / zeros); // small-range correction
            return e;
        }
    }

    /** MinHash signature: estimate Jaccard similarity of two sets. */
    public static long[] minHashSignature(int[] set, int numHashes) {
        long[] sig = new long[numHashes];
        Arrays.fill(sig, Long.MAX_VALUE);
        for (int x : set) for (int i = 0; i < numHashes; i++) {
            sig[i] = Math.min(sig[i], mix((long) x * 1_000_003L + i) >>> 1); // >>>1 keeps it non-negative
        }
        return sig;
    }
    public static double minHashSimilarity(long[] a, long[] b) {
        int same = 0;
        for (int i = 0; i < a.length; i++) if (a[i] == b[i]) same++;
        return (double) same / a.length;
    }

    /** Consistent hashing ring: adding/removing a server only moves a few keys. */
    public static class ConsistentHashRing {
        private final TreeMap<Long, String> ring = new TreeMap<>();
        private final int replicas;
        public ConsistentHashRing(int replicas) { this.replicas = replicas; }
        private static long hashStr(String s) { long h = 1125899906842597L; for (char c : s.toCharArray()) h = mix(h * 31 + c); return h >>> 1; }
        public void addNode(String node) { for (int i = 0; i < replicas; i++) ring.put(hashStr(node + "#" + i), node); }
        public void removeNode(String node) { for (int i = 0; i < replicas; i++) ring.remove(hashStr(node + "#" + i)); }
        public String nodeFor(String key) {
            if (ring.isEmpty()) return null;
            Map.Entry<Long, String> e = ring.ceilingEntry(hashStr(key));
            return (e != null ? e : ring.firstEntry()).getValue();
        }
    }
}
