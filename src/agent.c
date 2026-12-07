/* A conversa da ARA 317: comandos em português, respostas em português. */
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ara317.h"

static void fmt_num(double v, char *out, size_t n) {
    snprintf(out, n, "%.12g", v);
}

static void lower_str(char *s) {
    for (; *s; s++) *s = (char)tolower((unsigned char)*s);
}

static int starts_with(const char *s, const char *prefix) {
    return strncmp(s, prefix, strlen(prefix)) == 0;
}

/* Lê números separados por espaço. Devolve a quantidade ou -1. */
static int parse_floats(const char *s, double *xs, int max) {
    int n = 0;
    const char *p = s;
    while (*p && n < max) {
        while (*p == ' ') p++;
        if (!*p) break;
        char *end;
        double v = strtod(p, &end);
        if (end == p) return -1;
        xs[n++] = v;
        p = end;
    }
    return n;
}

static const char *help_text(void) {
    return "📖 O que a ARA 317 sabe fazer:\n"
           "\n"
           "  🧮 Expressões:   2*(3+4)^2 · sin(pi/2) · sqrt(144) · log(1000)\n"
           "                   funções: sin cos tan asin acos atan sinh cosh tanh\n"
           "                            log ln sqrt abs exp · constantes pi e\n"
           "  🧩 Equações:     resolver 2x+3=7 · resolver x^2-4=0\n"
           "  📈 Derivada:     derivada x^2 em 3\n"
           "  📊 Integral:     integral x^2 de 0 ate 3\n"
           "  🔢 Matrizes:     matriz det [[1,2],[3,4]]\n"
           "                   matriz inv [[1,2],[3,4]]\n"
           "                   matriz transp [[1,2],[3,4]]\n"
           "                   matriz soma [[1,2],[3,4]] + [[5,6],[7,8]]\n"
           "                   matriz mult [[1,2],[3,4]] * [[5,6],[7,8]]\n"
           "  🧮 Sistema:      sistema [[2,1],[1,3]] = [5,10]\n"
           "  📉 Estatística:  media 2 4 4 5 7 9 · mediana 1 2 3 4 · moda 1 2 2 3\n"
           "                   desvio 2 4 4 4 5 5 7 9 · variancia 2 4 4 4 5 5 7 9\n"
           "  🔍 Números:      primos 50 · primo 97 · fib 10 · fatorial 5\n"
           "                   mdc 48 18 · mmc 4 6\n"
           "\n"
           "  🚪 sair — encerra a conversa";
}

static int cmd_solve(const char *arg, char *out, size_t n) {
    char err[256];
    double x;
    if (ara_solve_equation(arg, 1, &x, err, sizeof(err)) != 0 &&
        ara_solve_equation(arg, -1, &x, err, sizeof(err)) != 0) {
        snprintf(out, n, "❌ Não consegui resolver: %s", err);
        return 0;
    }
    char num[64];
    fmt_num(x, num, sizeof(num));
    snprintf(out, n, "✅ %s  →  x = %s", arg, num);
    return 0;
}

static int cmd_derivative(const char *arg, char *out, size_t n) {
    /* Formato: <expressão> em <ponto> */
    const char *em = strstr(arg, " em ");
    if (!em) {
        snprintf(out, n, "❌ Use: derivada <expressão em x> em <ponto> — ex.: derivada x^2 em 3");
        return 0;
    }
    char expr[512], num[64];
    size_t len = (size_t)(em - arg);
    if (len >= sizeof(expr)) len = sizeof(expr) - 1;
    memcpy(expr, arg, len); expr[len] = '\0';
    double x = strtod(em + 4, NULL);
    char err[256];
    static char g_expr[512];
    snprintf(g_expr, sizeof(g_expr), "%s", expr);
    double d;
    extern int ara_derivative_expr(const char *, double, double *, char *, size_t);
    if (ara_derivative_expr(g_expr, x, &d, err, sizeof(err)) != 0) {
        snprintf(out, n, "❌ %s", err);
        return 0;
    }
    fmt_num(d, num, sizeof(num));
    char xs[64];
    fmt_num(x, xs, sizeof(xs));
    snprintf(out, n, "📈 d/dx(%s) em x = %s  →  %s", expr, xs, num);
    return 0;
}

