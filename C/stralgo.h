#ifndef DSA_STRALGO_H
#define DSA_STRALGO_H

/* String algorithms and text structures.
 * Functions returning `char *` or `int *` give you malloc'd memory: free() it.
 * Match functions append the start indexes to an IntVec (iv_init it first). */

#include "common.h"

/* ---- basics ---- */
void char_frequency(const char *s, int freq[26]);
bool is_anagram(const char *a, const char *b);
bool is_palindrome(const char *s);
char *str_reverse(const char *s);

/* ---- pattern matching ---- */
void naive_search(const char *t, const char *p, IntVec *out);
int *prefix_function(const char *p);                       /* KMP failure table, strlen(p) entries */
void kmp_search(const char *t, const char *p, IntVec *out);
void rabin_karp(const char *t, const char *p, IntVec *out);
int *z_function(const char *s);
void z_search(const char *t, const char *p, IntVec *out);
void horspool(const char *t, const char *p, IntVec *out);
/* Aho-Corasick: lower-case letters only. Appends "pattern@index" strings to `out`. */
void aho_corasick(const char *text, const char **patterns, int k, StrVec *out);

/* ---- advanced strings ---- */
char *longest_palindrome(const char *s);                   /* Manacher */
int *suffix_array(const char *s);
int *lcp_array(const char *s, const int *sa);
char *longest_repeated_substring(const char *s);
char *longest_common_substring(const char *a, const char *b);
void lyndon_factorization(const char *s, StrVec *out);
char *bwt(const char *s);                                  /* '$' sentinel is appended */
char *inverse_bwt(const char *last);
char *rle(const char *s);
bool wildcard_match(const char *s, const char *p);         /* '?' = one char, '*' = any run */

/* ---- text structures ---- */
typedef struct { char *buf; int cap, gap_start, gap_end; } GapBuffer;
void gap_init(GapBuffer *g);
void gap_move_cursor(GapBuffer *g, int pos);
void gap_insert(GapBuffer *g, char c);
void gap_backspace(GapBuffer *g);
char *gap_text(const GapBuffer *g);
void gap_free(GapBuffer *g);

typedef struct Rope { struct Rope *left, *right; char *leaf; int weight; } Rope;   /* weight = length of left part */
Rope *rope_new(const char *s);
Rope *rope_concat(Rope *a, Rope *b);
int rope_length(const Rope *r);
char rope_char_at(const Rope *r, int i);
char *rope_to_string(const Rope *r);
void rope_free(Rope *r);

typedef struct { bool from_added; int start, len; } Piece;
typedef struct { char *original; char *added; int added_len, added_cap; Piece *pieces; int npieces, pcap; } PieceTable;
void pt_init(PieceTable *t, const char *original);
void pt_insert(PieceTable *t, int pos, const char *text);
char *pt_text(const PieceTable *t);
void pt_free(PieceTable *t);

typedef struct { const char *base; int from, to; } StringView;   /* a window into a string, no copying */
StringView view_make(const char *base, int from, int to);
int sview_length(StringView v);
char sview_char_at(StringView v, int i);
StringView sview_sub(StringView v, int s, int e);
char *sview_to_string(StringView v);

#endif
