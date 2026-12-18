package dsa;

import java.util.*;

/**
 * Linear data structures: arrays, linked lists, stacks, queues, deques, caches.
 * Everything here is written from scratch (no java.util collections doing the real work).
 */
public final class LinearStructures {
    private LinearStructures() {}

    // ------------------------------------------------------------------ Arrays

    /** Dynamic array: doubles its capacity when full. add = O(1) amortised. */
    public static class DynamicArray {
        private int[] data = new int[2];
        private int size;

        public void add(int v) {
            if (size == data.length) data = Arrays.copyOf(data, size * 2);
            data[size++] = v;
        }
        public int get(int i) { check(i); return data[i]; }
        public void set(int i, int v) { check(i); data[i] = v; }
        public void insert(int i, int v) {
            if (i < 0 || i > size) throw new IndexOutOfBoundsException("index " + i);
            add(0); // grow if needed (size is now +1)
            System.arraycopy(data, i, data, i + 1, size - 1 - i);
            data[i] = v;
        }
        public int removeAt(int i) {
            check(i);
            int v = data[i];
            System.arraycopy(data, i + 1, data, i, size - i - 1);
            size--;
            return v;
        }
        public int size() { return size; }
        public int[] toArray() { return Arrays.copyOf(data, size); }
        private void check(int i) { if (i < 0 || i >= size) throw new IndexOutOfBoundsException("index " + i); }
    }

    /** Circular array / ring buffer / circular queue with fixed capacity. */
    public static class RingBuffer {
        private final int[] buf;
        private int head, size;

        public RingBuffer(int capacity) { buf = new int[capacity]; }
        /** Returns false when full. */
        public boolean offer(int v) {
            if (size == buf.length) return false;
            buf[(head + size) % buf.length] = v;
            size++;
            return true;
        }
        public int poll() {
            if (size == 0) throw new NoSuchElementException();
            int v = buf[head];
            head = (head + 1) % buf.length;
            size--;
            return v;
        }
        public int peek() { if (size == 0) throw new NoSuchElementException(); return buf[head]; }
        public int size() { return size; }
        public boolean isFull() { return size == buf.length; }
        public boolean isEmpty() { return size == 0; }
    }

    /** Bit array (bit vector): 64 booleans per long. */
    public static class BitArray {
        private final long[] words;
        private final int n;

        public BitArray(int n) { this.n = n; words = new long[(n + 63) / 64]; }
        public void set(int i) { words[i >> 6] |= 1L << (i & 63); }
        public void clear(int i) { words[i >> 6] &= ~(1L << (i & 63)); }
        public boolean get(int i) { return (words[i >> 6] >>> (i & 63) & 1L) != 0; }
        public int count() { int c = 0; for (long w : words) c += Long.bitCount(w); return c; }
        public int length() { return n; }
    }

    /** Sparse matrix: stores only non-zero cells. */
    public static class SparseMatrix {
        private final Map<Long, Integer> cells = new HashMap<>();
        private final int rows, cols;

        public SparseMatrix(int rows, int cols) { this.rows = rows; this.cols = cols; }
        public void set(int r, int c, int v) {
            long key = (long) r * cols + c;
            if (v == 0) cells.remove(key); else cells.put(key, v);
        }
        public int get(int r, int c) { return cells.getOrDefault((long) r * cols + c, 0); }
        public int nonZeroCount() { return cells.size(); }
        public int rows() { return rows; }
    }

    // ------------------------------------------------------------ Linked lists

    /** Singly linked list. */
    public static class SinglyLinkedList {
        public static class Node {
            public int val;
            public Node next;
            public Node(int v) { val = v; }
        }
        public Node head;
        private int size;