static int cmd_integral(const char *arg, char *out, size_t n) {
    /* Formato: <expressão> de <a> ate <b> */
    const char *de = strstr(arg, " de ");
    if (!de) {
        snprintf(out, n, "❌ Use: integral <expressão em x> de <a> ate <b> — ex.: integral x^2 de 0 ate 3");
        return 0;
    }
    char expr[512];
    size_t len = (size_t)(de - arg);
    if (len >= sizeof(expr)) len = sizeof(expr) - 1;
    memcpy(expr, arg, len); expr[len] = '\0';
    double a, b;
    char rest[128];
    snprintf(rest, sizeof(rest), "%s", de + 4);
    char *ate = strstr(rest, " ate ");
    if (!ate) ate = strstr(rest, " até ");
    if (!ate) {
        snprintf(out, n, "❌ Use: integral <expressão em x> de <a> ate <b> — ex.: integral x^2 de 0 ate 3");
        return 0;
    }
    *ate = '\0';
    a = strtod(rest, NULL);
    b = strtod(ate + 5, NULL);
    char err[256];
    extern int ara_integral_expr(const char *, double, double, double *, char *, size_t);
    double area;
    if (ara_integral_expr(expr, a, b, &area, err, sizeof(err)) != 0) {
        snprintf(out, n, "❌ %s", err);
        return 0;
    }
    char sa[64], sb[64], sv[64];
    fmt_num(a, sa, sizeof(sa)); fmt_num(b, sb, sizeof(sb)); fmt_num(area, sv, sizeof(sv));
    snprintf(out, n, "📊 ∫(%s) de %s até %s  →  %s", expr, sa, sb, sv);
    return 0;
}

static int cmd_matrix(const char *arg, char *out, size_t n) {
    char err[256];
    char buf[4096];
    if (starts_with(arg, "det ")) {
        AraMatrix *m = ara_matrix_parse(arg + 4, err, sizeof(err));
        if (!m) { snprintf(out, n, "❌ %s", err); return 0; }
        double d;
        if (ara_matrix_det(m, &d, err, sizeof(err)) != 0) {
            snprintf(out, n, "❌ %s", err);
        } else {
            ara_matrix_print(m, buf, sizeof(buf));
            char num[64]; fmt_num(d, num, sizeof(num));
            snprintf(out, n, "🔢 det =\n%s\n→ %s", buf, num);
        }
        ara_matrix_free(m);
        return 0;
    }
    if (starts_with(arg, "inv ")) {
        AraMatrix *m = ara_matrix_parse(arg + 4, err, sizeof(err));
        if (!m) { snprintf(out, n, "❌ %s", err); return 0; }
        AraMatrix *inv = ara_matrix_inverse(m, err, sizeof(err));
        if (!inv) snprintf(out, n, "❌ %s", err);
        else {
            ara_matrix_print(inv, buf, sizeof(buf));
            snprintf(out, n, "🔢 inversa =\n%s", buf);
            ara_matrix_free(inv);
        }
        ara_matrix_free(m);
        return 0;
    }
    if (starts_with(arg, "transp ")) {
        AraMatrix *m = ara_matrix_parse(arg + 7, err, sizeof(err));
        if (!m) { snprintf(out, n, "❌ %s", err); return 0; }
        AraMatrix *t = ara_matrix_transpose(m);
        ara_matrix_print(t, buf, sizeof(buf));
        snprintf(out, n, "🔢 transposta =\n%s", buf);
        ara_matrix_free(t);
        ara_matrix_free(m);
        return 0;
    }
    const char *plus = strchr(arg, '+');
    const char *star = strchr(arg, '*');
    if (plus || star) {
        char op = plus ? '+' : '*';
        const char *sep = plus ? plus : star;
        char left[1024], right[1024];
        size_t llen = (size_t)(sep - arg);
        if (llen >= sizeof(left)) llen = sizeof(left) - 1;
        memcpy(left, arg, llen); left[llen] = '\0';
        snprintf(right, sizeof(right), "%s", sep + 1);
        AraMatrix *a = ara_matrix_parse(left, err, sizeof(err));
        if (!a) { snprintf(out, n, "❌ %s", err); return 0; }
        AraMatrix *b = ara_matrix_parse(right, err, sizeof(err));
        if (!b) { snprintf(out, n, "❌ %s", err); ara_matrix_free(a); return 0; }
        AraMatrix *r = (op == '+') ? ara_matrix_add(a, b, err, sizeof(err))
                                   : ara_matrix_mul(a, b, err, sizeof(err));
        if (!r) snprintf(out, n, "❌ %s", err);
        else {
            ara_matrix_print(r, buf, sizeof(buf));
            snprintf(out, n, "%s =\n%s", op == '+' ? "➕ soma" : "✖️ produto", buf);
            ara_matrix_free(r);
        }
        ara_matrix_free(a);
        ara_matrix_free(b);
        return 0;
    }
    snprintf(out, n, "❌ Use: matriz det|inv|transp [[...]] ou matriz [[...]] +|* [[...]]");
    return 0;
}

