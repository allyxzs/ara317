/* Testes da ARA 317 — rode com `make test`.
 * Cada CHECK conta um caso; o programa sai com erro se algum falhar. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ara317.h"

static int failures = 0;
static int checks = 0;

#define CHECK(cond, ...) do { \
    checks++; \
    if (!(cond)) { failures++; printf("FALHOU: " __VA_ARGS__); printf("\n"); } \
} while (0)

#define CHECK_NEAR(got, want, eps) CHECK(fabs((got) - (want)) <= (eps), \
    "%s = %.12g, queria %.12g", #got, (double)(got), (double)(want))

static void test_expr(void) {
    char err[256];
    double v;
    CHECK(ara_eval("2+3*4", &v, err, sizeof(err)) == 0 && v == 14, "2+3*4");
    CHECK(ara_eval("(2+3)*4", &v, err, sizeof(err)) == 0 && v == 20, "(2+3)*4");
    CHECK_NEAR((ara_eval("2^3^2", &v, err, sizeof(err)), v), 512, 1e-9);
    CHECK_NEAR((ara_eval("sin(pi/2)", &v, err, sizeof(err)), v), 1, 1e-9);
    CHECK_NEAR((ara_eval("sqrt(16)+log(100)", &v, err, sizeof(err)), v), 6, 1e-9);
    CHECK_NEAR((ara_eval("2*(3+4)^2", &v, err, sizeof(err)), v), 98, 1e-9);
    CHECK(ara_eval("1/0", &v, err, sizeof(err)) != 0, "1/0 deveria falhar");
    CHECK(ara_eval("foo(1)", &v, err, sizeof(err)) != 0, "foo(1) deveria falhar");
    CHECK(ara_eval_at("x^2-4", 3, &v, err, sizeof(err)) == 0 && v == 5, "x^2-4 em x=3");
}

static void test_numeric(void) {
    char err[256];
    double v;
    CHECK(ara_derivative_expr("x^2", 3, &v, err, sizeof(err)) == 0, "derivada");
    CHECK_NEAR(v, 6, 1e-4);
    CHECK(ara_integral_expr("x^2", 0, 3, &v, err, sizeof(err)) == 0, "integral");
    CHECK_NEAR(v, 9, 1e-6);
    CHECK(ara_solve_equation("2x+3=7", 0, &v, err, sizeof(err)) == 0, "2x+3=7");
    CHECK_NEAR(v, 2, 1e-9);
    CHECK(ara_solve_equation("x^2-4=0", 1, &v, err, sizeof(err)) == 0, "x^2-4=0");
    CHECK_NEAR(v, 2, 1e-9);
    CHECK(ara_solve_equation("x^2-4=0", -1, &v, err, sizeof(err)) == 0, "x^2-4=0 raiz negativa");
    CHECK_NEAR(v, -2, 1e-9);
}

static void test_matrix(void) {
    char err[256];
    AraMatrix *a = ara_matrix_parse("[[1,2],[3,4]]", err, sizeof(err));
    AraMatrix *b = ara_matrix_parse("[[5,6],[7,8]]", err, sizeof(err));
    CHECK(a && b, "parse de matriz: %s", err);
    AraMatrix *m = ara_matrix_mul(a, b, err, sizeof(err));
    CHECK(m && ara_matrix_get(m, 0, 0) == 19 && ara_matrix_get(m, 1, 1) == 50,
          "multiplicação de matrizes");
    double d;
    CHECK(ara_matrix_det(a, &d, err, sizeof(err)) == 0, "determinante");
    CHECK_NEAR(d, -2, 1e-9);
    AraMatrix *inv = ara_matrix_inverse(a, err, sizeof(err));
    CHECK(inv != NULL, "inversa: %s", err);
    AraMatrix *id = ara_matrix_mul(a, inv, err, sizeof(err));
    CHECK_NEAR(ara_matrix_get(id, 0, 0), 1, 1e-9);
    CHECK_NEAR(ara_matrix_get(id, 1, 1), 1, 1e-9);
    double bv[2] = {5, 11};
    double *x = ara_solve_linear(a, bv, err, sizeof(err));
    CHECK(x && fabs(x[0] - 1) < 1e-9 && fabs(x[1] - 2) < 1e-9, "sistema linear");
    free(x);
    ara_matrix_free(a); ara_matrix_free(b); ara_matrix_free(m);
    ara_matrix_free(inv); ara_matrix_free(id);
}

static void test_stats(void) {
    char err[256];
    double xs[] = {2, 4, 4, 4, 5, 5, 7, 9};
    double v;
    CHECK(ara_mean(xs, 8, &v, err, sizeof(err)) == 0 && v == 5, "média");
    CHECK(ara_median(xs, 8, &v, err, sizeof(err)) == 0 && v == 4.5, "mediana");
    double modes[8];
    int nm = 0;
    CHECK(ara_mode(xs, 8, modes, &nm, err, sizeof(err)) == 0 && nm == 1 && modes[0] == 4, "moda");
    CHECK(ara_stddev(xs, 8, &v, err, sizeof(err)) == 0 && fabs(v - 2) < 1e-9, "desvio padrão");
    CHECK(ara_gcd(48, 18) == 6, "mdc");
    CHECK(ara_lcm(4, 6) == 12, "mmc");
    long f;
    CHECK(ara_factorial(5, &f, err, sizeof(err)) == 0 && f == 120, "fatorial");
    CHECK(ara_is_prime(97) && !ara_is_prime(100), "primalidade");
    int count;
    int *primes = ara_primes_up_to(10, &count);
    CHECK(count == 4 && primes[3] == 7, "primos até 10");
    free(primes);
    CHECK(ara_fib(10, &f, err, sizeof(err)) == 0 && f == 55, "fibonacci");
}

static void test_agent(void) {
    char out[8192];
    ara_agent_handle("2*(3+4)^2", out, sizeof(out));
    CHECK(strstr(out, "98") != NULL, "agente expressão: %s", out);
    ara_agent_handle("resolver 2x+3=7", out, sizeof(out));
    CHECK(strstr(out, "x = 2") != NULL, "agente equação: %s", out);
    ara_agent_handle("matriz det [[1,2],[3,4]]", out, sizeof(out));
    CHECK(strstr(out, "-2") != NULL, "agente matriz: %s", out);
    ara_agent_handle("primos 10", out, sizeof(out));
    CHECK(strstr(out, "2 3 5 7") != NULL, "agente primos: %s", out);
    ara_agent_handle("fib 10", out, sizeof(out));
    CHECK(strstr(out, "55") != NULL, "agente fib: %s", out);
    ara_agent_handle("banana", out, sizeof(out));
    CHECK(strstr(out, "Não entendi") != NULL, "agente erro: %s", out);
}

int main(void) {
    test_expr();
    test_numeric();
    test_matrix();
    test_stats();
    test_agent();
    printf("%d verificações, %d falhas\n", checks, failures);
    return failures ? 1 : 0;
}
