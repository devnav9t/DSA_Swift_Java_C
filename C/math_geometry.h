#ifndef DSA_MATH_GEOMETRY_H
#define DSA_MATH_GEOMETRY_H

/* Bit manipulation, number theory, combinatorics, numerical methods and computational geometry.
 * Functions returning pointers give you malloc'd memory: free() it. */

#include "common.h"

/* ================================= Bits ================================= */
int set_bit(int x, int i);
int clear_bit(int x, int i);
int toggle_bit(int x, int i);
bool check_bit(int x, int i);
int count_set_bits(uint32_t x);                          /* Brian Kernighan: each loop removes the lowest set bit */
bool is_power_of_two(int x);
uint32_t reverse_bits(uint32_t x);
int gray_code(int n);
int single_number(const int *a, int n);                  /* the one value that appears once, others twice */
void subsets_by_mask(const int *a, int n, IntLists *out);
typedef struct { int b[31]; } XorBasis;                  /* linear basis for XOR */
void xb_init(XorBasis *x);
bool xb_insert(XorBasis *x, int v);
int xb_max_xor(const XorBasis *x);

/* =========================== Number theory ============================ */
ll gcd_ll(ll a, ll b);
ll lcm_ll(ll a, ll b);
ll extended_gcd(ll a, ll b, ll *x, ll *y);               /* returns g, with a*x + b*y = g */
ll mod_pow(ll base, ll exp, ll mod);
ll mod_inverse(ll a, ll m);                              /* -1 if no inverse exists */
ll crt(const ll *r, const ll *m, int n);                 /* pairwise coprime moduli */
ll euler_totient(ll n);
int prime_factors(ll n, ll *out);                        /* out needs 64 slots; returns how many (with repeats) */
bool *sieve(int n);                                      /* prime[i] for 0..n */
int *linear_sieve_spf(int n);                            /* smallest prime factor table */
ll *segmented_sieve(ll lo, ll hi, int *count);           /* primes in [lo, hi] */
bool is_prime(ll n);                                     /* deterministic Miller-Rabin for 64-bit */
ll pollard_rho(ll n);                                    /* a non-trivial factor of composite n */
ll *divisors(ll n, int *count);                          /* ascending */
int *mobius(int n);                                      /* mu[0..n] */

/* ============================ Combinatorics ============================ */
ll *pascal(int n);                                       /* (n+1)*(n+1) table, row-major */
ll ncr_mod(int n, int r, ll p);                          /* p prime */
ll catalan(int n);
ll derangements(int n);
ll ncr(int n, int r);
ll stars_and_bars(int n, int k);
ll factorial(int n);

/* ============================== Numerical =============================== */
ll *mat_pow(const ll *a, int n, ll e, ll mod);           /* n*n matrices */
ll fib_matrix(ll n, ll mod);
double newton_sqrt(double x);
bool gaussian_solve(const double *A, const double *b, int n, double *x);   /* A is n*n; false if singular */
double integrate(double (*f)(double), double a, double b, int steps);      /* trapezoid rule */
ll *poly_multiply_fft(const ll *a, int na, const ll *b, int nb);           /* na+nb-1 coefficients */

/* ============================== Geometry ============================== */
typedef struct { ll x, y; } Pt;
ll cross(Pt o, Pt a, Pt b);
ll dot(Pt a, Pt b);
int orientation(Pt a, Pt b, Pt c);                       /* +1 counter-clockwise, -1 clockwise, 0 collinear */
double distance_pts(Pt a, Pt b);
double point_line_distance(Pt p, Pt a, Pt b);
bool segments_intersect(Pt a, Pt b, Pt c, Pt d);
double polygon_area(const Pt *p, int n);                 /* shoelace formula */
bool point_in_polygon(const Pt *poly, int n, double px, double py);
int convex_hull(const Pt *pts, int n, Pt *out);          /* out needs 2n slots; returns hull size (counter-clockwise) */
double closest_pair(const Pt *pts, int n);

#endif
