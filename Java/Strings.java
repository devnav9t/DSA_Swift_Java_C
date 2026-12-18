package dsa;

import java.util.*;

/**
 * String algorithms and text structures.
 */
public final class Strings {
    private Strings() {}

    // ------------------------------------------------------------- Basics

    public static int[] charFrequency(String s) { int[] f = new int[26]; for (char c : s.toCharArray()) if (c >= 'a' && c <= 'z') f[c - 'a']++; return f; }
    public static boolean isAnagram(String a, String b) { return Arrays.equals(charFrequency(a), charFrequency(b)); }
    public static boolean isPalindrome(String s) { for (int i = 0, j = s.length() - 1; i < j; i++, j--) if (s.charAt(i) != s.charAt(j)) return false; return true; }
    public static String reverse(String s) { return new StringBuilder(s).reverse().toString(); }

    // ----------------------------------------------------- Pattern matching

    /** Naive O(n*m) matching. Returns all start indexes. */
    public static List<Integer> naiveSearch(String t, String p) {
        List<Integer> r = new ArrayList<>();
        for (int i = 0; i + p.length() <= t.length(); i++) if (t.startsWith(p, i)) r.add(i);
        return r;
    }

    /** KMP failure table: lps[i] = length of longest proper prefix of p[0..i] that is also a suffix. */
    public static int[] prefixFunction(String p) {
        int[] lps = new int[p.length()];
        for (int i = 1, k = 0; i < p.length(); i++) {
            while (k > 0 && p.charAt(i) != p.charAt(k)) k = lps[k - 1];
            if (p.charAt(i) == p.charAt(k)) k++;
            lps[i] = k;
        }
        return lps;
    }
    public static List<Integer> kmpSearch(String t, String p) {
        List<Integer> r = new ArrayList<>();
        if (p.isEmpty()) return r;
        int[] lps = prefixFunction(p);
        for (int i = 0, k = 0; i < t.length(); i++) {
            while (k > 0 && t.charAt(i) != p.charAt(k)) k = lps[k - 1];
            if (t.charAt(i) == p.charAt(k)) k++;
            if (k == p.length()) { r.add(i - k + 1); k = lps[k - 1]; }
        }
        return r;
    }

    /** Rabin-Karp using a rolling hash. */
    public static List<Integer> rabinKarp(String t, String p) {
        List<Integer> r = new ArrayList<>();
        int n = t.length(), m = p.length();
        if (m == 0 || m > n) return r;
        final long MOD = 1_000_000_007L, B = 131;
        long hp = 0, ht = 0, pow = 1;
        for (int i = 0; i < m; i++) { hp = (hp * B + p.charAt(i)) % MOD; ht = (ht * B + t.charAt(i)) % MOD; if (i > 0) pow = pow * B % MOD; }
        for (int i = 0; ; i++) {
            if (hp == ht && t.startsWith(p, i)) r.add(i); // verify to avoid false positives
            if (i + m >= n) break;
            ht = ((ht - t.charAt(i) * pow % MOD + MOD) * B + t.charAt(i + m)) % MOD;
        }
        return r;
    }

    /** Z-function: z[i] = length of longest common prefix of s and s[i..]. */
    public static int[] zFunction(String s) {
        int n = s.length(); int[] z = new int[n];
        for (int i = 1, l = 0, r = 0; i < n; i++) {
            if (i < r) z[i] = Math.min(r - i, z[i - l]);
            while (i + z[i] < n && s.charAt(z[i]) == s.charAt(i + z[i])) z[i]++;
            if (i + z[i] > r) { l = i; r = i + z[i]; }
        }
        return z;
    }
    public static List<Integer> zSearch(String t, String p) {
        List<Integer> r = new ArrayList<>();
        if (p.isEmpty()) return r;
        int[] z = zFunction(p + "\u0001" + t);
        for (int i = p.length() + 1; i < z.length; i++) if (z[i] == p.length()) r.add(i - p.length() - 1);
        return r;
    }

