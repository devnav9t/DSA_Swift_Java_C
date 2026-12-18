# Data Structures and Algorithms — Master List

## Part I — Data Structures

### 1. Arrays
- Static arrays
- Dynamic arrays
- Multidimensional arrays
- Jagged arrays
- Circular arrays
- Sorted arrays
- Unsorted arrays
- Sparse arrays
- Bit arrays / bit vectors
- Packed arrays
- Parallel arrays
- Difference arrays
- Prefix-sum arrays
- Suffix-sum arrays
- Coordinate-compressed arrays
- Memory-mapped arrays
- Dense matrices
- Sparse matrices
- Diagonal matrices
- Triangular matrices
- Symmetric matrices
- Toeplitz matrices

### 2. Strings and Text Representations
- Character arrays
- Immutable strings
- Mutable strings / string builders
- String buffers
- Substrings and string views
- Ropes
- Piece tables
- Suffix arrays
- LCP (longest common prefix) arrays
- Generalized suffix arrays

### 3. Linked Lists
- Singly linked lists
- Doubly linked lists
- Circular singly linked lists
- Circular doubly linked lists
- Header linked lists
- Sentinel / dummy-node linked lists
- XOR linked lists
- Unrolled linked lists
- Skip lists
- Multilevel linked lists
- Intrusive linked lists

### 4. Hash-based Data Structures
- Hash tables
- Hash maps
- Hash sets
- Multimaps
- Multisets
- Frequency maps / counting maps
- Direct-address tables
- Chained hash tables
- Open-addressing hash tables
  - Linear probing
  - Quadratic probing
  - Double hashing
- Cuckoo hashing
- Robin Hood hashing
- Hopscotch hashing
- Perfect hashing
- Consistent hashing
- Bloom filters
- Counting Bloom filters
- Cuckoo filters
- Quotient filters
- XOR filters
- Ribbon filters
- HyperLogLog
- Count-Min Sketch
- Count Sketch
- MinHash
- SimHash
- Locality-sensitive hashing (LSH)

### 5. Stacks
- Array-based stack
- Linked-list-based stack
- Dynamic stack
- Fixed-size stack
- Monotonic increasing stack
- Monotonic decreasing stack
- Min stack
- Max stack
- Persistent stack
- Two stacks in one array

### 6. Queues and Deques

**Queues**
- Simple queue
- Circular queue
- Array-based queue
- Linked-list-based queue
- Priority queue
- Blocking queue
- Bounded queue
- Delay queue
- Work-stealing queue
- Multilevel priority queue

**Deques**
- Double-ended queue
- Input-restricted deque
- Output-restricted deque
- Monotonic deque

### 7. Trees

**General and binary trees**
- General / N-ary tree
- Rooted tree
- Ordered tree
- Unordered tree
- Forest
- Binary tree
- Full binary tree
- Complete binary tree
- Perfect binary tree
- Balanced binary tree
- Degenerate binary tree
- Skewed binary tree
- Threaded binary tree

**Binary Search Trees and balanced BSTs**
- Binary Search Tree (BST)
- AVL tree
- Red-Black tree
- Splay tree
- Treap
- Scapegoat tree
- Weight-balanced tree
- Randomized BST
- Order-statistic tree

**Multiway search trees**
- 2–3 tree
- 2–3–4 tree
- B-tree
- B+ tree
- B* tree

**Heap trees**
- Binary heap
- Min heap
- Max heap
- D-ary heap
- Binomial heap
- Fibonacci heap
- Pairing heap
- Leftist heap
- Skew heap
- Soft heap

**Range-query and interval trees**
- Segment tree
- Lazy-propagation segment tree
- Persistent segment tree
- Dynamic / implicit segment tree
- Merge-sort tree
- Fenwick tree / Binary Indexed Tree (BIT)
- Interval tree
- Range tree
- Sparse table
- Sqrt tree
- Wavelet tree
- Wavelet matrix

**String and prefix trees**
- Trie / prefix tree
- Compressed trie
- Radix tree
- Patricia trie
- Ternary search tree
- Suffix tree
- Generalized suffix tree
- X-fast trie
- Y-fast trie
- Van Emde Boas tree

**Other specialized trees**
- Cartesian tree
- Expression tree
- Abstract syntax tree (AST)
- Merkle tree
- Persistent tree
- Interval search tree
- Link-cut tree
- Euler-tour tree
- Heavy-light decomposition tree
- Centroid decomposition tree
- Finger tree
- Zipper
- Succinct tree representations

