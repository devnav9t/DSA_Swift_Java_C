# Data Structures and Algorithms — Beginner Study Guide

A revisit-friendly guide that explains every data structure and algorithm from
[`data_structures_and_algorithms_master_list.md`](data_structures_and_algorithms_master_list.md) in plain English.

---

## How to use this guide

1. **First pass:** read only the **Idea** and **Real-life picture** lines. Skim the flowchart.
2. **Second pass:** read **Cost** and **Use it when**. Trace the flowchart with a tiny example on paper.
3. **Third pass:** open the code (Java / Swift / C) and run the tests.
4. **Revisit:** cover everything except the **Remember** bullets and try to say the rest from memory.

**Flowchart colours**

| Colour | Meaning |
|---|---|
| Green rounded box | Start or finish |
| Yellow diamond | A question (yes / no decision) |
| Plain blue-grey box | A step you do |

**Entry layout**

| Label | What it tells you |
|---|---|
| **Idea** | What it is, in one or two sentences |
| **Real-life picture** | An everyday comparison |
| **Cost** | Speed in Big-O (see the primer below). `n` = number of items |
| **Use it when** | The situation where it shines |
| **Code** | Where to find it in this repo |
| **Remember** | Quick-recall bullets |

**Entries marked "concept only"** are in the master list but not coded in this repo. They are explained briefly in tables.

---

## Where the code lives

| Topic | Java (`Java/`, package `dsa`) | Swift (`Swift/`) | C (`C/`) |
|---|---|---|---|
| Arrays, lists, stacks, queues, caches | `LinearStructures.java` | `LinearStructures.swift` | `linear.h/.c` |
| Hash structures and sketches | `HashStructures.java` | `HashStructures.swift` | `hashing.h/.c` |
| Trees, heaps, tries, range queries, DSU | `Trees.java` | `Trees.swift` | `trees.h/.c` |
| Graphs | `Graphs.java` | `Graphs.swift` | `graphs.h/.c` |
| Searching, sorting, array algorithms | `SearchSort.java` | `SearchSort.swift` | `searchsort.h/.c` |
| Strings and text structures | `Strings.java` | `Strings.swift` | `stralgo.h/.c` |
| Dynamic programming | `DynamicProgramming.java` | `DynamicProgramming.swift` | `dp.h/.c` |
| Backtracking and greedy | `BacktrackingGreedy.java` | `BacktrackingGreedy.swift` | `backtracking_greedy.h/.c` |
| Bits, math, geometry | `MathBitsGeometry.java` | `MathBitsGeometry.swift` | `math_geometry.h/.c` |
| Advanced techniques | `Advanced.java` | `Advanced.swift` | `advanced.h/.c` |
| **Tests** (`Test/`) | `DSATests.java` | `DSATests.swift` | `test_dsa.c` |

Shared helpers: `Swift/Common.swift` and `C/common.h/.c`. In the entries below, **Code** names the class (Java and Swift) or function prefix (C).

---

## Big-O primer (how to read "Cost")

Big-O says how the work grows when the input grows. It ignores small constants.

| Name | Written | Feels like | 1,000 items | 1,000,000 items |
|---|---|---|---|---|
| Constant | O(1) | Open a door | 1 step | 1 step |
| Logarithmic | O(log n) | Halve the pile each time | 10 steps | 20 steps |
| Linear | O(n) | Read every page | 1,000 | 1,000,000 |
| Linearithmic | O(n log n) | Good sorting | 10,000 | 20,000,000 |
| Quadratic | O(n²) | Compare every pair | 1,000,000 | 1,000,000,000,000 (too slow) |
| Exponential | O(2ⁿ) | Try every subset | astronomical | impossible |

```mermaid
flowchart LR
    A["O(1)<br/>instant"] --> B["O(log n)<br/>great"] --> C["O(n)<br/>fine"] --> D["O(n log n)<br/>good sort"] --> E["O(n²)<br/>slow"] --> F["O(2ⁿ)<br/>too slow"]
    style A fill:#d4edda,stroke:#28a745,color:#000
    style B fill:#d4edda,stroke:#28a745,color:#000
    style C fill:#e8f5d0,stroke:#7cb342,color:#000
    style D fill:#fff3cd,stroke:#e0a800,color:#000
    style E fill:#ffe0b2,stroke:#fb8c00,color:#000
    style F fill:#f8d7da,stroke:#dc3545,color:#000
```

**Amortised O(1)** means "almost always O(1); the rare slow step is spread out over many fast ones" (e.g. a dynamic array that sometimes doubles).

---

## Which tool should I pick? (master decision map)