static int cmd_system(const char *arg, char *out, size_t n) {
    const char *eq = strchr(arg, '=');
    if (!eq) {
        snprintf(out, n, "❌ Use: sistema [[2,1],[1,3]] = [5,10]");
        return 0;
    }
    char err[256];
    char left[1024];
    size_t llen = (size_t)(eq - arg);
    if (llen >= sizeof(left)) llen = sizeof(left) - 1;
    memcpy(left, arg, llen); left[llen] = '\0';
    AraMatrix *a = ara_matrix_parse(left, err, sizeof(err));
    if (!a) { snprintf(out, n, "❌ %s", err); return 0; }
    char btxt[256];
    snprintf(btxt, sizeof(btxt), "%s", eq + 1);
    /* btxt é "[5,10]": tira os colchetes e lê os números. */
    char *p = btxt;
    while (*p == ' ' || *p == '[') p++;
    char *end = p + strlen(p);
    while (end > p && (end[-1] == ' ' || end[-1] == ']')) *--end = '\0';
    for (char *c = p; *c; c++) if (*c == ',') *c = ' ';
    double b[64];
    int nb = parse_floats(p, b, 64);
    if (nb < 0) { snprintf(out, n, "❌ vetor b inválido"); ara_matrix_free(a); return 0; }
    double *x = ara_solve_linear(a, b, err, sizeof(err));
    if (!x) { snprintf(out, n, "❌ %s", err); ara_matrix_free(a); return 0; }
    size_t o = (size_t)snprintf(out, n, "✅ Solução do sistema:\n");
    for (int i = 0; i < a->rows; i++) {
        char num[64];
        fmt_num(x[i], num, sizeof(num));
        o += (size_t)snprintf(out + o, n - o, "   x%d = %s\n", i + 1, num);
    }
    free(x);
    ara_matrix_free(a);
    return 0;
}

static int cmd_numbers(const char *arg, char *out, size_t n, const char *kind) {
    double xs[128];
    int cnt = parse_floats(arg, xs, 128);
    if (cnt < 0 || cnt == 0) {
        snprintf(out, n, "❌ Informe números separados por espaço — ex.: %s 2 4 4 5 7 9", kind);
        return 0;
    }
    char err[256], num[64];
    double v;
    if (strcmp(kind, "media") == 0) {
        if (ara_mean(xs, cnt, &v, err, sizeof(err)) != 0) { snprintf(out, n, "❌ %s", err); return 0; }
        fmt_num(v, num, sizeof(num));
        snprintf(out, n, "📉 média = %s", num);
    } else if (strcmp(kind, "mediana") == 0) {
        if (ara_median(xs, cnt, &v, err, sizeof(err)) != 0) { snprintf(out, n, "❌ %s", err); return 0; }
        fmt_num(v, num, sizeof(num));
        snprintf(out, n, "📉 mediana = %s", num);
    } else if (strcmp(kind, "moda") == 0) {
        double modes[128];
        int nm = 0;
        if (ara_mode(xs, cnt, modes, &nm, err, sizeof(err)) != 0) { snprintf(out, n, "❌ %s", err); return 0; }
        size_t o = (size_t)snprintf(out, n, "📉 moda = [");
        for (int i = 0; i < nm; i++) {
            fmt_num(modes[i], num, sizeof(num));
            o += (size_t)snprintf(out + o, n - o, "%s%s", i ? ", " : "", num);
        }
        snprintf(out + o, n - o, "]");
    } else if (strcmp(kind, "desvio") == 0) {
        if (ara_stddev(xs, cnt, &v, err, sizeof(err)) != 0) { snprintf(out, n, "❌ %s", err); return 0; }
        fmt_num(v, num, sizeof(num));
        snprintf(out, n, "📉 desvio padrão = %s", num);
    } else if (strcmp(kind, "variancia") == 0) {
        if (ara_variance(xs, cnt, &v, err, sizeof(err)) != 0) { snprintf(out, n, "❌ %s", err); return 0; }
        fmt_num(v, num, sizeof(num));
        snprintf(out, n, "📉 variância = %s", num);
    }
    return 0;
}