### 8. Graphs

**Graph classifications**
- Directed graph
- Undirected graph
- Mixed graph
- Weighted graph
- Unweighted graph
- Positive-weight graph
- Negative-weight graph
- Connected graph
- Disconnected graph
- Strongly connected graph
- Weakly connected graph
- Simple graph
- Multigraph
- Pseudograph
- Complete graph
- Bipartite graph
- Complete bipartite graph
- Cyclic graph
- Acyclic graph
- Directed acyclic graph (DAG)
- Tree and forest
- Planar graph
- Sparse graph
- Dense graph
- Regular graph
- Eulerian graph
- Hamiltonian graph

**Graph representations**
- Adjacency matrix
- Adjacency list
- Edge list
- Incidence matrix
- Compressed Sparse Row (CSR)
- Compressed Sparse Column (CSC)

**Specialized graph structures**
- Disjoint Set Union (DSU) / Union-Find
- Rollback DSU
- Persistent DSU
- Weighted DSU
- Parity DSU
- Strongly connected component decomposition
- Block-cut tree
- Bridge tree
- Condensation graph
- Residual graph
- Flow network
- Tree decomposition
- SPQR tree

### 9. Disjoint Set Union (Union-Find)
- Basic disjoint-set forest
- Union by rank
- Union by size
- Path compression
- Path halving
- Path splitting
- Rollback DSU
- Persistent DSU
- Weighted DSU
- Parity DSU

### 10. Spatial and Geometric Data Structures
- K-D tree
- Quadtree
- Octree
- R-tree
- R*-tree
- Bounding Volume Hierarchy (BVH)
- Point-region quadtree
- Range tree
- Interval tree
- AABB tree

### 11. Probabilistic and Approximate Data Structures
- Bloom filter
- Counting Bloom filter
- Cuckoo filter
- Quotient filter
- XOR filter
- Ribbon filter
- HyperLogLog
- Count-Min Sketch
- Count Sketch
- MinHash
- SimHash
- Locality-Sensitive Hashing (LSH)

### 12. Caches, Buffers and Advanced Structures
- LRU cache
- LFU cache
- ARC cache
- Circular buffer
- Ring buffer
- Gap buffer
- Rope
- Piece table
- Cache-oblivious structures
- Persistent data structures
- Functional data structures
- Immutable data structures
- Succinct data structures
- Compressed data structures
- Lock-free queues
- Lock-free stacks
- Wait-free data structures
- Bounded MPMC queues
- Skip graphs

---

## Part II — Algorithms

### 13. Searching Algorithms

**Basic searching**
- Linear search
- Sentinel linear search
- Binary search (iterative and recursive)
- Ternary search
- Jump search
- Interpolation search
- Exponential search
- Fibonacci search

**Binary-search variations**
- Lower bound
- Upper bound
- First occurrence
- Last occurrence
- First-true / last-false search
- Search in a rotated sorted array
- Search in a nearly sorted array
- Search in an unbounded / infinite sorted array
- Search in a 2D matrix
- Binary search on the answer
- Parametric search
- Parallel binary search
- Fractional cascading

**Selection and specialized searching**
- Search in a bitonic array
- Galloping search
- Quickselect
- Randomized selection
- Median of medians

### 14. Sorting Algorithms

**Elementary comparison sorts**
- Bubble sort
- Selection sort
- Insertion sort
- Gnome sort
- Comb sort
- Cocktail shaker sort
- Shell sort
- Cycle sort

**Efficient comparison sorts**
- Merge sort
- Quick sort
- Heap sort
- Tree sort
- Introsort
- Timsort
- Smoothsort
- Patience sort

**Non-comparison sorts**
- Counting sort
- Radix sort
- Bucket sort
- Pigeonhole sort
- Flash sort

**Specialized sorting**
- External merge sort
- K-way merge
- Topological sorting
- Bitonic sort
- Odd-even merge sort
- Sorting networks
- Tournament-tree sorting

**Sorting concepts**
- Stable vs unstable sorting
- In-place vs out-of-place sorting
- Adaptive sorting
- Internal vs external sorting
- Comparison-sorting lower bounds
- Custom comparator sorting

