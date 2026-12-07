/* Cálculo numérico da ARA 317: derivada, integral, Newton e equações. */
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ara317.h"

/* Adaptador: transforma uma expressão em x numa ara_func. */
typedef struct { char expr[512]; char err[256]; } ExprCtx;

static double expr_func(double x, void *ctx) {
    ExprCtx *c = ctx;
    double v;
    if (ara_eval_at(c->expr, x, &v, c->err, sizeof(c->err)) != 0) return NAN;
    return v;
}

int ara_derivative(ara_func f, void *ctx, double x, double *out, char *err, size_t errn) {    const double h = 1e-5;
    double f1 = f(x + h, ctx), f2 = f(x - h, ctx);
    if (isnan(f1) || isnan(f2)) {
        snprintf(err, errn, "não consegui avaliar a função perto de x=%g", x);
        return -1;
    }
    *out = (f1 - f2) / (2 * h);
    return 0;
}

int ara_integral(ara_func f, void *ctx, double a, double b, double *out, char *err, size_t errn) {
    const int n = 1000;
    double h = (b - a) / n, sum = 0;
    for (int i = 0; i <= n; i++) {
        double y = f(a + i * h, ctx);
        if (isnan(y)) {
            snprintf(err, errn, "não consegui avaliar a função em x=%g", a + i * h);
            return -1;
        }
        double coef = 1.0;
        if (i == 0 || i == n) coef = 1;
        else if (i % 2 == 1) coef = 4;
        else coef = 2;
        sum += coef * y;
    }
    *out = sum * h / 3;
    return 0;
}

int ara_newton(ara_func f, void *ctx, double x0, double *out, char *err, size_t errn) {
    double x = x0;
    for (int i = 0; i < 100; i++) {
        double fx = f(x, ctx);
        if (isnan(fx)) {
            snprintf(err, errn, "não consegui avaliar a função em x=%g", x);
            return -1;
        }
        if (fabs(fx) < 1e-12) { *out = x; return 0; }
        double d;
        if (ara_derivative(f, ctx, x, &d, err, errn) != 0) return -1;
        if (fabs(d) < 1e-12) {
            snprintf(err, errn, "derivada quase zero em x=%g — tente outro chute inicial", x);
            return -1;
        }
        x -= fx / d;
    }
    snprintf(err, errn, "não convergiu em 100 iterações a partir de x=%g", x0);
    return -1;
}

/* Insere '*' implícito: "2x" -> "2*x", "3(x+1)" -> "3*(x+1)", ")(" -> ")*(". */
static void insert_implicit_mult(const char *in, char *out, size_t n) {
    size_t o = 0;
    char prev = 0;
    for (size_t i = 0; in[i] && o + 2 < n; i++) {
        char r = in[i];
        if (prev && (isdigit((unsigned char)prev) || prev == 'x' || prev == ')') &&
            (r == 'x' || r == '(')) {
            out[o++] = '*';
        }
        out[o++] = r;
        prev = r;
    }
    out[o] = '\0';
}

int ara_solve_equation(const char *eq, double guess, double *out, char *err, size_t errn) {
    char clean[1024], left[512], right[512];
    size_t j = 0;
    for (size_t i = 0; eq[i] && j + 1 < sizeof(clean); i++) {
        if (eq[i] != ' ') clean[j++] = eq[i];
    }
    clean[j] = '\0';
    char with_mult[1024];
    insert_implicit_mult(clean, with_mult, sizeof(with_mult));
    const char *eqpos = strchr(with_mult, '=');
    if (eqpos) {
        size_t llen = (size_t)(eqpos - with_mult);
        if (llen >= sizeof(left)) { snprintf(err, errn, "equação muito longa"); return -1; }
        memcpy(left, with_mult, llen); left[llen] = '\0';
        snprintf(right, sizeof(right), "%s", eqpos + 1);
    } else {
        snprintf(left, sizeof(left), "%s", with_mult);
        snprintf(right, sizeof(right), "0");
    }
    /* f(x) = esquerda - direita; a raiz de f é a solução. */
    char combined[1024];
    snprintf(combined, sizeof(combined), "(%s)-(%s)", left, right);
    ExprCtx ctx;
    snprintf(ctx.expr, sizeof(ctx.expr), "%s", combined);
    return ara_newton(expr_func, &ctx, guess, out, err, errn);
}

/* Atalhos que avaliam uma expressão em x sem o chamador montar contexto. */
int ara_derivative_expr(const char *expr, double x, double *out, char *err, size_t errn) {
    ExprCtx ctx;
    snprintf(ctx.expr, sizeof(ctx.expr), "%s", expr);
    return ara_derivative(expr_func, &ctx, x, out, err, errn);
}

int ara_integral_expr(const char *expr, double a, double b, double *out, char *err, size_t errn) {
    ExprCtx ctx;
    snprintf(ctx.expr, sizeof(ctx.expr), "%s", expr);
    return ara_integral(expr_func, &ctx, a, b, out, err, errn);
}
