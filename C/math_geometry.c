#include "math_geometry.h"

#define PI_CONST 3.14159265358979323846

/* ================================================================= Bits */

int set_bit(int x, int i) { return x | (1 << i); }
int clear_bit(int x, int i) { return x & ~(1 << i); }
int toggle_bit(int x, int i) { return x ^ (1 << i); }
bool check_bit(int x, int i) { return ((x >> i) & 1) == 1; }

int count_set_bits(uint32_t x) {
    int c = 0;
    while (x != 0) { x &= x - 1; c++; }
    return c;
}

bool is_power_of_two(int x) { return x > 0 && (x & (x - 1)) == 0; }

uint32_t reverse_bits(uint32_t x) {
    uint32_t r = 0;
    for (int i = 0; i < 32; i++) { r = (r << 1) | (x & 1u); x >>= 1; }
    return r;
}

int gray_code(int n) { return n ^ (n >> 1); }

int single_number(const int *a, int n) {
    int x = 0;
    for (int i = 0; i < n; i++) x ^= a[i];
    return x;
}

void subsets_by_mask(const int *a, int n, IntLists *out) {
    IntVec cur;
    iv_init(&cur);
    for (int mask = 0; mask < (1 << n); mask++) {
        iv_clear(&cur);
        for (int i = 0; i < n; i++) if ((mask >> i) & 1) iv_push(&cur, a[i]);
        il_push(out, cur.data, cur.len);
    }
    iv_free(&cur);
}

void xb_init(XorBasis *x) { memset(x->b, 0, sizeof x->b); }

bool xb_insert(XorBasis *x, int v) {
    for (int i = 30; i >= 0; i--) {
        if (((v >> i) & 1) == 0) continue;
        if (x->b[i] == 0) { x->b[i] = v; return true; }
        v ^= x->b[i];
    }
    return false;
}

int xb_max_xor(const XorBasis *x) {
    int r = 0;
    for (int i = 30; i >= 0; i--) if ((r ^ x->b[i]) > r) r ^= x->b[i];
    return r;
}

/* ======================================================== Number theory */

ll gcd_ll(ll a, ll b) {
    while (b != 0) { ll t = a % b; a = b; b = t; }
    return a < 0 ? -a : a;
}

ll lcm_ll(ll a, ll b) { return a / gcd_ll(a, b) * b; }

ll extended_gcd(ll a, ll b, ll *x, ll *y) {
    if (b == 0) { *x = 1; *y = 0; return a; }
    ll x1, y1;
    ll g = extended_gcd(b, a % b, &x1, &y1);
    *x = y1;
    *y = x1 - (a / b) * y1;
    return g;
}

/* a*b mod m without overflow */
static ll mulmod(ll a, ll b, ll m) {
#if defined(__SIZEOF_INT128__) && !defined(_WIN32)   /* Windows linkers lack the 128-bit helper routines */
    return (ll)((unsigned __int128)a * (unsigned __int128)b % (unsigned __int128)m);
#else
    ll r = 0;
    a %= m;
    while (b > 0) {                                    /* double-and-add */
        if (b & 1) r = (r + a) % m;
        a = (a * 2) % m;
        b >>= 1;
    }
    return r;
#endif
}

ll mod_pow(ll base, ll exp, ll mod) {
    ll r = 1 % mod;
    base = ((base % mod) + mod) % mod;
    while (exp > 0) {
        if (exp & 1) r = mulmod(r, base, mod);
        base = mulmod(base, base, mod);
        exp >>= 1;
    }
    return r;
}

ll mod_inverse(ll a, ll m) {
    ll x, y;
    ll g = extended_gcd(a, m, &x, &y);
    if (g != 1) return -1;
    return ((x % m) + m) % m;
}

ll crt(const ll *r, const ll *m, int n) {
    ll M = 1;
    for (int i = 0; i < n; i++) M *= m[i];
    ll res = 0;
    for (int i = 0; i < n; i++) {
        ll Mi = M / m[i];
        res = (res + r[i] * Mi % M * mod_inverse(Mi % m[i], m[i])) % M;
    }
    return res;
}