### 15. Array and Sequence Algorithms
- Array traversal and transformation
- In-place reversal
- Array partitioning
- Three-way partitioning
- Dutch National Flag algorithm
- Cyclic sort
- Prefix sum
- Suffix sum
- Prefix XOR
- Difference array
- 2D prefix sum
- 2D difference array
- Running aggregates
- Kadane's algorithm
- Maximum-subarray algorithm
- Coordinate compression
- Sweep-line processing
- Meet in the middle
- Sorting plus scanning
- Sorting plus two pointers

### 16. Recursion and Divide-and-Conquer Algorithms

**Recursion forms**
- Linear recursion
- Binary recursion
- Tail recursion
- Mutual recursion
- Tree recursion
- Nested recursion
- Backtracking recursion
- Memoized recursion
- Recursive tree traversal

**Divide and conquer**
- Binary search
- Merge sort
- Quick sort
- Closest pair of points
- Strassen matrix multiplication
- Karatsuba multiplication
- Fast Fourier Transform (FFT)
- Divide-and-conquer DP optimization
- CDQ divide and conquer
- Divide-and-conquer convex hull methods

### 17. Backtracking and Search Algorithms
- Subset generation
- Subsequences generation
- Permutation generation
- Combination generation
- Combination Sum
- N-Queens
- Sudoku solver
- Rat in a Maze
- Word Search
- Palindrome partitioning
- Generate Parentheses
- Graph coloring
- Hamiltonian path search
- Knight's Tour
- Subset Sum search
- Constraint-satisfaction search
- Branch and bound
- Pruning
- Constraint propagation

### 18. Greedy Algorithms
- Activity selection
- Interval scheduling
- Interval partitioning
- Fractional Knapsack
- Job sequencing with deadlines
- Huffman coding
- Optimal merge pattern
- Gas Station
- Jump Game
- Minimum platforms
- Minimum arrows to burst balloons
- Meeting-room scheduling
- Greedy graph coloring
- Kruskal's algorithm
- Prim's algorithm
- Dijkstra's algorithm
- Task scheduling
- Exchange-argument proofs
- Matroid greedy algorithms

### 19. Dynamic Programming

**DP foundations**
- Memoization
- Tabulation
- Top-down DP
- Bottom-up DP
- State definition and transitions
- Space optimization
- Rolling-array DP

**One-dimensional DP**
- Fibonacci DP
- Climbing Stairs
- House Robber
- Maximum Subarray DP
- Decode Ways
- Minimum Cost Climbing Stairs
- Maximum Product Subarray

**Two-dimensional and grid DP**
- Grid DP
- Unique Paths
- Minimum Path Sum
- Obstacle-grid paths
- Matrix Chain Multiplication
- Minimum Falling Path Sum

**Knapsack DP**
- 0/1 Knapsack
- Unbounded Knapsack
- Bounded Knapsack
- Subset Sum
- Equal Partition
- Target Sum
- Coin Change
- Rod Cutting
- Multiple Knapsack

**Subsequence DP**
- Longest Increasing Subsequence (LIS)
- Longest Decreasing Subsequence
- Longest Common Subsequence (LCS)
- Longest Bitonic Subsequence
- Maximum Sum Increasing Subsequence
- Longest Palindromic Subsequence
- Shortest Common Supersequence

**String DP**
- Edit Distance
- Wildcard Matching
- Regular Expression Matching
- Distinct Subsequences
- Interleaving String
- Palindrome Partitioning
- Minimum Insertions to Palindrome
- Word Break
- Scramble String

**Interval and partition DP**
- Matrix Chain Multiplication
- Burst Balloons
- Boolean Parenthesization
- Optimal Binary Search Tree
- Palindrome Partitioning
- Minimum Cost to Cut a Stick
- Strange Printer

**Tree DP**
- Maximum Path Sum
- Tree Diameter
- House Robber III
- Tree Matching
- Rerooting DP
- Subtree DP
- Independent Set on Trees
- Tree Knapsack DP

**Graph DP**
- DAG shortest-path DP
- Longest path in a DAG
- Shortest-path counting
- Bitmask DP on graphs
- Hamiltonian-path DP
- Traveling Salesperson DP

**Advanced DP**
- Digit DP
- Bitmask DP
- Profile DP
- Probability DP
- Expected-value DP
- State-compression DP
- Sum Over Subsets (SOS) DP
- Rerooting DP
- Divide-and-conquer DP optimization
- Convex Hull Trick DP optimization
- Knuth optimization
- Monotonic-queue DP optimization
- Li Chao tree optimization
- WQS binary search / Aliens trick