    /** Boyer-Moore-Horspool: skip ahead using a bad-character table. */
    public static List<Integer> horspool(String t, String p) {
        List<Integer> r = new ArrayList<>();
        int n = t.length(), m = p.length();
        if (m == 0 || m > n) return r;
        int[] shift = new int[256]; Arrays.fill(shift, m);
        for (int i = 0; i < m - 1; i++) shift[p.charAt(i) & 255] = m - 1 - i;
        int i = 0;
        while (i <= n - m) {
            int j = m - 1;
            while (j >= 0 && t.charAt(i + j) == p.charAt(j)) j--;
            if (j < 0) r.add(i);
            i += shift[t.charAt(i + m - 1) & 255];
        }
        return r;
    }

    /** Aho-Corasick: find many patterns in one pass. Returns "pattern@index" strings sorted by index. */
    public static List<String> ahoCorasick(String text, String[] patterns) {
        List<int[]> go = new ArrayList<>(); List<Integer> fail = new ArrayList<>(); List<List<Integer>> out = new ArrayList<>();
        go.add(new int[26]); Arrays.fill(go.get(0), -1); fail.add(0); out.add(new ArrayList<>());
        for (int pi = 0; pi < patterns.length; pi++) {
            int cur = 0;
            for (char c : patterns[pi].toCharArray()) {
                int x = c - 'a';
                if (go.get(cur)[x] == -1) { go.get(cur)[x] = go.size(); int[] nn = new int[26]; Arrays.fill(nn, -1); go.add(nn); fail.add(0); out.add(new ArrayList<>()); }
                cur = go.get(cur)[x];
            }
            out.get(cur).add(pi);
        }
        Queue<Integer> q = new ArrayDeque<>();
        for (int c = 0; c < 26; c++) { int v = go.get(0)[c]; if (v == -1) go.get(0)[c] = 0; else { fail.set(v, 0); q.add(v); } }
        while (!q.isEmpty()) {
            int u = q.poll();
            for (int c = 0; c < 26; c++) {
                int v = go.get(u)[c];
                if (v == -1) go.get(u)[c] = go.get(fail.get(u))[c];
                else { fail.set(v, go.get(fail.get(u))[c]); out.get(v).addAll(out.get(fail.get(v))); q.add(v); }
            }
        }
        List<String> res = new ArrayList<>();
        int cur = 0;
        for (int i = 0; i < text.length(); i++) {
            cur = go.get(cur)[text.charAt(i) - 'a'];
            for (int pi : out.get(cur)) res.add(patterns[pi] + "@" + (i - patterns[pi].length() + 1));
        }
        return res;
    }

    // ---------------------------------------------------- Advanced strings

    /** Manacher: longest palindromic substring in O(n). */
    public static String longestPalindrome(String s) {
        if (s.isEmpty()) return "";
        StringBuilder sb = new StringBuilder("^");
        for (char c : s.toCharArray()) sb.append('#').append(c);
        sb.append("#$");
        String t = sb.toString();
        int[] p = new int[t.length()];
        int c = 0, r = 0, best = 0, bi = 0;
        for (int i = 1; i < t.length() - 1; i++) {
            if (i < r) p[i] = Math.min(r - i, p[2 * c - i]);
            while (t.charAt(i + 1 + p[i]) == t.charAt(i - 1 - p[i])) p[i]++;
            if (i + p[i] > r) { c = i; r = i + p[i]; }
            if (p[i] > best) { best = p[i]; bi = i; }
        }
        int start = (bi - best) / 2;
        return s.substring(start, start + best);
    }