ll euler_totient(ll n) {
    ll r = n;
    for (ll p = 2; p * p <= n; p++)
        if (n % p == 0) { while (n % p == 0) n /= p; r -= r / p; }
    if (n > 1) r -= r / n;
    return r;
}

int prime_factors(ll n, ll *out) {
    int k = 0;
    for (ll p = 2; p * p <= n; p++) while (n % p == 0) { out[k++] = p; n /= p; }
    if (n > 1) out[k++] = n;
    return k;
}

bool *sieve(int n) {
    bool *comp = calloc((size_t)n + 1, sizeof(bool));
    bool *prime = calloc((size_t)n + 1, sizeof(bool));
    for (ll i = 2; i * i <= n; i++)
        if (!comp[i]) for (ll j = i * i; j <= n; j += i) comp[j] = true;
    for (int i = 2; i <= n; i++) prime[i] = !comp[i];
    free(comp);
    return prime;
}

int *linear_sieve_spf(int n) {
    int *spf = calloc((size_t)n + 1, sizeof(int));
    int *primes = malloc(sizeof(int) * ((size_t)n + 1));
    int np = 0;
    for (int i = 2; i <= n; i++) {
        if (spf[i] == 0) { spf[i] = i; primes[np++] = i; }
        for (int k = 0; k < np; k++) {
            int p = primes[k];
            if (p > spf[i] || (ll)i * p > n) break;
            spf[i * p] = p;
        }
    }
    free(primes);
    return spf;
}

ll *segmented_sieve(ll lo, ll hi, int *count) {
    int lim = (int)sqrt((double)hi) + 1;
    bool *base = sieve(lim);
    bool *comp = calloc((size_t)(hi - lo + 1), sizeof(bool));
    for (int p = 2; p <= lim; p++) {
        if (!base[p]) continue;
        ll start = MAX((ll)p * p, (lo + p - 1) / p * p);
        for (ll j = start; j <= hi; j += p) comp[j - lo] = true;
    }
    ll *r = malloc(sizeof(ll) * (size_t)(hi - lo + 1));
    int k = 0;
    for (ll i = MAX(lo, 2); i <= hi; i++) if (!comp[i - lo]) r[k++] = i;
    *count = k;
    free(base);
    free(comp);
    return r;
}

static const ll MR_BASES[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};

