#ifndef DSA_BACKTRACKING_GREEDY_H
#define DSA_BACKTRACKING_GREEDY_H

/* Backtracking and greedy algorithms.
 * Boards and grids are stored flat: cell (r, c) is b[r * cols + c].
 * Interval/job arrays are flat too: n pairs {a, b} are 2n ints. */

#include "common.h"
#include "graphs.h"

/* ============================ Backtracking ============================ */
void bt_subsets(const int *a, int n, IntLists *out);
void bt_permutations(const int *a, int n, IntLists *out);
void bt_combinations(int n, int k, IntLists *out);                  /* all k-combinations of 1..n */
void bt_combination_sum(const int *c, int n, int target, IntLists *out);   /* candidates may be reused */
int n_queens(int n);                                                /* number of solutions */
bool n_queens_one(int n, int *pos);                                 /* pos[row] = column; pos has n entries */
bool solve_sudoku(int *b);                                          /* 81 cells, 0 = empty, solved in place */
bool rat_in_maze(const int *m, int n, char *path);                  /* path buffer needs n*n+1 chars; 1 = open */
bool word_search(char *g, int rows, int cols, const char *w);
void generate_parentheses(int n, StrVec *out);
void palindrome_partitions(const char *s, StrVec *out);             /* each partition as "a|a|b" */
bool graph_coloring(const Graph *g, int m);
bool hamiltonian_path(const Graph *g);
bool knights_tour(int n, int *board);                               /* board is n*n, filled with move numbers */

/* ============================== Greedy ============================== */
int activity_selection(const int *acts, int n);                     /* n pairs {start, end} */
int erase_overlap_intervals(const int *iv, int n);
double fractional_knapsack(const int *wt, const int *val, int n, int cap);
int job_sequencing(const int *jobs, int n);                         /* n pairs {deadline, profit} */
void huffman(const char *text, char *codes[256]);                   /* codes[c] = malloc'd "0101", or NULL if c is absent */
void huffman_free(char *codes[256]);
int optimal_merge(const int *sizes, int n);
int gas_station(const int *gas, const int *cost, int n);
bool can_jump(const int *a, int n);
int min_platforms(const int *arr, const int *dep, int n);
int min_arrows(const int *pts, int n);                              /* n pairs {xstart, xend} */
int meeting_rooms(const int *iv, int n);
int task_scheduler(const char *tasks, int n);                       /* cooldown n between equal tasks */
int greedy_coins(const int *coins_desc, int k, int amount);         /* -1 if exact change is impossible */

#endif