### 20. Tree Algorithms

**Traversal**
- Preorder traversal
- Inorder traversal
- Postorder traversal
- Level-order traversal
- Zigzag level-order traversal
- Morris traversal
- Iterative DFS
- Recursive DFS
- Boundary traversal
- Vertical-order traversal
- Diagonal traversal
- Reverse level-order traversal

**Binary Search Tree algorithms**
- Search
- Insertion
- Deletion
- Find minimum / maximum
- Inorder successor
- Inorder predecessor
- BST validation
- BST construction
- BST balancing
- Lowest Common Ancestor
- Kth smallest / largest
- Range queries

**Binary tree algorithms**
- Height / depth calculation
- Diameter calculation
- Maximum path sum
- Symmetry checking
- Tree inversion
- Serialization
- Deserialization
- Subtree checking
- Root-to-leaf path search
- Path Sum
- Construction from traversal sequences
- Vertical and horizontal distance calculations

**Advanced tree algorithms**
- Lowest Common Ancestor
- Binary lifting
- Euler Tour technique
- Heavy-Light Decomposition
- Centroid Decomposition
- Tree rerooting
- Tree DP
- Small-to-large merging
- DSU on Tree
- Link-Cut Tree operations
- Virtual-tree construction
- Tree isomorphism
- Tree hashing

### 21. Graph Algorithms

**Traversal and exploration**
- Depth-First Search (DFS)
- Breadth-First Search (BFS)
- Iterative DFS
- Recursive DFS
- Multi-source BFS
- Bidirectional BFS
- 0-1 BFS
- Flood fill
- Connected-components discovery
- Grid traversal

**Cycle detection**
- Cycle detection in undirected graphs
- Cycle detection in directed graphs
- DFS-based cycle detection
- BFS-based cycle detection
- Union-Find-based cycle detection
- Negative-cycle detection

**Shortest paths**
- BFS shortest path
- Dijkstra's algorithm
- Bellman-Ford algorithm
- Floyd-Warshall algorithm
- Johnson's algorithm
- A* search
- 0-1 BFS
- DAG shortest path
- Bidirectional Dijkstra
- SPFA

**Minimum spanning trees**
- Prim's algorithm
- Kruskal's algorithm
- Boruvka's algorithm
- Reverse-delete algorithm
- Minimum spanning forest
- Second-best MST
- Minimum bottleneck spanning tree

**Topological and dependency algorithms**
- Kahn's algorithm
- DFS-based topological sorting
- DAG processing
- Dependency resolution
- Critical Path Method

**Connectivity and decomposition**
- Union-Find
- Connected components
- Strongly Connected Components (SCC)
- Kosaraju's algorithm
- Tarjan's algorithm
- Bridges
- Articulation points
- Biconnected components
- Edge-biconnected components
- Vertex-biconnected components
- 2-edge-connected components
- 2-vertex-connected components

**Network flow and matching**
- Ford-Fulkerson
- Edmonds-Karp
- Dinic's algorithm
- Push-Relabel
- Maximum flow
- Minimum cut
- Minimum-cost maximum flow
- Circulation with demands
- Bipartite matching
- Hopcroft-Karp algorithm

**Other advanced graph algorithms**
- Eulerian path
- Eulerian circuit
- Hierholzer's algorithm
- Hamiltonian path
- Hamiltonian cycle
- Traveling Salesperson Problem
- Chinese Postman Problem
- Graph coloring
- Bipartite graph checking
- Maximum clique
- Maximum independent set
- Treewidth-based algorithms
- Dominator tree
- Transitive closure
- Reachability queries
- Dynamic connectivity
- Offline dynamic connectivity

### 22. String Algorithms

**Basic string processing**
- Character-frequency counting
- Anagram detection
- Palindrome checking
- String reversal
- Substring search
- String comparison
- Lexicographical ordering

**Pattern matching**
- Naive pattern matching
- Knuth-Morris-Pratt (KMP)
- Rabin-Karp
- Z algorithm
- Boyer-Moore
- Boyer-Moore-Horspool
- Aho-Corasick
- Finite-automaton-based matching

**Advanced string algorithms**
- Manacher's algorithm
- Suffix-array construction
- Suffix-tree construction
- Longest Common Prefix (LCP)
- Longest common substring
- Longest repeated substring
- Lyndon factorization
- Duval's algorithm
- Burrows-Wheeler Transform
- Suffix automaton
- Palindromic tree / Eertree
- Rolling hash
- Double hashing
- Trie-based pattern matching
- Wildcard matching