    /** Suffix array by sorting suffixes (simple O(n log^2 n)). */
    public static int[] suffixArray(String s) {
        Integer[] idx = new Integer[s.length()];
        for (int i = 0; i < idx.length; i++) idx[i] = i;
        Arrays.sort(idx, (a, b) -> s.substring(a).compareTo(s.substring(b)));
        int[] r = new int[idx.length];
        for (int i = 0; i < r.length; i++) r[i] = idx[i];
        return r;
    }
    /** Kasai: LCP array where lcp[i] = common prefix of suffix sa[i] and sa[i-1]. */
    public static int[] lcpArray(String s, int[] sa) {
        int n = s.length(); int[] rank = new int[n], lcp = new int[n];
        for (int i = 0; i < n; i++) rank[sa[i]] = i;
        for (int i = 0, h = 0; i < n; i++) {
            if (rank[i] > 0) {
                int j = sa[rank[i] - 1];
                while (i + h < n && j + h < n && s.charAt(i + h) == s.charAt(j + h)) h++;
                lcp[rank[i]] = h;
                if (h > 0) h--;
            } else h = 0;
        }
        return lcp;
    }
    public static String longestRepeatedSubstring(String s) {
        int[] sa = suffixArray(s), lcp = lcpArray(s, sa);
        int best = 0, at = 0;
        for (int i = 1; i < lcp.length; i++) if (lcp[i] > best) { best = lcp[i]; at = sa[i]; }
        return s.substring(at, at + best);
    }
    public static String longestCommonSubstring(String a, String b) {
        int best = 0, end = 0;
        int[][] dp = new int[a.length() + 1][b.length() + 1];
        for (int i = 1; i <= a.length(); i++) for (int j = 1; j <= b.length(); j++)
            if (a.charAt(i - 1) == b.charAt(j - 1)) { dp[i][j] = dp[i - 1][j - 1] + 1; if (dp[i][j] > best) { best = dp[i][j]; end = i; } }
        return a.substring(end - best, end);
    }

    /** Duval's algorithm: Lyndon factorisation. */
    public static List<String> lyndonFactorization(String s) {
        List<String> r = new ArrayList<>();
        int n = s.length(), i = 0;
        while (i < n) {
            int j = i + 1, k = i;
            while (j < n && s.charAt(k) <= s.charAt(j)) { k = s.charAt(k) < s.charAt(j) ? i : k + 1; j++; }
            while (i <= k) { r.add(s.substring(i, i + j - k)); i += j - k; }
        }
        return r;
    }

