/* Estatística descritiva e teoria dos números da ARA 317. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ara317.h"

static int cmp_double(const void *a, const void *b) {
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

int ara_mean(const double *xs, int n, double *out, char *err, size_t errn) {
    if (n <= 0) { snprintf(err, errn, "lista vazia"); return -1; }
    double s = 0;
    for (int i = 0; i < n; i++) s += xs[i];
    *out = s / n;
    return 0;
}

int ara_median(const double *xs, int n, double *out, char *err, size_t errn) {
    if (n <= 0) { snprintf(err, errn, "lista vazia"); return -1; }
    double *s = malloc(sizeof(double) * (size_t)n);
    memcpy(s, xs, sizeof(double) * (size_t)n);
    qsort(s, (size_t)n, sizeof(double), cmp_double);
    *out = (n % 2 == 1) ? s[n / 2] : (s[n / 2 - 1] + s[n / 2]) / 2;
    free(s);
    return 0;
}

int ara_mode(const double *xs, int n, double *modes, int *nmodes, char *err, size_t errn) {
    if (n <= 0) { snprintf(err, errn, "lista vazia"); return -1; }
    double *s = malloc(sizeof(double) * (size_t)n);
    memcpy(s, xs, sizeof(double) * (size_t)n);
    qsort(s, (size_t)n, sizeof(double), cmp_double);
    int best = 1, count = 1, m = 0;
    for (int i = 1; i <= n; i++) {
        if (i < n && s[i] == s[i - 1]) { count++; continue; }
        if (count > best) { best = count; m = 0; modes[m++] = s[i - 1]; }
        else if (count == best) { modes[m++] = s[i - 1]; }
        count = 1;
    }
    *nmodes = m;
    free(s);
    return 0;
}

int ara_variance(const double *xs, int n, double *out, char *err, size_t errn) {
    double mean;
    if (ara_mean(xs, n, &mean, err, errn) != 0) return -1;
    double s = 0;
    for (int i = 0; i < n; i++) s += (xs[i] - mean) * (xs[i] - mean);
    *out = s / n;
    return 0;
}

int ara_stddev(const double *xs, int n, double *out, char *err, size_t errn) {
    double v;
    if (ara_variance(xs, n, &v, err, errn) != 0) return -1;
    *out = sqrt(v);
    return 0;
}

long ara_gcd(long a, long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) { long t = b; b = a % b; a = t; }
    return a;
}

long ara_lcm(long a, long b) {
    if (a == 0 || b == 0) return 0;
    return a / ara_gcd(a, b) * b;
}

int ara_factorial(long n, long *out, char *err, size_t errn) {
    if (n < 0) { snprintf(err, errn, "fatorial não definido para %ld", n); return -1; }
    if (n > 20) { snprintf(err, errn, "fatorial de %ld estoura int64 (máximo: 20!)", n); return -1; }
    long r = 1;
    for (long i = 2; i <= n; i++) r *= i;
    *out = r;
    return 0;
}

int ara_is_prime(long n) {
    if (n < 2) return 0;
    if (n == 2 || n == 3) return 1;
    if (n % 2 == 0 || n % 3 == 0) return 0;
    for (long i = 5; i * i <= n; i += 6)
        if (n % i == 0 || n % (i + 2) == 0) return 0;
    return 1;
}

int *ara_primes_up_to(int n, int *count) {
    *count = 0;
    if (n < 2) return NULL;
    char *sieve = calloc((size_t)n + 1, 1);
    for (int i = 2; i <= n; i++) sieve[i] = 1;
    for (int i = 2; i * i <= n; i++)
        if (sieve[i])
            for (int j = i * i; j <= n; j += i) sieve[j] = 0;
    int c = 0;
    for (int i = 2; i <= n; i++) if (sieve[i]) c++;
    int *out = malloc(sizeof(int) * (size_t)c);
    int k = 0;
    for (int i = 2; i <= n; i++) if (sieve[i]) out[k++] = i;
    free(sieve);
    *count = c;
    return out;
}

int ara_fib(long n, long *out, char *err, size_t errn) {
    if (n < 0) { snprintf(err, errn, "Fibonacci não definido para %ld", n); return -1; }
    if (n > 92) { snprintf(err, errn, "Fibonacci de %ld estoura int64 (máximo: 92)", n); return -1; }
    long a = 0, b = 1;
    for (long i = 0; i < n; i++) { long t = a + b; a = b; b = t; }
    *out = a;
    return 0;
}