```mermaid
flowchart TD
    S([What do I need?]):::s --> Q1{Find by key fast?}:::q
    Q1 -- yes --> H["Hash map<br/>Section 4"]
    Q1 -- no --> Q2{Keep items sorted?}:::q
    Q2 -- yes --> T["BST / AVL / Treap / Skip list<br/>Sections 3 and 7"]
    Q2 -- no --> Q3{Need min or max quickly?}:::q
    Q3 -- yes --> HP["Heap / Priority queue<br/>Sections 6 and 7"]
    Q3 -- no --> Q4{Last in, first out?}:::q
    Q4 -- yes --> ST["Stack<br/>Section 5"]
    Q4 -- no --> Q5{First in, first out?}:::q
    Q5 -- yes --> QU["Queue / Deque<br/>Section 6"]
    Q5 -- no --> Q6{Things connected to things?}:::q
    Q6 -- yes --> G["Graph<br/>Section 8"]
    Q6 -- no --> Q7{Range sums or minimums?}:::q
    Q7 -- yes --> R["Prefix sums / Fenwick / Segment tree<br/>Sections 7 and 15"]
    Q7 -- no --> AR["Plain array or list<br/>Section 1"]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

---
---

# PART I — DATA STRUCTURES

A **data structure** is a way of organising data so some operations (find, add, remove) are fast.

---

## 1. Arrays

An **array** is a row of boxes in memory, numbered from 0. Jumping to box `i` is instant because the computer computes the address.

### 1.1 Static array
- **Idea:** Fixed size, decided when you create it.
- **Real-life picture:** An egg carton with 12 slots.
- **Cost:** read/write O(1); insert/delete in the middle O(n) (everything shifts).
- **Use it when:** You know the size up front.
- **Remember:** Fast to read, awkward to grow.

### 1.2 Dynamic array (growable list)
- **Idea:** An array that **doubles its capacity** when it fills up, copying old items over.
- **Real-life picture:** Moving to a bigger house when the rooms are full.
- **Cost:** add at end amortised O(1); get/set O(1); insert/remove in the middle O(n).
- **Use it when:** Default choice for "a list of things".
- **Code:** `DynamicArray` (Java, Swift) / `da_*` (C).

```mermaid
flowchart TD
    A([add value]):::s --> B{Is the array full?}:::q
    B -- no --> E[Put value at the next free slot]
    B -- yes --> C[Make a new array of double size]
    C --> D[Copy all old items across]
    D --> E
    E --> F[Increase count by 1]
    F --> G([done]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
- **Remember:** double when full; the copy is rare, so adding is "O(1) on average".

### 1.3 Multidimensional, jagged, circular, sorted, unsorted arrays
| Kind | One-line idea |
|---|---|
| Multidimensional (2-D) | A grid. Cell (r, c) lives at `r * columns + c` in one flat row. |
| Jagged array | An array of arrays where each row can have a different length. |
| Circular array | When you reach the end, wrap to the start (`index % size`). Basis of ring buffers. |
| Sorted array | Items in order, so binary search works (O(log n)); inserting costs O(n). |
| Unsorted array | Any order; searching needs a full scan O(n); insert at the end is cheap. |

### 1.4 Ring buffer (circular queue with fixed size)
- **Idea:** A fixed-size array where `head` chases `tail` around in a circle. When full, new items are refused (or overwrite the oldest).
- **Real-life picture:** A sushi conveyor belt with limited plates.
- **Cost:** offer / poll O(1).
- **Use it when:** Streaming data, keyboard buffers, logs of "the last N things".
- **Code:** `RingBuffer` / `rb_*`.

```mermaid
flowchart TD
    A([offer value]):::s --> B{count == capacity?}:::q
    B -- yes --> X([reject: buffer full]):::s
    B -- no --> C["slot = (head + count) mod capacity"]
    C --> D[Store value in slot]
    D --> E[count = count + 1]
    E --> F([accepted]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
- **Remember:** `mod capacity` is the wrap-around trick.

### 1.5 Bit array (bit vector)
- **Idea:** Store one yes/no flag per **bit** instead of per byte. 64 flags fit in one 64-bit word.
- **Real-life picture:** A wall of light switches.
- **Cost:** set / clear / get O(1); memory is 8x to 64x smaller than a boolean array.
- **Use it when:** Sieve of primes, visited flags, Bloom filters.
- **Code:** `BitArray` / `ba_*`.

```mermaid
flowchart LR
    A([flag number i]):::s --> B["word = i / 64"]
    A --> C["bit = i mod 64"]
    B --> D["Find word in the array"]
    C --> E["Mask = 1 shifted left by bit"]
    D --> F{Operation?}:::q
    E --> F
    F -- set --> G["word OR mask"]
    F -- clear --> H["word AND NOT mask"]
    F -- get --> I["word AND mask is not zero?"]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 1.6 Sparse array / sparse matrix
- **Idea:** If almost everything is zero, store **only the non-zero cells** with their positions.
- **Real-life picture:** A seating chart that lists only occupied seats in a huge stadium.
- **Cost:** memory proportional to the number of non-zero cells, not rows x columns.
- **Use it when:** Huge mostly-empty tables, graphs, text-vs-word matrices.
- **Code:** `SparseMatrix` / `sm_*` (coordinate list: row, column, value).

```mermaid
flowchart TD
    A([set r, c, value]):::s --> B{value == 0?}:::q
    B -- yes --> C[Remove the cell if it exists]
    B -- no --> D{Cell r,c already stored?}:::q
    D -- yes --> E[Overwrite its value]
    D -- no --> F[Append a new cell]
    C --> G([done]):::s
    E --> G
    F --> G
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 1.7 Prefix-sum, suffix-sum, difference arrays, coordinate compression
These are **techniques built on arrays**. They are explained with full flowcharts in [Section 15](#15-array-and-sequence-algorithms).

### 1.8 Other array types (concept only)
| Name | One-line idea |
|---|---|
| Packed array | Several small values squeezed into one machine word to save space. |
| Parallel arrays | Several arrays where index `i` in each describes the same item (names[i], ages[i]). |
| Memory-mapped array | The operating system maps a file into memory so you index it like an array. |
| Dense matrix | A normal 2-D grid where every cell is stored. |
| Diagonal matrix | Only the diagonal can be non-zero, so store just `n` values. |
| Triangular matrix | Non-zero only above (or below) the diagonal, so store about half. |
| Symmetric matrix | `m[i][j] == m[j][i]`, so store one triangle. |
| Toeplitz matrix | Every diagonal holds one repeated value, so store `2n - 1` numbers. |

---

## 2. Strings and Text Representations

A **string** is an array of characters. Editors and compilers need smarter layouts.

### 2.1 Basic string forms (concept only)
| Name | One-line idea |
|---|---|
| Character array | A plain array of characters. In C, ends with a `\0` marker. |
| Immutable string | Cannot change after creation (Java `String`, Swift value semantics). Safe to share. |
| Mutable string / String builder | Edit in place or append cheaply, then convert to a string at the end. |
| String buffer | A thread-safe builder. |

### 2.2 Substring and string view
- **Idea:** A **window** into an existing string: remember `(base, from, to)` instead of copying characters.
- **Real-life picture:** A magnifying glass over one line of a page.
- **Cost:** creating a view O(1); copying a substring costs O(length).
- **Code:** `StringView` / `view_make`, `sview_*`.

```mermaid
flowchart LR
    A([big string]):::s --> B["view = base + from + to"]
    B --> C["length = to - from"]
    B --> D["charAt i = base at from + i"]
    B --> E["sub s,e = new view with from+s, from+e"]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
```

### 2.3 Gap buffer
- **Idea:** An array with an **empty gap** at the cursor. Typing fills the gap; moving the cursor moves the gap.
- **Real-life picture:** A text editor: typing in the same spot is cheap.
- **Cost:** insert at the cursor O(1); moving the cursor O(distance).
- **Code:** `GapBuffer` / `gap_*`.

```mermaid
flowchart TD
    A([insert char]):::s --> B{Gap size is 0?}:::q
    B -- yes --> C[Grow the array and widen the gap]
    B -- no --> D[Write the char at gap start]
    C --> D
    D --> E[Gap start moves right by 1]
    E --> F([done]):::s
    G([move cursor to p]):::s --> H[Slide text across the gap until gap sits at p]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 2.4 Rope
- **Idea:** A **binary tree of small strings**. Joining two ropes just makes a new parent node; each node remembers the length of its left part (`weight`).
- **Real-life picture:** Gluing book chapters together instead of retyping the whole book.
- **Cost:** concat O(1); charAt O(depth).
- **Use it when:** Editing huge texts.
- **Code:** `Rope` / `rope_*`.

```mermaid
flowchart TD
    A([charAt i]):::s --> B{Node is a leaf?}:::q
    B -- yes --> C[Return the character at i in the leaf text]
    B -- no --> D{i < weight?}:::q
    D -- yes --> E[Go left with the same i]
    D -- no --> F["Go right with i - weight"]
    E --> B
    F --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 2.5 Piece table
- **Idea:** Keep the original text and an "added" text **unchanged**. A short list of pieces says which slice of which buffer to show, in order.
- **Real-life picture:** A scrapbook that references clippings instead of copying them. Undo is easy.
- **Cost:** insert O(pieces).
- **Code:** `PieceTable` / `pt_*`.

```mermaid
flowchart TD
    A([insert text at pos]):::s --> B[Append text to the ADDED buffer]
    B --> C[Find the piece that contains pos]
    C --> D[Split that piece into left and right parts]
    D --> E[Put a new piece pointing to the added text between them]
    E --> F([done]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
```

### 2.6 Suffix array and LCP array
Explained with the string algorithms in [Section 22](#22-string-algorithms). A **generalized suffix array** is the same idea built for several strings joined with separators.

---

## 3. Linked Lists

Items are separate **nodes**; each node stores a value and **pointers** to neighbours.

### 3.1 Singly linked list
- **Idea:** Each node knows only the **next** node.
- **Real-life picture:** A treasure hunt: each clue tells you where the next one is.
- **Cost:** add/remove at the front O(1); find O(n); no jump to index `i`.
- **Code:** `SinglyLinkedList` / `sll_*`.

```mermaid
flowchart LR
    H([head]):::s --> A["10"] --> B["20"] --> C["30"] --> N([null]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
```

**Reverse a list**
```mermaid
flowchart TD
    A([start: prev = null, cur = head]):::s --> B{cur is null?}:::q
    B -- yes --> Z["head = prev"] --> E([done]):::s
    B -- no --> C["save next = cur.next"]
    C --> D["cur.next = prev"]
    D --> F["prev = cur, cur = next"]
    F --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
- **Remember:** flip each arrow as you walk; three variables: `prev`, `cur`, `next`.

**Find the middle (slow and fast pointers)**
```mermaid
flowchart TD
    A([slow = head, fast = head]):::s --> B{fast and fast.next exist?}:::q
    B -- yes --> C["slow moves 1 step, fast moves 2 steps"] --> B
    B -- no --> D(["slow is the middle"]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

**Detect a cycle (Floyd's tortoise and hare)**
```mermaid
flowchart TD
    A([slow = fast = head]):::s --> B{fast or fast.next is null?}:::q
    B -- yes --> N([no cycle]):::s
    B -- no --> C["slow 1 step, fast 2 steps"]
    C --> D{slow == fast?}:::q
    D -- yes --> Y([cycle found]):::s
    D -- no --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
- **Remember:** on a loop the fast runner eventually laps the slow one.

### 3.2 Doubly linked list
- **Idea:** Each node knows **next and previous**. Two dummy "sentinel" nodes at the ends remove special cases.
- **Real-life picture:** A train where every carriage is joined to both neighbours.
- **Cost:** add/remove at both ends O(1); remove a known node O(1).
- **Code:** `DoublyLinkedList` / `dll_*`.

```mermaid
flowchart LR
    H([head sentinel]):::s <--> A["1"] <--> B["2"] <--> C["3"] <--> T([tail sentinel]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
```

### 3.3 Skip list
- **Idea:** A sorted linked list with **express lanes** on top. Each node is randomly promoted to higher lanes with probability 1/2. You ride the top lane, then step down.
- **Real-life picture:** A subway with express and local trains.
- **Cost:** search, insert, remove O(log n) on average.
- **Use it when:** You want a sorted set that is easy to code (used in Redis).
- **Code:** `SkipList` / `skip_*`.

```mermaid
flowchart TD
    A([search v]):::s --> B[Start at the top lane of the head]
    B --> C{Next node on this lane is less than v?}:::q
    C -- yes --> D[Move right]
    D --> C
    C -- no --> E{Already on the bottom lane?}:::q
    E -- no --> F[Drop down one lane]
    F --> C
    E -- yes --> G{Next node equals v?}:::q
    G -- yes --> H([found]):::s
    G -- no --> I([not found]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 3.4 Other linked-list types (concept only)
| Name | One-line idea |
|---|---|
| Circular singly linked list | The last node points back to the first, with no null end. |
| Circular doubly linked list | Same, with previous pointers too. |
| Header linked list | A special first node that stores extra info (like the length). |
| Sentinel / dummy-node list | A fake node at the start (or end) that removes "empty list" special cases. |
| XOR linked list | Stores `prev XOR next` in one field to save memory. |
| Unrolled linked list | Each node holds a small array: fewer pointers and better cache use. |
| Multilevel linked list | Nodes can have a "child" list hanging below (like folders). |
| Intrusive linked list | The pointers live inside your own object instead of in a wrapper node. |

---

## 4. Hash-based Data Structures

A **hash function** turns a key into a number. That number says which **bucket** (array slot) to use, so lookups are O(1) on average.

```mermaid
flowchart LR
    K(["key 'apple'"]):::s --> F["hash function"] --> N["big number"] --> M["mod table size"] --> B(["bucket 3"]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
```

### 4.1 Hash table, hash map, hash set, multimap, multiset, frequency map (family overview)
| Name | One-line idea |
|---|---|
| Hash table | The general structure: array of buckets plus a hash function. |
| Hash map | Key to value. |
| Hash set | Keys only; answers "is x in the set?". |
| Multimap | One key to many values. |
| Multiset | A set that allows duplicates (counts them). |
| Frequency / counting map | Key to how many times it appeared. |
| Direct-address table | Key itself is the index (only works for small integer keys). |

### 4.2 Chained hash table (separate chaining)
- **Idea:** Each bucket holds a **linked list**. Colliding keys share the same list.
- **Real-life picture:** Mailboxes where several flats share one box.
- **Cost:** average O(1); worst O(n). Resize (double the buckets) when the **load factor** exceeds 0.75.
- **Code:** `ChainedHashMap` / `chm_*`.

```mermaid
flowchart TD
    A([put key, value]):::s --> B["i = hash(key) mod buckets"]
    B --> C{key already in bucket i's list?}:::q
    C -- yes --> D[Overwrite its value]
    C -- no --> E[Add a new node to the list]
    E --> F{load factor over 0.75?}:::q
    F -- yes --> G[Double buckets and re-insert everything]
    F -- no --> H([done]):::s
    D --> H
    G --> H
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 4.3 Open addressing, linear probing
- **Idea:** No lists. If a slot is taken, **try the next slot**, then the next. Removed slots become **tombstones** so searches do not stop early.
- **Real-life picture:** Looking for a parking spot: if taken, drive to the next one.
- **Cost:** average O(1) while the table is not too full.
- **Code:** `LinearProbingMap` / `lpm_*`.

```mermaid
flowchart TD
    A([get key]):::s --> B["i = hash(key) mod capacity"]
    B --> C{Slot i state?}:::q
    C -- empty --> N([not found]):::s
    C -- used and same key --> Y([found]):::s
    C -- used other key or tombstone --> D["i = i + 1, wrap around"]
    D --> C
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
- **Remember:** a tombstone says "keep looking"; an empty slot says "stop".

### 4.4 Other probing and hashing schemes (concept only)
| Name | One-line idea |
|---|---|
| Quadratic probing | Jump 1, 4, 9, 16... slots to avoid long clumps. |
| Double hashing | A second hash function decides the step size. |
| Cuckoo hashing | Each key has two possible homes; a newcomer kicks out the current owner. Lookups touch at most 2 slots. |
| Robin Hood hashing | Items far from home steal the slot from items close to home, which evens out probe lengths. |
| Hopscotch hashing | Every item stays within a small "neighbourhood" of its home slot. |
| Perfect hashing | A custom hash for a fixed key set with zero collisions. |

### 4.5 Frequency map (counting)
- **Idea:** Walk the data once; add 1 to the key's counter.
- **Code:** `frequencyMap` / `frequency_map`.

```mermaid
flowchart TD
    A([for each item x]):::s --> B{x in map?}:::q
    B -- yes --> C["count[x] = count[x] + 1"]
    B -- no --> D["count[x] = 1"]
    C --> E{more items?}:::q
    D --> E
    E -- yes --> A
    E -- no --> F([done]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 4.6 Consistent hashing
- **Idea:** Place servers and keys on a **circle**. A key belongs to the first server clockwise. Adding or removing a server moves only a few keys. "Virtual nodes" (replicas) even out the load.
- **Real-life picture:** Houses on a ring road; each parcel goes to the next depot you meet driving clockwise.
- **Use it when:** Distributed caches and databases.
- **Code:** `ConsistentHashRing` / `chr_*`.

```mermaid
flowchart TD
    A([nodeFor key]):::s --> B["h = hash(key)"]
    B --> C[Binary search the sorted ring for the first point with hash >= h]
    C --> D{Found one?}:::q
    D -- yes --> E[Use that point's server]
    D -- no --> F[Wrap to the first point on the ring]
    F --> E
    E --> G([server name]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 4.7 Probabilistic structures (Bloom, counting Bloom, Count-Min, HyperLogLog, MinHash)
They trade a **small chance of error** for **huge memory savings**. They are grouped in [Section 11](#11-probabilistic-and-approximate-data-structures).

---

## 5. Stacks

A **stack** is **LIFO**: Last In, First Out. Only the top is touched.

```mermaid
flowchart LR
    P1([push 3]):::s --> S1["stack: 3"] --> P2([push 7]):::s --> S2["stack: 3, 7"] --> P3([pop]):::s --> S3["returns 7, stack: 3"]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
```
- **Real-life picture:** A pile of plates.
- **Cost:** push, pop, peek all O(1).
- **Use it when:** Undo, back button, recursion, matching brackets, parsing expressions.

### 5.1 Array-based and dynamic stack
- **Idea:** Push appends to a growable array; pop removes the last element.
- **Code:** `ArrayStack` / `astack_*`. A **fixed-size stack** is the same but refuses pushes when full.

### 5.2 Linked-list stack
- **Idea:** `top` points to the newest node; push makes a node that points to the old top.
- **Code:** `LinkedStack` / `lstack_*`.

```mermaid
flowchart TD
    A([push v]):::s --> B[new node holds v]
    B --> C[new node's next = top]
    C --> D[top = new node]
    D --> E([done]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
```

### 5.3 Min stack (and Max stack)
- **Idea:** Keep a second stack storing "the smallest value so far" at each level. Minimum is always on top of that second stack.
- **Cost:** push, pop, **min** all O(1).
- **Code:** `MinStack` / `minstack_*`. A max stack just flips the comparison.

```mermaid
flowchart TD
    A([push v]):::s --> B[Push v on the value stack]
    B --> C{Min stack empty or v <= its top?}:::q
    C -- yes --> D[Push v on the min stack]
    C -- no --> E[Push the old minimum again]
    D --> F([getMin = top of min stack]):::s
    E --> F
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 5.4 Monotonic stack (increasing / decreasing)
- **Idea:** Keep the stack in sorted order by popping anything that breaks the order. Great for "next greater element" questions.
- **Cost:** O(n) total, because each item is pushed and popped once.
- **Code:** `nextGreaterElements` / `next_greater_elements`.

```mermaid
flowchart TD
    A([for each index i from left to right]):::s --> B{Stack not empty and a at top < a at i?}:::q
    B -- yes --> C["Pop top j, answer[j] = a[i]"]
    C --> B
    B -- no --> D[Push i]
    D --> E{more items?}:::q
    E -- yes --> A
    E -- no --> F([leftover indexes get -1]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
- **Remember:** a smaller item waits on the stack until a bigger one arrives.

### 5.5 Balanced brackets (classic stack use)
- **Code:** `balancedBrackets` / `balanced_brackets`.

```mermaid
flowchart TD
    A([read next character]):::s --> B{Opening bracket?}:::q
    B -- yes --> C[Push it]
    B -- no --> D{Closing bracket?}:::q
    D -- no --> A
    D -- yes --> E{Stack empty or top does not match?}:::q
    E -- yes --> X([not balanced]):::s
    E -- no --> F[Pop]
    C --> G{End of text?}:::q
    F --> G
    G -- no --> A
    G -- yes --> H{Stack empty?}:::q
    H -- yes --> Y([balanced]):::s
    H -- no --> X
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 5.6 Persistent stack
- **Idea:** Never change an old stack. `push` creates a **new version** that shares the old nodes.
- **Real-life picture:** Git history: old versions stay valid.
- **Code:** `PersistentStack` / `pstack_*` (arena-managed in C).

```mermaid
flowchart LR
    V1["version 1: [1]"] --> V2["version 2 = push 2 on v1: [2, 1]"]
    V1 --> V3["version 3 = push 3 on v1: [3, 1]"]
```

### 5.7 Two stacks in one array (concept only)
One array, one stack grows from the left end and the other from the right end. They only collide when the array is truly full, so no space is wasted.

---

## 6. Queues and Deques

A **queue** is **FIFO**: First In, First Out. Add at the back, remove from the front.

- **Real-life picture:** A line at a shop.
- **Cost:** enqueue and dequeue O(1).

### 6.1 Linked-list queue
- **Idea:** Keep `head` and `tail`. Enqueue at the tail; dequeue at the head.
- **Code:** `LinkedQueue` / `lq_*`.

```mermaid
flowchart TD
    A([enqueue v]):::s --> B[Make a node for v]
    B --> C{Queue empty?}:::q
    C -- yes --> D[head = tail = node]
    C -- no --> E[tail.next = node, tail = node]
    D --> F([done]):::s
    E --> F
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 6.2 Circular / array-based / bounded queue
Same as the ring buffer in [1.4](#14-ring-buffer-circular-queue-with-fixed-size). A **bounded queue** has a maximum size.

### 6.3 Queue from two stacks
- **Idea:** Push into an **inbox** stack. To dequeue, if the **outbox** is empty, pour the inbox into it (this reverses the order), then pop.
- **Cost:** amortised O(1).
- **Code:** `TwoStackQueue` / `tsq_*`.

```mermaid
flowchart TD
    A([dequeue]):::s --> B{Outbox empty?}:::q
    B -- yes --> C[Move every item from inbox to outbox]
    B -- no --> D[Pop the outbox]
    C --> D
    D --> E([return the item]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 6.4 Deque (double-ended queue)
- **Idea:** Add and remove at **both** ends in O(1).
- **Code:** `CircularDeque` / `dq_*`.
- **Variants:** input-restricted (insert at one end only) and output-restricted (remove at one end only).

```mermaid
flowchart LR
    F([front]):::s <--> A["9"] <--> B["7"] <--> C["8"] <--> R([back]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
```

### 6.5 Monotonic deque: sliding window maximum
- **Idea:** Keep indexes in a deque whose values are decreasing. The front is always the window maximum.
- **Cost:** O(n).
- **Code:** `slidingWindowMax` / `sliding_window_max`.

```mermaid
flowchart TD
    A([for each i]):::s --> B{Front index is outside the window?}:::q
    B -- yes --> C[Remove the front]
    B -- no --> D
    C --> D{Back value <= a at i?}:::q
    D -- yes --> E[Remove the back] --> D
    D -- no --> F[Add i at the back]
    F --> G{Window is full?}:::q
    G -- yes --> H[Record the front value as the max]
    G -- no --> I([next i]):::s
    H --> I
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 6.6 Priority queue
- **Idea:** "Serve the most important first", not the oldest. Usually built on a **heap** (see [7.6](#76-binary-heap-min-heap-and-max-heap)).
- **Real-life picture:** A hospital emergency room.
- **Cost:** push and pop O(log n); peek O(1).

### 6.7 Other queues (concept only)
| Name | One-line idea |
|---|---|
| Blocking queue | A consumer waits when empty; a producer waits when full. Used between threads. |
| Delay queue | Items become available only after their delay expires. |
| Work-stealing queue | Idle workers steal tasks from the other end of a busy worker's deque. |
| Multilevel priority queue | Several queues, one per priority level; serve the highest non-empty one. |

---

## 7. Trees

A **tree** is a set of **nodes** joined by edges, with one **root** at the top and no loops. Every node has one parent (except the root) and any number of children. A node with no children is a **leaf**.

```mermaid
flowchart TD
    R((1 root)):::root --> A((2)) & B((3))
    A --> C((4 leaf)):::leaf & D((5 leaf)):::leaf
    B --> E((6 leaf)):::leaf
    classDef root fill:#d4edda,stroke:#28a745,color:#000
    classDef leaf fill:#e3f2fd,stroke:#3b82d4,color:#000
```

### 7.1 Kinds of trees (concept only)
| Name | One-line idea |
|---|---|
| General / N-ary tree | Each node can have any number of children (folders and files). |
| Rooted / ordered / unordered tree | Rooted: has a top node. Ordered: child order matters. Unordered: it does not. |
| Forest | A collection of separate trees. |
| Binary tree | Each node has at most 2 children: left and right. |
| Full binary tree | Every node has 0 or 2 children. |
| Complete binary tree | Every level is full except maybe the last, which fills left to right. Heaps use this. |
| Perfect binary tree | All leaves on the same level, every inner node has 2 children. |
| Balanced binary tree | Left and right heights differ by little at every node, so height is about log n. |
| Degenerate / skewed tree | Every node has one child. It is really a linked list, so operations become O(n). |
| Threaded binary tree | Empty child pointers are reused to point to the inorder neighbour, so you can walk without a stack. |

### 7.2 Binary tree traversals (visit every node)
Same tree, different visiting order. For the tree above:

| Order | Rule | Result |
|---|---|---|
| **Preorder** | node, left, right | 1 2 4 5 3 6 |
| **Inorder** | left, node, right | 4 2 5 1 3 6 |
| **Postorder** | left, right, node | 4 5 2 6 3 1 |
| **Level order** | one level at a time (uses a queue) | 1 / 2 3 / 4 5 6 |
| **Zigzag** | level order, reversing every other level | 1 / 3 2 / 4 5 6 |

- **Cost:** O(n) time. Recursion uses O(height) space.
- **Code:** `preorder`, `inorder`, `postorder`, `inorderIterative`, `morrisInorder`, `levelOrder`, `zigzagLevelOrder` in `Trees` (C: same names in `trees.h`).
- **Remember:** In a **BST**, inorder gives **sorted** order. Preorder is good for copying a tree. Postorder is good for deleting a tree.

```mermaid
flowchart TD
    A([inorder node]):::s --> B{node is null?}:::q
    B -- yes --> Z([return]):::s
    B -- no --> C[inorder of left child]
    C --> D[visit the node]
    D --> E[inorder of right child]
    E --> Z
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

**Iterative inorder (explicit stack)**
```mermaid
flowchart TD
    A([cur = root]):::s --> B{cur exists or stack not empty?}:::q
    B -- no --> Z([done]):::s
    B -- yes --> C{cur exists?}:::q
    C -- yes --> D[Push cur, go left] --> B
    C -- no --> E[Pop into cur, visit it]
    E --> F[cur = cur.right] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

**Level order (BFS on a tree)**
```mermaid
flowchart TD
    A([queue = root]):::s --> B{queue empty?}:::q
    B -- yes --> Z([done]):::s
    B -- no --> C[Take the number of nodes now in the queue = one level]
    C --> D[Pop each, record its value, push its children]
    D --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

**Morris traversal** visits inorder with **O(1) extra space**. Before going left, it temporarily links the left subtree's rightmost node back to the current node (a "thread"), then removes the thread afterwards.

### 7.3 Binary Search Tree (BST)
- **Idea:** For every node: **everything on the left is smaller, everything on the right is bigger.**
- **Real-life picture:** A "guess the number" game. Each question throws away half the options.
- **Cost:** search, insert, delete O(height). Balanced: O(log n). Degenerate: O(n).
- **Code:** `BST` / `bst_*`.

**Search / insert**
```mermaid
flowchart TD
    A([find v starting at root]):::s --> B{node is null?}:::q
    B -- yes --> N([not found / insert here]):::s
    B -- no --> C{v == node value?}:::q
    C -- yes --> Y([found]):::s
    C -- no --> D{v < node value?}:::q
    D -- yes --> E[go left] --> B
    D -- no --> F[go right] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

**Delete** (three cases)
```mermaid
flowchart TD
    A([delete node X]):::s --> B{How many children?}:::q
    B -- none --> C[Remove X]
    B -- one --> D[Replace X with its child]
    B -- two --> E[Find the inorder successor = smallest in the right subtree]
    E --> F[Copy the successor's value into X]
    F --> G[Delete the successor from the right subtree]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

**Other BST operations**
| Operation | Idea |
|---|---|
| Min / max | Keep going left (min) or right (max). |
| Successor | Smallest value greater than v: go right once then all the way left; otherwise the last ancestor where you turned left. |
| Predecessor | Mirror image of successor. |
| k-th smallest | Do an inorder walk and stop at the k-th item. |
| Range query | Inorder walk that skips subtrees outside `[lo, hi]`. |
| LCA in a BST | Start at the root. If both values are smaller, go left. If both are bigger, go right. Otherwise this node is the answer. |
| Validate a BST | Pass down an allowed `(low, high)` range and check each node fits. |
| Build balanced BST | Take the middle of a sorted array as root, recurse on each half. |

### 7.4 Self-balancing BSTs
A plain BST can become a stick if you insert sorted data. These repair themselves.

#### AVL tree
- **Idea:** After every insert/delete, make sure the **heights of the left and right subtrees differ by at most 1**. If not, **rotate**.
- **Cost:** O(log n) guaranteed.
- **Code:** `AVLTree` / `avl_*`.

```mermaid
flowchart TD
    A([insert or delete]):::s --> B[Do a normal BST operation]
    B --> C[Walk back up, updating heights]
    C --> D{Balance factor of a node is 2 or -2?}:::q
    D -- no --> E([balanced]):::s
    D -- yes --> F{Which shape?}:::q
    F -- "Left-Left" --> G[Single right rotation]
    F -- "Right-Right" --> H[Single left rotation]
    F -- "Left-Right" --> I[Rotate left at child, then right]
    F -- "Right-Left" --> J[Rotate right at child, then left]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
**Rotation picture:** a right rotation lifts the left child up and pushes the old top down to the right.
```mermaid
flowchart LR
    subgraph Before
    A3((3)) --> A2((2)) --> A1((1))
    end
    subgraph After
    B2((2)) --> B1((1)) & B3((3))
    end
    Before --> After
```

#### Treap
- **Idea:** A BST by key **and** a heap by a **random priority**. Randomness keeps it balanced on average.
- **Cost:** O(log n) expected.
- **Code:** `Treap` / `treap_*`.

```mermaid
flowchart TD
    A([insert key]):::s --> B[Insert as in a BST and give it a random priority]
    B --> C{Priority higher than its parent's?}:::q
    C -- yes --> D[Rotate it up] --> C
    C -- no --> E([heap order restored]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Others (concept only)
| Name | One-line idea |
|---|---|
| Red-Black tree | Nodes are coloured red or black with rules that keep the longest path at most 2x the shortest. Used in many standard libraries. |
| Splay tree | Every accessed node is rotated to the root, so recently used items are fast. |
| Scapegoat tree | Rebuilds a whole subtree when it becomes too lopsided. |
| Weight-balanced tree | Balances by subtree size instead of height. |
| Randomized BST | Insert randomly at the root with probability based on size. |
| Order-statistic tree | A BST that also stores subtree sizes, so "k-th smallest" and "rank of x" are O(log n). |

### 7.5 Multiway search trees (concept only)
| Name | One-line idea |
|---|---|
| 2-3 tree | Nodes have 1 or 2 keys and 2 or 3 children. Always perfectly balanced. |
| 2-3-4 tree | Nodes have up to 3 keys. Red-Black trees are an encoding of these. |
| B-tree | Each node holds many sorted keys. Very shallow, so few disk reads. Used in databases and file systems. |
| B+ tree | A B-tree where only leaves hold data and leaves are linked for fast range scans. |
| B* tree | A B-tree that keeps nodes at least 2/3 full by sharing with siblings. |

### 7.6 Binary heap (min-heap and max-heap)
- **Idea:** A **complete binary tree stored in an array** where each parent is **<= its children** (min-heap) or **>=** (max-heap). The smallest (or largest) is always at index 0.
- **Real-life picture:** A tournament bracket where the champion always sits on top.
- **Index maths (0-based):** parent = `(i - 1) / 2`, children = `2i + 1` and `2i + 2`.
- **Cost:** peek O(1); push and pop O(log n); **build from an array O(n)** using bottom-up heapify.
- **Code:** `MinHeap`, `MaxHeap` / `intheap_*` (C).

**Push (sift up)**
```mermaid
flowchart TD
    A([push v]):::s --> B[Put v at the end of the array]
    B --> C{Has a parent and v < parent?}:::q
    C -- yes --> D[Swap with the parent] --> C
    C -- no --> E([done]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

**Pop (sift down)**
```mermaid
flowchart TD
    A([pop]):::s --> B[Save the root as the answer]
    B --> C[Move the last item to the root]
    C --> D{Is it larger than its smaller child?}:::q
    D -- yes --> E[Swap with the smaller child] --> D
    D -- no --> F([return the saved answer]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

**Other heaps**
| Name | One-line idea |
|---|---|
| D-ary heap | Each node has d children: shallower, fewer levels. |
| Leftist heap (**coded**) | A heap tree where merging is O(log n). Keeps the right path short. `LeftistHeap` / `leftist_*`. |
| Skew heap | A simpler self-adjusting leftist heap. |
| Binomial heap | A list of special trees; merge works like binary addition. |
| Fibonacci heap | Lazy heap with O(1) amortised decrease-key (useful in theory for Dijkstra). |
| Pairing heap | Simple and fast in practice. |
| Soft heap | Allows a few "corrupted" keys in exchange for speed. |

### 7.7 Range-query structures
Answer "sum / min of items between l and r" quickly, even while data changes.

#### Segment tree (with lazy propagation)
- **Idea:** A tree where each node stores the answer (e.g. sum) for a **range**. The root covers everything; children cover each half. "Lazy" means: postpone range updates and push them down only when needed.
- **Cost:** build O(n); range query and range update O(log n).
- **Code:** `SegmentTree` / `seg_*`.

```mermaid
flowchart TD
    A([query l..r at a node]):::s --> B{Node range is outside l..r?}:::q
    B -- yes --> Z0([return 0]):::s
    B -- no --> C{Node range is fully inside l..r?}:::q
    C -- yes --> Z1([return the stored sum]):::s
    C -- no --> D[Push pending lazy updates down]
    D --> E[Query left child + query right child]
    E --> Z2([return the total]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Fenwick tree (Binary Indexed Tree)
- **Idea:** A compact array that stores partial sums. Index `i` covers the last `lowbit(i)` positions, where `lowbit(i) = i & -i`.
- **Cost:** update and prefix sum O(log n). Very short code.
- **Code:** `FenwickTree` / `fen_*`.

```mermaid
flowchart TD
    A([prefix sum up to i]):::s --> B["total = 0, i = i + 1"]
    B --> C{i > 0?}:::q
    C -- yes --> D["total += tree at i"]
    D --> E["i = i - (i AND -i)<br/>drop the lowest set bit"] --> C
    C -- no --> F([return total]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
- **Remember:** range sum(l, r) = prefix(r) - prefix(l - 1).

#### Sparse table
- **Idea:** Precompute the minimum of every range whose length is a power of two. Any range is covered by two overlapping power-of-two ranges. Works only if the data **does not change**.
- **Cost:** build O(n log n); query **O(1)**.
- **Code:** `SparseTable` / `sparse_*`.

```mermaid
flowchart TD
    A([min of l..r]):::s --> B["k = floor of log2 of (r - l + 1)"]
    B --> C["Take table[k][l] and table[k][r - 2^k + 1]"]
    C --> D([answer = smaller of the two]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
```

#### Others (concept only)
| Name | One-line idea |
|---|---|
| Persistent segment tree | Every update creates a new root that shares most nodes, so you can query old versions. |
| Dynamic / implicit segment tree | Creates nodes only when needed, so it works on huge ranges. |
| Merge-sort tree | Each node stores a sorted list of its range. Good for "count values less than x in a range". |
| Interval tree | Stores intervals, answers "which intervals overlap this point?". |
| Range tree | Multi-dimensional range search. |
| Sqrt tree | Range queries in O(1) using sqrt-sized blocks. |
| Wavelet tree / matrix | Splits values by bits, answers k-th smallest in a range and counts. |

### 7.8 Trie (prefix tree)
- **Idea:** Each edge is a **letter**. Words that share a beginning share a path. A flag marks "a word ends here".
- **Real-life picture:** Phone autocomplete.
- **Cost:** insert and search O(length of the word), independent of how many words are stored.
- **Code:** `Trie` / `trie_*`.

```mermaid
flowchart TD
    R((root)) -- a --> A((a))
    A -- p --> P1((p))
    P1 -- p --> P2(("p (word: app)"))
    P2 -- l --> L((l))
    L -- e --> E(("e (word: apple)"))
    P1 -- t --> T(("t (word: apt)"))
    R -- b --> B((b))
    B -- a --> BA((a))
    BA -- t --> BT(("t (word: bat)"))
```

```mermaid
flowchart TD
    A([insert word]):::s --> B[node = root]
    B --> C{More letters?}:::q
    C -- yes --> D{Child for this letter exists?}:::q
    D -- no --> E[Create it]
    D -- yes --> F
    E --> F["Move to the child, add 1 to its pass count"]
    F --> C
    C -- no --> G[Mark node as end of word]
    G --> H([done]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
- **Prefix search:** follow the letters; if you never fall off the tree, the prefix exists. The `pass` counter at the last node gives the number of words with that prefix.
- **Autocomplete:** after reaching the prefix node, walk its subtree in alphabetical order and collect words.
- **Bitwise trie (maximum XOR pair):** see [Section 24](#24-bit-manipulation-algorithms).

**Other string trees (concept only)**
| Name | One-line idea |
|---|---|
| Compressed trie / Radix tree / Patricia trie | Chains of single-child nodes are merged into one edge labelled with a string. |
| Ternary search tree | Each node has 3 children (less, equal, greater): space-saving trie. |
| Suffix tree / generalized suffix tree | A compressed trie of all suffixes of a string (or several strings). |
| X-fast / Y-fast trie, Van Emde Boas tree | Integer sets with O(log log U) operations. |

### 7.9 Other specialised trees (concept only unless marked)
| Name | One-line idea |
|---|---|
| Cartesian tree | A tree that is a heap by value and keeps array order inorder. |
| Expression tree / AST | Operators are inner nodes, numbers are leaves. Compilers use these. |
| Merkle tree (**coded**) | Each parent stores a hash of its children, so one root hash summarises all data. `MerkleTree` / `merkle_*`. |
| Persistent tree | Updates make new versions; old versions stay valid. |
| Link-cut tree | Maintains a forest where edges can be added and removed, with path queries. |
| Euler-tour tree | A tree represented by its Euler tour sequence. |
| Heavy-light decomposition tree | Splits a tree into long chains so path queries use few segments. |
| Centroid decomposition tree | Repeatedly removes the "centre" node so every path crosses O(log n) centroids. |
| Finger tree | A functional sequence with fast access near both ends. |
| Zipper | A way to focus on one position in an immutable tree. |
| Succinct tree | A tree stored in about 2n bits. |

---

## 8. Graphs

A **graph** is a set of **vertices** (dots) joined by **edges** (lines). Use it for roads, friendships, web links, dependencies.

```mermaid
flowchart LR
    A((A)) --- B((B))
    A --- C((C))
    B --- D((D))
    C --- D
    D --- E((E))
```

### 8.1 Kinds of graphs
| Kind | Meaning |
|---|---|
| Directed / undirected / mixed | Edges have a direction (one-way street), no direction, or both kinds. |
| Weighted / unweighted | Edges carry a number (distance, cost) or not. |
| Positive-weight / negative-weight | Whether any weight is below zero. Negative weights break Dijkstra. |
| Connected / disconnected | Is there a path between every pair of vertices? |
| Strongly / weakly connected | For directed graphs: path both ways, or only if you ignore directions. |
| Simple graph | No self-loops and no repeated edges. |
| Multigraph / pseudograph | Repeated edges allowed / self-loops also allowed. |
| Complete graph | Every pair of vertices is joined. |
| Bipartite graph | Vertices split into two groups; edges go only between groups. Same as "2-colourable". |
| Complete bipartite graph | Every vertex of one group joins every vertex of the other. |
| Cyclic / acyclic | Contains a loop, or none. |
| DAG | Directed Acyclic Graph: one-way edges, no loops. Task dependencies. |
| Tree and forest | A connected graph with no cycles, and a set of them. |
| Planar graph | Can be drawn with no crossing edges. |
| Sparse / dense | Few edges (about n) / many edges (about n squared). |
| Regular graph | Every vertex has the same degree. |
| Eulerian graph | Has a walk using every **edge** once. |
| Hamiltonian graph | Has a path visiting every **vertex** once. |

### 8.2 How to store a graph
| Representation | Idea | Space | Edge check | List neighbours |
|---|---|---|---|---|
| **Adjacency list** (used here) | For each vertex, a list of its neighbours | O(V + E) | O(degree) | fast |
| **Adjacency matrix** | V x V grid of 0/1 or weights | O(V²) | O(1) | O(V) |
| **Edge list** | Just a list of `(u, v, w)` | O(E) | O(E) | slow |
| Incidence matrix | Rows are vertices, columns are edges | O(V·E) | - | - |
| CSR / CSC | Compact arrays packing all adjacency lists back to back | O(V + E) | - | very fast and cache friendly |

- **Code:** `Graph` (adjacency list plus edge list) / `graph_init`, `graph_add_edge`, `graph_adjacency_matrix`.

### 8.3 Specialised graph structures (concept only)
| Name | One-line idea |
|---|---|
| Condensation graph | Shrink each strongly connected component to one vertex; the result is a DAG. |
| Block-cut tree | Tree of biconnected components and articulation points. |
| Bridge tree | Tree of 2-edge-connected components joined by bridges. |
| Residual graph / flow network | Used in max-flow: shows how much more can still be pushed along each edge. |
| Tree decomposition / SPQR tree | Break a graph into tree-like pieces to solve hard problems on "tree-like" graphs. |

---

## 9. Disjoint Set Union (Union-Find)

- **Idea:** Track **groups**. Two operations: `find(x)` = which group is x in? `union(a, b)` = merge their groups.
- **Real-life picture:** Friend circles: "are Ann and Raj in the same circle?"
- **How:** Each group is a tree; the root is the group's name. Two speed-ups:
  - **Union by size:** hang the smaller tree under the bigger one.
  - **Path compression:** when you find the root, point everyone you passed straight at it.
- **Cost:** nearly O(1) per operation (inverse-Ackermann).
- **Code:** `DSU` / `dsu_*`.

```mermaid
flowchart TD
    A([find x]):::s --> B{parent of x is x?}:::q
    B -- yes --> Y([x is the root]):::s
    B -- no --> C["parent of x = find of parent (compress)"]
    C --> Y2([return that root]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
```mermaid
flowchart TD
    A([union a, b]):::s --> B["ra = find a, rb = find b"]
    B --> C{ra == rb?}:::q
    C -- yes --> N([already together, return false]):::s
    C -- no --> D[Attach the smaller tree under the larger]
    D --> E[Add sizes, components minus 1]
    E --> Y([return true]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

**Variants**
| Name | One-line idea | Code |
|---|---|---|
| Union by rank / size | Keep trees shallow. | built into `DSU` |
| Path compression / halving / splitting | Flatten the tree while finding. | built into `DSU` |
| **Rollback DSU** | No path compression, but keeps a history so the last union can be **undone**. Used for offline dynamic connectivity. | `RollbackDSU` / `rdsu_*` |
| **Weighted DSU** | Stores "value[x] - value[root]" so you can answer "how far apart are a and b?". | `WeightedDSU` / `wdsu_*` |
| Persistent DSU | Every version stays queryable. | concept only |
| Parity DSU | Stores whether a node has the same or opposite "colour" as its root (bipartite checks). | concept only |

---

## 10. Spatial and Geometric Data Structures

Organise things by **position** so "what is near here?" is fast.

### 10.1 K-D tree
- **Idea:** A BST for points. Alternate the split axis: level 0 compares x, level 1 compares y, and so on.
- **Cost:** nearest neighbour about O(log n) on average.
- **Code:** `KdTree` / `kd_*`.

```mermaid
flowchart TD
    A([nearest to target]):::s --> B[Go down the near side first]
    B --> C[At each node, update the best point found]
    C --> D{Distance to the splitting line is less than best distance?}:::q
    D -- yes --> E[Also search the other side]
    D -- no --> F[Skip the other side]
    E --> G([best point]):::s
    F --> G
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 10.2 Quadtree
- **Idea:** Split a square into **4 equal quarters** whenever it holds too many points. Query a rectangle by visiting only quarters that overlap it.
- **Code:** `QuadTree` / `qt_*`.

```mermaid
flowchart TD
    A([insert point]):::s --> B{Point inside this square?}:::q
    B -- no --> X([reject]):::s
    B -- yes --> C{Not split and has room?}:::q
    C -- yes --> D[Store the point here]
    C -- no --> E{Already split?}:::q
    E -- no --> F[Split into 4 children and push stored points down]
    E -- yes --> G
    F --> G[Insert into the child that contains it]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 10.3 Others (concept only)
| Name | One-line idea |
|---|---|
| Octree | The 3-D version of a quadtree (8 children). |
| R-tree / R*-tree | Groups nearby rectangles in boxes inside boxes. Used in map databases. |
| BVH / AABB tree | A tree of bounding boxes used for fast collision and ray tests in games. |
| Point-region quadtree | A quadtree that splits at fixed halves of space. |
| Range tree / Interval tree | See [7.7](#77-range-query-structures). |

---

## 11. Probabilistic and Approximate Data Structures

They answer with **tiny memory**, in exchange for a **small, controlled error**. Great for huge data streams.

### 11.1 Bloom filter
- **Idea:** A bit array and `k` hash functions. Adding an item sets `k` bits. A lookup checks those `k` bits.
- **Answer:** "**Definitely not** in the set" or "**probably** in the set". There are **no false negatives**.
- **Real-life picture:** A bouncer with a rough guest list who never turns away a real guest but sometimes lets in a stranger.
- **Code:** `BloomFilter` / `bloom_*`.

```mermaid
flowchart TD
    A([mightContain x]):::s --> B[Compute the k hash positions of x]
    B --> C{All k bits are 1?}:::q
    C -- yes --> Y([probably yes]):::s
    C -- no --> N([definitely no]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 11.2 Counting Bloom filter
- **Idea:** Use small **counters** instead of bits, so you can **remove** items (subtract 1 on each position).
- **Code:** `CountingBloomFilter` / `cbloom_*`.

### 11.3 Count-Min Sketch
- **Idea:** A small grid of counters: `d` rows, each with its own hash. Add: bump one counter per row. Estimate: take the **minimum** across rows.
- **Answer:** an estimate that is **never too low** (it can be a bit too high).
- **Use it when:** Counting the most frequent items in a stream.
- **Code:** `CountMinSketch` / `cms_*`.

```mermaid
flowchart TD
    A([estimate x]):::s --> B["For each row r, read counter at (r, hash_r of x)"]
    B --> C([return the smallest of those d numbers]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
```

### 11.4 HyperLogLog
- **Idea:** Count **how many different items** you saw. Hash each item; the hash's **leading zeros** show how rare it is. Seeing a very rare pattern means you probably saw a lot of items. Many small registers are averaged.
- **Memory:** a few kilobytes for billions of items, about 1-2 percent error.
- **Code:** `HyperLogLog` / `hll_*`.

```mermaid
flowchart TD
    A([add x]):::s --> B["h = hash x"]
    B --> C["First p bits choose a register"]
    C --> D["Count leading zeros in the rest, plus 1 = rank"]
    D --> E["register = max of old value and rank"]
    E --> F([estimate = formula over all registers]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
```

### 11.5 MinHash
- **Idea:** Estimate how **similar two sets** are (Jaccard similarity = shared / total). For many hash functions, keep the smallest hash of each set. The fraction of equal minimums approximates the similarity.
- **Code:** `minHashSignature`, `minHashSimilarity` / `minhash_*`.

```mermaid
flowchart LR
    A["Set A"] --> SA["signature: min hash per hash function"]
    B["Set B"] --> SB["signature"]
    SA --> C{Compare position by position}
    SB --> C
    C --> D(["similarity = matching positions / total"])
```

### 11.6 Others (concept only)
| Name | One-line idea |
|---|---|
| Cuckoo filter | Like a Bloom filter but supports deletion; stores short fingerprints in a cuckoo hash table. |
| Quotient filter | Compact fingerprint table that is cache friendly and mergeable. |
| XOR filter / Ribbon filter | Static (read-only) filters that are smaller and faster than Bloom filters. |
| Count Sketch | Like Count-Min but uses signed counters, so errors cancel out. |
| SimHash | A fingerprint where similar documents get similar hashes. |
| Locality-sensitive hashing (LSH) | Hashes that make **similar** items land in the **same bucket**, for fast near-neighbour search. |

---

## 12. Caches, Buffers and Advanced Structures

### 12.1 LRU cache (Least Recently Used)
- **Idea:** A cache with a size limit. When full, throw away the item **unused for the longest time**.
- **How:** a **hash map** (instant lookup) plus a **doubly linked list** (order of use: newest at the front).
- **Cost:** get and put O(1).
- **Code:** `LRUCache` / `lru_*`.

```mermaid
flowchart TD
    A([get key]):::s --> B{In the map?}:::q
    B -- no --> N([return -1]):::s
    B -- yes --> C[Move that node to the front of the list]
    C --> Y([return its value]):::s
    P([put key, value]):::s --> Q{Key exists?}:::q
    Q -- yes --> R[Update the value and move to front]
    Q -- no --> T{Cache is full?}:::q
    T -- yes --> U[Remove the node at the back and its map entry]
    T -- no --> V
    U --> V[Insert the new node at the front and in the map]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 12.2 Already covered
| Name | Where |
|---|---|
| Circular / ring buffer | [1.4](#14-ring-buffer-circular-queue-with-fixed-size) |
| Gap buffer, Rope, Piece table | [2.3 to 2.5](#23-gap-buffer) |
| Persistent data structures | [5.6](#56-persistent-stack) |

### 12.3 Concept only
| Name | One-line idea |
|---|---|
| LFU cache | Evicts the item used the **fewest** times. |
| ARC cache | Adaptive: balances recency and frequency. |
| Cache-oblivious structures | Designed to be fast on any cache size without knowing it. |
| Functional / immutable data structures | Never modified; "updates" make new versions that share unchanged parts. |
| Succinct / compressed data structures | Stored in close to the theoretical minimum number of bits yet still queryable. |
| Lock-free / wait-free queues and stacks | Thread-safe using atomic operations instead of locks. |
| Bounded MPMC queue | A fixed-size queue for Multiple Producers and Multiple Consumers. |
| Skip graphs | Distributed version of skip lists. |

---
---

# PART II — ALGORITHMS

An **algorithm** is a step-by-step recipe for solving a problem.

---

## 13. Searching Algorithms

**Goal:** find where `x` is in a collection (or learn that it is missing).

### 13.1 Linear search
- **Idea:** Check every item from the start until you find it.
- **Cost:** O(n). Works on **unsorted** data.
- **Code:** `linearSearch` / `linear_search`.
- **Sentinel variant:** put the target at the very end so the loop needs no "end of array" check.

```mermaid
flowchart TD
    A([i = 0]):::s --> B{i < n?}:::q
    B -- no --> N([not found: -1]):::s
    B -- yes --> C{a at i == x?}:::q
    C -- yes --> Y([found at i]):::s
    C -- no --> D[i = i + 1] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 13.2 Binary search
- **Idea:** On a **sorted** array, look at the middle. If the target is smaller, discard the right half; if bigger, discard the left half. Repeat.
- **Real-life picture:** Looking up a word in a dictionary.
- **Cost:** O(log n). 1,000,000 items need only about 20 looks.
- **Code:** `binarySearch`, `binarySearchRecursive` / `binary_search`.

```mermaid
flowchart TD
    A([lo = 0, hi = n - 1]):::s --> B{lo <= hi?}:::q
    B -- no --> N([not found: -1]):::s
    B -- yes --> C["mid = lo + (hi - lo) / 2"]
    C --> D{a at mid == x?}:::q
    D -- yes --> Y([found at mid]):::s
    D -- no --> E{a at mid < x?}:::q
    E -- yes --> F["lo = mid + 1"] --> B
    E -- no --> G["hi = mid - 1"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
- **Remember:** write `lo + (hi - lo) / 2`, not `(lo + hi) / 2`, to avoid overflow. The loop condition is `lo <= hi`.

### 13.3 Other basic searches
| Algorithm | Idea | Cost | Code |
|---|---|---|---|
| **Ternary search** | On a **peak-shaped** (rise then fall) array, compare two probe points and discard a third of the range. | O(log n) | `ternarySearchMaxIndex` |
| **Jump search** | Jump ahead in blocks of size about sqrt(n) until you pass the target, then scan back inside that block. | O(sqrt n) | `jumpSearch` |
| **Interpolation search** | Guess the position from the value, like opening a phone book near "S" for "Smith". Best on evenly spread data. | O(log log n) average | `interpolationSearch` |
| **Exponential search** | Check positions 1, 2, 4, 8... until you pass the target, then binary search inside. Good when the size is unknown or the target is near the front. | O(log n) | `exponentialSearch` |
| **Fibonacci search** | Like binary search but splits using Fibonacci numbers; uses only addition and subtraction. | O(log n) | concept only |

```mermaid
flowchart TD
    A([exponential search]):::s --> B{a at 0 == x?}:::q
    B -- yes --> Y([found]):::s
    B -- no --> C["bound = 1"]
    C --> D{bound < n and a at bound < x?}:::q
    D -- yes --> E["bound = bound * 2"] --> D
    D -- no --> F["Binary search between bound/2 and min of bound, n-1"]
    F --> Z([result]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 13.4 Binary-search variations
| Variation | Idea | Code |
|---|---|---|
| **Lower bound** | First index whose value is >= x (insertion point). | `lowerBound` |
| **Upper bound** | First index whose value is > x. | `upperBound` |
| **First / last occurrence** | Leftmost / rightmost position of a repeated value. | `firstOccurrence`, `lastOccurrence` |
| **First true / last false** | If a yes/no test flips from false to true exactly once, binary search finds the flip. | `firstTrue` |
| **Rotated sorted array** | One half is always sorted; decide which half the target is in. | `searchRotated` |
| **Nearly sorted array** | Each item is at most one slot away: check `mid - 1`, `mid`, `mid + 1`. | concept only |
| **Unbounded / infinite array** | Use exponential search to find a range, then binary search. | `exponentialSearch` |
| **2-D matrix** | If rows and columns are sorted, start at a corner and step left or down. | `searchMatrix` |
| **Binary search on the answer** | Guess an answer, test whether it is feasible, and search the answer space. | `firstTrue`, `intSqrt` |
| **Parametric search / Parallel binary search / Fractional cascading** | Advanced offline techniques for many queries at once. See [Section 29](#29-advanced-algorithmic-techniques). | concept only |

**Lower and upper bound**
```mermaid
flowchart TD
    A([lo = 0, hi = n]):::s --> B{lo < hi?}:::q
    B -- no --> R(["return lo"]):::s
    B -- yes --> C["mid = lo + (hi - lo) / 2"]
    C --> D{"Lower bound: a at mid < x?<br/>Upper bound: a at mid <= x?"}:::q
    D -- yes --> E["lo = mid + 1"] --> B
    D -- no --> F["hi = mid"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

**Binary search on the answer** (example: integer square root)
```mermaid
flowchart TD
    A([Choose range lo..hi that contains the answer]):::s --> B{lo < hi?}:::q
    B -- no --> Z(["answer = lo"]):::s
    B -- yes --> C["mid = middle"]
    C --> D{"Is mid good enough?<br/>(for sqrt: mid * mid >= n)"}:::q
    D -- yes --> E["hi = mid"] --> B
    D -- no --> F["lo = mid + 1"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
- **Remember:** "smallest value that works" = lower-bound style on a yes/no test.

**Rotated sorted array** (example: 4 5 6 7 0 1 2)
```mermaid
flowchart TD
    A([lo, hi]):::s --> B{lo <= hi?}:::q
    B -- no --> N([not found]):::s
    B -- yes --> C["mid"]
    C --> D{a at mid == x?}:::q
    D -- yes --> Y([found]):::s
    D -- no --> E{"Left half sorted?<br/>a at lo <= a at mid"}:::q
    E -- yes --> F{x inside the left half?}:::q
    F -- yes --> G["hi = mid - 1"] --> B
    F -- no --> H["lo = mid + 1"] --> B
    E -- no --> I{x inside the right half?}:::q
    I -- yes --> H
    I -- no --> G
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 13.5 Selection and specialised searching
| Algorithm | Idea | Cost | Code |
|---|---|---|---|
| **Bitonic array search** | Binary search for the peak (where values stop rising), then search each side. | O(log n) | `bitonicPeak` |
| **Galloping search** | Another name for exponential search; used inside Timsort merges. | O(log n) | `exponentialSearch` |
| **Quickselect** | Like quicksort, but recurse into **one** side only to find the k-th smallest. | O(n) average | `quickselect` |
| **Randomized selection** | Quickselect with a random pivot, so no input is always bad. | O(n) expected | `quickselect` |
| **Median of medians** | Picks a guaranteed-good pivot, so quickselect is O(n) in the **worst** case. | O(n) | concept only |

```mermaid
flowchart TD
    A([k-th smallest, 0-based k]):::s --> B[Pick a pivot, partition: smaller left, larger right]
    B --> C{Pivot lands at index k?}:::q
    C -- yes --> Y([pivot is the answer]):::s
    C -- no --> D{k less than pivot index?}:::q
    D -- yes --> E[Repeat on the left part] --> B
    D -- no --> F[Repeat on the right part with the same k] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

---

## 14. Sorting Algorithms

**Goal:** put items in order.

### 14.1 Sorting concepts
| Term | Meaning |
|---|---|
| **Stable** | Equal items keep their original relative order (matters when sorting by one column, then another). |
| **In-place** | Uses O(1) extra memory. |
| **Adaptive** | Faster when the input is already nearly sorted. |
| **Internal / external** | Fits in memory / too big for memory, uses disk. |
| **Comparison lower bound** | Any sort that only compares items needs at least about `n log n` comparisons. Counting-type sorts avoid comparing, so they can beat it. |
| **Custom comparator** | You provide the "which comes first?" rule (e.g. sort words by length, then alphabetically). Code: `sortStringsByLength`. |

### 14.2 Cheat table (all coded unless marked)
| Sort | Best | Average | Worst | Extra space | Stable | Idea in one line |
|---|---|---|---|---|---|---|
| Bubble | n | n² | n² | 1 | yes | Swap neighbours that are out of order; big values "bubble" up. |
| Selection | n² | n² | n² | 1 | no | Repeatedly pick the smallest of the rest. |
| Insertion | n | n² | n² | 1 | yes | Insert each item into the sorted left part (like sorting cards in hand). |
| Gnome | n | n² | n² | 1 | yes | Walk forward; if out of order, swap and step back. |
| Comb | n log n | n²/2^p | n² | 1 | no | Bubble sort with a shrinking gap that kills "turtles". |
| Cocktail shaker | n | n² | n² | 1 | yes | Bubble sort in both directions. |
| Shell | n log n | depends on gaps | n² | 1 | no | Insertion sort on items far apart first, then closer. |
| Cycle | n² | n² | n² | 1 | no | Places each item directly into its final slot; minimises writes. |
| **Merge** | n log n | n log n | n log n | n | yes | Split in half, sort each, merge. |
| **Quick** | n log n | n log n | n² | log n | no | Pick a pivot, partition, sort each side. |
| **Heap** | n log n | n log n | n log n | 1 | no | Build a max-heap, repeatedly move the max to the end. |
| Tree sort | n log n | n log n | n² | n | depends | Insert into a BST, read inorder. |
| Introsort | n log n | n log n | n log n | log n | no | Quicksort that switches to heapsort if recursion goes too deep. |
| Counting | n + k | n + k | n + k | k | yes | Count how many of each value, then rebuild. |
| Radix | d(n + k) | d(n + k) | d(n + k) | n + k | yes | Sort by each digit using a stable sort. |
| Bucket | n + k | n + k | n² | n | yes | Spread into buckets by value range, sort each. |
| Pigeonhole | n + range | n + range | n + range | range | yes | One hole per value; drop items in and read back. |
| Bitonic | n log² n | n log² n | n log² n | 1 | no | A sorting network; parallel friendly. Needs a power-of-two size. |
| Timsort, Smoothsort, Patience, Flash | | | | | | Concept only: Timsort = merge sort + insertion sort on natural runs (Python, Java objects). Smoothsort = adaptive heapsort. Patience sort = card piles (also gives LIS length). Flash sort = distribution sort. |

### 14.3 Elementary sorts

#### Bubble sort
```mermaid
flowchart TD
    A([repeat n - 1 passes]):::s --> B[Compare each neighbouring pair]
    B --> C{Left is bigger than right?}:::q
    C -- yes --> D[Swap them]
    C -- no --> E
    D --> E{Reached the end of the pass?}:::q
    E -- no --> B
    E -- yes --> F{Any swap happened this pass?}:::q
    F -- yes --> A
    F -- no --> G([sorted, stop early]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
Example pass on `5 1 4`: compare 5,1 swap, then 5,4 swap, giving `1 4 5`.

#### Selection sort
```mermaid
flowchart TD
    A([i = 0]):::s --> B{i < n - 1?}:::q
    B -- no --> Z([sorted]):::s
    B -- yes --> C["Find the smallest in positions i to n-1"]
    C --> D["Swap it with position i"]
    D --> E["i = i + 1"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Insertion sort
```mermaid
flowchart TD
    A([i = 1]):::s --> B{i < n?}:::q
    B -- no --> Z([sorted]):::s
    B -- yes --> C["key = a at i, j = i - 1"]
    C --> D{j >= 0 and a at j > key?}:::q
    D -- yes --> E["Shift a at j one slot right, j = j - 1"] --> D
    D -- no --> F["Put key at j + 1"]
    F --> G["i = i + 1"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
- **Remember:** best for small or nearly sorted data.

#### Gnome, comb, cocktail, shell, cycle (short)
| Sort | Mini-flowchart in words |
|---|---|
| Gnome | At position i: if `a[i-1] <= a[i]` move forward, else swap and move back one. |
| Comb | `gap = n`. Loop: `gap = gap / 1.3`; compare items `gap` apart and swap if needed; stop when `gap = 1` and no swaps. |
| Cocktail | Bubble pass left to right, then right to left; shrink both ends. |
| Shell | For each gap in n/2, n/4 ... 1: do insertion sort on items `gap` apart. |
| Cycle | For each start: count how many items are smaller to find its true position, put it there, continue the cycle with the displaced item. |

### 14.4 Efficient comparison sorts

#### Merge sort
- **Idea:** Divide and conquer: split, sort halves, **merge** two sorted halves.
- **Cost:** O(n log n) always; needs extra O(n) space; stable.
- **Code:** `mergeSort` / `merge_sort`.

```mermaid
flowchart TD
    A([mergeSort a]):::s --> B{Length <= 1?}:::q
    B -- yes --> Z([already sorted]):::s
    B -- no --> C[Split into left half and right half]
    C --> D[mergeSort left]
    C --> E[mergeSort right]
    D --> F[Merge: repeatedly take the smaller front item]
    E --> F
    F --> Z2([sorted]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

**Merge step**
```mermaid
flowchart TD
    A([i at left start, j at right start]):::s --> B{Both sides have items?}:::q
    B -- yes --> C{left at i <= right at j?}:::q
    C -- yes --> D[Copy left item, i + 1] --> B
    C -- no --> E[Copy right item, j + 1] --> B
    B -- no --> F[Copy whatever remains] --> G([merged]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Quick sort
- **Idea:** Pick a **pivot**, move smaller items to its left and bigger to its right, then sort both sides.
- **Cost:** O(n log n) average; O(n²) if pivots are consistently bad (use a random pivot).
- **Code:** `quickSort` / `quick_sort`.

```mermaid
flowchart TD
    A([quickSort lo..hi]):::s --> B{lo >= hi?}:::q
    B -- yes --> Z([done]):::s
    B -- no --> C[Choose a pivot]
    C --> D[Partition: smaller than pivot left, larger right]
    D --> E["p = final pivot position"]
    E --> F["quickSort lo..p-1"]
    E --> G["quickSort p+1..hi"]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Heap sort
- **Idea:** Turn the array into a max-heap (O(n)). Swap the root (the max) to the end, shrink the heap, sift down. Repeat.
- **Code:** `heapSort` / `heap_sort`.

```mermaid
flowchart TD
    A([build max-heap in place]):::s --> B{Heap size > 1?}:::q
    B -- no --> Z([sorted]):::s
    B -- yes --> C[Swap root with the last heap item]
    C --> D[Heap size - 1]
    D --> E[Sift the new root down] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Tree sort and Introsort
| Sort | Idea |
|---|---|
| Tree sort | Insert all items into a BST (counting duplicates), then read the tree in order. |
| Introsort | Start with quicksort. If recursion depth passes `2 log n`, switch to heapsort. Tiny pieces use insertion sort. Used by C++ `std::sort`. |

### 14.5 Non-comparison sorts

#### Counting sort
- **Idea:** For small integer values: count each value, then write them out in order.
- **Code:** `countingSort` / `counting_sort`.

```mermaid
flowchart TD
    A([values from 0 to max]):::s --> B["count[v] = how many times v appears"]
    B --> C["Walk v from 0 to max"]
    C --> D["Write v exactly count[v] times to the output"]
    D --> Z([sorted]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
```

#### Radix sort
- **Idea:** Sort by the **least significant digit** first, then the next digit, and so on. Each pass is a stable counting sort.
- **Code:** `radixSort` / `radix_sort`.

```mermaid
flowchart TD
    A([exp = 1]):::s --> B{max / exp > 0?}:::q
    B -- no --> Z([sorted]):::s
    B -- yes --> C["Stable counting sort by digit = (value / exp) mod 10"]
    C --> D["exp = exp * 10"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
Example: `170 45 75 90` sorts by ones, tens, then hundreds.

#### Bucket and pigeonhole sort
| Sort | Idea |
|---|---|
| Bucket | For numbers in [0, 1): make `n` buckets, drop each number in bucket `floor(n * x)`, sort each small bucket, join. |
| Pigeonhole | One "hole" for every possible value in the range [min, max]; drop each item into its hole and read the holes in order. |

### 14.6 Specialised sorting
| Name | Idea |
|---|---|
| **K-way merge** | Merge `k` sorted lists using a min-heap of the current front items. See [Section 23](#23-heap-and-priority-queue-algorithms). |
| **Topological sort** | Order tasks so each comes after its prerequisites. See [Section 21](#21-graph-algorithms). |
| **Bitonic sort** | A sorting network: build a "rise then fall" sequence, then merge it with fixed compare-swap steps. Code: `bitonicSort`. |
| External merge sort, Odd-even merge sort, Sorting networks, Tournament-tree sort | Concept only: sort files bigger than memory by merging sorted chunks; fixed compare-swap circuits that suit hardware; tournament trees pick winners round by round. |

---

## 15. Array and Sequence Algorithms

Small, powerful tricks on arrays.

### 15.1 Reverse in place and two pointers
- **Idea:** Put one pointer at each end and move them towards each other.
- **Code:** `reverseInPlace`, `twoSumSorted`.

```mermaid
flowchart TD
    A(["l = 0, r = n - 1"]):::s --> B{l < r?}:::q
    B -- no --> Z([done]):::s
    B -- yes --> C["Swap a at l with a at r"]
    C --> D["l + 1, r - 1"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

**Two sum on a sorted array**
```mermaid
flowchart TD
    A(["l = 0, r = n - 1"]):::s --> B{l < r?}:::q
    B -- no --> N([no pair]):::s
    B -- yes --> C["s = a at l + a at r"]
    C --> D{s == target?}:::q
    D -- yes --> Y([found the pair]):::s
    D -- no --> E{s < target?}:::q
    E -- yes --> F["l + 1 (need a bigger sum)"] --> B
    E -- no --> G["r - 1 (need a smaller sum)"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 15.2 Partitioning and the Dutch National Flag
- **Idea:** Sort an array of 0s, 1s and 2s in one pass with three regions: `[0s][1s][unknown][2s]`.
- **Cost:** O(n) time, O(1) space.
- **Code:** `dutchFlag`, `partitionBy`.

```mermaid
flowchart TD
    A(["low = 0, mid = 0, high = n - 1"]):::s --> B{mid <= high?}:::q
    B -- no --> Z([sorted]):::s
    B -- yes --> C{a at mid is?}:::q
    C -- 0 --> D["swap low and mid; low + 1; mid + 1"] --> B
    C -- 1 --> E["mid + 1"] --> B
    C -- 2 --> F["swap mid and high; high - 1"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 15.3 Cyclic sort and first missing positive
- **Idea:** If values are 1..n, value `v` belongs at index `v - 1`. Swap each item to its home. Anything not at home reveals a **missing** or **duplicate** number.
- **Cost:** O(n) time, O(1) space.
- **Code:** `cyclicSort`, `firstMissingPositive`.

```mermaid
flowchart TD
    A([i = 0]):::s --> B{i < n?}:::q
    B -- no --> Z([sorted]):::s
    B -- yes --> C["home = a at i - 1"]
    C --> D{"a at i is in 1..n and a at home != a at i?"}:::q
    D -- yes --> E["Swap a at i with a at home"] --> D
    D -- no --> F["i + 1"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
First missing positive: after this, the first index `i` where `a[i] != i + 1` gives the answer `i + 1`.

### 15.4 Prefix sum, suffix sum, prefix XOR
- **Idea:** Precompute running totals. Then any range sum is `prefix[r+1] - prefix[l]`: **O(1)** per query after O(n) set-up.
- **Code:** `prefixSum`, `rangeSum`, `prefixXor`.

```mermaid
flowchart LR
    A["a: 2 4 6 8"] --> B["prefix: 0 2 6 12 20"]
    B --> C["sum of positions 1..3 = prefix[4] - prefix[1] = 20 - 2 = 18"]
```
- **Suffix sum** is the same, built from the right.
- **Prefix XOR:** `XOR(l..r) = px[r+1] XOR px[l]`, because XOR cancels itself.

### 15.5 Difference array (range updates)
- **Idea:** To "add v to every item in l..r", change just two cells: `d[l] += v` and `d[r+1] -= v`. A final prefix sum rebuilds the array.
- **Cost:** each update O(1); rebuild O(n).
- **Code:** `applyRangeUpdates` / `apply_range_updates`.

```mermaid
flowchart TD
    A([for each update l, r, v]):::s --> B["d at l += v"]
    B --> C["d at r + 1 -= v"]
    C --> D{more updates?}:::q
    D -- yes --> A
    D -- no --> E["Prefix-sum d to get the final array"]
    E --> Z([done]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 15.6 2-D prefix sum and 2-D difference array
- **Idea:** `P[r][c]` = sum of the whole rectangle from the top-left to `(r, c)`. Any rectangle sum uses inclusion-exclusion:
  `sum = P[r2][c2] - P[r1-1][c2] - P[r2][c1-1] + P[r1-1][c1-1]`.
- **Code:** `prefixSum2D`, `rectSum`.
- The **2-D difference array** does four corner updates for a rectangle add.

### 15.7 Kadane's algorithm (maximum subarray)
- **Idea:** At each item decide: extend the current run, or start fresh here? Keep the best run seen.
- **Cost:** O(n).
- **Code:** `kadane`.

```mermaid
flowchart TD
    A(["best = first item, cur = first item"]):::s --> B[Next item x]
    B --> C["cur = max of x, cur + x"]
    C --> D["best = max of best, cur"]
    D --> E{more items?}:::q
    E -- yes --> B
    E -- no --> Z([return best]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
Example: `-2 1 -3 4 -1 2 1 -5 4` gives `6` (the run `4 -1 2 1`).

### 15.8 Coordinate compression
- **Idea:** Replace huge values with their **rank** (0, 1, 2...) when only the order matters.
- **Code:** `compress`.

```mermaid
flowchart LR
    A["100 5 20 100"] --> B["sort and remove duplicates: 5 20 100"] --> C["replace each by its position: 2 0 1 2"]
```

### 15.9 Merging, sweep line, other techniques
| Technique | Idea | Code |
|---|---|---|
| **Merge two sorted arrays** | Two pointers, take the smaller front each time. | `mergeSorted` |
| **Sweep line** | Turn intervals into start (+1) and end (-1) events, sort them, and sweep. Gives the max overlap (rooms, platforms needed). | `maxOverlap` |
| **Running aggregates** | Maintain sum, min, max, or count as you scan. | - |
| **Sorting plus scanning / two pointers** | Sort first, then one linear pass solves it. | - |
| **Meet in the middle** | Split a 2^n search into two 2^(n/2) halves and combine. | concept only |
| **Array traversal and transformation** | map / filter / reduce style passes. | - |

```mermaid
flowchart TD
    A([intervals]):::s --> B["Make events: start gives +1, end gives -1"]
    B --> C["Sort events by time (ends before starts at a tie)"]
    C --> D["Walk the events, keep a running count"]
    D --> E([answer = highest count seen]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
```

---

## 16. Recursion and Divide-and-Conquer

**Recursion:** a function that calls itself on a smaller version of the problem. It needs a **base case** (when to stop).

```mermaid
flowchart TD
    A([solve n]):::s --> B{Base case? e.g. n <= 1}:::q
    B -- yes --> C([return the known answer]):::s
    B -- no --> D[Break into smaller problems]
    D --> E[Call solve on each smaller problem]
    E --> F[Combine their answers]
    F --> G([return the result]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 16.1 Forms of recursion
| Form | Meaning | Example |
|---|---|---|
| Linear | One recursive call each time | factorial: `n * f(n-1)` |
| Binary | Two calls each time | Fibonacci: `f(n-1) + f(n-2)` |
| Tail | The recursive call is the very last action (can become a loop) | sum with accumulator |
| Mutual | A calls B and B calls A | is_even / is_odd |
| Tree | Calls branch like a tree | tree traversals, subsets |
| Nested | An argument is itself a recursive call | Ackermann function |
| Backtracking | Try a choice, recurse, undo it | [Section 17](#17-backtracking-and-search-algorithms) |
| Memoized | Remember answers to avoid repeat work | [Section 19](#19-dynamic-programming-dp) |
| Tree traversal | Visit node, recurse on children | [7.2](#72-binary-tree-traversals-visit-every-node) |

### 16.2 Divide and conquer
Three steps: **Divide** the problem, **Conquer** each part, **Combine** answers.

| Algorithm | Divide | Combine | Where |
|---|---|---|---|
| Binary search | Half the range | Nothing | [13.2](#132-binary-search) |
| Merge sort | Halves | Merge | [14.4](#144-efficient-comparison-sorts) |
| Quick sort | Around a pivot | Nothing | [14.4](#144-efficient-comparison-sorts) |
| **Closest pair of points** | Split points by x | Check the strip near the split | [Section 26](#26-computational-geometry) |
| **FFT** | Split coefficients into even and odd | Butterfly combine | [Section 25](#25-mathematical-and-number-theoretic-algorithms) |
| Strassen matrix multiplication | 2x2 blocks with 7 multiplications instead of 8 | Add blocks | concept only |
| Karatsuba multiplication | Split big numbers, 3 multiplications instead of 4 | Shift and add | concept only |
| D&C DP optimisation, CDQ divide and conquer, D&C convex hull | Use the structure of the problem to solve halves independently | Merge | concept only |

---

## 17. Backtracking and Search Algorithms

- **Idea:** Build a solution one **choice** at a time. If a choice leads to a dead end, **undo** it (backtrack) and try the next.
- **Real-life picture:** Exploring a maze: at every fork pick a path; at a dead end walk back to the last fork.
- **Pattern:** **choose, explore, un-choose.**
- **Cost:** often exponential, so **pruning** (stopping early when a path cannot work) is essential.

```mermaid
flowchart TD
    A([solve state]):::s --> B{Is this a complete solution?}:::q
    B -- yes --> C[Record the solution]
    B -- no --> D[For each possible choice]
    D --> E{Is the choice valid? prune if not}:::q
    E -- no --> D
    E -- yes --> F[Make the choice]
    F --> G["solve the new state"]
    G --> H[Undo the choice]
    H --> D
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 17.1 Subsets, permutations, combinations
| Problem | Count for n items | Idea | Code |
|---|---|---|---|
| Subsets | 2ⁿ | For each item: include it or skip it | `subsets` |
| Permutations | n! | Pick any unused item for each position | `permutations` |
| Combinations (n choose k) | C(n, k) | Pick items in increasing order so no repeats | `combinations` |
| Combination sum | varies | Pick candidates (reuse allowed) until the sum matches; prune when over | `combinationSum` |
| Subset sum search | varies | Include or exclude each item, prune when the sum is too big | see also DP |

```mermaid
flowchart TD
    A([subsets i, current]):::s --> B{i == n?}:::q
    B -- yes --> C[Save a copy of current]
    B -- no --> D[Skip item i: go to i+1]
    D --> E[Add item i to current]
    E --> F[Go to i+1]
    F --> G[Remove item i from current]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
**Subsequences** (keep order, may skip items) are generated the same way as subsets.

### 17.2 N-Queens
- **Goal:** Place `n` queens on an n x n board so none attack each other (not in the same row, column or diagonal).
- **Idea:** Place one queen per row; for each column check it is safe; recurse; undo.
- **Check:** use three sets: used columns, used `row - col` diagonals, used `row + col` diagonals.
- **Answers:** n=6 gives 4 solutions; n=8 gives 92.
- **Code:** `nQueens`, `nQueensOne`.

```mermaid
flowchart TD
    A([place row r]):::s --> B{r == n?}:::q
    B -- yes --> C[Count or record the solution]
    B -- no --> D[Try each column c]
    D --> E{Column c and both diagonals free?}:::q
    E -- no --> D
    E -- yes --> F[Place the queen, mark column and diagonals]
    F --> G["place row r + 1"]
    G --> H[Remove the queen, unmark]
    H --> D
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 17.3 Sudoku solver
- **Idea:** Find the next empty cell, try digits 1 to 9 that fit the row, column and 3x3 box, recurse. If stuck, undo.
- **Code:** `solveSudoku`.

```mermaid
flowchart TD
    A([find an empty cell]):::s --> B{None left?}:::q
    B -- yes --> Y([solved]):::s
    B -- no --> C[For digit d = 1 to 9]
    C --> D{d fits row, column and box?}:::q
    D -- no --> C
    D -- yes --> E[Write d]
    E --> F{Solve the rest succeeds?}:::q
    F -- yes --> Y
    F -- no --> G[Erase d] --> C
    C -- all digits tried --> N([return false: backtrack]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 17.4 Rat in a maze, word search, knight's tour
| Problem | Idea | Code |
|---|---|---|
| **Rat in a maze** | From (0,0) to the bottom-right corner moving Down/Left/Right/Up on open cells; mark visited, recurse, unmark. | `ratInMaze` |
| **Word search** | From each cell, match the next letter in 4 directions; mark the cell used while exploring. | `wordSearch` |
| **Knight's tour** | Move a knight so it visits every square once. Try moves; undo if stuck. (Warnsdorff's rule: try squares with fewest onward moves first.) | `knightsTour` |

```mermaid
flowchart TD
    A([at cell r, c with word index i]):::s --> B{i == word length?}:::q
    B -- yes --> Y([found]):::s
    B -- no --> C{Out of board or letter differs or used?}:::q
    C -- yes --> N([dead end]):::s
    C -- no --> D[Mark the cell used]
    D --> E[Try up, down, left, right with i + 1]
    E --> F[Unmark the cell]
    F --> G([any direction worked?]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 17.5 Generate Parentheses and palindrome partitioning
| Problem | Idea | Code |
|---|---|---|
| **Generate Parentheses** | Add `(` if you have opens left; add `)` only if closes < opens. | `generateParentheses` |
| **Palindrome partitioning** | Cut the string at each prefix that is a palindrome; recurse on the rest. | `palindromePartitions` |

```mermaid
flowchart TD
    A([build string s, open count, close count]):::s --> B{Length == 2n?}:::q
    B -- yes --> C[Save s]
    B -- no --> D{open < n?}:::q
    D -- yes --> E["add ( and recurse"]
    D -- no --> F
    E --> F{close < open?}:::q
    F -- yes --> G["add ) and recurse"]
    F -- no --> H([return]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 17.6 Graph colouring and Hamiltonian path
| Problem | Idea | Code |
|---|---|---|
| **Graph colouring (m colours)** | Colour vertices one by one; a colour is allowed if no neighbour has it. | `graphColoring` |
| **Hamiltonian path** | Extend a path by an unvisited neighbour; backtrack when stuck. | `hamiltonianPath` |

### 17.7 Search-technique concepts
| Name | One-line idea |
|---|---|
| **Pruning** | Cut off branches that cannot lead to a valid or better answer. |
| **Constraint-satisfaction search** | Variables with allowed values and rules (Sudoku is one). |
| **Constraint propagation** | After a choice, shrink the options of other variables (if a cell must be 5, remove 5 from its row). |
| **Branch and bound** | Like backtracking for **optimisation**: track the best answer so far and skip branches whose best possible result is worse. |

---

## 18. Greedy Algorithms

- **Idea:** At every step take the **best-looking choice right now** and never reconsider.
- **Works when:** a local best choice leads to a global best (proved by an **exchange argument**: swapping any optimal solution's choice for the greedy one does not make it worse).
- **Warning:** greedy fails on many problems (e.g. coins `{1, 3, 4}` for amount 6: greedy gives 4+1+1, but 3+3 is better; use DP).

```mermaid
flowchart TD
    A([sort or prioritise the choices]):::s --> B[Take the best remaining choice]
    B --> C{Does it fit the rules?}:::q
    C -- yes --> D[Keep it]
    C -- no --> E[Skip it]
    D --> F{More choices?}:::q
    E --> F
    F -- yes --> B
    F -- no --> G([done]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 18.1 Activity selection / interval scheduling
- **Goal:** pick the maximum number of non-overlapping activities.
- **Greedy rule:** always pick the activity that **finishes earliest**.
- **Code:** `activitySelection`, `eraseOverlapIntervals`.

```mermaid
flowchart TD
    A([sort activities by end time]):::s --> B["lastEnd = very small"]
    B --> C[Next activity]
    C --> D{start >= lastEnd?}:::q
    D -- yes --> E["Take it; lastEnd = its end; count + 1"]
    D -- no --> F[Skip]
    E --> G{more?}:::q
    F --> G
    G -- yes --> C
    G -- no --> Z([count]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
- **Erase overlap intervals** = total - activitySelection result.
- **Interval partitioning / Meeting rooms:** the minimum number of rooms equals the maximum overlap (sweep line, or a min-heap of end times). Code: `meetingRooms`, `minPlatforms`.

### 18.2 Fractional knapsack
- **Goal:** fill a bag with weight limit, taking **fractions** of items for maximum value.
- **Greedy rule:** best **value per kilogram** first.
- **Code:** `fractionalKnapsack`.

```mermaid
flowchart TD
    A([sort items by value / weight, highest first]):::s --> B[Next item]
    B --> C{Whole item fits?}:::q
    C -- yes --> D[Take all of it, reduce remaining capacity]
    C -- no --> E[Take the fraction that fits, then stop]
    D --> F{Capacity left and items left?}:::q
    F -- yes --> B
    F -- no --> Z([total value]):::s
    E --> Z
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 18.3 Job sequencing with deadlines
- **Goal:** each job takes 1 time unit, has a deadline and a profit; maximise profit.
- **Greedy rule:** highest profit first, put it in the **latest free slot** before its deadline.
- **Code:** `jobSequencing`.

### 18.4 Huffman coding
- **Goal:** compress text. Frequent letters get **short bit codes**, rare ones get long codes. No code is the start of another (prefix-free).
- **Greedy rule:** repeatedly merge the two **least frequent** nodes using a min-heap.
- **Code:** `huffman`.

```mermaid
flowchart TD
    A([count frequency of each character]):::s --> B[Put each as a leaf in a min-heap]
    B --> C{Heap has more than 1 node?}:::q
    C -- yes --> D[Pop the two smallest]
    D --> E[Make a parent with frequency = sum]
    E --> F[Push the parent back] --> C
    C -- no --> G["Walk the tree: left = 0, right = 1"]
    G --> Z([each leaf's path is its code]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
Example: `aaaabbc` has a:4, b:2, c:1. Merge c+b = 3, then 3+a = 7. Codes: a=`0`, b=`11`, c=`10` give 10 bits in total.

### 18.5 Optimal merge pattern
- **Goal:** merge files of given sizes with the least total cost (merging sizes x and y costs x + y).
- **Greedy rule:** always merge the **two smallest**. (Same heap trick as Huffman.)
- **Code:** `optimalMerge`. Example `2 3 4 5` costs `5 + 9 + 14 = 28`.

### 18.6 Gas Station and Jump Game
| Problem | Greedy idea | Code |
|---|---|---|
| **Gas Station** | If the tank goes negative at station `i`, no start between the previous start and `i` can work, so restart at `i + 1`. If total gas >= total cost, a start exists. | `gasStation` |
| **Jump Game** | Track the **farthest** index you can reach. If you are ever at an index beyond it, you are stuck. | `canJump` |

```mermaid
flowchart TD
    A(["farthest = 0"]):::s --> B[For each index i]
    B --> C{i > farthest?}:::q
    C -- yes --> N([cannot reach the end]):::s
    C -- no --> D["farthest = max of farthest, i + a at i"]
    D --> E{farthest >= last index?}:::q
    E -- yes --> Y([can reach]):::s
    E -- no --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 18.7 Minimum platforms, arrows to burst balloons, meeting rooms, task scheduler
| Problem | Greedy idea | Code |
|---|---|---|
| **Minimum platforms** | Sort arrivals and departures separately; walk both: arrival means +1 train, departure means -1. Keep the peak. | `minPlatforms` |
| **Minimum arrows (balloons)** | Sort by end. Shoot at the first balloon's end; skip every balloon that starts before it; shoot again at the next. | `minArrows` |
| **Meeting rooms** | Sort by start; use a min-heap of end times; reuse a room if the earliest end has passed. | `meetingRooms` |
| **Task scheduler (cooldown n)** | The most frequent task sets the frame: `(maxCount - 1) * (n + 1) + (number of tasks tied at max)`; never less than the number of tasks. | `taskScheduler` |

### 18.8 Coins (greedy) and greedy graph colouring
| Problem | Idea | Code |
|---|---|---|
| **Greedy coins** | Take the largest coin that fits, repeat. Correct for coin systems like 25, 10, 5, 1 (41 is 25 + 10 + 5 + 1 = 4 coins). Wrong for arbitrary coins. | `greedyCoins` |
| **Greedy graph colouring** | Colour each vertex with the smallest colour not used by its neighbours. Not always optimal, but always valid. | `greedyColoring` |

### 18.9 Greedy graph algorithms
**Kruskal**, **Prim** (minimum spanning trees) and **Dijkstra** (shortest paths) are greedy. They appear in [Section 21](#21-graph-algorithms).

### 18.10 Theory notes
| Name | One-line idea |
|---|---|
| Exchange-argument proof | Show any optimal answer can be changed, step by step, to match the greedy answer without getting worse. |
| Matroid greedy | A mathematical structure for which greedy is **guaranteed** optimal (spanning trees form one). |

---
---

## 19. Dynamic Programming (DP)

- **Idea:** If a problem breaks into **overlapping smaller problems**, solve each small problem **once**, remember the answer, and reuse it.
- **Real-life picture:** Writing intermediate results in a notebook instead of recomputing them.
- **Use it when:** (1) the answer can be built from answers to smaller versions, and (2) the same smaller versions come up again and again.

### 19.1 The recipe (use it for every DP problem)
1. **State:** what do I need to know to describe a sub-problem? (e.g. `dp[i]` = best answer using the first `i` items.)
2. **Transition:** how does a state follow from smaller states?
3. **Base case:** the smallest states with known answers.
4. **Order:** compute small states first (bottom-up), or recurse and cache (top-down).
5. **Answer:** which state holds the final answer?

```mermaid
flowchart TD
    A([Problem]):::s --> B[1 Define the state dp of ...]
    B --> C[2 Write the transition from smaller states]
    C --> D[3 Set the base cases]
    D --> E{Style?}:::q
    E -- Top-down --> F["Recursion + memo (cache)"]
    E -- Bottom-up --> G["Loops filling a table"]
    F --> H[5 Read the answer]
    G --> H
    H --> I{Only need the last row or two?}:::q
    I -- yes --> J[Space optimisation: keep a rolling array]
    I -- no --> Z([done]):::s
    J --> Z
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

| Term | Meaning |
|---|---|
| **Memoization / top-down** | Write the recursion, store each result in a map or array the first time, return the stored value afterwards. |
| **Tabulation / bottom-up** | Fill a table from the base cases upwards with loops. |
| **Space optimisation / rolling array** | If `dp[i]` depends only on `dp[i-1]`, keep two variables or one row instead of the whole table. |

**Fibonacci: the classic**
```mermaid
flowchart TD
    A([fib n]):::s --> B{n <= 1?}:::q
    B -- yes --> C([return n]):::s
    B -- no --> D{n in memo?}:::q
    D -- yes --> E([return memo n]):::s
    D -- no --> F["memo n = fib n-1 + fib n-2"]
    F --> G([return memo n]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
Without memo it is O(2ⁿ); with memo it is **O(n)**. Code: `fibMemo`, `fibTab` / `fib_memo`, `fib_tab`.

### 19.2 One-dimensional DP
| Problem | State and transition | Code |
|---|---|---|
| **Climbing stairs** (1 or 2 steps) | `ways[i] = ways[i-1] + ways[i-2]` (5 stairs gives 8) | `climbStairs` |
| **House Robber** (no two neighbours) | `best[i] = max(best[i-1], best[i-2] + a[i])` (`2 7 9 3 1` gives 12) | `houseRobber` |
| **Min cost climbing stairs** | `c[i] = cost[i] + min(c[i-1], c[i-2])` | `minCostClimbingStairs` |
| **Decode ways** (`"226"` is 3) | one digit valid adds `dp[i-1]`; two digits in 10..26 adds `dp[i-2]` | `decodeWays` |
| **Maximum product subarray** | Track both the max and min product ending here (a negative flips them) | `maxProductSubarray` |
| **Maximum subarray** | Kadane's algorithm: `cur = max(x, cur + x)` | `kadane` ([15.7](#157-kadanes-algorithm-maximum-subarray)) |

```mermaid
flowchart TD
    A(["prev2 = 0, prev1 = 0"]):::s --> B[For each house value x]
    B --> C["take = prev2 + x"]
    C --> D["best = max of prev1, take"]
    D --> E["prev2 = prev1, prev1 = best"]
    E --> F{more houses?}:::q
    F -- yes --> B
    F -- no --> Z([return prev1]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 19.3 Grid DP
| Problem | State and transition | Code |
|---|---|---|
| **Unique paths** (right/down only) | `p[r][c] = p[r-1][c] + p[r][c-1]` (3x7 gives 28) | `uniquePaths` |
| **With obstacles** | Same, but a blocked cell has 0 paths | `uniquePathsWithObstacles` |
| **Minimum path sum** | `m[r][c] = grid[r][c] + min(m[r-1][c], m[r][c-1])` | `minPathSum` |
| **Min falling path sum** | `m[r][c] = grid[r][c] + min of the three cells above` | `minFallingPathSum` |

```mermaid
flowchart TD
    A([Fill the first row and column]):::s --> B[For each remaining cell r, c]
    B --> C{Blocked?}:::q
    C -- yes --> D["paths = 0"]
    C -- no --> E["paths = from above + from left"]
    D --> F{more cells?}:::q
    E --> F
    F -- yes --> B
    F -- no --> Z([answer at bottom-right]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 19.4 Knapsack family
**0/1 Knapsack:** each item can be taken **once** or not at all. Maximise value within weight limit `W`.
- **State:** `dp[w]` = best value with capacity `w`.
- **Transition:** for each item, loop `w` **downwards** from `W` to `weight`: `dp[w] = max(dp[w], dp[w - weight] + value)`.
- **Why downwards?** So an item is not used twice.
- **Code:** `knapsack01` (`weights 10 20 30`, `values 60 100 120`, `W = 50` gives 220).

```mermaid
flowchart TD
    A(["dp array of size W+1, all 0"]):::s --> B[For each item]
    B --> C["For w from W down to item weight"]
    C --> D["dp w = max of dp w, dp w - weight + value"]
    D --> E{more w?}:::q
    E -- yes --> C
    E -- no --> F{more items?}:::q
    F -- yes --> B
    F -- no --> Z([answer dp W]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

| Problem | Idea | Code |
|---|---|---|
| **Unbounded knapsack** | Items can be reused: loop `w` **upwards**. | `unboundedKnapsack` |
| **Bounded / multiple knapsack** | Each item has a limited count: treat copies as separate items (or use binary splitting). | concept only |
| **Subset sum** | `dp[s]` = can some subset make sum `s`? | `subsetSum` |
| **Equal partition** | Subset sum with target = total / 2 (total must be even). | `equalPartition` |
| **Target sum** (assign + or -) | Becomes a subset-sum **count**: find subsets with sum `(total + target) / 2`. | `targetSum` |
| **Coin change (min coins)** | `dp[a] = 1 + min(dp[a - coin])`; impossible stays infinity. | `coinChangeMin` |
| **Coin change (ways)** | Loop coins outside, amounts inside: `dp[a] += dp[a - coin]`. | `coinChangeWays` |
| **Rod cutting** | `dp[n] = max(price[i] + dp[n - i])` over cut sizes `i`. | `rodCutting` |

```mermaid
flowchart TD
    A(["dp 0 = 0, other amounts = infinity"]):::s --> B[For amount a from 1 to target]
    B --> C[For each coin c <= a]
    C --> D["dp a = min of dp a, dp a - c + 1"]
    D --> E{more coins?}:::q
    E -- yes --> C
    E -- no --> F{more amounts?}:::q
    F -- yes --> B
    F -- no --> G{dp target is infinity?}:::q
    G -- yes --> N([-1: impossible]):::s
    G -- no --> Y([dp target]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 19.5 Subsequence DP
A **subsequence** keeps the order but may skip items.

#### Longest Increasing Subsequence (LIS)
- **State:** `dp[i]` = length of the longest increasing subsequence ending at `i`.
- **Transition:** `dp[i] = 1 + max(dp[j])` for `j < i` with `a[j] < a[i]`. O(n²). (A faster O(n log n) version keeps a `tails` array and binary-searches it.)
- **Code:** `lis` (`10 9 2 5 3 7 101 18` gives 4). Longest decreasing is the same with reversed comparisons.

```mermaid
flowchart TD
    A([dp all 1]):::s --> B[For i from 1 to n-1]
    B --> C[For j from 0 to i-1]
    C --> D{a at j < a at i?}:::q
    D -- yes --> E["dp i = max of dp i, dp j + 1"]
    D -- no --> F
    E --> F{more j?}:::q
    F -- yes --> C
    F -- no --> G{more i?}:::q
    G -- yes --> B
    G -- no --> Z([answer = max of dp]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Longest Common Subsequence (LCS)
- **State:** `dp[i][j]` = LCS length of the first `i` letters of A and first `j` letters of B.
- **Transition:** letters equal gives `dp[i-1][j-1] + 1`; otherwise `max(dp[i-1][j], dp[i][j-1])`.
- **Code:** `lcs`, `lcsString` (`AGGTAB` and `GXTXAYB` give 4, `GTAB`).

```mermaid
flowchart TD
    A([i, j]):::s --> B{A at i-1 == B at j-1?}:::q
    B -- yes --> C["dp i j = dp i-1 j-1 + 1"]
    B -- no --> D["dp i j = max of dp i-1 j, dp i j-1"]
    C --> Z([next cell]):::s
    D --> Z
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

| Problem | Idea | Code |
|---|---|---|
| **Longest bitonic subsequence** | LIS ending at `i` + LDS starting at `i` - 1, maximise. | `longestBitonicSubsequence` |
| **Max sum increasing subsequence** | LIS where you add values instead of counting. | `maxSumIncreasingSubsequence` |
| **Longest palindromic subsequence** | LCS of the string and its reverse. | `longestPalindromicSubsequence` |
| **Shortest common supersequence** | `len(A) + len(B) - LCS`. | `shortestCommonSupersequenceLength` |

### 19.6 String DP
#### Edit distance (Levenshtein)
- **Goal:** fewest insert, delete, replace operations to turn word A into word B.
- **State:** `dp[i][j]` = edit distance between first `i` letters of A and first `j` of B.
- **Transition:** equal letters cost `dp[i-1][j-1]`; otherwise `1 + min(delete, insert, replace)`.
- **Code:** `editDistance` (`kitten` to `sitting` is 3).

```mermaid
flowchart TD
    A([i, j]):::s --> B{A at i-1 == B at j-1?}:::q
    B -- yes --> C["dp i j = dp i-1 j-1"]
    B -- no --> D["dp i j = 1 + min of<br/>dp i-1 j delete,<br/>dp i j-1 insert,<br/>dp i-1 j-1 replace"]
    C --> Z([next cell]):::s
    D --> Z
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

| Problem | Idea | Code |
|---|---|---|
| **Distinct subsequences** | Count ways T appears as a subsequence of S: match adds `dp[i-1][j-1]`, always add `dp[i-1][j]`. | `distinctSubsequences` |
| **Interleaving string** | `dp[i][j]` = can the first `i` of A and first `j` of B form the first `i+j` of C? | `isInterleave` |
| **Word break** | `dp[i]` true if some `j < i` has `dp[j]` true and `s[j..i)` is in the dictionary. | `wordBreak` |
| **Min insertions to palindrome** | `n - longest palindromic subsequence`. | `minInsertionsToPalindrome` |
| **Palindrome partitioning (min cuts)** | `cut[i]` = fewest cuts for the first `i` letters, using a palindrome table. | `palindromePartitionMinCuts` |
| **Wildcard matching** | `?` matches one letter, `*` matches any run: 2-D table. Also coded greedily as `wildcardMatch` (see [22](#22-string-algorithms)). | `wildcardMatch` |
| Regular expression matching, Scramble string | Similar 2-D / 3-D tables with more cases. | concept only |

### 19.7 Interval and partition DP
Solve for **every sub-interval** `[i, j]`, shortest first. The answer for a long interval combines a **split point** `k` inside.

```mermaid
flowchart TD
    A([for length = 2 up to n]):::s --> B[For each start i, j = i + length - 1]
    B --> C[For each split point k between i and j]
    C --> D["dp i j = best of dp i j, combine of dp i k and dp k+1 j plus cost"]
    D --> E{more k?}:::q
    E -- yes --> C
    E -- no --> F{more i?}:::q
    F -- yes --> B
    F -- no --> G{more lengths?}:::q
    G -- yes --> A
    G -- no --> Z([answer dp 0 n-1]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

| Problem | Meaning | Code |
|---|---|---|
| **Matrix chain multiplication** | Best bracketing to multiply matrices with fewest operations (`10x30, 30x5, 5x60` gives 4500). | `matrixChain` |
| **Burst balloons** | `k` = the **last** balloon burst in `[i, j]`: `nums[i-1]*nums[k]*nums[j+1] + dp[i][k-1] + dp[k+1][j]`. | `burstBalloons` |
| **Min cost to cut a stick** | `k` = first cut; cost = length + both sides. | `minCostToCutStick` |
| **Boolean parenthesization** | Count ways to bracket `T/F` and `&|^` to give true. | `booleanParenthesization` |
| Optimal BST, Strange printer | Same interval pattern. | concept only |

### 19.8 Tree DP
Compute each node's answer from its children's answers (a post-order walk).

| Problem | Idea | Code |
|---|---|---|
| **House Robber III** | For each node return `(rob it, skip it)`: rob = `val + skip(left) + skip(right)`; skip = `max(left pair) + max(right pair)`. | `houseRobberTree` |
| **Max path sum / Tree diameter** | At each node combine the best downward paths of the children. See [20](#20-tree-algorithms). | `maxPathSum`, `diameter` |
| Independent set on trees, Tree matching, Tree knapsack | Same idea with more states per node. | concept only |
| **Rerooting DP** | Compute answers for every root by first doing a down pass, then an up pass reusing results. | concept only |
| **Subtree DP** | Any quantity defined per subtree (size, sum). | `subtreeSizes` ([Section 29](#29-advanced-algorithmic-techniques)) |

### 19.9 Graph DP and DAG DP
| Problem | Idea | Code |
|---|---|---|
| **DAG shortest path** | Process vertices in topological order and relax their edges. | `dagShortestPath` |
| **Longest path in a DAG** | Same, taking the maximum. | `longestPathDag` |
| Shortest-path counting | Count how many shortest paths reach each vertex while running BFS/Dijkstra. | concept only |

### 19.10 Advanced DP
#### Bitmask DP and Travelling Salesperson (TSP)
- **Idea:** Use an integer's bits as a **set** of visited items. `dp[mask][last]` = cheapest way to visit the cities in `mask`, finishing at `last`.
- **Cost:** O(2ⁿ · n²). Fine for n up to about 20.
- **Code:** `tsp` (4 cities example gives 80). This also covers Hamiltonian-path DP.

```mermaid
flowchart TD
    A(["dp of only city 0 visited = 0"]):::s --> B[For each mask in increasing order]
    B --> C[For each last city in mask]
    C --> D[For each next city not in mask]
    D --> E["dp mask with next, next = min of itself, dp mask last + dist last next"]
    E --> F{more?}:::q
    F -- yes --> B
    F -- no --> G["Answer = min over last of dp full, last + dist last 0"]
    G --> Z([done]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Digit DP
- **Idea:** Count numbers up to `N` with some digit property by building the number digit by digit, tracking "am I still tight to N's prefix?".
- **Code:** `countWithoutDigit4` (numbers 1..50 with no digit 4: 36).

#### Sum Over Subsets (SOS) DP
- **Idea:** For every mask, compute the sum of `f[sub]` over all `sub` that are subsets of the mask. For each bit, add the value of the mask with that bit removed.
- **Cost:** O(n · 2ⁿ) instead of O(3ⁿ).
- **Code:** `sosDp`.

```mermaid
flowchart TD
    A([f = copy of the input]):::s --> B[For each bit b]
    B --> C[For each mask]
    C --> D{mask has bit b?}:::q
    D -- yes --> E["f mask += f mask without bit b"]
    D -- no --> F
    E --> F{more masks?}:::q
    F -- yes --> C
    F -- no --> G{more bits?}:::q
    G -- yes --> B
    G -- no --> Z([f mask = subset sums]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Other advanced DP (concept only)
| Name | One-line idea |
|---|---|
| Profile DP / State-compression DP | Bitmask of the "frontier" of a grid (tiling problems). |
| Probability DP / Expected-value DP | `dp` stores a probability or expected value instead of a count. |
| Divide-and-conquer optimisation, Knuth optimisation | Exploit monotonic split points to speed up an O(n²) or O(n³) DP. |
| Convex Hull Trick / Li Chao tree | Speed up DPs of the form `dp[i] = min(dp[j] + b[j] * a[i])` using lines. See [Section 29](#29-advanced-algorithmic-techniques). |
| Monotonic-queue optimisation | A sliding-window minimum over a DP window. |
| WQS binary search (Aliens trick) | Remove a "use at most k" limit with a penalty found by binary search. |

---

## 20. Tree Algorithms

Most are **recursion on a tree**: solve left, solve right, combine.

### 20.1 Traversals
See [7.2](#72-binary-tree-traversals-visit-every-node) for preorder, inorder, postorder, level order, zigzag and Morris traversal.

| Extra traversal | Idea |
|---|---|
| **Reverse level order** | Level order, then reverse the list of levels. |
| **Boundary traversal** | Left edge top-down, then leaves left-to-right, then right edge bottom-up. |
| **Vertical order** | Give the root column 0; left child is column - 1, right child is column + 1; group nodes by column. |
| **Diagonal traversal** | Right child stays on the same diagonal; left child starts a new one. |
| **Iterative / recursive DFS** | Recursion uses the call stack; the iterative version uses your own stack. |

### 20.2 BST algorithms
Search, insert, delete, min/max, successor, predecessor, validate, build, LCA, k-th smallest and range queries are in [7.3](#73-binary-search-tree-bst). **BST balancing** means AVL, Red-Black, Treap or "sorted array to BST" ([7.4](#74-self-balancing-bsts)).

### 20.3 Binary tree algorithms
Each of these is "ask the children, then combine".

| Algorithm | Idea | Code |
|---|---|---|
| **Height** | `1 + max(height(left), height(right))`; empty tree is 0. | `height` |
| **Diameter** | Longest path between any two nodes: at each node `leftHeight + rightHeight`; take the max. | `diameter` |
| **Max path sum** | At each node: `val + max(0, bestDown(left)) + max(0, bestDown(right))`. | `maxPathSum` |
| **Symmetry** | Mirror check: `left.left` vs `right.right` and `left.right` vs `right.left`. | `isSymmetric` |
| **Invert (mirror)** | Swap left and right at every node. | `invert` |
| **Same tree / Subtree** | Compare structure and values; for subtree, try every node as the start. | `isSameTree`, `isSubtree` |
| **Root-to-leaf path / Path Sum** | Subtract the node value on the way down; at a leaf check for 0. | `hasPathSum` |
| **Serialize / deserialize** | Preorder text with `#` for empty: `1,2,#,#,3,#,#`. Read it back with the same order. | `serialize`, `deserialize` |
| **Build from preorder + inorder** | The first preorder item is the root; find it in inorder to split left and right parts. | `buildFromPreIn` |
| **Horizontal / vertical distance** | Track depth and column while walking. | concept only |

```mermaid
flowchart TD
    A([height node]):::s --> B{node is null?}:::q
    B -- yes --> C([return 0]):::s
    B -- no --> D["l = height left"]
    D --> E["r = height right"]
    E --> F(["return 1 + max l, r"]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

```mermaid
flowchart TD
    A([build pre, in]):::s --> B{Empty?}:::q
    B -- yes --> Z([null]):::s
    B -- no --> C["root = first of preorder"]
    C --> D["Find root in inorder at index k"]
    D --> E["Left subtree = build with k items from each list"]
    D --> F["Right subtree = build with the rest"]
    E --> G([attach to root]):::s
    F --> G
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 20.4 Advanced tree algorithms
#### Lowest Common Ancestor (LCA)
- **Idea:** The lowest node that has both `a` and `b` below (or equal to) it.
- **Simple recursion:** if the current node is `a` or `b`, return it. Ask both children. If both return something, **this node** is the LCA; otherwise return whichever side returned something.
- **Code:** `lca`, `lcaBST`.

```mermaid
flowchart TD
    A([lca node, a, b]):::s --> B{node is null or equals a or b?}:::q
    B -- yes --> C([return node]):::s
    B -- no --> D["L = lca left"]
    D --> E["R = lca right"]
    E --> F{L and R both found?}:::q
    F -- yes --> G([return node]):::s
    F -- no --> H([return whichever is not null]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Binary lifting
- **Idea:** Store each node's `2^k`-th ancestor for every `k`. To find the LCA: lift the deeper node up to the same depth, then lift both together from big jumps to small.
- **Cost:** preprocessing O(n log n); each query O(log n).
- **Code:** `BinaryLiftingLCA` / `bl_*`.

```mermaid
flowchart TD
    A([lca a, b]):::s --> B[Lift the deeper node to the same depth using jumps]
    B --> C{a == b?}:::q
    C -- yes --> Y([that is the LCA]):::s
    C -- no --> D[For k from high to low]
    D --> E{up k of a != up k of b?}:::q
    E -- yes --> F[Jump both up by 2 to the k]
    E -- no --> G
    F --> G{more k?}:::q
    G -- yes --> D
    G -- no --> H(["LCA = parent of a"]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Euler tour technique
- **Idea:** Do a DFS and record `tin[v]` (time entering) and `tout[v]` (time leaving). The subtree of `v` is a **contiguous interval** `[tin, tout]`. So "is v an ancestor of u?" is `tin[v] <= tin[u] <= tout[v]`, and subtree queries become range queries.
- **Code:** `EulerTour` / `euler_*`, `subtreeSizes`, `treeDiameter`, `centroid`.

#### Others (concept only)
| Name | One-line idea |
|---|---|
| Heavy-Light Decomposition | Split the tree into long "heavy" chains. A path crosses O(log n) chains, so use a segment tree on each chain. |
| Centroid decomposition | Remove the centroid (a node whose removal leaves pieces of at most n/2), recurse on the pieces. |
| Tree rerooting | Compute answers for all roots by moving the root along edges. |
| Small-to-large merging / DSU on tree | Merge the smaller child's data into the larger one; O(n log n) total. |
| Link-cut tree | Dynamic forest with path operations in O(log n) amortised. |
| Virtual tree | A compressed tree on only the "interesting" nodes plus their LCAs. |
| Tree isomorphism / hashing | Decide whether two trees have the same shape by hashing canonical forms. |

---

## 21. Graph Algorithms

Vertices are 0..n-1. See [Section 8](#8-graphs) for graph types and storage.

```mermaid
flowchart TD
    S([What do I want from the graph?]):::s --> A{Visit or explore everything?}:::q
    A -- yes --> A1["BFS / DFS<br/>21.1"]
    A -- no --> B{Shortest path?}:::q
    B -- "unweighted" --> B1["BFS"]
    B -- "weights >= 0" --> B2["Dijkstra"]
    B -- "negative weights" --> B3["Bellman-Ford"]
    B -- "all pairs" --> B4["Floyd-Warshall"]
    B -- "DAG" --> B5["Topological order + relax"]
    B -- "no" --> C{Cheapest way to connect all?}:::q
    C -- yes --> C1["Kruskal / Prim<br/>MST"]
    C -- no --> D{Order tasks with dependencies?}:::q
    D -- yes --> D1["Topological sort"]
    D -- no --> E{Groups / weak spots?}:::q
    E -- yes --> E1["Components, SCC, bridges,<br/>articulation points"]
    E -- no --> F{Max flow or matching?}:::q
    F -- yes --> F1["Max flow, bipartite matching"]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 21.1 Traversal and exploration
#### Breadth-First Search (BFS)
- **Idea:** Explore **level by level**: all neighbours at distance 1, then distance 2, and so on. Uses a **queue**.
- **Real-life picture:** Ripples spreading from a stone in a pond.
- **Cost:** O(V + E).
- **Good for:** shortest path in an unweighted graph, levels, connectivity.
- **Code:** `bfs`, `bfsDistances` / `g_bfs`, `g_bfs_distances`.

```mermaid
flowchart TD
    A([queue = start, mark start visited]):::s --> B{Queue empty?}:::q
    B -- yes --> Z([done]):::s
    B -- no --> C[Take the front vertex u and process it]
    C --> D[For each neighbour v of u]
    D --> E{v not visited?}:::q
    E -- yes --> F["Mark v visited, distance v = distance u + 1, push v"]
    E -- no --> G
    F --> G{more neighbours?}:::q
    G -- yes --> D
    G -- no --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Depth-First Search (DFS)
- **Idea:** Go as **deep** as possible along one path, then backtrack. Uses recursion (a stack).
- **Real-life picture:** Exploring a maze by always taking the next unexplored corridor.
- **Cost:** O(V + E).
- **Good for:** cycles, components, topological order, bridges, SCC.
- **Code:** `dfsRecursive`, `dfsIterative` / `g_dfs_recursive`, `g_dfs_iterative`.

```mermaid
flowchart TD
    A([dfs u]):::s --> B[Mark u visited, record u]
    B --> C[For each neighbour v of u]
    C --> D{v not visited?}:::q
    D -- yes --> E["dfs v"]
    D -- no --> F
    E --> F{more neighbours?}:::q
    F -- yes --> C
    F -- no --> Z([return]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
**Iterative DFS:** the same, but push the start on your own stack, pop a vertex, and push its unvisited neighbours.

**BFS vs DFS**
| | BFS | DFS |
|---|---|---|
| Data structure | Queue | Stack / recursion |
| Visits | Nearest first | Deepest first |
| Shortest path (unweighted) | Yes | No |
| Memory | Widest level | Longest path |

#### Variants
| Variant | Idea | Code |
|---|---|---|
| **Multi-source BFS** | Start the queue with **all** sources at distance 0 (distance to the nearest source). | `multiSourceBfs` |
| **0-1 BFS** | Edges weigh 0 or 1: use a **deque**; push 0-edges to the front and 1-edges to the back. | `zeroOneBfs` |
| **Flood fill** | BFS/DFS on a grid: recolour a connected region. | `floodFill` |
| **Grid traversal / islands** | Treat cells as vertices; count the DFS starts to count islands. | `countIslands` |
| **Connected components** | Start a DFS from every unvisited vertex; count the starts. | `connectedComponents` |
| Bidirectional BFS | Search from both ends and meet in the middle. | concept only |

```mermaid
flowchart TD
    A([count = 0]):::s --> B[For each vertex v]
    B --> C{v not visited?}:::q
    C -- yes --> D["count + 1, run DFS/BFS from v to mark its component"]
    C -- no --> E
    D --> E{more vertices?}:::q
    E -- yes --> B
    E -- no --> Z([return count]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 21.2 Cycle detection
| Case | Idea | Code |
|---|---|---|
| **Undirected (DFS)** | Meeting a visited vertex that is **not your parent** means a cycle. | `hasCycleUndirected` |
| **Undirected (Union-Find)** | For each edge: if both ends are already in the same set, it closes a cycle. | `DSU` |
| **Directed (DFS, 3 colours)** | Colour white (new), grey (on the current path), black (done). Reaching a **grey** vertex means a cycle. | `hasCycleDirected` |
| **BFS-based** | Kahn's algorithm: if you cannot remove every vertex, a cycle exists. | `topoSortKahn` |
| **Negative cycle** | Bellman-Ford: if relaxing still improves after V-1 rounds. | `bellmanFord` |

```mermaid
flowchart TD
    A([dfs u, state grey]):::s --> B[For each neighbour v]
    B --> C{v is grey?}:::q
    C -- yes --> X([cycle found]):::s
    C -- no --> D{v is white?}:::q
    D -- yes --> E["dfs v"] --> F
    D -- no --> F{more neighbours?}:::q
    F -- yes --> B
    F -- no --> G[Mark u black]
    G --> Z([no cycle through u]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 21.3 Shortest paths
```mermaid
flowchart TD
    S([Shortest path?]):::s --> Q1{Unweighted?}:::q
    Q1 -- yes --> R1["BFS"]
    Q1 -- no --> Q2{Negative weights?}:::q
    Q2 -- no --> Q3{All pairs?}:::q
    Q3 -- no --> R2["Dijkstra"]
    Q3 -- yes --> R3["Floyd-Warshall or Dijkstra from each source"]
    Q2 -- yes --> Q4{DAG?}:::q
    Q4 -- yes --> R4["DAG shortest path"]
    Q4 -- no --> R5["Bellman-Ford (or Johnson for all pairs)"]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Dijkstra's algorithm
- **Idea:** Always settle the **closest unsettled** vertex using a **min-heap**. Because weights are not negative, its distance is final.
- **Cost:** O((V + E) log V).
- **Does not work with negative edges.**
- **Code:** `dijkstra`, `shortestPath` / `g_dijkstra`, `g_shortest_path`.

```mermaid
flowchart TD
    A(["dist = infinity, dist of start = 0, push start with 0"]):::s --> B{Heap empty?}:::q
    B -- yes --> Z([dist holds the answers]):::s
    B -- no --> C["Pop vertex u with the smallest distance d"]
    C --> D{d > dist u?}:::q
    D -- yes --> B
    D -- no --> E[For each edge u to v with weight w]
    E --> F{"dist u + w < dist v?"}:::q
    F -- yes --> G["dist v = dist u + w, push v"]
    F -- no --> H
    G --> H{more edges?}:::q
    H -- yes --> E
    H -- no --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
**Remember:** "relax" an edge means "is going through u a shorter way to v?".
Stale heap entries (an older, bigger `d`) are skipped at the "d > dist u" check; this is **lazy deletion**.

#### Bellman-Ford
- **Idea:** Relax **every** edge, repeated `V - 1` times. Shortest paths use at most `V - 1` edges. A further improvement means a **negative cycle**.
- **Cost:** O(V · E). Handles negative weights.
- **Code:** `bellmanFord` (returns "no answer" when a negative cycle exists).

```mermaid
flowchart TD
    A(["dist = infinity, dist of start = 0"]):::s --> B["Repeat V - 1 times"]
    B --> C[For every edge u to v with weight w]
    C --> D{"dist u + w < dist v?"}:::q
    D -- yes --> E["dist v = dist u + w"]
    D -- no --> F
    E --> F{more edges?}:::q
    F -- yes --> C
    F -- no --> G{more rounds?}:::q
    G -- yes --> B
    G -- no --> H{Any edge can still improve?}:::q
    H -- yes --> X([negative cycle]):::s
    H -- no --> Y([dist is final]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
**SPFA** is Bellman-Ford with a queue of "changed" vertices, so it is often faster.

#### Floyd-Warshall (all pairs)
- **Idea:** For each possible **middle** vertex `k`, check whether `i -> k -> j` beats `i -> j`.
- **Cost:** O(V³).
- **Code:** `floydWarshall`.

```mermaid
flowchart TD
    A(["dist = matrix, 0 on the diagonal"]):::s --> B[For each middle vertex k]
    B --> C[For each i]
    C --> D[For each j]
    D --> E{"dist i k + dist k j < dist i j?"}:::q
    E -- yes --> F["dist i j = dist i k + dist k j"]
    E -- no --> G
    F --> G{more?}:::q
    G -- yes --> B
    G -- no --> Z([all pairs done]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### A* search
- **Idea:** Dijkstra plus a **guess** `h` of the remaining distance (e.g. Manhattan distance on a grid). Always expand the vertex with the lowest `g + h`. Faster when `h` never over-estimates.
- **Code:** `aStarGrid` / `g_astar_grid`.

```mermaid
flowchart TD
    A([push start with f = h start]):::s --> B{Open set empty?}:::q
    B -- yes --> N([no path]):::s
    B -- no --> C["Pop the vertex with the lowest f = g + h"]
    C --> D{It is the target?}:::q
    D -- yes --> Y([return g]):::s
    D -- no --> E[For each neighbour, compute a new g]
    E --> F{Better than the known g?}:::q
    F -- yes --> G["Record g, push with f = g + h"]
    F -- no --> H
    G --> H{more neighbours?}:::q
    H -- yes --> E
    H -- no --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Others
| Algorithm | Idea | Code |
|---|---|---|
| **DAG shortest path** | Topological order, relax edges once: O(V + E), negative weights allowed. | `dagShortestPath` |
| **0-1 BFS** | See [21.1](#211-traversal-and-exploration). | `zeroOneBfs` |
| Johnson's algorithm | Re-weight edges using Bellman-Ford so Dijkstra can run from every source. | concept only |
| Bidirectional Dijkstra | Search from both ends. | concept only |

### 21.4 Minimum Spanning Tree (MST)
A **spanning tree** connects all vertices with `V - 1` edges. The **minimum** one has the smallest total weight. (Cable the whole town for the least wire.)

```mermaid
flowchart LR
    subgraph Graph
    A((A)) -- 1 --- B((B))
    B -- 2 --- C((C))
    C -- 3 --- D((D))
    A -- 4 --- C
    A -- 10 --- D
    end
    subgraph MST
    A2((A)) -- 1 --- B2((B))
    B2 -- 2 --- C2((C))
    C2 -- 3 --- D2((D))
    end
    Graph --> MST
```
Total weight 6.

#### Kruskal's algorithm
- **Idea:** Sort edges by weight; add each edge **unless it makes a cycle** (checked with Union-Find).
- **Cost:** O(E log E).
- **Code:** `kruskal`.

```mermaid
flowchart TD
    A([sort edges by weight]):::s --> B[Next edge u, v]
    B --> C{find u != find v?}:::q
    C -- yes --> D[Union u and v, add the weight]
    C -- no --> E[Skip: it would form a cycle]
    D --> F{V - 1 edges chosen?}:::q
    E --> G{more edges?}:::q
    F -- yes --> Z([MST total]):::s
    F -- no --> G
    G -- yes --> B
    G -- no --> Z
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Prim's algorithm
- **Idea:** Grow one tree from a start vertex. Always add the **cheapest edge leaving the tree** (min-heap).
- **Cost:** O(E log V).
- **Code:** `prim`.

```mermaid
flowchart TD
    A([push all edges of the start vertex]):::s --> B{Heap empty or tree complete?}:::q
    B -- yes --> Z([MST total]):::s
    B -- no --> C[Pop the cheapest edge to v]
    C --> D{v already in the tree?}:::q
    D -- yes --> B
    D -- no --> E[Add v and the edge weight, push v's edges]
    E --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

Others (concept only): **Boruvka** (every component picks its cheapest outgoing edge each round), **reverse-delete** (remove the heaviest edges that do not disconnect), **minimum spanning forest** (MST per component), **second-best MST**, **minimum bottleneck spanning tree** (an MST is one).

### 21.5 Topological and dependency algorithms
- **Goal:** order the vertices of a **DAG** so every edge goes from earlier to later (courses and prerequisites, build steps).
- **Impossible** if there is a cycle.

#### Kahn's algorithm (BFS style)
- **Idea:** Repeatedly take vertices with **in-degree 0** (no unmet prerequisites), remove them, and lower their neighbours' in-degree.
- **Code:** `topoSortKahn`.

```mermaid
flowchart TD
    A([compute in-degree of every vertex]):::s --> B[Queue all vertices with in-degree 0]
    B --> C{Queue empty?}:::q
    C -- no --> D[Pop u, append it to the order]
    D --> E[For each edge u to v: in-degree v - 1]
    E --> F{in-degree v == 0?}:::q
    F -- yes --> G[Push v] --> C
    F -- no --> C
    C -- yes --> H{Order has all vertices?}:::q
    H -- yes --> Y([valid order]):::s
    H -- no --> X([cycle: no order]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### DFS-based topological sort
- **Idea:** Run DFS; add a vertex to a list **after** all its descendants finish; the **reverse** of that list is a topological order.
- **Code:** `topoSortDfs`.

| Related | Idea |
|---|---|
| **DAG processing / Dependency resolution** | Walk in topological order so each task runs after its prerequisites. |
| **Critical Path Method** | Longest path in a task DAG: the minimum total project time. See `longestPathDag`. |

### 21.6 Connectivity and decomposition
#### Strongly Connected Components (SCC): Kosaraju's algorithm
- **Idea:** An SCC is a group where every vertex can reach every other. **Kosaraju:** (1) DFS on the graph, record the finish order. (2) Reverse all edges. (3) DFS in decreasing finish order; each DFS tree is one SCC.
- **Cost:** O(V + E).
- **Code:** `kosarajuScc`, `sccCount`. **Tarjan's algorithm** finds the same result in one DFS using "low-link" values (concept only).

```mermaid
flowchart TD
    A([DFS on the original graph, push vertices by finish time]):::s --> B[Reverse every edge]
    B --> C[Pop vertices from the finish stack]
    C --> D{Vertex not yet assigned?}:::q
    D -- yes --> E[DFS on the reversed graph: everything reached is one SCC]
    D -- no --> F
    E --> F{stack empty?}:::q
    F -- no --> C
    F -- yes --> Z([component id per vertex]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Bridges and articulation points (Tarjan low-link)
- **Bridge:** an edge whose removal **disconnects** the graph. **Articulation point:** a vertex whose removal disconnects it. (Weak spots in a network.)
- **Idea:** In one DFS keep `tin[v]` (discovery time) and `low[v]` (earliest discovery time reachable from `v`'s subtree using at most one back edge).
  - Tree edge `u to v` is a **bridge** if `low[v] > tin[u]`.
  - `u` is an **articulation point** if some child has `low[v] >= tin[u]` (or `u` is the root with 2 or more children).
- **Code:** `bridges`, `articulationPoints`.

```mermaid
flowchart TD
    A([dfs u, parent p]):::s --> B["tin u = low u = timer"]
    B --> C[For each neighbour v except the parent]
    C --> D{v already visited?}:::q
    D -- yes --> E["low u = min of low u, tin v (back edge)"]
    D -- no --> F["dfs v, then low u = min of low u, low v"]
    F --> G{"low v > tin u?"}:::q
    G -- yes --> H[Edge u-v is a bridge]
    G -- no --> I
    E --> I
    H --> I{more neighbours?}:::q
    I -- yes --> C
    I -- no --> Z([return]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

Concept only: biconnected / 2-edge-connected / 2-vertex-connected components are the pieces left after cutting at bridges or articulation points.

#### Bipartite check
- **Idea:** Try to 2-colour the graph with BFS/DFS: neighbours must get opposite colours. A clash means an odd cycle, so **not** bipartite.
- **Code:** `isBipartite`.

```mermaid
flowchart TD
    A([colour start 0, queue it]):::s --> B{Queue empty?}:::q
    B -- yes --> Y([bipartite]):::s
    B -- no --> C[Pop u]
    C --> D[For each neighbour v]
    D --> E{v uncoloured?}:::q
    E -- yes --> F["colour v = opposite of u, push v"]
    E -- no --> G{same colour as u?}:::q
    G -- yes --> X([not bipartite]):::s
    G -- no --> H
    F --> H{more neighbours?}:::q
    H -- yes --> D
    H -- no --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 21.7 Network flow and matching
**Flow network:** edges have **capacities**; send as much "stuff" as possible from a source `s` to a sink `t` (pipes, traffic, bandwidth).

#### Maximum flow (Ford-Fulkerson / Edmonds-Karp)
- **Idea:** Repeat: find any path from `s` to `t` that still has spare capacity (an **augmenting path**), push the **bottleneck** amount along it, and update the **residual** capacities (including reverse edges so you can undo choices). Stop when no path remains. **Edmonds-Karp** finds each path with BFS (shortest path first): O(V · E²).
- **Code:** `maxFlow` / `g_max_flow` (CLRS example gives 23).
- **Max-flow min-cut theorem:** the maximum flow equals the capacity of the smallest cut that separates `s` from `t`.

```mermaid
flowchart TD
    A(["flow = 0, residual = capacity"]):::s --> B[BFS from s to t on edges with residual > 0]
    B --> C{Path found?}:::q
    C -- no --> Z([flow is the maximum]):::s
    C -- yes --> D[Bottleneck = smallest residual on the path]
    D --> E["On each path edge: residual - bottleneck;<br/>on the reverse edge: residual + bottleneck"]
    E --> F["flow = flow + bottleneck"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```
Other flow algorithms (concept only): **Dinic** (BFS levels plus blocking flows), **Push-Relabel**, **min-cost max-flow**, **circulation with demands**, **minimum cut**.

#### Bipartite matching
- **Goal:** pair up left vertices with right vertices (jobs and workers) so the number of pairs is maximum.
- **Idea (augmenting paths / Kuhn):** For each left vertex, try to match it. If its desired partner is taken, try to **re-match** the partner elsewhere (recursively).
- **Code:** `bipartiteMatching`. (**Hopcroft-Karp** is the faster version, concept only.)

```mermaid
flowchart TD
    A([try match left vertex u]):::s --> B[For each right neighbour v not yet tried]
    B --> C[Mark v as tried]
    C --> D{v is free OR the left vertex matched to v can move elsewhere?}:::q
    D -- yes --> E[Match u with v]
    E --> Y([success]):::s
    D -- no --> F{more neighbours?}:::q
    F -- yes --> B
    F -- no --> X([fail]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 21.8 Other graph algorithms
#### Eulerian path and circuit (Hierholzer)
- **Goal:** walk that uses **every edge exactly once**.
- **Rule (undirected):** a circuit needs every degree even; a path needs exactly 0 or 2 odd-degree vertices (start at an odd one).
- **Idea:** Walk edges, deleting them as used. When stuck, add the vertex to the answer and step back. The answer is built in reverse.
- **Code:** `eulerianPath`.

```mermaid
flowchart TD
    A([stack = start]):::s --> B{Stack empty?}:::q
    B -- yes --> Z([reverse the path list]):::s
    B -- no --> C["u = top of the stack"]
    C --> D{u has an unused edge to v?}:::q
    D -- yes --> E[Remove that edge, push v] --> B
    D -- no --> F[Pop u and append it to the path] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Transitive closure
- **Goal:** for every pair `(i, j)`, can `i` reach `j`?
- **Idea:** Floyd-Warshall with booleans: `reach[i][j] = reach[i][j] OR (reach[i][k] AND reach[k][j])`.
- **Code:** `transitiveClosure`.

#### Greedy colouring, Hamiltonian, graph colouring, TSP
See [17.6](#176-graph-colouring-and-hamiltonian-path), [18.8](#188-coins-greedy-and-greedy-graph-colouring) and [19.10](#1910-advanced-dp).

#### Concept only
| Name | One-line idea |
|---|---|
| Chinese Postman | Shortest closed walk covering every edge (add duplicate edges to fix odd degrees). |
| Maximum clique / Maximum independent set | Largest fully connected group / largest group with no edges; both are hard (NP-hard) in general. |
| Treewidth-based algorithms | Fast on graphs that are "almost trees". |
| Dominator tree | In a flow graph, which vertices every path must pass through. |
| Reachability queries, Dynamic connectivity, Offline dynamic connectivity | Answer "are u and v connected?" while edges are added or removed (rollback DSU + divide and conquer). |

---
---


## 22. String Algorithms

Strings are arrays of characters, so most array ideas apply. The tricky part is **searching for a pattern** without re-checking the same characters again and again. Let `n` = text length and `m` = pattern length.

```mermaid
flowchart TD
    S([What string problem do I have?]):::s --> A{Find ONE pattern in a text?}:::q
    A -- yes --> A1{Need guaranteed O n+m?}:::q
    A1 -- yes --> A2["KMP or Z algorithm"]
    A1 -- "no, simple is fine" --> A3["Naive / Horspool / Rabin-Karp"]
    A -- no --> B{Find MANY patterns at once?}:::q
    B -- yes --> B1["Aho-Corasick"]
    B -- no --> C{Palindromes?}:::q
    C -- yes --> C1["Manacher"]
    C -- no --> D{Repeated or common substrings?}:::q
    D -- yes --> D1["Suffix array + LCP"]
    D -- no --> E{Compress or rotate?}:::q
    E -- yes --> E1["RLE, BWT, Lyndon / Duval"]
    E -- no --> F["Wildcard matching (DP / greedy)"]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 22.1 Basics
| Name | Idea | Cost | Code |
|---|---|---|---|
| Character frequency | Count each letter in an array of 26 counters. | O(n) | `charFrequency` / `char_frequency` |
| Anagram check | Two words are anagrams if their frequency tables are equal. | O(n) | `isAnagram` / `is_anagram` |
| Palindrome check | Two pointers walk inward from both ends and compare. | O(n) | `isPalindrome` / `is_palindrome` |
| Reverse string | Swap characters from the two ends moving inward. | O(n) | `reverse` / `str_reverse` |

```mermaid
flowchart TD
    A([i = 0, j = last]):::s --> B{i < j?}:::q
    B -- no --> Y([It is a palindrome]):::s
    B -- yes --> C{s i == s j?}:::q
    C -- no --> N([Not a palindrome]):::s
    C -- yes --> D["i++, j--"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 22.2 Pattern searching
#### Naive search
- **Idea:** Slide the pattern over the text one step at a time and compare letter by letter.
- **Real-life picture:** Holding a stencil over a page and moving it one letter at a time.
- **Cost:** O(n x m) worst case.
- **Use it when:** strings are short; it is the easiest to get right.
- **Code:** `naiveSearch` / `naive_search`.

```mermaid
flowchart TD
    A([shift = 0]):::s --> B{shift <= n - m?}:::q
    B -- no --> Z([done]):::s
    B -- yes --> C[Compare pattern with text at shift]
    C --> D{All m letters match?}:::q
    D -- yes --> E[Record shift as a match]
    D -- no --> F
    E --> F["shift++"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### KMP (Knuth-Morris-Pratt) and the prefix function
- **Idea:** Before searching, build a table `pi[i]` = length of the longest proper prefix of the pattern that is also a suffix of `pattern[0..i]`. After a mismatch, **jump back using the table** instead of starting over. The text pointer never moves backwards.
- **Real-life picture:** Reading a word you half-matched, and knowing exactly how much of it you can still keep.
- **Cost:** O(n + m).
- **Code:** `prefixFunction`, `kmpSearch` / `prefix_function`, `kmp_search`.

```mermaid
flowchart TD
    A([Build pi table for pattern]):::s --> B["k = 0, scan text left to right"]
    B --> C{Text letter == pattern k?}:::q
    C -- yes --> D["k++"]
    C -- no --> E{k > 0?}:::q
    E -- yes --> F["k = pi k-1  (fall back)"] --> C
    E -- no --> G[Move to next text letter]
    D --> H{k == m?}:::q
    H -- yes --> I["Match found, k = pi m-1"]
    H -- no --> G
    I --> G
    G --> C
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

- **Remember:** Prefix function of `ababaca` is `0 0 1 2 3 0 1`.

#### Rabin-Karp (rolling hash)
- **Idea:** Turn each window of `m` letters into a **number (hash)**. Sliding by one letter updates the hash in O(1): remove the old letter, add the new one. Only compare letters when the hashes match.
- **Real-life picture:** Comparing fingerprints first, and faces only if fingerprints agree.
- **Cost:** O(n + m) on average; O(n x m) if many hash collisions.
- **Good for:** searching for many patterns of the same length, plagiarism checks.
- **Code:** `rabinKarp` / `rabin_karp`.

```mermaid
flowchart TD
    A([Hash the pattern and the first window]):::s --> B{Hashes equal?}:::q
    B -- yes --> C[Compare letters to rule out a collision]
    C --> D{Real match?}:::q
    D -- yes --> E[Record match]
    D -- no --> F
    B -- no --> F["Roll: remove left letter, add right letter"]
    E --> F
    F --> G{More windows?}:::q
    G -- yes --> B
    G -- no --> Z([done]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Z algorithm
- **Idea:** `z[i]` = how many letters starting at `i` match the **start** of the string. To search, build `pattern + '#' + text`; any position with `z = m` is a match.
- **Cost:** O(n + m).
- **Code:** `zFunction`, `zSearch` / `z_function`, `z_search`.

```mermaid
flowchart TD
    A([Join pattern + '#' + text]):::s --> B["Compute z array, keeping a window l..r that already matches the prefix"]
    B --> C{i inside window?}:::q
    C -- yes --> D["Start z i from the value copied from inside the window"]
    C -- no --> E["Start z i at 0"]
    D --> F[Extend by comparing letters]
    E --> F
    F --> G{z i == m?}:::q
    G -- yes --> H[Pattern found at i - m - 1]
    G -- no --> I[Next i]
    H --> I
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Boyer-Moore-Horspool
- **Idea:** Compare the pattern from its **right end**. On a mismatch, look at the text letter under the pattern's last position and **skip ahead** by a pre-computed amount (bad-character table). Often skips whole chunks.
- **Cost:** O(n / m) best, O(n x m) worst; very fast in practice.
- **Code:** `horspool`.

```mermaid
flowchart TD
    A([Build skip table: distance of each letter from the pattern end]):::s --> B[Align pattern at shift 0]
    B --> C[Compare from the right end going left]
    C --> D{All matched?}:::q
    D -- yes --> E[Record match]
    D -- no --> F
    E --> F["Shift by skip[ text letter under pattern's last cell ]"]
    F --> G{shift within text?}:::q
    G -- yes --> C
    G -- no --> Z([done]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Aho-Corasick (many patterns at once)
- **Idea:** Put all patterns in a **trie** ([7.8](#78-trie-prefix-tree) style), then add **failure links** (like KMP's jump-back) so the text is scanned **once**.
- **Real-life picture:** A spam filter looking for thousands of banned words in one pass.
- **Cost:** O(n + total pattern length + matches).
- **Code:** `ahoCorasick` / `aho_corasick`.

```mermaid
flowchart TD
    A([Insert every pattern into a trie]):::s --> B["BFS: set a failure link for each node"]
    B --> C[Read the text one letter at a time]
    C --> D{Child edge for this letter?}:::q
    D -- no --> E["Follow failure link until there is one (or root)"]
    E --> D
    D -- yes --> F[Move to child]
    F --> G["Report every pattern that ends here (also via output links)"]
    G --> C
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 22.3 Palindromes and substrings
#### Manacher (longest palindromic substring)
- **Idea:** Expand around every centre, but **reuse** what was learned from a palindrome already found (its mirror image) so no letter is checked many times.
- **Cost:** O(n). (Expanding around each centre naively is O(n²).)
- **Code:** `longestPalindrome` / `longest_palindrome`.

```mermaid
flowchart TD
    A([Insert '#' between letters so odd and even cases merge]):::s --> B["Keep centre c and right edge r of the rightmost palindrome"]
    B --> C{i < r?}:::q
    C -- yes --> D["radius i = min of r - i and radius of mirror 2c - i"]
    C -- no --> E["radius i = 0"]
    D --> F[Try to expand further]
    E --> F
    F --> G{i + radius > r?}:::q
    G -- yes --> H["Update c = i, r = i + radius"]
    G -- no --> I[Next i]
    H --> I
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Suffix array and LCP array
- **Idea:** List every suffix of the string, **sort them**, and store their starting positions. The **LCP array** stores how many letters neighbouring suffixes share.
- **Real-life picture:** A book index where every possible ending of the text is sorted alphabetically.
- **Cost:** about O(n log² n) with simple sorting; the LCP array is built in O(n) (Kasai).
- **Code:** `suffixArray`, `lcpArray` / `suffix_array`, `lcp_array`.

```mermaid
flowchart TD
    A(["banana"]):::s --> B["Suffixes: banana, anana, nana, ana, na, a"]
    B --> C["Sort them: a, ana, anana, banana, na, nana"]
    C --> D["Suffix array = 5 3 1 0 4 2"]
    D --> E["LCP of neighbours = 1 3 0 0 2"]
    E --> F([Biggest LCP value = longest repeated substring 'ana']):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
```

#### Longest repeated substring and longest common substring
| Name | Idea | Code |
|---|---|---|
| Longest repeated substring | The **maximum value in the LCP array** points at the answer. | `longestRepeatedSubstring` / `longest_repeated_substring` |
| Longest common substring (two strings) | DP table: `dp[i][j] = dp[i-1][j-1] + 1` if letters match, else 0. Track the max. | `longestCommonSubstring` / `longest_common_substring` |

#### Lyndon factorization (Duval)
- **Idea:** Cut a string into pieces where each piece is **smaller than all its own rotations** and pieces are in non-increasing order. Duval does it in one pass.
- **Used for:** smallest rotation of a string.
- **Cost:** O(n).
- **Code:** `lyndonFactorization` / `lyndon_factorization`.

### 22.4 Encoding, compression and matching with wildcards
#### Run-Length Encoding (RLE)
- **Idea:** Replace a run of the same letter by the letter and its count: `aaabcc` -> `a3b1c2`.
- **Cost:** O(n). **Code:** `rle`.

```mermaid
flowchart TD
    A([i = 0]):::s --> B{i < n?}:::q
    B -- no --> Z([return result]):::s
    B -- yes --> C["j = i, move j while s j == s i"]
    C --> D["Append s i and count j - i"]
    D --> E["i = j"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Burrows-Wheeler Transform (BWT)
- **Idea:** Sort all rotations of the string (with a `$` end marker) and keep the **last column**. Similar letters tend to group together, which makes compression easier. It can be reversed exactly.
- **Used in:** bzip2, DNA search tools.
- **Code:** `bwt`, `inverseBwt` / `bwt`, `inverse_bwt`.

```mermaid
flowchart TD
    A(["banana$"]):::s --> B[Write all rotations]
    B --> C[Sort the rotations]
    C --> D["Take the LAST letter of each: annb$aa"]
    D --> E["Inverse: repeatedly prepend the column and sort, n times"]
    E --> F(["banana$ restored"]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
```

#### Wildcard matching
- **Idea:** `?` matches exactly one letter; `*` matches any run (even empty). Walk both strings; when you see `*`, remember its place and **try to match more letters** if later parts fail.
- **Cost:** O(n x m) worst case (greedy is usually faster).
- **Code:** `wildcardMatch` / `wildcard_match`.

```mermaid
flowchart TD
    A([i in text, j in pattern, star = none]):::s --> B{i < n?}:::q
    B -- no --> C["Skip trailing '*' in pattern; success if j reaches the end"]
    B -- yes --> D{"pattern j is '?' or equals s i?"}:::q
    D -- yes --> E["i++, j++"] --> B
    D -- no --> F{"pattern j is '*'?"}:::q
    F -- yes --> G["Remember star = j and mark = i, j++"] --> B
    F -- no --> H{Earlier star exists?}:::q
    H -- yes --> I["Let star absorb one more letter: mark++, i = mark, j = star + 1"] --> B
    H -- no --> X([no match]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Concept only
| Name | One-line idea |
|---|---|
| Suffix automaton | The smallest automaton that accepts every substring of a string; answers "is this a substring?" and counts distinct substrings in linear time. |
| Eertree (palindromic tree) | A tree whose nodes are all distinct palindromes of a string. |
| Finite-automaton matching | Pre-build a state machine for the pattern; scan text in exactly `n` steps. |
| Full Boyer-Moore | Horspool plus the "good suffix" rule for even bigger skips. |
| Generalized suffix array | Suffix array for several strings joined with separators. |

---

## 23. Heap and Priority-Queue Algorithms

A **heap** keeps the smallest (or largest) item on top. See [Section 7.6](#76-binary-heap-min-heap-and-max-heap) for how a heap works. Push and pop cost O(log n); peek costs O(1).

```mermaid
flowchart TD
    S([Which heap trick?]):::s --> A{Need the K biggest or smallest?}:::q
    A -- yes --> A1["Keep a heap of size K"]
    A -- no --> B{Merge sorted lists?}:::q
    B -- yes --> B1["K-way merge"]
    B -- no --> C{Middle value of a stream?}:::q
    C -- yes --> C1["Two heaps: max-heap + min-heap"]
    C -- no --> D{Sort in place?}:::q
    D -- yes --> D1["Heap sort"]
    D -- no --> E{Cheapest next edge or vertex?}:::q
    E -- yes --> E1["Dijkstra / Prim"]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 23.1 Building and sorting
#### Heapify (build a heap fast)
- **Idea:** Start from the **last parent** and **sift down** each node. Most nodes are near the bottom and move very little.
- **Cost:** O(n) (not O(n log n)).
- **Code:** `intheap_from_array` in C; building happens inside `heapSort` in Java and Swift.

```mermaid
flowchart TD
    A([i = last parent index]):::s --> B{i >= 0?}:::q
    B -- no --> Z([heap ready]):::s
    B -- yes --> C[Sift down node i: swap with smaller child while child is smaller]
    C --> D["i--"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Heap sort
- **Idea:** Build a max-heap, then repeatedly **swap the root with the last item** and shrink the heap.
- **Cost:** O(n log n), O(1) extra space, not stable.
- **Code:** `heapSort` / `heap_sort`.

```mermaid
flowchart TD
    A([Build max-heap]):::s --> B{Heap size > 1?}:::q
    B -- no --> Z([sorted]):::s
    B -- yes --> C[Swap root with last item of heap]
    C --> D[Shrink heap by one - the last item is now in its final place]
    D --> E[Sift the new root down] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 23.2 Top-K family
#### Kth largest element
- **Idea:** Keep a **min-heap of size K**. When a new number is bigger than the root, replace the root. The root at the end is the Kth largest.
- **Cost:** O(n log K).
- **Code:** `kthLargest` / `kth_largest`.

```mermaid
flowchart TD
    A([min-heap empty]):::s --> B[Take the next number x]
    B --> C{Heap size < K?}:::q
    C -- yes --> D[Push x]
    C -- no --> E{x > heap top?}:::q
    E -- yes --> F[Pop top, push x]
    E -- no --> G[Ignore x]
    D --> H{More numbers?}:::q
    F --> H
    G --> H
    H -- yes --> B
    H -- no --> Z([Answer = heap top]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Top-K frequent elements
- **Idea:** Count with a hash map, then keep the K most frequent in a heap (or sort the counts).
- **Cost:** O(n log K). **Code:** `topKFrequent` / `top_k_frequent`.

#### K-way merge
- **Idea:** Put the **first item of each sorted list** in a min-heap. Pop the smallest, then push the next item from the same list.
- **Real-life picture:** Merging K queues of people by height into one line.
- **Cost:** O(N log K) where N = total items.
- **Code:** `kWayMerge` / `k_way_merge`.

```mermaid
flowchart TD
    A([Push the first item of each list]):::s --> B{Heap empty?}:::q
    B -- yes --> Z([merged output complete]):::s
    B -- no --> C[Pop smallest, append to output]
    C --> D{That list has a next item?}:::q
    D -- yes --> E[Push the next item from that list]
    D -- no --> B
    E --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 23.3 Running median with two heaps
- **Idea:** Keep the **smaller half** in a max-heap and the **bigger half** in a min-heap. Their tops are the middle values. Keep the sizes equal (or differing by one).
- **Cost:** O(log n) per insert, O(1) to read the median.
- **Code:** `MedianFinder` / `MedianFinder`, `median_add`, `median_get`.

```mermaid
flowchart TD
    A([New number x]):::s --> B{x <= top of small-half max-heap?}:::q
    B -- yes --> C[Push to max-heap]
    B -- no --> D[Push to min-heap]
    C --> E{Sizes differ by more than 1?}:::q
    D --> E
    E -- yes --> F[Move the top of the bigger heap to the other]
    E -- no --> G
    F --> G{Total count odd?}:::q
    G -- yes --> H([Median = top of the bigger heap]):::s
    G -- no --> I([Median = average of both tops]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 23.4 Lazy deletion and heap-powered graph algorithms
| Name | Idea | Where |
|---|---|---|
| Lazy deletion | Heaps cannot remove from the middle quickly. Instead leave stale items inside and **skip them when popped** (e.g. "is this distance outdated?"). | Used inside Dijkstra |
| Dijkstra with a heap | Pop the closest unfinished vertex, relax its edges. | [21.3](#213-shortest-paths) |
| Prim with a heap | Pop the cheapest edge leaving the tree. | [21.4](#214-minimum-spanning-tree-mst) |
| Leftist heap | A heap whose merge is O(log n). | `LeftistHeap`, [7.6](#76-binary-heap-min-heap-and-max-heap) |

---

## 24. Bit Manipulation Algorithms

Computers store numbers as bits (0 or 1). Working on bits directly is **very fast** and gives neat tricks. Quick operator reminder:

| Operator | Meaning | Example |
|---|---|---|
| `&` | AND: 1 only if both are 1 | `6 & 3 = 2` |
| `\|` | OR: 1 if either is 1 | `6 \| 3 = 7` |
| `^` | XOR: 1 if they differ | `6 ^ 3 = 5` |
| `~` | NOT: flip every bit | `~0 = -1` |
| `<<` / `>>` | Shift left / right (multiply / divide by 2 per step) | `1 << 3 = 8` |

```mermaid
flowchart TD
    S([Bit trick needed]):::s --> A{Change ONE bit?}:::q
    A -- yes --> A1["set: x OR 1<<i<br/>clear: x AND NOT 1<<i<br/>toggle: x XOR 1<<i<br/>check: x>>i AND 1"]
    A -- no --> B{Count bits or test power of two?}:::q
    B -- yes --> B1["Kernighan popcount<br/>x AND x-1"]
    B -- no --> C{Find the one unpaired number?}:::q
    C -- yes --> C1["XOR everything"]
    C -- no --> D{All subsets of a small set?}:::q
    D -- yes --> D1["Loop mask 0 to 2^n - 1"]
    D -- no --> E{Max XOR?}:::q
    E -- yes --> E1["XOR basis or bitwise trie"]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 24.1 Single-bit operations
| Operation | Formula | Code |
|---|---|---|
| Set bit `i` to 1 | `x \| (1 << i)` | `setBit` / `set_bit` |
| Clear bit `i` to 0 | `x & ~(1 << i)` | `clearBit` / `clear_bit` |
| Toggle bit `i` | `x ^ (1 << i)` | `toggleBit` / `toggle_bit` |
| Check bit `i` | `(x >> i) & 1` | `checkBit` / `check_bit` |

### 24.2 Counting and testing
#### Kernighan popcount (count set bits)
- **Idea:** `x & (x - 1)` **removes the lowest 1-bit**. Count how many times you can do it before `x` becomes 0.
- **Cost:** O(number of 1 bits).
- **Code:** `countSetBits` / `count_set_bits`.

```mermaid
flowchart TD
    A([count = 0]):::s --> B{x != 0?}:::q
    B -- no --> Z([return count]):::s
    B -- yes --> C["x = x AND x-1  (drop lowest 1-bit)"]
    C --> D["count++"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

- **Power of two test:** a power of two has exactly one 1-bit, so `x > 0 and (x & (x-1)) == 0`. Code: `isPowerOfTwo` / `is_power_of_two`.

#### Reverse bits
- **Idea:** Take the lowest bit of `x`, push it into the result from the right, shift `x` right; repeat 32 times.
- **Code:** `reverseBits` / `reverse_bits`.

### 24.3 Gray code
- **Idea:** A sequence where **neighbouring numbers differ by exactly one bit**. Formula: `gray(n) = n XOR (n >> 1)`.
- **Used in:** rotary encoders, error-resistant counters.
- **Code:** `grayCode` / `gray_code`.
- **Remember:** 0, 1, 3, 2, 6, 7, 5, 4 for n = 0..7.

### 24.4 XOR tricks
#### Single number
- **Idea:** `a ^ a = 0` and `a ^ 0 = a`. XOR all numbers: pairs cancel, the **lonely number** remains.
- **Cost:** O(n), O(1) space. **Code:** `singleNumber` / `single_number`.

```mermaid
flowchart TD
    A([result = 0]):::s --> B[Take next number v]
    B --> C["result = result XOR v"]
    C --> D{More numbers?}:::q
    D -- yes --> B
    D -- no --> Z([result = the unpaired number]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### XOR basis (linear basis) and maximum XOR
- **Idea:** Keep at most 31 numbers, each owning a **different highest bit**. Any XOR of input numbers can be made from them. To get the max XOR, go from the high bit down and XOR whenever it makes the answer bigger.
- **Cost:** O(31) per insert.
- **Code:** `XorBasis` / `xb_insert`, `xb_max_xor`.

```mermaid
flowchart TD
    A([Insert v]):::s --> B[For bit from 30 down to 0]
    B --> C{Bit set in v?}:::q
    C -- no --> B
    C -- yes --> D{Basis slot for this bit empty?}:::q
    D -- yes --> E[Store v there, stop]
    D -- no --> F["v = v XOR basis[bit]"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Bitwise trie and maximum XOR pair
- **Idea:** Store numbers as 0/1 paths in a binary trie. For each number, walk the trie preferring the **opposite bit** at each level to make the XOR large.
- **Cost:** O(31 n). **Code:** `maxXorPair` / `max_xor_pair`.

### 24.5 Bitmask subsets and bitset DP
- **Subsets by mask:** for `n` items, every number `mask` from `0` to `2^n - 1` is a subset: bit `i` set means item `i` is in. Code: `subsetsByMask` / `subsets_by_mask`.

```mermaid
flowchart TD
    A([mask = 0]):::s --> B{mask < 2^n?}:::q
    B -- no --> Z([all subsets listed]):::s
    B -- yes --> C[For each i: if bit i of mask is set, include item i]
    C --> D["mask++"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

- **Fast exponentiation by bits:** see [Section 25.2](#252-modular-arithmetic) (`modPow` reads the exponent bit by bit).
- **Bitset DP:** use a long row of bits as a DP table so one shift-and-OR updates many cells at once (for example subset-sum is `bits |= bits << value`). Concept: it divides the work by the word size (32 or 64).

---

## 25. Mathematical and Number-Theoretic Algorithms

```mermaid
flowchart TD
    S([What maths problem?]):::s --> A{Common divisor or multiple?}:::q
    A -- yes --> A1["GCD / LCM / Extended Euclid"]
    A -- no --> B{Big power or remainder?}:::q
    B -- yes --> B1["Modular exponentiation, inverse, CRT"]
    B -- no --> C{Primes?}:::q
    C -- yes --> C1{"Many primes or one number?"}:::q
    C1 -- many --> C2["Sieve family"]
    C1 -- one --> C3["Miller-Rabin; Pollard rho to factor"]
    C -- no --> D{Counting arrangements?}:::q
    D -- yes --> D1["Pascal, nCr, Catalan, derangements"]
    D -- no --> E{Equations, roots, area?}:::q
    E -- yes --> E1["Gaussian elimination, Newton, integration"]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 25.1 GCD, LCM and Extended Euclid
#### GCD (Euclid's algorithm)
- **Idea:** `gcd(a, b) = gcd(b, a mod b)`. Repeat until `b` is 0.
- **Real-life picture:** Cutting the biggest square tiles that exactly cover a floor of size a x b.
- **Cost:** O(log min(a, b)).
- **Code:** `gcd` / `gcd_ll`.

```mermaid
flowchart TD
    A([gcd a, b]):::s --> B{b == 0?}:::q
    B -- yes --> Z([answer = a]):::s
    B -- no --> C["t = a mod b, a = b, b = t"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

- **LCM:** `lcm(a, b) = a / gcd(a, b) * b`. Code: `lcm` / `lcm_ll`.
- **Extended Euclid:** also finds `x, y` with `a*x + b*y = gcd(a, b)`. These are the key to modular inverses. Code: `extendedGcd` / `extended_gcd`.

### 25.2 Modular arithmetic
#### Modular exponentiation (fast power)
- **Idea:** Compute `base^exp mod m` by **squaring**: if the exponent is even, square the base and halve the exponent; if odd, multiply the answer by the base first.
- **Cost:** O(log exp).
- **Code:** `modPow` / `mod_pow`.

```mermaid
flowchart TD
    A([result = 1]):::s --> B{exp > 0?}:::q
    B -- no --> Z([return result]):::s
    B -- yes --> C{exp is odd?}:::q
    C -- yes --> D["result = result * base mod m"]
    C -- no --> E
    D --> E["base = base * base mod m, exp = exp / 2"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Modular inverse
- **Idea:** The number `x` with `a * x = 1 (mod m)`. It exists only when `gcd(a, m) = 1`. Get it from Extended Euclid.
- **Used for:** "division" under a modulus. **Code:** `modInverse` / `mod_inverse`.

#### Chinese Remainder Theorem (CRT)
- **Idea:** If `x = r1 (mod m1)` and `x = r2 (mod m2)` with coprime moduli, there is **one** answer modulo `m1 * m2`. Combine the equations one at a time.
- **Code:** `crt`.

### 25.3 Primes and factors
#### Euler totient
- **Idea:** `phi(n)` = how many numbers from 1 to n are coprime with n. Factor `n` and apply `n * (1 - 1/p)` for each prime factor `p`.
- **Code:** `eulerTotient` / `euler_totient`; `primeFactors` / `prime_factors` for the factor list.

#### Sieve of Eratosthenes
- **Idea:** Write 2..n. Take the smallest unmarked number as prime and **cross out its multiples**. Start crossing at `p*p`.
- **Cost:** O(n log log n).
- **Code:** `sieve`.

```mermaid
flowchart TD
    A([All numbers 2..n marked prime]):::s --> B[p = 2]
    B --> C{"p * p <= n?"}:::q
    C -- no --> Z([unmarked numbers are primes]):::s
    C -- yes --> D{p still marked prime?}:::q
    D -- yes --> E["Cross out p*p, p*p + p, p*p + 2p ... up to n"]
    D -- no --> F
    E --> F["p++"] --> C
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

| Related | Idea | Code |
|---|---|---|
| Segmented sieve | Sieve small primes first, then cross out multiples inside a window `[lo, hi]`; needs little memory. | `segmentedSieve` / `segmented_sieve` |
| Linear sieve | Every number is crossed out exactly once, by its **smallest prime factor**; gives the factor table. | `linearSieveSpf` / `linear_sieve_spf` |

#### Miller-Rabin primality test
- **Idea:** For a candidate `n`, write `n - 1 = 2^s * d` and test a few bases. A prime always passes; a composite fails for most bases. With fixed bases it is **exact for 64-bit** numbers.
- **Cost:** O(k log^2 n).
- **Code:** `isPrime` / `is_prime`.

```mermaid
flowchart TD
    A([n]):::s --> B{n < 2 or small prime check?}:::q
    B -- decided --> Z1([answer]):::s
    B -- no --> C["Write n-1 = 2^s * d"]
    C --> D[For each test base a]
    D --> E["x = a^d mod n"]
    E --> F{"x is 1 or n-1?"}:::q
    F -- yes --> D
    F -- no --> G["Square x up to s-1 times; reach n-1?"]
    G -- no --> H([composite]):::s
    G -- yes --> D
    D --> I([all bases passed: prime]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Pollard's rho
- **Idea:** Find a **non-trivial factor** of a big composite number by iterating `x -> x*x + c` and watching for a collision with `gcd`. Fast even for 18-digit numbers.
- **Code:** `pollardRho` / `pollard_rho`.

#### Divisors and Möbius
| Name | Idea | Code |
|---|---|---|
| Divisors | Loop `i` up to `sqrt(n)`; each hit gives `i` and `n / i`. | `divisors` |
| Möbius function | `mu(n)` is 0 if a prime repeats in n, else `(-1)^(number of primes)`. Used in inclusion-exclusion counting. | `mobius` |

### 25.4 Combinatorics (counting)
| Name | Meaning | Code |
|---|---|---|
| Factorial | `n! = 1*2*...*n` (arrangements of n items) | `factorial` |
| nCr | Ways to choose `r` of `n`: `n! / (r! (n-r)!)` | `nCr` / `ncr` |
| Pascal's triangle | Each entry is the sum of the two above it; entry = nCr | `pascal` |
| nCr mod p | Use modular inverse of factorials when `p` is prime | `nCrMod` / `ncr_mod` |
| Catalan number | Count of balanced bracket strings, binary trees, etc.: `C(2n, n) / (n+1)` | `catalan` |
| Derangements | Permutations where nobody stays in place: `D(n) = (n-1)(D(n-1) + D(n-2))` | `derangements` |
| Stars and bars | Ways to split `n` identical items into `k` boxes: `C(n+k-1, k-1)` | `starsAndBars` / `stars_and_bars` |

```mermaid
flowchart TD
    A([Pascal row r]):::s --> B["Start with 1"]
    B --> C["Each next cell = cell above-left + cell above"]
    C --> D["Row ends with 1"]
    D --> E([Cell r, k equals nCr]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
```

### 25.5 Numerical methods
| Name | Idea | Code |
|---|---|---|
| Newton's square root | Improve a guess `g` by `g = (g + x/g) / 2`; converges very fast. | `newtonSqrt` / `newton_sqrt` |
| Matrix power | Square the matrix repeatedly (like fast power). | `matPow` / `mat_pow` |
| Fibonacci by matrix | `[[1,1],[1,0]]^n` holds Fib numbers: O(log n). | `fibMatrix` / `fib_matrix` |
| Gaussian elimination | Make the matrix triangular row by row, then back-substitute to solve linear equations. | `gaussianSolve` / `gaussian_solve` |
| Numerical integration | Approximate area under a curve with many thin trapezoids. | `integrate` |
| FFT polynomial multiply | Multiply two polynomials in O(n log n) by going to "frequency space" and back. | `polyMultiplyFft` / `poly_multiply_fft` |

```mermaid
flowchart TD
    A([Guess g = x]):::s --> B["g_new = (g + x / g) / 2"]
    B --> C{"g_new close to g?"}:::q
    C -- no --> D["g = g_new"] --> B
    C -- yes --> Z([sqrt x = g_new]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Concept only
| Name | One-line idea |
|---|---|
| NTT (Number Theoretic Transform) | FFT done with integers modulo a prime, so no rounding errors. |
| Burnside's lemma | Count distinct arrangements when rotations or flips count as the same. |
| Fermat's little theorem | `a^(p-1) = 1 (mod p)` for prime `p`; gives a quick inverse `a^(p-2)`. |
| Wilson's theorem | `p` is prime exactly when `(p-1)! = -1 (mod p)`. |
| Fast inverse square root | A famous bit-level trick for an approximate `1/sqrt(x)`. |

---

## 26. Computational Geometry

Points, lines and polygons. We use **integer coordinates** where possible so there are no rounding surprises.

```mermaid
flowchart TD
    S([Geometry question]):::s --> A{Which side is a point on?}:::q
    A -- yes --> A1["Cross product / orientation"]
    A -- no --> B{Do two segments cross?}:::q
    B -- yes --> B1["Segment intersection"]
    B -- no --> C{Inside a polygon?}:::q
    C -- yes --> C1["Ray casting"]
    C -- no --> D{Area?}:::q
    D -- yes --> D1["Shoelace"]
    D -- no --> E{Outer boundary of points?}:::q
    E -- yes --> E1["Convex hull"]
    E -- no --> F{Nearest two points?}:::q
    F -- yes --> F1["Closest pair"]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 26.1 Building blocks
| Name | Idea | Code |
|---|---|---|
| Distance | `sqrt(dx² + dy²)` | `distance` / `distance_pts` |
| Dot product | `ax*bx + ay*by`; 0 means a right angle, positive means pointing roughly the same way. | `dot` |
| Cross product | `(a-o) x (b-o)`; the sign tells the turn direction, the size is twice the triangle area. | `cross` |
| Orientation | Sign of the cross product: +1 anticlockwise, -1 clockwise, 0 in a straight line. | `orientation` |
| Point-line distance | `abs(cross) / length of segment` | `pointLineDistance` / `point_line_distance` |

```mermaid
flowchart TD
    A([Points a, b, c]):::s --> B["v = cross of a to b and a to c"]
    B --> C{v > 0?}:::q
    C -- yes --> D([Anticlockwise turn]):::s
    C -- no --> E{v < 0?}:::q
    E -- yes --> F([Clockwise turn]):::s
    E -- no --> G([Collinear - same line]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 26.2 Segment intersection
- **Idea:** Segments `ab` and `cd` cross if `c` and `d` are on **opposite sides** of `ab` **and** `a` and `b` are on opposite sides of `cd`. Handle collinear touching as a special case.
- **Code:** `segmentsIntersect` / `segments_intersect`.

```mermaid
flowchart TD
    A([Segments ab and cd]):::s --> B["o1 = orient a,b,c  o2 = orient a,b,d<br/>o3 = orient c,d,a  o4 = orient c,d,b"]
    B --> C{o1 != o2 and o3 != o4?}:::q
    C -- yes --> Y([They intersect]):::s
    C -- no --> D{A collinear point lies on the other segment?}:::q
    D -- yes --> Y
    D -- no --> N([They do not intersect]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 26.3 Polygons
#### Point in polygon (ray casting)
- **Idea:** Shoot a ray to the right from the point and **count edge crossings**. Odd = inside, even = outside.
- **Cost:** O(n). **Code:** `pointInPolygon` / `point_in_polygon`.

```mermaid
flowchart TD
    A([inside = false]):::s --> B[For each polygon edge]
    B --> C{Edge straddles the point's y and the crossing is to the right?}:::q
    C -- yes --> D["Flip inside"]
    C -- no --> E
    D --> E{More edges?}:::q
    E -- yes --> B
    E -- no --> Z([return inside]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Polygon area (shoelace)
- **Idea:** Sum `x_i * y_(i+1) - x_(i+1) * y_i` over all edges, take the absolute value, halve it.
- **Cost:** O(n). **Code:** `polygonArea` / `polygon_area`.

### 26.4 Convex hull
- **Idea:** The convex hull is the shape you get by stretching a **rubber band** around all the points. Monotone chain: sort the points, build the lower hull and the upper hull, and **pop the last point whenever the turn is not anticlockwise**.
- **Cost:** O(n log n).
- **Code:** `convexHull` / `convex_hull`.

```mermaid
flowchart TD
    A([Sort points by x then y]):::s --> B[Build lower hull: for each point p]
    B --> C{"Last two hull points + p make a non-left turn?"}:::q
    C -- yes --> D[Pop last hull point] --> C
    C -- no --> E[Push p]
    E --> F{More points?}:::q
    F -- yes --> B
    F -- no --> G[Repeat in reverse order for the upper hull]
    G --> H([Join both parts: the hull]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 26.5 Closest pair of points
- **Idea (divide and conquer):** Sort by x, split in half, solve each half, let `d` be the smaller answer. Then check only points within `d` of the dividing line, sorted by y; each needs comparing with just a few neighbours.
- **Cost:** O(n log n). **Code:** `closestPair` / `closest_pair`.

```mermaid
flowchart TD
    A([Points sorted by x]):::s --> B{Few points?}:::q
    B -- yes --> C[Brute force all pairs]
    B -- no --> D[Split at the middle and recurse on both halves]
    D --> E["d = min of the two answers"]
    E --> F["Collect points within d of the middle line"]
    F --> G["Compare each strip point with the next few by y"]
    G --> H([Answer = smallest distance found]):::s
    C --> H
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Concept only
| Name | One-line idea |
|---|---|
| Graham scan, Jarvis march (gift wrapping), QuickHull | Other ways to build a convex hull (sort by angle / wrap around / split like quicksort). |
| Rotating calipers | Spin a pair of parallel lines around a hull to get diameter or width in O(n). |
| Half-plane intersection | Region satisfying many "one side of a line" constraints. |
| Voronoi diagram / Delaunay triangulation | Regions closest to each point / the best-shaped triangles joining them. |
| Minkowski sum | "Add" two shapes: used in collision and motion planning. |

---

## 27. Randomized Algorithms

These use random numbers to get **simple code, good average speed, or a good chance of the right answer**.

```mermaid
flowchart TD
    S([Randomized algorithm]):::s --> A{Is the answer always correct?}:::q
    A -- "yes, only the running time is random" --> B["Las Vegas<br/>randomized quicksort / quickselect"]
    A -- "no, small chance of a wrong answer" --> C["Monte Carlo<br/>Karger min-cut, Miller-Rabin"]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

| Type | Answer | Time | Example |
|---|---|---|---|
| **Las Vegas** | Always correct | Random (fast on average) | Randomized quicksort |
| **Monte Carlo** | Correct with high probability | Fixed | Karger min-cut, Miller-Rabin |

### 27.1 Fisher-Yates shuffle
- **Idea:** Go from the last position down to 1. Swap the current item with a **random item at or before it**. Every ordering is equally likely.
- **Real-life picture:** Drawing cards from a hat one by one and placing them in a new row.
- **Cost:** O(n).
- **Code:** `shuffle`.

```mermaid
flowchart TD
    A([i = n - 1]):::s --> B{i > 0?}:::q
    B -- no --> Z([shuffled]):::s
    B -- yes --> C["j = random number from 0 to i"]
    C --> D["Swap a i and a j"]
    D --> E["i--"] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 27.2 Reservoir sampling
- **Idea:** Pick `k` random items from a stream of **unknown length** using only `k` slots. Keep the first `k`. For item number `i` (counting from 1) after that, pick a random number `r` in `0..i-1`; if `r < k`, overwrite slot `r`.
- **Cost:** O(n), O(k) memory.
- **Code:** `reservoirSample` / `reservoir_sample`.

```mermaid
flowchart TD
    A([Fill reservoir with the first k items]):::s --> B[Read next item number i]
    B --> C["r = random in 0 to i-1"]
    C --> D{r < k?}:::q
    D -- yes --> E["Replace reservoir r with the item"]
    D -- no --> F[Discard item]
    E --> G{Stream ended?}:::q
    F --> G
    G -- no --> B
    G -- yes --> Z([Reservoir is a fair sample]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 27.3 Randomized quickselect and quicksort
- **Idea:** Choose the pivot at **random** so no special input can always force the worst case. Expected time is O(n) for quickselect and O(n log n) for quicksort.
- **Code:** `quickselect`; sorting in [14](#14-sorting-algorithms).

### 27.4 Karger's min-cut
- **Idea:** Pick a **random edge** and merge its two ends into one vertex. Repeat until two vertices remain; the edges between them form a cut. Repeat the whole process many times and keep the smallest cut found.
- **Real-life picture:** Gluing neighbouring towns together at random until two big regions remain.
- **Type:** Monte Carlo.
- **Code:** `kargerMinCut` / `karger_min_cut`.

```mermaid
flowchart TD
    A([Start with n vertices]):::s --> B{More than 2 vertices?}:::q
    B -- yes --> C[Pick a random remaining edge u-v]
    C --> D[Merge v into u and remove self-loops]
    D --> B
    B -- no --> E["Cut size = edges left between the two vertices"]
    E --> F{Tried enough times?}:::q
    F -- no --> A
    F -- yes --> Z([Return smallest cut seen]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 27.5 Randomization inside data structures
| Name | How randomness helps | See |
|---|---|---|
| Treap | Random priorities keep the BST balanced on average. | [7.4](#74-self-balancing-bsts) |
| Skip list | Each item gets a random height (coin flips). | [3.3](#33-skip-list) |
| Bloom filter, hashing | Random-looking hashes spread items evenly. | [Section 11](#11-probabilistic-and-approximate-data-structures) |

---

## 28. Approximation and Optimization Algorithms

Some problems (NP-hard) have no known fast exact solution. These methods give a **good-enough answer quickly**.

```mermaid
flowchart TD
    S([Hard optimisation problem]):::s --> A{Need a guarantee on quality?}:::q
    A -- yes --> B["Approximation algorithm<br/>vertex cover, set cover"]
    A -- no --> C{Rough landscape with many local peaks?}:::q
    C -- yes --> D["Simulated annealing,<br/>genetic algorithm, tabu"]
    C -- no --> E["Hill climbing"]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 28.1 Hill climbing
- **Idea:** Look at your neighbours; **move to a better one**; stop when none is better.
- **Real-life picture:** Climbing a hill in fog by always stepping uphill. You may end on a small hill, not the highest.
- **Weak point:** gets stuck in **local optima**.
- **Code:** `hillClimb` / `hill_climb`.

```mermaid
flowchart TD
    A([Start at a random point]):::s --> B[Check neighbours]
    B --> C{Any neighbour better?}:::q
    C -- yes --> D[Move to the best one] --> B
    C -- no --> Z([Stop: local peak]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 28.2 Simulated annealing
- **Idea:** Like hill climbing, but sometimes **accept a worse move**, with a probability that shrinks as the "temperature" cools. This lets the search escape local peaks.
- **Real-life picture:** Metal cooling slowly into a strong crystal.
- **Code:** `simulatedAnnealing` / `simulated_annealing`.

```mermaid
flowchart TD
    A([Pick start, high temperature T]):::s --> B[Propose a random nearby move]
    B --> C{Move is better?}:::q
    C -- yes --> D[Accept]
    C -- no --> E{"Random number < exp(-worse by / T)?"}:::q
    E -- yes --> D
    E -- no --> F[Reject]
    D --> G["Cool: T = T * 0.99"]
    F --> G
    G --> H{T low enough?}:::q
    H -- no --> B
    H -- yes --> Z([Best solution seen]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 28.3 Approximation algorithms
#### Vertex cover (2-approximation)
- **Idea:** Pick any uncovered edge, add **both** its endpoints to the cover, delete every edge touching them, repeat. The answer is **at most twice** the best possible size.
- **Code:** `vertexCoverApprox` / `vertex_cover_approx`.

```mermaid
flowchart TD
    A([cover = empty]):::s --> B{Any uncovered edge u-v?}:::q
    B -- no --> Z([Return cover]):::s
    B -- yes --> C[Add u and v to the cover]
    C --> D[Mark every edge touching u or v as covered] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Greedy set cover
- **Idea:** Repeatedly pick the set that covers the **most still-uncovered items** until everything is covered. Quality is within about `ln n` of the best.
- **Code:** `setCoverGreedy` / `set_cover_greedy`.

```mermaid
flowchart TD
    A([uncovered = whole universe]):::s --> B{uncovered empty?}:::q
    B -- yes --> Z([Return chosen sets]):::s
    B -- no --> C[Pick the set that covers the most uncovered items]
    C --> D[Add it to chosen, remove its items from uncovered] --> B
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Concept only
| Name | One-line idea |
|---|---|
| Genetic algorithm | Keep a population of solutions; combine (crossover) and randomly change (mutation) the best ones, generation by generation. |
| Tabu search | Local search with a memory of recent moves that are forbidden, to avoid going in circles. |
| Linear programming / Simplex | Optimise a linear goal under linear limits by walking along the corners of the feasible region. |
| Integer programming | Linear programming where the answers must be whole numbers; much harder. |
| Constraint programming | Describe rules a solution must satisfy and let a solver search for one. |
| Approximation schemes (PTAS/FPTAS) | Algorithms that get as close to optimal as you like, paying with more time. |

---

## 29. Advanced Algorithmic Techniques

These are "power tools" used mainly in contests and high-performance systems. Each solves **many queries on one data set** quickly.

```mermaid
flowchart TD
    S([Many queries on the same data]):::s --> A{Range query, no updates?}:::q
    A -- yes --> A1{Min or max?}:::q
    A1 -- yes --> A2["Sparse table O 1"]
    A1 -- no --> A3["Prefix sums, Mo's algorithm"]
    A -- no --> B{Range query with updates?}:::q
    B -- yes --> B1["Segment tree, Fenwick, sqrt decomposition"]
    B -- no --> C{Tree questions?}:::q
    C -- yes --> C1["Euler tour, binary lifting, centroid, HLD"]
    C -- no --> D{Undo needed?}:::q
    D -- yes --> D1["Rollback DSU"]
    D -- no --> E{Speed up a DP?}:::q
    E -- yes --> E1["Convex Hull Trick"]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 29.1 Range-query helpers
#### Sparse table
- **Idea:** Pre-compute the minimum of every block of size 1, 2, 4, 8, ... Any range is covered by **two overlapping blocks**, so a query is O(1). Works because overlap does not change a minimum.
- **Cost:** O(n log n) build, O(1) query, no updates.
- **Code:** `SparseTable` / `sparse_min`.

```mermaid
flowchart TD
    A([Level 0 = the array]):::s --> B["Level k i = min of level k-1 i and level k-1 i + 2^(k-1)"]
    B --> C[Query l..r]
    C --> D["k = floor of log2 of length"]
    D --> E["Answer = min of level k l and level k r - 2^k + 1"]
    E --> Z([O 1 answer]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
```

#### Square-root decomposition
- **Idea:** Cut the array into blocks of size about `sqrt(n)`. Keep each block's sum. A query adds whole blocks plus a few single items. An update fixes one block sum.
- **Cost:** O(sqrt n) per query and update.
- **Code:** `SqrtDecomposition` / `sqrtd_sum`, `sqrtd_update`.

```mermaid
flowchart TD
    A([Query sum l..r]):::s --> B[Add single items until l reaches a block start]
    B --> C[Add whole block sums while a full block fits]
    C --> D[Add remaining single items at the end]
    D --> Z([Total]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
```

#### Mo's algorithm
- **Idea:** Answer many range queries **offline** by sorting them by block of `l` and then by `r`. Slide a window `[l, r]` one step at a time, adding or removing one element, and record the answer when the window matches a query.
- **Cost:** about O((n + q) sqrt n).
- **Example:** number of distinct values in each range.
- **Code:** `distinctInRanges` / `distinct_in_ranges`.

```mermaid
flowchart TD
    A([Read all queries]):::s --> B["Sort by (l / block size, r)"]
    B --> C[For each query in that order]
    C --> D["Move window edges l and r one step at a time, updating counts"]
    D --> E[Store the answer for this query]
    E --> F{More queries?}:::q
    F -- yes --> C
    F -- no --> Z([Print answers in original order]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

### 29.2 Tree techniques
#### Euler tour
- **Idea:** Run a DFS and record the **time you enter and leave** each node (`tin`, `tout`). A subtree is then one **contiguous range**, and `v` is an ancestor of `u` if `tin[v] <= tin[u]` and `tout[u] <= tout[v]`.
- **Code:** `EulerTour` / `euler_init`, `euler_is_ancestor`.

#### Binary lifting
- **Idea:** Store the `2^k`-th ancestor of every node. Jump up in powers of two to find an ancestor or the LCA in O(log n).
- **Code:** `BinaryLiftingLCA` / `bl_lca`. Details in [Lowest Common Ancestor](#lowest-common-ancestor-lca).

```mermaid
flowchart TD
    A([LCA of a and b]):::s --> B[Lift the deeper node up so depths match]
    B --> C{Same node now?}:::q
    C -- yes --> Z([That node is the LCA]):::s
    C -- no --> D[For k from high to low]
    D --> E{"up k a != up k b?"}:::q
    E -- yes --> F[Jump both a and b up 2^k]
    E -- no --> G[Try smaller k]
    F --> G
    G --> H([LCA = parent of a]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Subtree sizes, diameter and centroid
| Name | Idea | Code |
|---|---|---|
| Subtree sizes | DFS: size = 1 + sum of children sizes. | `subtreeSizes` / `subtree_sizes` |
| Tree diameter | BFS from anywhere to the farthest node, then BFS again from there; the farthest distance is the diameter. | `treeDiameter` / `tree_diameter_edges` |
| Centroid | A node whose removal leaves every piece with at most n/2 nodes. | `centroid` / `tree_centroid` |

### 29.3 Other techniques
#### Rollback DSU
- **Idea:** A Union-Find **without path compression** and with a stack of changes, so the last union can be **undone**. Needed for offline dynamic connectivity.
- **Code:** `RollbackDSU` / `rdsu_union`, `rdsu_rollback`.

```mermaid
flowchart TD
    A([union a, b]):::s --> B["Find the roots of a and b"]
    B --> C{Same root?}:::q
    C -- yes --> D[Push nothing, return false]
    C -- no --> E["Attach smaller tree under bigger, push the change on a stack"]
    E --> F[Later: rollback pops the stack and restores the two roots]
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Convex Hull Trick (CHT)
- **Idea:** For DPs like `dp[i] = min over j of (m_j * x_i + b_j)`, each `j` is a **line**. Keep only lines that can be the minimum somewhere, then answer each query by binary search.
- **Code:** `ConvexHullTrick` / `cht_add_line`, `cht_query`.

#### Sweep line
- **Idea:** Move an imaginary vertical line across the plane; process **events** (start, end, point) in order, keeping a structure of what the line currently touches. Used for overlapping intervals, meeting rooms and segment intersection.
- **See:** `meetingRooms` / `meeting_rooms` and `minPlatforms` / `min_platforms` in [18](#18-greedy-algorithms).

```mermaid
flowchart TD
    A([Create events: start +1, end -1]):::s --> B[Sort events by position]
    B --> C[Go through events in order]
    C --> D["active = active + event value"]
    D --> E["best = max best, active"]
    E --> F{More events?}:::q
    F -- yes --> C
    F -- no --> Z([best = most overlap]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
    classDef q fill:#fff3cd,stroke:#e0a800,color:#000
```

#### Coordinate compression
- **Idea:** Replace huge values by their **rank** (0, 1, 2, ...) so they fit in a small array or Fenwick tree. Order is preserved.
- **Code:** `compress`.

```mermaid
flowchart TD
    A(["values 900, 5, 70000, 5"]):::s --> B["Sort and remove duplicates: 5, 900, 70000"]
    B --> C["Rank of each value by binary search"]
    C --> Z(["compressed: 1, 0, 2, 0"]):::s
    classDef s fill:#d4edda,stroke:#28a745,color:#000
```

#### Concept only
| Name | One-line idea |
|---|---|
| Li Chao tree | A segment tree over x that stores one line per node; more flexible than Convex Hull Trick. |
| Heavy-Light Decomposition (HLD) | Split a tree into a few long paths so path queries become range queries. |
| Centroid decomposition | Repeatedly remove the centroid to get a tree of depth O(log n) for path questions. |
| Small-to-large merging | When merging two sets always move the **smaller** into the larger: O(n log n) total. |
| Parallel binary search | Binary search many queries together, sharing one sweep per round. |
| Fractional cascading | Share search work between linked sorted lists. |
| Offline dynamic connectivity | Segment tree over time + rollback DSU. |
| Persistent queries | Ask questions about old versions of a structure. |

---

# Final Cheat Sheet

## How to study this guide
1. **Read one section per sitting.** Start with the picture (the flowchart), then the one-line **Idea**.
2. **Say it out loud:** "What does it do, how fast is it, when do I use it?"
3. **Run the code.** Each entry names the function in Java, Swift and C. Run the tests in the `Test/` folder and then change a few lines to see what breaks.
4. **Revisit on a schedule:** after 1 day, 3 days, 1 week and 1 month.

## Complexity cheat sheet
| Speed | Name | Typical examples |
|---|---|---|
| O(1) | Constant | Array index, hash lookup, stack push/pop |
| O(log n) | Logarithmic | Binary search, heap push/pop, balanced BST |
| O(n) | Linear | Scan an array, BFS/DFS (O(V+E)), KMP |
| O(n log n) | Linearithmic | Merge sort, heap sort, Dijkstra with a heap, convex hull |
| O(n²) | Quadratic | Bubble/insertion sort, naive DP tables |
| O(2^n) / O(n!) | Exponential / factorial | Subsets, permutations, brute-force TSP |

## "Which tool?" quick table
| I need to... | Reach for |
|---|---|
| Find something in a sorted array | Binary search |
| Look up by key very fast | Hash table |
| Keep data sorted while inserting | Balanced BST (AVL, red-black) |
| Get the smallest/largest repeatedly | Heap |
| Process in last-in-first-out order | Stack |
| Process in first-in-first-out order | Queue |
| Check "same group?" | Union-Find |
| Prefix search / autocomplete | Trie |
| Shortest path, no weights | BFS |
| Shortest path, weights >= 0 | Dijkstra |
| Order tasks with dependencies | Topological sort |
| Cheapest network connecting all nodes | Kruskal / Prim |
| Optimise with overlapping subproblems | Dynamic programming |
| Try all possibilities with pruning | Backtracking |
| Find a pattern in text | KMP / Z / Rabin-Karp |
| Range sum with updates | Fenwick / Segment tree |
| Is x possibly in the set? (tiny memory) | Bloom filter |

## Self-test checklist
Tick an item only when you can explain it **without looking**.
- [ ] Big-O of common operations on arrays, linked lists, hash tables, heaps, BSTs
- [ ] How BFS and DFS differ and what data structure each uses
- [ ] Why Dijkstra fails with negative edges
- [ ] The 3 steps of dynamic programming: state, transition, base case
- [ ] The backtracking pattern: choose, explore, un-choose
- [ ] KMP prefix function on a short word
- [ ] Euclid's GCD and fast modular power
- [ ] Why `x & (x - 1)` removes the lowest set bit
- [ ] How a heap keeps the smallest on top (sift up / sift down)
- [ ] How Union-Find uses path compression and union by size

---

*End of the guide. Source list: [data_structures_and_algorithms_master_list.md](data_structures_and_algorithms_master_list.md).*