int ara_agent_handle(const char *line, char *out, size_t n) {
    while (*line == ' ') line++;
    if (!*line) { out[0] = '\0'; return 0; }
    char low[1024];
    snprintf(low, sizeof(low), "%s", line);
    lower_str(low);

    if (strcmp(low, "ajuda") == 0 || strcmp(low, "help") == 0 || strcmp(low, "?") == 0) {
        snprintf(out, n, "%s", help_text());
        return 0;
    }
    if (strcmp(low, "sair") == 0 || strcmp(low, "exit") == 0 || strcmp(low, "quit") == 0) {
        snprintf(out, n, "👋 Até mais! A ARA 317 fica por aqui — quando precisar de matemática, é só chamar.");
        return 1;
    }
    if (strcmp(low, "sobre") == 0) {
        snprintf(out, n, "🤖 ARA 317 — agente matemática em C.\n"
                         "Eu calculo expressões, resolvo equações, derivo, integro, opero matrizes,\n"
                         "faço estatística e brinco com teoria dos números. Digite \"ajuda\" para ver tudo.");
        return 0;
    }

    /* Comandos com prefixo. */
    if (starts_with(low, "resolver ") || starts_with(low, "resolva "))
        return cmd_solve(line + (starts_with(low, "resolver ") ? 9 : 8), out, n);
    if (starts_with(low, "derivada ")) return cmd_derivative(line + 9, out, n);
    if (starts_with(low, "integral ")) return cmd_integral(line + 9, out, n);
    if (starts_with(low, "matriz ")) return cmd_matrix(line + 7, out, n);
    if (starts_with(low, "sistema ")) return cmd_system(line + 8, out, n);
    if (starts_with(low, "media ") || starts_with(low, "média "))
        return cmd_numbers(line + 6, out, n, "media");
    if (starts_with(low, "mediana ")) return cmd_numbers(line + 8, out, n, "mediana");
    if (starts_with(low, "moda ")) return cmd_numbers(line + 5, out, n, "moda");
    if (starts_with(low, "desvio ")) return cmd_numbers(line + 7, out, n, "desvio");
    if (starts_with(low, "variancia ") || starts_with(low, "variância "))
        return cmd_numbers(line + 10, out, n, "variancia");
    if (starts_with(low, "primos ")) {
        int m = atoi(line + 7);
        if (m < 2 || m > 100000) {
            snprintf(out, n, "❌ Use: primos <n> — ex.: primos 50");
            return 0;
        }
        int count;
        int *primes = ara_primes_up_to(m, &count);
        size_t o = (size_t)snprintf(out, n, "🔍 primos até %d: [", m);
        for (int i = 0; i < count; i++)
            o += (size_t)snprintf(out + o, n - o, "%s%d", i ? " " : "", primes[i]);
        snprintf(out + o, n - o, "]");
        free(primes);
        return 0;
    }
    if (starts_with(low, "primo ")) {
        long v = atol(line + 6);
        snprintf(out, n, ara_is_prime(v) ? "✅ %ld é primo!" : "❌ %ld não é primo.", v);
        return 0;
    }
    if (starts_with(low, "fib ") || starts_with(low, "fibonacci ")) {
        long v = atol(line + (starts_with(low, "fibonacci ") ? 10 : 4));
        char err[256];
        long f;
        if (ara_fib(v, &f, err, sizeof(err)) != 0) { snprintf(out, n, "❌ %s", err); return 0; }
        snprintf(out, n, "🌀 Fibonacci(%ld) = %ld", v, f);
        return 0;
    }
    if (starts_with(low, "fatorial ")) {
        long v = atol(line + 9);
        char err[256];
        long f;
        if (ara_factorial(v, &f, err, sizeof(err)) != 0) { snprintf(out, n, "❌ %s", err); return 0; }
        snprintf(out, n, "❗ %ld! = %ld", v, f);
        return 0;
    }
    if (starts_with(low, "mdc ")) {
        long a, b;
        if (sscanf(line + 4, "%ld %ld", &a, &b) != 2) {
            snprintf(out, n, "❌ Use: mdc <a> <b> — ex.: mdc 48 18");
            return 0;
        }
        snprintf(out, n, "🔢 mdc(%ld, %ld) = %ld", a, b, ara_gcd(a, b));
        return 0;
    }
    if (starts_with(low, "mmc ")) {
        long a, b;
        if (sscanf(line + 4, "%ld %ld", &a, &b) != 2) {
            snprintf(out, n, "❌ Use: mmc <a> <b> — ex.: mmc 4 6");
            return 0;
        }
        snprintf(out, n, "🔢 mmc(%ld, %ld) = %ld", a, b, ara_lcm(a, b));
        return 0;
    }

    /* Sem prefixo: tenta avaliar como expressão. */
    char err[256];
    double v;
    if (ara_eval(line, &v, err, sizeof(err)) == 0) {
        char num[64];
        fmt_num(v, num, sizeof(num));
        snprintf(out, n, "🧮 %s = %s", line, num);
        return 0;
    }
    snprintf(out, n, "🤔 Não entendi. Tente uma expressão como \"2*(3+4)^2\" ou digite \"ajuda\".");
    return 0;
}