bool is_prime(ll n) {
    if (n < 2) return false;
    for (int i = 0; i < 12; i++) if (n % MR_BASES[i] == 0) return n == MR_BASES[i];
    ll d = n - 1;
    int r = 0;
    while ((d & 1) == 0) { d >>= 1; r++; }
    for (int i = 0; i < 12; i++) {
        ll x = mod_pow(MR_BASES[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int j = 1; j < r; j++) {
            x = mulmod(x, x, n);
            if (x == n - 1) { composite = false; break; }
        }
        if (composite) return false;
    }
    return true;
}

ll pollard_rho(ll n) {
    if (n % 2 == 0) return 2;
    Rng rng;
    rng_seed(&rng, 5);
    for (;;) {
        ll x = 2 + rng_range(&rng, 0, 999), y = x, c = 1 + rng_range(&rng, 0, 999), d = 1;
        while (d == 1) {
            x = (mulmod(x, x, n) + c) % n;
            y = (mulmod(y, y, n) + c) % n;
            y = (mulmod(y, y, n) + c) % n;               /* y moves twice as fast as x */
            d = gcd_ll(x > y ? x - y : y - x, n);
        }
        if (d != n) return d;
    }
}

static int cmp_ll(const void *x, const void *y) { ll a = *(const ll *)x, b = *(const ll *)y; return (a > b) - (a < b); }

ll *divisors(ll n, int *count) {
    ll *d = malloc(sizeof(ll) * 2 * ((size_t)sqrt((double)n) + 2));
    int k = 0;
    for (ll i = 1; i * i <= n; i++)
        if (n % i == 0) { d[k++] = i; if (i != n / i) d[k++] = n / i; }
    qsort(d, (size_t)k, sizeof(ll), cmp_ll);
    *count = k;
    return d;
}

int *mobius(int n) {
    int *mu = calloc((size_t)n + 1, sizeof(int));
    int *spf = linear_sieve_spf(n);
    if (n >= 1) mu[1] = 1;
    for (int i = 2; i <= n; i++) {
        int p = spf[i], q = i / p;
        mu[i] = (q % p == 0) ? 0 : -mu[q];
    }
    free(spf);
    return mu;
}

/* ========================================================== Combinatorics */

ll *pascal(int n) {
    int W = n + 1;
    ll *t = calloc((size_t)W * (size_t)W, sizeof(ll));
    for (int i = 0; i <= n; i++) {
        t[i * W] = 1;
        for (int j = 1; j <= i; j++) t[i * W + j] = t[(i - 1) * W + j - 1] + (j <= i - 1 ? t[(i - 1) * W + j] : 0);
    }
    return t;
}

ll ncr_mod(int n, int r, ll p) {
    if (r < 0 || r > n) return 0;
    ll num = 1, den = 1;
    for (int i = 0; i < r; i++) { num = num * (n - i) % p; den = den * (i + 1) % p; }
    return num * mod_pow(den, p - 2, p) % p;
}

ll catalan(int n) {
    ll c = 1;
    for (int i = 0; i < n; i++) c = c * 2 * (2 * i + 1) / (i + 2);
    return c;
}

ll derangements(int n) {
    if (n == 0) return 1;
    ll a = 1, b = 0;
    for (int i = 2; i <= n; i++) { ll t = (i - 1) * (a + b); a = b; b = t; }
    return b;
}

ll ncr(int n, int r) {
    if (r < 0 || r > n) return 0;
    r = MIN(r, n - r);
    ll x = 1;
    for (int i = 1; i <= r; i++) x = x * (n - r + i) / i;
    return x;
}

ll stars_and_bars(int n, int k) { return ncr(n + k - 1, k - 1); }

ll factorial(int n) {
    ll f = 1;
    for (int i = 2; i <= n; i++) f *= i;
    return f;
}

/* ============================================================== Numerical */

static ll *mat_mul(const ll *a, const ll *b, int n, ll mod) {
    ll *c = calloc((size_t)n * (size_t)n, sizeof(ll));
    for (int i = 0; i < n; i++)
        for (int k = 0; k < n; k++)
            if (a[i * n + k] != 0)
                for (int j = 0; j < n; j++) c[i * n + j] = (c[i * n + j] + a[i * n + k] * b[k * n + j]) % mod;
    return c;
}

ll *mat_pow(const ll *a_in, int n, ll e, ll mod) {
    ll *r = calloc((size_t)n * (size_t)n, sizeof(ll));
    for (int i = 0; i < n; i++) r[i * n + i] = 1;
    ll *a = malloc(sizeof(ll) * (size_t)n * (size_t)n);
    memcpy(a, a_in, sizeof(ll) * (size_t)n * (size_t)n);
    while (e > 0) {
        if (e & 1) { ll *t = mat_mul(r, a, n, mod); free(r); r = t; }
        ll *sq = mat_mul(a, a, n, mod);
        free(a);
        a = sq;
        e >>= 1;
    }
    free(a);
    return r;
}

ll fib_matrix(ll n, ll mod) {
    if (n == 0) return 0;
    const ll base[4] = {1, 1, 1, 0};
    ll *p = mat_pow(base, 2, n - 1, mod);
    ll r = p[0];
    free(p);
    return r;
}

double newton_sqrt(double x) {
    double g = x < 1 ? 1 : x;
    for (int i = 0; i < 60; i++) g = 0.5 * (g + x / g);
    return g;
}

bool gaussian_solve(const double *A, const double *b, int n, double *x) {
    int W = n + 1;
    double *m = malloc(sizeof(double) * (size_t)n * (size_t)W);
    for (int i = 0; i < n; i++) {
        memcpy(m + i * W, A + i * n, sizeof(double) * (size_t)n);
        m[i * W + n] = b[i];
    }
    bool ok = true;
    for (int c = 0; c < n && ok; c++) {
        int piv = c;
        for (int r = c + 1; r < n; r++) if (fabs(m[r * W + c]) > fabs(m[piv * W + c])) piv = r;   /* partial pivoting */
        if (fabs(m[piv * W + c]) < 1e-12) { ok = false; break; }
        for (int k = 0; k < W; k++) { double t = m[c * W + k]; m[c * W + k] = m[piv * W + k]; m[piv * W + k] = t; }
        for (int r = c + 1; r < n; r++) {
            double f = m[r * W + c] / m[c * W + c];
            for (int k = c; k <= n; k++) m[r * W + k] -= f * m[c * W + k];
        }
    }
    if (ok) {
        for (int i = n - 1; i >= 0; i--) {
            double s = m[i * W + n];
            for (int j = i + 1; j < n; j++) s -= m[i * W + j] * x[j];
            x[i] = s / m[i * W + i];
        }
    }
    free(m);
    return ok;
}

double integrate(double (*f)(double), double a, double b, int steps) {
    double h = (b - a) / steps, s = 0.5 * (f(a) + f(b));
    for (int i = 1; i < steps; i++) s += f(a + i * h);
    return s * h;
}

static void fft(double *re, double *im, int n, bool inverse) {
    for (int i = 1, j = 0; i < n; i++) {                   /* bit-reversal permutation */
        int bit = n >> 1;
        for (; (j & bit) != 0; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) {
            double t = re[i]; re[i] = re[j]; re[j] = t;
            t = im[i]; im[i] = im[j]; im[j] = t;
        }
    }
    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2 * PI_CONST / len * (inverse ? -1 : 1), wr = cos(ang), wi = sin(ang);
        for (int i = 0; i < n; i += len) {
            double cr = 1, ci = 0;
            for (int j = 0; j < len / 2; j++) {
                int u = i + j, v = i + j + len / 2;
                double xr = re[v] * cr - im[v] * ci, xi = re[v] * ci + im[v] * cr;
                re[v] = re[u] - xr; im[v] = im[u] - xi;
                re[u] += xr; im[u] += xi;
                double ncr_ = cr * wr - ci * wi;
                ci = cr * wi + ci * wr;
                cr = ncr_;
            }
        }
    }
    if (inverse) for (int i = 0; i < n; i++) { re[i] /= n; im[i] /= n; }
}

