package dsa;

import java.util.*;

/**
 * Searching, sorting and array/sequence algorithms.
 */
public final class SearchSort {
    private SearchSort() {}

    // ------------------------------------------------------------- Searching

    public static int linearSearch(int[] a, int x) { for (int i = 0; i < a.length; i++) if (a[i] == x) return i; return -1; }

    public static int binarySearch(int[] a, int x) {
        int lo = 0, hi = a.length - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (a[mid] == x) return mid;
            if (a[mid] < x) lo = mid + 1; else hi = mid - 1;
        }
        return -1;
    }
    public static int binarySearchRecursive(int[] a, int x, int lo, int hi) {
        if (lo > hi) return -1;
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == x) return mid;
        return a[mid] < x ? binarySearchRecursive(a, x, mid + 1, hi) : binarySearchRecursive(a, x, lo, mid - 1);
    }

    /** First index i with a[i] >= x (a.length if none). */
    public static int lowerBound(int[] a, int x) {
        int lo = 0, hi = a.length;
        while (lo < hi) { int m = lo + (hi - lo) / 2; if (a[m] >= x) hi = m; else lo = m + 1; }
        return lo;
    }
    /** First index i with a[i] > x. */
    public static int upperBound(int[] a, int x) {
        int lo = 0, hi = a.length;
        while (lo < hi) { int m = lo + (hi - lo) / 2; if (a[m] > x) hi = m; else lo = m + 1; }
        return lo;
    }
    public static int firstOccurrence(int[] a, int x) { int i = lowerBound(a, x); return i < a.length && a[i] == x ? i : -1; }
    public static int lastOccurrence(int[] a, int x) { int i = upperBound(a, x) - 1; return i >= 0 && a[i] == x ? i : -1; }

    public static int ternarySearchMaxIndex(int[] unimodal) {
        int lo = 0, hi = unimodal.length - 1;
        while (hi - lo > 2) {
            int m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
            if (unimodal[m1] < unimodal[m2]) lo = m1; else hi = m2;
        }
        int best = lo;
        for (int i = lo; i <= hi; i++) if (unimodal[i] > unimodal[best]) best = i;
        return best;
    }

    public static int jumpSearch(int[] a, int x) {
        int n = a.length, step = (int) Math.sqrt(n), prev = 0;
        if (n == 0) return -1;
        while (a[Math.min(step, n) - 1] < x) { prev = step; step += (int) Math.sqrt(n); if (prev >= n) return -1; }
        for (int i = prev; i < Math.min(step, n); i++) if (a[i] == x) return i;
        return -1;
    }

    public static int interpolationSearch(int[] a, int x) {
        int lo = 0, hi = a.length - 1;
        while (lo <= hi && x >= a[lo] && x <= a[hi]) {
            if (a[hi] == a[lo]) return a[lo] == x ? lo : -1;
            int pos = lo + (int) ((long) (x - a[lo]) * (hi - lo) / ((long) a[hi] - a[lo]));
            if (a[pos] == x) return pos;
            if (a[pos] < x) lo = pos + 1; else hi = pos - 1;
        }
        return -1;
    }

    public static int exponentialSearch(int[] a, int x) {
        if (a.length == 0) return -1;
        if (a[0] == x) return 0;
        int i = 1;
        while (i < a.length && a[i] <= x) i *= 2;
        int lo = i / 2, hi = Math.min(i, a.length - 1);
        while (lo <= hi) { int m = lo + (hi - lo) / 2; if (a[m] == x) return m; if (a[m] < x) lo = m + 1; else hi = m - 1; }
        return -1;
    }

    public static int searchRotated(int[] a, int x) {
        int lo = 0, hi = a.length - 1;
        while (lo <= hi) {
            int m = lo + (hi - lo) / 2;
            if (a[m] == x) return m;
            if (a[lo] <= a[m]) { if (a[lo] <= x && x < a[m]) hi = m - 1; else lo = m + 1; }
            else { if (a[m] < x && x <= a[hi]) lo = m + 1; else hi = m - 1; }
        }
        return -1;
    }

    /** Search a matrix whose rows and columns are sorted: start top-right and walk. */
    public static boolean searchMatrix(int[][] m, int x) {
        if (m.length == 0) return false;
        int r = 0, c = m[0].length - 1;
        while (r < m.length && c >= 0) { if (m[r][c] == x) return true; if (m[r][c] > x) c--; else r++; }
        return false;
    }

    /** Binary search on the answer: smallest x in [lo,hi] where ok(x) is true (ok is false..false true..true). */
    public static long firstTrue(long lo, long hi, java.util.function.LongPredicate ok) {
        while (lo < hi) { long m = lo + (hi - lo) / 2; if (ok.test(m)) hi = m; else lo = m + 1; }
        return lo;
    }
    /** Integer square root via binary search on the answer. */
    public static long intSqrt(long n) { return firstTrue(0, 3_037_000_500L, x -> x * x > n) - 1; }

    /** Peak element of a bitonic (increasing then decreasing) array. */
    public static int bitonicPeak(int[] a) {
        int lo = 0, hi = a.length - 1;
        while (lo < hi) { int m = lo + (hi - lo) / 2; if (a[m] < a[m + 1]) lo = m + 1; else hi = m; }
        return lo;
    }

    /** Quickselect: k-th smallest (k is 0-based), average O(n). */
    public static int quickselect(int[] src, int k) {
        int[] a = src.clone();
        Random rnd = new Random(1);
        int lo = 0, hi = a.length - 1;
        while (true) {
            if (lo == hi) return a[lo];
            int p = lo + rnd.nextInt(hi - lo + 1);
            int pivot = a[p]; swap(a, p, hi);
            int store = lo;
            for (int i = lo; i < hi; i++) if (a[i] < pivot) swap(a, i, store++);
            swap(a, store, hi);
            if (k == store) return a[k];
            if (k < store) hi = store - 1; else lo = store + 1;
        }
    }

    // --------------------------------------------------------------- Sorting

    private static void swap(int[] a, int i, int j) { int t = a[i]; a[i] = a[j]; a[j] = t; }

    public static void bubbleSort(int[] a) {
        for (int i = 0; i < a.length - 1; i++) {
            boolean swapped = false;
            for (int j = 0; j < a.length - 1 - i; j++) if (a[j] > a[j + 1]) { swap(a, j, j + 1); swapped = true; }
            if (!swapped) return; // adaptive: already sorted
        }
    }
    public static void selectionSort(int[] a) {
        for (int i = 0; i < a.length - 1; i++) {
            int m = i;
            for (int j = i + 1; j < a.length; j++) if (a[j] < a[m]) m = j;
            swap(a, i, m);
        }
    }
    public static void insertionSort(int[] a) {
        for (int i = 1; i < a.length; i++) {
            int key = a[i], j = i - 1;
            while (j >= 0 && a[j] > key) { a[j + 1] = a[j]; j--; }
            a[j + 1] = key;
        }
    }
    public static void gnomeSort(int[] a) {
        int i = 0;
        while (i < a.length) { if (i == 0 || a[i - 1] <= a[i]) i++; else { swap(a, i, i - 1); i--; } }
    }
    public static void combSort(int[] a) {
        int gap = a.length; boolean swapped = true;
        while (gap > 1 || swapped) {
            gap = Math.max(1, (int) (gap / 1.3)); swapped = false;
            for (int i = 0; i + gap < a.length; i++) if (a[i] > a[i + gap]) { swap(a, i, i + gap); swapped = true; }
        }
    }
    public static void cocktailSort(int[] a) {
        int lo = 0, hi = a.length - 1; boolean swapped = true;
        while (swapped) {
            swapped = false;
            for (int i = lo; i < hi; i++) if (a[i] > a[i + 1]) { swap(a, i, i + 1); swapped = true; }
            hi--;
            for (int i = hi; i > lo; i--) if (a[i - 1] > a[i]) { swap(a, i, i - 1); swapped = true; }
            lo++;
        }
    }
    public static void shellSort(int[] a) {
        for (int gap = a.length / 2; gap > 0; gap /= 2)
            for (int i = gap; i < a.length; i++) { int t = a[i], j = i; while (j >= gap && a[j - gap] > t) { a[j] = a[j - gap]; j -= gap; } a[j] = t; }
    }
    public static void cycleSort(int[] a) {
        for (int start = 0; start < a.length - 1; start++) {
            int item = a[start], pos = start;
            for (int i = start + 1; i < a.length; i++) if (a[i] < item) pos++;
            if (pos == start) continue;
            while (item == a[pos]) pos++;
            int t = a[pos]; a[pos] = item; item = t;
            while (pos != start) {
                pos = start;
                for (int i = start + 1; i < a.length; i++) if (a[i] < item) pos++;
                while (item == a[pos]) pos++;
                t = a[pos]; a[pos] = item; item = t;
            }
        }
    }

    public static void mergeSort(int[] a) { if (a.length > 1) msort(a, new int[a.length], 0, a.length - 1); }
    private static void msort(int[] a, int[] tmp, int lo, int hi) {
        if (lo >= hi) return;
        int mid = (lo + hi) >>> 1;
        msort(a, tmp, lo, mid); msort(a, tmp, mid + 1, hi);
        int i = lo, j = mid + 1, k = lo;
        while (i <= mid && j <= hi) tmp[k++] = a[i] <= a[j] ? a[i++] : a[j++]; // <= keeps it stable
        while (i <= mid) tmp[k++] = a[i++];
        while (j <= hi) tmp[k++] = a[j++];
        System.arraycopy(tmp, lo, a, lo, hi - lo + 1);
    }

    public static void quickSort(int[] a) { qsort(a, 0, a.length - 1, new Random(3)); }
    private static void qsort(int[] a, int lo, int hi, Random rnd) {
        while (lo < hi) {
            int p = lo + rnd.nextInt(hi - lo + 1);
            swap(a, p, hi);
            int pivot = a[hi], i = lo;
            for (int j = lo; j < hi; j++) if (a[j] < pivot) swap(a, i++, j);
            swap(a, i, hi);
            if (i - lo < hi - i) { qsort(a, lo, i - 1, rnd); lo = i + 1; } else { qsort(a, i + 1, hi, rnd); hi = i - 1; }
        }
    }

    public static void heapSort(int[] a) { Trees.heapSort(a); }

    /** Tree sort: insert into a BST, read back inorder. (Duplicates are kept via counts.) */
    public static void treeSort(int[] a) {
        TreeMap<Integer, Integer> t = new TreeMap<>();
        for (int x : a) t.merge(x, 1, Integer::sum);
        int i = 0;
        for (Map.Entry<Integer, Integer> e : t.entrySet()) for (int c = 0; c < e.getValue(); c++) a[i++] = e.getKey();
    }

    /** Intro-sort: quicksort that switches to heapsort when recursion gets too deep. */
    public static void introSort(int[] a) { intro(a, 0, a.length - 1, 2 * (32 - Integer.numberOfLeadingZeros(Math.max(1, a.length)))); }
    private static void intro(int[] a, int lo, int hi, int depth) {
        if (hi - lo < 16) { for (int i = lo + 1; i <= hi; i++) { int k = a[i], j = i - 1; while (j >= lo && a[j] > k) { a[j + 1] = a[j]; j--; } a[j + 1] = k; } return; }
        if (depth == 0) { int[] sub = Arrays.copyOfRange(a, lo, hi + 1); Trees.heapSort(sub); System.arraycopy(sub, 0, a, lo, sub.length); return; }
        int mid = (lo + hi) >>> 1;
        if (a[mid] < a[lo]) swap(a, mid, lo);
        if (a[hi] < a[lo]) swap(a, hi, lo);
        if (a[hi] < a[mid]) swap(a, hi, mid);
        int pivot = a[mid]; swap(a, mid, hi - 1);
        int i = lo, j = hi - 1;
        while (true) { while (a[++i] < pivot) { } while (a[--j] > pivot && j > lo) { } if (i >= j) break; swap(a, i, j); }
        swap(a, i, hi - 1);
        intro(a, lo, i - 1, depth - 1); intro(a, i + 1, hi, depth - 1);
    }

    // ---------------------------------------------------- Non-comparison sorts

    /** Counting sort for values in [0, max]. */
    public static void countingSort(int[] a, int max) {
        int[] c = new int[max + 1];
        for (int x : a) c[x]++;
        int k = 0;
        for (int v = 0; v <= max; v++) while (c[v]-- > 0) a[k++] = v;
    }
    /** LSD radix sort for non-negative ints (base 10). */
    public static void radixSort(int[] a) {
        int max = 0; for (int x : a) max = Math.max(max, x);
        int[] out = new int[a.length];
        for (long exp = 1; max / exp > 0; exp *= 10) {
            int[] c = new int[10];
            for (int x : a) c[(int) (x / exp % 10)]++;
            for (int i = 1; i < 10; i++) c[i] += c[i - 1];
            for (int i = a.length - 1; i >= 0; i--) out[--c[(int) (a[i] / exp % 10)]] = a[i];
            System.arraycopy(out, 0, a, 0, a.length);
        }
    }
    /** Bucket sort for doubles in [0,1). */
    public static void bucketSort(double[] a) {
        int n = a.length;
        List<List<Double>> b = new ArrayList<>();
        for (int i = 0; i < n; i++) b.add(new ArrayList<>());
        for (double x : a) b.get((int) (x * n)).add(x);
        int k = 0;
        for (List<Double> l : b) { Collections.sort(l); for (double x : l) a[k++] = x; }
    }
    public static void pigeonholeSort(int[] a) {
        if (a.length == 0) return;
        int min = a[0], max = a[0];
        for (int x : a) { min = Math.min(min, x); max = Math.max(max, x); }
        int[] holes = new int[max - min + 1];
        for (int x : a) holes[x - min]++;
        int k = 0;
        for (int i = 0; i < holes.length; i++) while (holes[i]-- > 0) a[k++] = i + min;
    }

    public static void bitonicSort(int[] a) {
        // length must be a power of two
        int n = a.length;
        for (int k = 2; k <= n; k <<= 1)
            for (int j = k >> 1; j > 0; j >>= 1)
                for (int i = 0; i < n; i++) {
                    int l = i ^ j;
                    if (l > i) { boolean asc = (i & k) == 0; if ((a[i] > a[l]) == asc) swap(a, i, l); }
                }
    }

    /** Sort a list using a custom comparator (here: by length, then alphabetically). */
    public static void sortStringsByLength(String[] a) {
        Arrays.sort(a, Comparator.comparingInt(String::length).thenComparing(Comparator.naturalOrder()));
    }

    // --------------------------------------------- Array & sequence algorithms

    public static void reverseInPlace(int[] a) { for (int i = 0, j = a.length - 1; i < j; i++, j--) swap(a, i, j); }

    /** Dutch National Flag: sorts an array of 0,1,2 in one pass. */
    public static void dutchFlag(int[] a) {
        int lo = 0, mid = 0, hi = a.length - 1;
        while (mid <= hi) {
            if (a[mid] == 0) swap(a, lo++, mid++);
            else if (a[mid] == 1) mid++;
            else swap(a, mid, hi--);
        }
    }
    /** Lomuto partition around a pivot value; returns the number of elements &lt; pivot. */
    public static int partition(int[] a, int pivot) {
        int i = 0;
        for (int j = 0; j < a.length; j++) if (a[j] < pivot) swap(a, i++, j);
        return i;
    }
    /** Cyclic sort for a permutation of 1..n (O(n), O(1) space). */
    public static void cyclicSort(int[] a) {
        int i = 0;
        while (i < a.length) { int c = a[i] - 1; if (a[i] != a[c]) swap(a, i, c); else i++; }
    }
    /** Smallest missing positive integer (uses cyclic-sort idea). */
    public static int firstMissingPositive(int[] src) {
        int[] a = src.clone(); int n = a.length;
        for (int i = 0; i < n; i++) while (a[i] > 0 && a[i] <= n && a[a[i] - 1] != a[i]) swap(a, i, a[i] - 1);
        for (int i = 0; i < n; i++) if (a[i] != i + 1) return i + 1;
        return n + 1;
    }

    public static long[] prefixSum(int[] a) { long[] p = new long[a.length + 1]; for (int i = 0; i < a.length; i++) p[i + 1] = p[i] + a[i]; return p; }
    /** Sum of a[l..r] using a prefix-sum array. */
    public static long rangeSum(long[] prefix, int l, int r) { return prefix[r + 1] - prefix[l]; }
    public static int[] prefixXor(int[] a) { int[] p = new int[a.length + 1]; for (int i = 0; i < a.length; i++) p[i + 1] = p[i] ^ a[i]; return p; }

    /** Difference array: apply many range additions then rebuild. updates = {l, r, v}. */
    public static int[] applyRangeUpdates(int n, int[][] updates) {
        int[] d = new int[n + 1];
        for (int[] u : updates) { d[u[0]] += u[2]; d[u[1] + 1] -= u[2]; }
        int[] res = new int[n]; int run = 0;
        for (int i = 0; i < n; i++) { run += d[i]; res[i] = run; }
        return res;
    }
    /** 2-D prefix sums. */
    public static long[][] prefixSum2D(int[][] m) {
        int R = m.length, C = m[0].length;
        long[][] p = new long[R + 1][C + 1];
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) p[i + 1][j + 1] = m[i][j] + p[i][j + 1] + p[i + 1][j] - p[i][j];
        return p;
    }
    public static long rectSum(long[][] p, int r1, int c1, int r2, int c2) { return p[r2 + 1][c2 + 1] - p[r1][c2 + 1] - p[r2 + 1][c1] + p[r1][c1]; }

    /** Kadane: maximum subarray sum. */
    public static long kadane(int[] a) {
        long best = a[0], cur = a[0];
        for (int i = 1; i < a.length; i++) { cur = Math.max(a[i], cur + a[i]); best = Math.max(best, cur); }
        return best;
    }

    /** Coordinate compression: replace values by their rank (0-based). */
    public static int[] compress(int[] a) {
        int[] s = Arrays.stream(a).distinct().sorted().toArray();
        int[] r = new int[a.length];
        for (int i = 0; i < a.length; i++) r[i] = Arrays.binarySearch(s, a[i]);
        return r;
    }

    /** Two-sum on a sorted array with two pointers. */
    public static int[] twoSumSorted(int[] a, int target) {
        int i = 0, j = a.length - 1;
        while (i < j) { int s = a[i] + a[j]; if (s == target) return new int[]{i, j}; if (s < target) i++; else j--; }
        return null;
    }

    /** Merge two sorted arrays. */
    public static int[] mergeSorted(int[] a, int[] b) {
        int[] r = new int[a.length + b.length];
        int i = 0, j = 0, k = 0;
        while (i < a.length && j < b.length) r[k++] = a[i] <= b[j] ? a[i++] : b[j++];
        while (i < a.length) r[k++] = a[i++];
        while (j < b.length) r[k++] = b[j++];
        return r;
    }

    /** Sweep line: maximum number of overlapping intervals (meeting rooms needed). intervals = {start, end}. */
    public static int maxOverlap(int[][] intervals) {
        int n = intervals.length;
        int[] s = new int[n], e = new int[n];
        for (int i = 0; i < n; i++) { s[i] = intervals[i][0]; e[i] = intervals[i][1]; }
        Arrays.sort(s); Arrays.sort(e);
        int rooms = 0, best = 0, j = 0;
        for (int i = 0; i < n; i++) { while (e[j] <= s[i]) { j++; rooms--; } rooms++; best = Math.max(best, rooms); }
        return best;
    }

    /** Fisher-Yates shuffle. */
    public static void shuffle(int[] a, Random rnd) { for (int i = a.length - 1; i > 0; i--) swap(a, i, rnd.nextInt(i + 1)); }

    /** Reservoir sampling: pick k items uniformly from a stream of unknown length. */
    public static int[] reservoirSample(int[] stream, int k, Random rnd) {
        int[] res = Arrays.copyOf(stream, k);
        for (int i = k; i < stream.length; i++) { int j = rnd.nextInt(i + 1); if (j < k) res[j] = stream[i]; }
        return res;
    }

    public static boolean isSorted(int[] a) { for (int i = 1; i < a.length; i++) if (a[i - 1] > a[i]) return false; return true; }
}