    /** Burrows-Wheeler transform (with '$' sentinel appended) and its inverse. */
    public static String bwt(String s) {
        String t = s + "$";
        int n = t.length();
        Integer[] idx = new Integer[n];
        for (int i = 0; i < n; i++) idx[i] = i;
        Arrays.sort(idx, (a, b) -> (t.substring(a) + t.substring(0, a)).compareTo(t.substring(b) + t.substring(0, b)));
        StringBuilder sb = new StringBuilder();
        for (int i : idx) sb.append(t.charAt((i + n - 1) % n));
        return sb.toString();
    }
    public static String inverseBwt(String last) {
        int n = last.length();
        String[] table = new String[n]; Arrays.fill(table, "");
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) table[j] = last.charAt(j) + table[j];
            Arrays.sort(table);
        }
        for (String row : table) if (row.endsWith("$")) return row.substring(0, n - 1);
        return "";
    }

    /** Run-length encoding. */
    public static String rle(String s) {
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < s.length(); ) { int j = i; while (j < s.length() && s.charAt(j) == s.charAt(i)) j++; sb.append(s.charAt(i)).append(j - i); i = j; }
        return sb.toString();
    }

    /** Wildcard matching with '?' (one char) and '*' (any sequence). */
    public static boolean wildcardMatch(String s, String p) {
        boolean[][] dp = new boolean[s.length() + 1][p.length() + 1];
        dp[0][0] = true;
        for (int j = 1; j <= p.length(); j++) if (p.charAt(j - 1) == '*') dp[0][j] = dp[0][j - 1];
        for (int i = 1; i <= s.length(); i++) for (int j = 1; j <= p.length(); j++) {
            char c = p.charAt(j - 1);
            if (c == '*') dp[i][j] = dp[i - 1][j] || dp[i][j - 1];
            else if (c == '?' || c == s.charAt(i - 1)) dp[i][j] = dp[i - 1][j - 1];
        }
        return dp[s.length()][p.length()];
    }

    // ------------------------------------------------------ Text structures

    /** Gap buffer: a text editor buffer with a movable gap. */
    public static class GapBuffer {
        private char[] buf = new char[8];
        private int gapStart = 0, gapEnd = 8;
        private void grow() {
            char[] nb = new char[buf.length * 2];
            System.arraycopy(buf, 0, nb, 0, gapStart);
            int tail = buf.length - gapEnd;
            System.arraycopy(buf, gapEnd, nb, nb.length - tail, tail);
            gapEnd = nb.length - tail; buf = nb;
        }
        public void moveCursor(int pos) {
            while (gapStart > pos) buf[--gapEnd] = buf[--gapStart];
            while (gapStart < pos) buf[gapStart++] = buf[gapEnd++];
        }
        public void insert(char c) { if (gapStart == gapEnd) grow(); buf[gapStart++] = c; }
        public void backspace() { if (gapStart > 0) gapStart--; }
        public String text() { return new String(buf, 0, gapStart) + new String(buf, gapEnd, buf.length - gapEnd); }
    }

    /** Rope: concatenation tree for cheap joining/splitting of big strings. */
    public static class Rope {
        private final Rope left, right; private final String leaf; private final int weight; // weight = length of left subtree
        public Rope(String s) { leaf = s; left = right = null; weight = s.length(); }
        private Rope(Rope l, Rope r) { left = l; right = r; leaf = null; weight = l.length(); }
        public int length() { return leaf != null ? leaf.length() : weight + right.length(); }
        public static Rope concat(Rope a, Rope b) { return new Rope(a, b); }
        public char charAt(int i) {
            if (leaf != null) return leaf.charAt(i);
            return i < weight ? left.charAt(i) : right.charAt(i - weight);
        }
        @Override public String toString() { return leaf != null ? leaf : left.toString() + right.toString(); }
    }

    /** Piece table: original text + append-only add buffer; edits only change a list of pieces. */
    public static class PieceTable {
        private final String original; private final StringBuilder added = new StringBuilder();
        private static class Piece { boolean fromAdded; int start, len; Piece(boolean f, int s, int l) { fromAdded = f; start = s; len = l; } }
        private final List<Piece> pieces = new ArrayList<>();
        public PieceTable(String original) { this.original = original; if (!original.isEmpty()) pieces.add(new Piece(false, 0, original.length())); }
        public void insert(int pos, String text) {
            int start = added.length(); added.append(text);
            Piece np = new Piece(true, start, text.length());
            int offset = 0;
            for (int i = 0; i < pieces.size(); i++) {
                Piece p = pieces.get(i);
                if (pos <= offset + p.len) {
                    int cut = pos - offset;
                    if (cut == 0) pieces.add(i, np);
                    else if (cut == p.len) pieces.add(i + 1, np);
                    else {
                        Piece right = new Piece(p.fromAdded, p.start + cut, p.len - cut);
                        p.len = cut;
                        pieces.add(i + 1, np); pieces.add(i + 2, right);
                    }
                    return;
                }
                offset += p.len;
            }
            pieces.add(np);
        }
        public String text() {
            StringBuilder sb = new StringBuilder();
            for (Piece p : pieces) sb.append((p.fromAdded ? added : original), p.start, p.start + p.len);
            return sb.toString();
        }
    }

    /** Immutable view of part of a string (no copying). */
    public static final class StringView implements CharSequence {
        private final String base; private final int from, to;
        public StringView(String base, int from, int to) { this.base = base; this.from = from; this.to = to; }
        @Override public int length() { return to - from; }
        @Override public char charAt(int i) { return base.charAt(from + i); }
        @Override public CharSequence subSequence(int s, int e) { return new StringView(base, from + s, from + e); }
        @Override public String toString() { return base.substring(from, to); }
    }
}