ll *poly_multiply_fft(const ll *a, int na, const ll *b, int nb) {
    int need = na + nb - 1, n = 1;
    while (n < need) n <<= 1;
    double *ar = calloc((size_t)n, sizeof(double)), *ai = calloc((size_t)n, sizeof(double));
    double *br = calloc((size_t)n, sizeof(double)), *bi = calloc((size_t)n, sizeof(double));
    for (int i = 0; i < na; i++) ar[i] = (double)a[i];
    for (int i = 0; i < nb; i++) br[i] = (double)b[i];
    fft(ar, ai, n, false);
    fft(br, bi, n, false);
    for (int i = 0; i < n; i++) {
        double r = ar[i] * br[i] - ai[i] * bi[i], im = ar[i] * bi[i] + ai[i] * br[i];
        ar[i] = r;
        ai[i] = im;
    }
    fft(ar, ai, n, true);
    ll *res = malloc(sizeof(ll) * (size_t)need);
    for (int i = 0; i < need; i++) res[i] = llround(ar[i]);
    free(ar); free(ai); free(br); free(bi);
    return res;
}

/* ============================================================== Geometry */

ll cross(Pt o, Pt a, Pt b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); }
ll dot(Pt a, Pt b) { return a.x * b.x + a.y * b.y; }
int orientation(Pt a, Pt b, Pt c) { ll v = cross(a, b, c); return (v > 0) - (v < 0); }
double distance_pts(Pt a, Pt b) { return hypot((double)(a.x - b.x), (double)(a.y - b.y)); }
double point_line_distance(Pt p, Pt a, Pt b) { return fabs((double)cross(a, b, p)) / distance_pts(a, b); }

static bool on_segment(Pt a, Pt b, Pt p) {
    return MIN(a.x, b.x) <= p.x && p.x <= MAX(a.x, b.x) && MIN(a.y, b.y) <= p.y && p.y <= MAX(a.y, b.y);
}