        public void addFirst(int v) { Node n = new Node(v); n.next = head; head = n; size++; }
        public void addLast(int v) {
            Node n = new Node(v);
            if (head == null) head = n;
            else { Node c = head; while (c.next != null) c = c.next; c.next = n; }
            size++;
        }
        public boolean remove(int v) {
            if (head == null) return false;
            if (head.val == v) { head = head.next; size--; return true; }
            Node c = head;
            while (c.next != null && c.next.val != v) c = c.next;
            if (c.next == null) return false;
            c.next = c.next.next;
            size--;
            return true;
        }
        public void reverse() {
            Node prev = null, cur = head;
            while (cur != null) { Node nx = cur.next; cur.next = prev; prev = cur; cur = nx; }
            head = prev;
        }
        /** Slow/fast pointers: slow ends at the middle. */
        public Node middle() {
            Node s = head, f = head;
            while (f != null && f.next != null) { s = s.next; f = f.next.next; }
            return s;
        }
        /** Floyd's tortoise and hare cycle detection. */
        public static boolean hasCycle(Node h) {
            Node s = h, f = h;
            while (f != null && f.next != null) {
                s = s.next; f = f.next.next;
                if (s == f) return true;
            }
            return false;
        }
        public int size() { return size; }
        public int[] toArray() {
            int[] a = new int[size]; int i = 0;
            for (Node c = head; c != null; c = c.next) a[i++] = c.val;
            return a;
        }
    }

    /** Doubly linked list using two sentinel (dummy) nodes so edge cases vanish. */
    public static class DoublyLinkedList {
        public static class Node {
            public int val;
            public Node prev, next;
            public Node(int v) { val = v; }
        }
        private final Node head = new Node(0), tail = new Node(0);
        private int size;

        public DoublyLinkedList() { head.next = tail; tail.prev = head; }
        public void addFirst(int v) { insertAfter(head, new Node(v)); }
        public void addLast(int v) { insertAfter(tail.prev, new Node(v)); }
        public int removeFirst() { if (size == 0) throw new NoSuchElementException(); return unlink(head.next); }
        public int removeLast() { if (size == 0) throw new NoSuchElementException(); return unlink(tail.prev); }
        private void insertAfter(Node p, Node n) { n.prev = p; n.next = p.next; p.next.prev = n; p.next = n; size++; }
        private int unlink(Node n) { n.prev.next = n.next; n.next.prev = n.prev; size--; return n.val; }
        public int size() { return size; }
        public int[] toArray() {
            int[] a = new int[size]; int i = 0;
            for (Node c = head.next; c != tail; c = c.next) a[i++] = c.val;
            return a;
        }
        public int[] toArrayReversed() {
            int[] a = new int[size]; int i = 0;
            for (Node c = tail.prev; c != head; c = c.prev) a[i++] = c.val;
            return a;
        }
    }

    /** Skip list: a sorted linked list with random express lanes. Expected O(log n). */
    public static class SkipList {
        private static final int MAX = 16;
        private static class N { int v; N[] nx; N(int v, int lv) { this.v = v; nx = new N[lv]; } }
        private final N head = new N(Integer.MIN_VALUE, MAX);
        private int level = 1;
        private final Random rnd = new Random(42);

        private int randomLevel() { int l = 1; while (l < MAX && rnd.nextBoolean()) l++; return l; }
        public boolean contains(int v) {
            N c = head;
            for (int i = level - 1; i >= 0; i--) while (c.nx[i] != null && c.nx[i].v < v) c = c.nx[i];
            c = c.nx[0];
            return c != null && c.v == v;
        }
        public void insert(int v) {
            N[] upd = new N[MAX];
            N c = head;
            for (int i = level - 1; i >= 0; i--) {
                while (c.nx[i] != null && c.nx[i].v < v) c = c.nx[i];
                upd[i] = c;
            }
            int lv = randomLevel();
            if (lv > level) { for (int i = level; i < lv; i++) upd[i] = head; level = lv; }
            N n = new N(v, lv);
            for (int i = 0; i < lv; i++) { n.nx[i] = upd[i].nx[i]; upd[i].nx[i] = n; }
        }
        public boolean remove(int v) {
            N[] upd = new N[MAX];
            N c = head;
            for (int i = level - 1; i >= 0; i--) {
                while (c.nx[i] != null && c.nx[i].v < v) c = c.nx[i];
                upd[i] = c;
            }
            N t = c.nx[0];
            if (t == null || t.v != v) return false;
            for (int i = 0; i < level; i++) if (upd[i].nx[i] == t) upd[i].nx[i] = t.nx[i];
            while (level > 1 && head.nx[level - 1] == null) level--;
            return true;
        }
    }

