/* race4.c -- illustration only (not part of any proof).
 * Tabulates d(x) = pi(x;4,3) - pi(x;4,1) for all integers 1 <= x <= N
 * with a segmented sieve of Eratosthenes, and reports:
 *   - every maximal run of integers x with d(x) < 0 (start, end, min d),
 *   - at X = 10^k: #{x <= X : d>0}, #{d=0}, #{d<0},
 *   - the maximum over X <= N of #{x <= X : d(x) < 0} / X (attained at the end of a run).
 * d is constant on [p_i, p_{i+1}), so we count integers by gaps between primes.
 * Build: sh build.sh (or gcc -O3 -o race4 race4.c -lm)   Run: ./bin/race4 10000000000
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

typedef long long ll;
static ll N;
static ll d = 0;             /* current value of d(x) */
static ll last = 1;          /* integers 1..last-1 already accounted */
static ll cpos = 0, czero = 0, cneg = 0;
static ll run_start = -1, run_min = 0, nruns = 0;
static double maxfrac = 0; static ll maxfrac_at = 0;
static ll nextcheck = 10;

static void flush_to(ll upto) { /* account integers x in [last, upto-1] with current d */
    while (last < upto) {
        ll stop = upto;
        if (nextcheck <= N && nextcheck < stop) stop = nextcheck + 1;
        ll len = stop - last;
        if (d > 0) cpos += len; else if (d == 0) czero += len; else cneg += len;
        last = stop;
        if (nextcheck <= N && last == nextcheck + 1) {
            printf("CHECK X=%lld pos=%lld zero=%lld neg=%lld frac_pos=%.10f frac_neg=%.3e\n",
                   nextcheck, cpos, czero, cneg, (double)cpos / nextcheck, (double)cneg / nextcheck);
            fflush(stdout);
            nextcheck *= 10;
        }
    }
}

static void on_prime(ll p) {
    flush_to(p);
    ll old = d;
    if ((p & 3) == 3) d++; else if ((p & 3) == 1) d--;
    if (old >= 0 && d < 0) { run_start = p; run_min = d; }
    if (d < 0 && d < run_min) run_min = d;
    if (old < 0 && d >= 0) {
        /* run of negative values was [run_start, p-1] */
        nruns++;
        double fr = (double)cneg / (double)(p - 1);
        if (fr > maxfrac) { maxfrac = fr; maxfrac_at = p - 1; }
        printf("NEGRUN %lld %lld %lld min=%lld cum_neg_frac_at_end=%.6e\n", nruns, run_start, p - 1, run_min, fr);
        fflush(stdout);
    }
}

int main(int argc, char **argv) {
    N = argc > 1 ? atoll(argv[1]) : 1000000;
    ll r = (ll)sqrtl((long double)N) + 2;
    char *small = calloc(r + 1, 1);
    ll *sp = malloc(sizeof(ll) * (r / 2 + 10)); ll ns = 0;
    for (ll i = 2; i <= r; i++) if (!small[i]) { sp[ns++] = i; for (ll j = i * i; j <= r; j += i) small[j] = 1; }
    const ll SEG = 1 << 22;
    char *seg = malloc(SEG);
    on_prime(2);
    for (ll lo = 3; lo <= N; lo += SEG) {  /* segment covers [lo, lo+SEG) */
        ll hi = lo + SEG; if (hi > N + 1) hi = N + 1;
        memset(seg, 0, hi - lo);
        for (ll k = 1; k < ns; k++) {      /* odd primes only; skip evens below */
            ll p = sp[k]; if (p * p >= hi) break;
            ll s = ((lo + p - 1) / p) * p; if (s < p * p) s = p * p; if ((s & 1) == 0) s += p;
            for (ll j = s; j < hi; j += 2 * p) seg[j - lo] = 1;
        }
        ll st = lo | 1;
        for (ll x = st; x < hi; x += 2) if (!seg[x - lo]) on_prime(x);
    }
    flush_to(N + 1);
    if (d < 0) {  /* a negative run still open at N: the fraction at X = N is a candidate maximum */
        double fr = (double)cneg / (double)N;
        if (fr > maxfrac) { maxfrac = fr; maxfrac_at = N; }
        printf("NEGRUN (open at N) %lld %lld min=%lld\n", run_start, N, run_min);
    }
    printf("FINAL N=%lld d(N)=%lld pos=%lld zero=%lld neg=%lld runs=%lld max_neg_frac=%.6e at X=%lld\n",
           N, d, cpos, czero, cneg, nruns, maxfrac, maxfrac_at);
    return 0;
}
