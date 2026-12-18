#ifndef DSA_DP_H
#define DSA_DP_H

/* Dynamic programming classics. Each function's comment states the DP "state".
 * 2-D grids are stored flat: cell (r, c) is g[r * cols + c]. */

#include "common.h"
#include "trees.h"
#include "graphs.h"

/* foundations */
ll fib_memo(int n, ll *memo);                 /* memo has n+1 entries, all set to -1 beforehand */
ll fib_tab(int n);

/* 1-D DP */
ll climb_stairs(int n);
int house_robber(const int *a, int n);
int min_cost_climbing_stairs(const int *cost, int n);
int decode_ways(const char *s);
int max_product_subarray(const int *a, int n);

/* grid DP */
ll unique_paths(int m, int n);
ll unique_paths_with_obstacles(const int *g, int rows, int cols);
int min_path_sum(const int *g, int rows, int cols);
int min_falling_path_sum(const int *g, int n);

/* knapsack family */
int knapsack01(const int *wt, const int *val, int n, int cap);
int unbounded_knapsack(const int *wt, const int *val, int n, int cap);
bool subset_sum(const int *a, int n, int target);
bool equal_partition(const int *a, int n);
int target_sum(const int *a, int n, int target);
int coin_change_min(const int *coins, int n, int amount);       /* -1 if impossible */
ll coin_change_ways(const int *coins, int n, int amount);
int rod_cutting(const int *price, int np, int n);

/* subsequence DP */
int lis(const int *a, int n);
int lcs(const char *a, const char *b);
char *lcs_string(const char *a, const char *b);                 /* malloc'd */
int longest_palindromic_subsequence(const char *s);
int shortest_common_supersequence_length(const char *a, const char *b);
int max_sum_increasing_subsequence(const int *a, int n);
int longest_bitonic_subsequence(const int *a, int n);

/* string DP */
int edit_distance(const char *a, const char *b);
int distinct_subsequences(const char *s, const char *t);
bool is_interleave(const char *a, const char *b, const char *c);
bool word_break(const char *s, const char **dict, int k);
int min_insertions_to_palindrome(const char *s);
int palindrome_partition_min_cuts(const char *s);

/* interval / partition DP */
int matrix_chain(const int *dims, int nd);
int burst_balloons(const int *nums, int n);
int min_cost_to_cut_stick(int n, const int *cuts, int k);
int boolean_parenthesization(const char *sym, const char *ops);

/* tree DP, bitmask DP, digit DP, SOS DP, DAG DP */
int house_robber_tree(const TreeNode *r);
int tsp(const int *dist, int n);                                 /* n*n matrix */
int count_without_digit4(int n);                                 /* numbers in [1, n] without a digit 4 */
ll *sos_dp(const ll *a, int bits);                               /* 2^bits entries */
int longest_path_dag(const Graph *g);

#endif