    // -------------------------------------------------------------------- Stacks

    /** Array-based stack (LIFO). */
    public static class ArrayStack {
        private int[] a = new int[4];
        private int top;
        public void push(int v) { if (top == a.length) a = Arrays.copyOf(a, top * 2); a[top++] = v; }
        public int pop() { if (top == 0) throw new NoSuchElementException(); return a[--top]; }
        public int peek() { if (top == 0) throw new NoSuchElementException(); return a[top - 1]; }
        public boolean isEmpty() { return top == 0; }
        public int size() { return top; }
    }

    /** Linked-list-based stack. */
    public static class LinkedStack {
        private static class N { int v; N next; N(int v, N n) { this.v = v; next = n; } }
        private N top;
        private int size;
        public void push(int v) { top = new N(v, top); size++; }
        public int pop() { if (top == null) throw new NoSuchElementException(); int v = top.v; top = top.next; size--; return v; }
        public int peek() { if (top == null) throw new NoSuchElementException(); return top.v; }
        public boolean isEmpty() { return top == null; }
        public int size() { return size; }
    }

    /** Min stack: getMin() in O(1) by remembering the minimum at every level. */
    public static class MinStack {
        private final ArrayStack vals = new ArrayStack(), mins = new ArrayStack();
        public void push(int v) { vals.push(v); mins.push(mins.isEmpty() ? v : Math.min(v, mins.peek())); }
        public int pop() { mins.pop(); return vals.pop(); }
        public int top() { return vals.peek(); }
        public int getMin() { return mins.peek(); }
        public boolean isEmpty() { return vals.isEmpty(); }
    }

    /** Persistent (immutable) stack: push/pop return a NEW stack, old versions stay valid. */
    public static final class PersistentStack {
        private final int value;
        private final PersistentStack rest;
        private final int size;
        public static final PersistentStack EMPTY = new PersistentStack(0, null, 0);
        private PersistentStack(int v, PersistentStack r, int s) { value = v; rest = r; size = s; }
        public PersistentStack push(int v) { return new PersistentStack(v, this, size + 1); }
        public PersistentStack pop() { if (size == 0) throw new NoSuchElementException(); return rest; }
        public int peek() { if (size == 0) throw new NoSuchElementException(); return value; }
        public int size() { return size; }
    }

    /** Monotonic stack: for each element, the next element to its right that is greater (or -1). */
    public static int[] nextGreaterElements(int[] a) {
        int[] res = new int[a.length];
        Arrays.fill(res, -1);
        ArrayStack st = new ArrayStack(); // holds indices with decreasing values
        for (int i = 0; i < a.length; i++) {
            while (!st.isEmpty() && a[st.peek()] < a[i]) res[st.pop()] = a[i];
            st.push(i);
        }
        return res;
    }

    /** Classic stack use: are brackets balanced? */
    public static boolean balancedBrackets(String s) {
        ArrayStack st = new ArrayStack();
        for (char c : s.toCharArray()) {
            if (c == '(' || c == '[' || c == '{') st.push(c);
            else if (c == ')' || c == ']' || c == '}') {
                if (st.isEmpty()) return false;
                char o = (char) st.pop();
                if ((c == ')' && o != '(') || (c == ']' && o != '[') || (c == '}' && o != '{')) return false;
            }
        }
        return st.isEmpty();
    }

    // -------------------------------------------------------------------- Queues

