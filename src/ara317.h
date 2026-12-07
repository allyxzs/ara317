/* ARA 317 — agente matemática em C.
 * Declarações públicas do motor matemático e da agente.
 * Tudo em C99, sem dependências além da libc e libm.
 */
#ifndef ARA317_H
#define ARA317_H

#include <stddef.h>

/* ------------------------------------------------------------------ */
/* Expressões                                                          */
/* ------------------------------------------------------------------ */

/* Avalia uma expressão ("2*(3+4)^2", "sin(pi/2)", "sqrt(16)").
 * Devolve 0 em sucesso e preenche *out; em erro devolve -1 e escreve
 * a mensagem em err (até errn bytes). */
int ara_eval(const char *expr, double *out, char *err, size_t errn);

/* Igual, mas com a variável x valendo v ("x^2-4" com x=3). */
int ara_eval_at(const char *expr, double x, double *out, char *err, size_t errn);

/* ------------------------------------------------------------------ */
/* Cálculo numérico                                                    */
/* ------------------------------------------------------------------ */

typedef double (*ara_func)(double x, void *ctx);

/* Derivada numérica f'(x) por diferença central. */
int ara_derivative(ara_func f, void *ctx, double x, double *out, char *err, size_t errn);

/* Atalhos: derivada/integral de uma expressão em x, sem montar contexto. */
int ara_derivative_expr(const char *expr, double x, double *out, char *err, size_t errn);
int ara_integral_expr(const char *expr, double a, double b, double *out, char *err, size_t errn);

/* Integral definida de a até b pela regra de Simpson (n=1000). */
int ara_integral(ara_func f, void *ctx, double a, double b, double *out, char *err, size_t errn);

/* Raiz de f(x)=0 por Newton-Raphson a partir de x0. */
int ara_newton(ara_func f, void *ctx, double x0, double *out, char *err, size_t errn);

/* Resolve "esquerda=direita" para x (ex.: "2x+3=7", "x^2-4=0"). */
int ara_solve_equation(const char *eq, double guess, double *out, char *err, size_t errn);

/* ------------------------------------------------------------------ */
/* Matrizes                                                            */
/* ------------------------------------------------------------------ */

typedef struct {
    int rows, cols;
    double *data; /* row-major: data[i*cols + j] */
} AraMatrix;

AraMatrix *ara_matrix_new(int rows, int cols);
void ara_matrix_free(AraMatrix *m);
double ara_matrix_get(const AraMatrix *m, int i, int j);
void ara_matrix_set(AraMatrix *m, int i, int j, double v);

/* Constrói uma matriz a partir de texto "[[1,2],[3,4]]". */
AraMatrix *ara_matrix_parse(const char *text, char *err, size_t errn);

AraMatrix *ara_matrix_add(const AraMatrix *a, const AraMatrix *b, char *err, size_t errn);
AraMatrix *ara_matrix_mul(const AraMatrix *a, const AraMatrix *b, char *err, size_t errn);
AraMatrix *ara_matrix_transpose(const AraMatrix *m);
int ara_matrix_det(const AraMatrix *m, double *out, char *err, size_t errn);
AraMatrix *ara_matrix_inverse(const AraMatrix *m, char *err, size_t errn);

/* Resolve A·x = b. O vetor solução tem a->rows elementos (alocado com malloc). */
double *ara_solve_linear(const AraMatrix *a, const double *b, char *err, size_t errn);

/* Imprime a matriz no buffer (4 casas decimais). */
void ara_matrix_print(const AraMatrix *m, char *out, size_t n);

/* ------------------------------------------------------------------ */
/* Estatística e teoria dos números                                    */
/* ------------------------------------------------------------------ */

int ara_mean(const double *xs, int n, double *out, char *err, size_t errn);
int ara_median(const double *xs, int n, double *out, char *err, size_t errn);
int ara_mode(const double *xs, int n, double *modes, int *nmodes, char *err, size_t errn);
int ara_variance(const double *xs, int n, double *out, char *err, size_t errn);
int ara_stddev(const double *xs, int n, double *out, char *err, size_t errn);

long ara_gcd(long a, long b);
long ara_lcm(long a, long b);
int ara_factorial(long n, long *out, char *err, size_t errn);
int ara_is_prime(long n);
/* Devolve os primos até n num array alocado com malloc; *count recebe a quantidade. */
int *ara_primes_up_to(int n, int *count);
int ara_fib(long n, long *out, char *err, size_t errn);

/* ------------------------------------------------------------------ */
/* Agente (conversa em português)                                      */
/* ------------------------------------------------------------------ */

/* Interpreta uma linha e escreve a resposta em out. Devolve 1 se a
 * usuária pediu para sair, 0 caso contrário. */
int ara_agent_handle(const char *line, char *out, size_t n);

#endif /* ARA317_H */