### 23. Heap and Priority-Queue Algorithms
- Heap construction
- Heapify
- Heap sort
- Extract minimum / maximum
- Kth largest element
- Kth smallest element
- Top K frequent elements
- K-way merge
- Median from data stream
- Two-heaps technique
- Running median
- Multiway merge
- Heap-based scheduling
- Lazy deletion in heaps
- Dijkstra with a priority queue
- Prim with a priority queue

### 24. Bit-Manipulation Algorithms
- Bitwise AND, OR, XOR and NOT
- Left shift and right shift
- Set a bit
- Clear a bit
- Toggle a bit
- Check a bit
- Count set bits
- Brian Kernighan's algorithm
- Bit reversal
- Bitmasking
- Subset generation using bitmasks
- Gray-code generation
- Prefix XOR
- XOR basis / linear basis
- Bitwise trie
- Maximum XOR pair
- Fast exponentiation using bits
- Bitset DP

### 25. Mathematical and Number-Theoretic Algorithms

**Number theory**
- Euclidean algorithm
- Extended Euclidean algorithm
- Greatest Common Divisor (GCD)
- Least Common Multiple (LCM)
- Modular arithmetic
- Modular exponentiation
- Modular multiplicative inverse
- Chinese Remainder Theorem
- Euler's totient function
- Fermat's Little Theorem
- Wilson's theorem
- Prime factorization
- Sieve of Eratosthenes
- Segmented sieve
- Linear sieve
- Miller-Rabin primality test
- Pollard's Rho
- Divisor enumeration
- Divisor sieve
- Möbius function
- Inclusion-Exclusion principle

**Combinatorics**
- Permutations
- Combinations
- Binomial coefficients
- Pascal's Triangle
- Catalan numbers
- Pigeonhole principle
- Inclusion-Exclusion
- Derangements
- Stars and Bars
- Combinatorial DP
- Burnside's lemma

**Numerical algorithms**
- Binary exponentiation
- Fast multiplication
- Newton-Raphson method
- Integer square root
- Fast inverse square root
- Matrix exponentiation
- Gaussian elimination
- Gauss-Jordan elimination
- Numerical integration
- Fast Fourier Transform (FFT)
- Number Theoretic Transform (NTT)

### 26. Computational Geometry
- Orientation test
- Cross product
- Dot product
- Point-line distance
- Line intersection
- Segment intersection
- Point-in-polygon
- Polygon area / Shoelace formula
- Convex hull
- Graham scan
- Andrew's monotone chain
- Jarvis march
- QuickHull
- Rotating calipers
- Closest pair of points
- Sweep-line geometry
- Line-segment intersection sweep
- Half-plane intersection
- Voronoi diagram construction
- Delaunay triangulation
- Minkowski sum
- Circle intersection
- Polygon triangulation

### 27. Randomized Algorithms
- Randomized Quick Sort
- Randomized Quickselect
- Reservoir sampling
- Fisher-Yates shuffle
- Monte Carlo algorithms
- Las Vegas algorithms
- Randomized hashing
- Randomized treap
- Skip-list randomization
- Karger's minimum-cut algorithm
- Randomized primality testing
- Randomized approximation algorithms

### 28. Approximation and Optimization Algorithms
- Greedy approximation
- Local search
- Simulated annealing
- Genetic algorithms
- Hill climbing
- Tabu search
- Linear programming
- Simplex algorithm
- Integer programming
- Branch and bound
- Constraint programming
- Approximation schemes
- Set-cover approximation
- Vertex-cover approximation
- Knapsack approximation
- Traveling Salesperson approximation

### 29. Advanced Algorithmic Techniques
- Meet in the middle
- Offline query processing
- Mo's algorithm
- Square-root decomposition
- Sqrt tree
- Sparse table
- Parallel binary search
- Sweep line
- Divide-and-conquer optimization
- Convex Hull Trick
- Li Chao tree
- Heavy-Light Decomposition
- Centroid Decomposition
- Small-to-large merging
- DSU on Tree
- Euler Tour technique
- Binary lifting
- Persistent query processing
- Rollback techniques
- Offline dynamic connectivity
- Randomized hashing
- Coordinate compression
- Fractional cascading