    /** Queue built from two stacks (amortised O(1)). */
    public static class TwoStackQueue {
        private final ArrayStack in = new ArrayStack(), out = new ArrayStack();
        public void enqueue(int v) { in.push(v); }
        public int dequeue() {
            if (out.isEmpty()) while (!in.isEmpty()) out.push(in.pop());
            return out.pop();
        }
        public boolean isEmpty() { return in.isEmpty() && out.isEmpty(); }
    }

    /** Linked-list-based queue (FIFO). */
    public static class LinkedQueue {
        private static class N { int v; N next; N(int v) { this.v = v; } }
        private N head, tail;
        private int size;
        public void enqueue(int v) { N n = new N(v); if (tail == null) head = tail = n; else { tail.next = n; tail = n; } size++; }
        public int dequeue() {
            if (head == null) throw new NoSuchElementException();
            int v = head.v; head = head.next; if (head == null) tail = null; size--; return v;
        }
        public int peek() { if (head == null) throw new NoSuchElementException(); return head.v; }
        public int size() { return size; }
        public boolean isEmpty() { return size == 0; }
    }

    /** Double-ended queue on a circular array. */
    public static class CircularDeque {
        private int[] a = new int[4];
        private int head, size;
        private void grow() {
            int[] b = new int[a.length * 2];
            for (int i = 0; i < size; i++) b[i] = a[(head + i) % a.length];
            a = b; head = 0;
        }
        public void addFirst(int v) { if (size == a.length) grow(); head = (head - 1 + a.length) % a.length; a[head] = v; size++; }
        public void addLast(int v) { if (size == a.length) grow(); a[(head + size) % a.length] = v; size++; }
        public int removeFirst() { if (size == 0) throw new NoSuchElementException(); int v = a[head]; head = (head + 1) % a.length; size--; return v; }
        public int removeLast() { if (size == 0) throw new NoSuchElementException(); int v = a[(head + size - 1) % a.length]; size--; return v; }
        public int peekFirst() { if (size == 0) throw new NoSuchElementException(); return a[head]; }
        public int peekLast() { if (size == 0) throw new NoSuchElementException(); return a[(head + size - 1) % a.length]; }
        public int size() { return size; }
        public boolean isEmpty() { return size == 0; }
    }

    /** Monotonic deque: maximum of every window of size k. */
    public static int[] slidingWindowMax(int[] a, int k) {
        if (a.length == 0 || k <= 0) return new int[0];
        int[] res = new int[a.length - k + 1];
        CircularDeque dq = new CircularDeque(); // indices, values decreasing
        for (int i = 0; i < a.length; i++) {
            while (!dq.isEmpty() && dq.peekFirst() <= i - k) dq.removeFirst();
            while (!dq.isEmpty() && a[dq.peekLast()] <= a[i]) dq.removeLast();
            dq.addLast(i);
            if (i >= k - 1) res[i - k + 1] = a[dq.peekFirst()];
        }
        return res;
    }

    // --------------------------------------------------------------------- Caches

    /** LRU cache: hash map for O(1) lookup + doubly linked list for recency order. */
    public static class LRUCache {
        private static class N { int k, v; N prev, next; N(int k, int v) { this.k = k; this.v = v; } }
        private final int cap;
        private final Map<Integer, N> map = new HashMap<>();
        private final N head = new N(0, 0), tail = new N(0, 0);

        public LRUCache(int capacity) { cap = capacity; head.next = tail; tail.prev = head; }
        private void unlink(N n) { n.prev.next = n.next; n.next.prev = n.prev; }
        private void pushFront(N n) { n.next = head.next; n.prev = head; head.next.prev = n; head.next = n; }
        /** Returns -1 if absent. */
        public int get(int key) {
            N n = map.get(key);
            if (n == null) return -1;
            unlink(n); pushFront(n);
            return n.v;
        }
        public void put(int key, int value) {
            N n = map.get(key);
            if (n != null) { n.v = value; unlink(n); pushFront(n); return; }
            if (map.size() == cap) { N lru = tail.prev; unlink(lru); map.remove(lru.k); }
            n = new N(key, value);
            map.put(key, n); pushFront(n);
        }
        public int size() { return map.size(); }
    }
}
