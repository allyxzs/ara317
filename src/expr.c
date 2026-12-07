/* Avaliador de expressões da ARA 317.
 *
 * Gramática:
 *   expr  := termo (('+' | '-') termo)*
 *   termo := fator (('*' | '/' | '%') fator)*
 *   fator := base ('^' fator)?          // potência associativa à direita
 *   base  := número | variável | função '(' expr ')' | '(' expr ')' | '-' base
 *   função: sin cos tan asin acos atan sinh cosh tanh log ln sqrt abs exp
 *   constantes: pi, e
 */
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ara317.h"

typedef struct {
    const char *src;
    int pos;
    double x;
    int has_x;
    char err[256];
} Parser;

static void skip_spaces(Parser *p) {
    while (isspace((unsigned char)p->src[p->pos])) p->pos++;
}

static char peek(Parser *p) {
    skip_spaces(p);
    return p->src[p->pos];
}

static int parse_expr(Parser *p, double *out);
static int parse_term(Parser *p, double *out);
static int parse_factor(Parser *p, double *out);
static int parse_base(Parser *p, double *out);

static int parse_number(Parser *p, double *out) {
    int start = p->pos;
    while (isdigit((unsigned char)p->src[p->pos]) || p->src[p->pos] == '.') p->pos++;
    char buf[64];
    int len = p->pos - start;
    if (len >= (int)sizeof(buf)) {
        snprintf(p->err, sizeof(p->err), "número muito longo");
        return -1;
    }
    memcpy(buf, p->src + start, (size_t)len);
    buf[len] = '\0';
    *out = strtod(buf, NULL);
    return 0;
}

typedef double (*fn1)(double);
static const struct { const char *name; fn1 fn; } funcs[] = {
    {"sin", sin}, {"cos", cos}, {"tan", tan},
    {"asin", asin}, {"acos", acos}, {"atan", atan},
    {"sinh", sinh}, {"cosh", cosh}, {"tanh", tanh},
    {"log", log10}, {"ln", log}, {"sqrt", sqrt},
    {"abs", fabs}, {"exp", exp},
    {NULL, NULL},
};

static int parse_ident(Parser *p, double *out) {
    int start = p->pos;
    while (isalpha((unsigned char)p->src[p->pos])) p->pos++;
    char name[32];
    int len = p->pos - start;
    if (len >= (int)sizeof(name)) {
        snprintf(p->err, sizeof(p->err), "identificador muito longo");
        return -1;
    }
    memcpy(name, p->src + start, (size_t)len);
    name[len] = '\0';
    for (int i = 0; name[i]; i++) name[i] = (char)tolower((unsigned char)name[i]);

    if (strcmp(name, "pi") == 0) { *out = M_PI; return 0; }
    if (strcmp(name, "e") == 0) { *out = M_E; return 0; }
    if (strcmp(name, "x") == 0) {
        if (!p->has_x) {
            snprintf(p->err, sizeof(p->err), "a variável x não tem valor nesta expressão");
            return -1;
        }
        *out = p->x;
        return 0;
    }
    for (int i = 0; funcs[i].name; i++) {
        if (strcmp(name, funcs[i].name) == 0) {
            if (peek(p) != '(') {
                snprintf(p->err, sizeof(p->err), "esperava '(' após %s", name);
                return -1;
            }
            p->pos++;
            double v;
            if (parse_expr(p, &v) != 0) return -1;
            if (peek(p) != ')') {
                snprintf(p->err, sizeof(p->err), "esperava ')' após argumento de %s", name);
                return -1;
            }
            p->pos++;
            *out = funcs[i].fn(v);
            return 0;
        }
    }
    snprintf(p->err, sizeof(p->err), "função ou constante desconhecida: %s", name);
    return -1;
}

static int parse_base(Parser *p, double *out) {
    char c = peek(p);
    if (c == '(') {
        p->pos++;
        if (parse_expr(p, out) != 0) return -1;
        if (peek(p) != ')') {
            snprintf(p->err, sizeof(p->err), "esperava ')'");
            return -1;
        }
        p->pos++;
        return 0;
    }
    if (c == '-') {
        p->pos++;
        if (parse_base(p, out) != 0) return -1;
        *out = -*out;
        return 0;
    }
    if (c == '+') {
        p->pos++;
        return parse_base(p, out);
    }
    if (isdigit((unsigned char)c) || c == '.') return parse_number(p, out);
    if (isalpha((unsigned char)c)) return parse_ident(p, out);
    snprintf(p->err, sizeof(p->err), "símbolo inesperado '%c'", c ? c : '?');
    return -1;
}

static int parse_factor(Parser *p, double *out) {
    double base;
    if (parse_base(p, &base) != 0) return -1;
    if (peek(p) == '^') {
        p->pos++;
        double exp;
        if (parse_factor(p, &exp) != 0) return -1; /* associativa à direita */
        *out = pow(base, exp);
        return 0;
    }
    *out = base;
    return 0;
}

static int parse_term(Parser *p, double *out) {
    double v;
    if (parse_factor(p, &v) != 0) return -1;
    for (;;) {
        char op = peek(p);
        if (op == '*') {
            p->pos++;
            double r;
            if (parse_factor(p, &r) != 0) return -1;
            v *= r;
        } else if (op == '/') {
            p->pos++;
            double r;
            if (parse_factor(p, &r) != 0) return -1;
            if (r == 0) {
                snprintf(p->err, sizeof(p->err), "divisão por zero");
                return -1;
            }
            v /= r;
        } else if (op == '%') {
            p->pos++;
            double r;
            if (parse_factor(p, &r) != 0) return -1;
            v = fmod(v, r);
        } else {
            break;
        }
    }
    *out = v;
    return 0;
}

static int parse_expr(Parser *p, double *out) {
    double v;
    if (parse_term(p, &v) != 0) return -1;
    for (;;) {
        char op = peek(p);
        if (op == '+') {
            p->pos++;
            double r;
            if (parse_term(p, &r) != 0) return -1;
            v += r;
        } else if (op == '-') {
            p->pos++;
            double r;
            if (parse_term(p, &r) != 0) return -1;
            v -= r;
        } else {
            break;
        }
    }
    *out = v;
    return 0;
}

static int eval_internal(const char *expr, double x, int has_x, double *out, char *err, size_t errn) {
    Parser p = { .src = expr, .pos = 0, .x = x, .has_x = has_x, .err = "" };
    double v;
    if (parse_expr(&p, &v) != 0) {
        snprintf(err, errn, "%s", p.err);
        return -1;
    }
    skip_spaces(&p);
    if (p.src[p.pos] != '\0') {
        snprintf(err, errn, "caractere inesperado '%c' na posição %d", p.src[p.pos], p.pos);
        return -1;
    }
    *out = v;
    return 0;
}

int ara_eval(const char *expr, double *out, char *err, size_t errn) {
    return eval_internal(expr, 0, 0, out, err, errn);
}

int ara_eval_at(const char *expr, double x, double *out, char *err, size_t errn) {
    return eval_internal(expr, x, 1, out, err, errn);
}