bool segments_intersect(Pt a, Pt b, Pt c, Pt d) {
    int o1 = orientation(a, b, c), o2 = orientation(a, b, d), o3 = orientation(c, d, a), o4 = orientation(c, d, b);
    if (o1 != o2 && o3 != o4) return true;
    return (o1 == 0 && on_segment(a, b, c)) || (o2 == 0 && on_segment(a, b, d)) ||
           (o3 == 0 && on_segment(c, d, a)) || (o4 == 0 && on_segment(c, d, b));
}

double polygon_area(const Pt *p, int n) {
    ll s = 0;
    for (int i = 0; i < n; i++) {
        Pt a = p[i], b = p[(i + 1) % n];
        s += a.x * b.y - b.x * a.y;
    }
    return (double)(s < 0 ? -s : s) / 2.0;
}

bool point_in_polygon(const Pt *poly, int n, double px, double py) {
    bool in = false;
    for (int i = 0, j = n - 1; i < n; j = i++) {
        if ((poly[i].y > py) != (poly[j].y > py) &&
            px < (double)(poly[j].x - poly[i].x) * (py - (double)poly[i].y) / (double)(poly[j].y - poly[i].y) + (double)poly[i].x)
            in = !in;
    }
    return in;
}

static int cmp_pt(const void *x, const void *y) {
    const Pt *a = x, *b = y;
    if (a->x != b->x) return a->x < b->x ? -1 : 1;
    return (a->y > b->y) - (a->y < b->y);
}

int convex_hull(const Pt *pts, int n, Pt *out) {
    Pt *p = malloc(sizeof(Pt) * (size_t)(n > 0 ? n : 1));
    memcpy(p, pts, sizeof(Pt) * (size_t)n);
    qsort(p, (size_t)n, sizeof(Pt), cmp_pt);
    int m = 0;
    for (int i = 0; i < n; i++) if (i == 0 || cmp_pt(&p[i], &p[i - 1]) != 0) p[m++] = p[i];   /* drop duplicates */
    if (m < 3) { memcpy(out, p, sizeof(Pt) * (size_t)m); free(p); return m; }
    int h = 0;
    for (int i = 0; i < m; i++) {                          /* lower hull */
        while (h >= 2 && cross(out[h - 2], out[h - 1], p[i]) <= 0) h--;
        out[h++] = p[i];
    }
    int lower = h + 1;
    for (int i = m - 2; i >= 0; i--) {                     /* upper hull */
        while (h >= lower && cross(out[h - 2], out[h - 1], p[i]) <= 0) h--;
        out[h++] = p[i];
    }
    free(p);
    return h - 1;                                          /* last point repeats the first */
}

static int cmp_pt_y(const void *x, const void *y) {
    const Pt *a = x, *b = y;
    return (a->y > b->y) - (a->y < b->y);
}

static double closest_rec(const Pt *p, int lo, int hi) {
    if (hi - lo < 3) {
        double best = DBL_MAX;
        for (int i = lo; i <= hi; i++) for (int j = i + 1; j <= hi; j++) best = MIN(best, distance_pts(p[i], p[j]));
        return best;
    }
    int mid = lo + (hi - lo) / 2;
    ll mid_x = p[mid].x;
    double d = MIN(closest_rec(p, lo, mid), closest_rec(p, mid + 1, hi));
    Pt *strip = malloc(sizeof(Pt) * (size_t)(hi - lo + 1));
    int k = 0;
    for (int i = lo; i <= hi; i++) if (fabs((double)(p[i].x - mid_x)) < d) strip[k++] = p[i];
    qsort(strip, (size_t)k, sizeof(Pt), cmp_pt_y);
    for (int i = 0; i < k; i++)
        for (int j = i + 1; j < k && (double)(strip[j].y - strip[i].y) < d; j++) d = MIN(d, distance_pts(strip[i], strip[j]));
    free(strip);
    return d;
}

double closest_pair(const Pt *pts, int n) {
    Pt *by_x = malloc(sizeof(Pt) * (size_t)n);
    memcpy(by_x, pts, sizeof(Pt) * (size_t)n);
    qsort(by_x, (size_t)n, sizeof(Pt), cmp_pt);
    double r = closest_rec(by_x, 0, n - 1);
    free(by_x);
    return r;
}
