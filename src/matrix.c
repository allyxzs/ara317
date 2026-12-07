/* Matrizes da ARA 317: soma, produto, transposta, determinante,
 * inversa (Gauss-Jordan) e sistemas lineares (Gauss). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ara317.h"

AraMatrix *ara_matrix_new(int rows, int cols) {
    AraMatrix *m = malloc(sizeof(*m));
    if (!m) return NULL;
    m->rows = rows;
    m->cols = cols;
    m->data = calloc((size_t)rows * (size_t)cols, sizeof(double));
    if (!m->data) { free(m); return NULL; }
    return m;
}

void ara_matrix_free(AraMatrix *m) {
    if (m) { free(m->data); free(m); }
}

double ara_matrix_get(const AraMatrix *m, int i, int j) { return m->data[i * m->cols + j]; }
void ara_matrix_set(AraMatrix *m, int i, int j, double v) { m->data[i * m->cols + j] = v; }

AraMatrix *ara_matrix_parse(const char *text, char *err, size_t errn) {
    /* Formato: [[1,2],[3,4]] — espaços são ignorados. */
    char clean[1024];
    size_t j = 0;
    for (size_t i = 0; text[i] && j + 1 < sizeof(clean); i++) {
        if (text[i] != ' ') clean[j++] = text[i];
    }
    clean[j] = '\0';
    if (strncmp(clean, "[[", 2) != 0 || strncmp(clean + strlen(clean) - 2, "]]", 2) != 0) {
        snprintf(err, errn, "matriz deve estar no formato [[1,2],[3,4]]");
        return NULL;
    }
    /* Conta linhas e colunas varrendo o texto. */
    int rows = 1, cols = 1;
    for (size_t i = 2; clean[i]; i++) {
        if (clean[i] == ']' && clean[i + 1] == ',') rows++;
        if (rows == 1 && clean[i] == ',') cols++;
    }
    AraMatrix *m = ara_matrix_new(rows, cols);
    if (!m) { snprintf(err, errn, "sem memória"); return NULL; }
    const char *p = clean + 2;
    for (int i = 0; i < rows; i++) {
        for (int k = 0; k < cols; k++) {
            char *end;
            double v = strtod(p, &end);
            if (end == p) {
                snprintf(err, errn, "valor inválido na matriz perto de '%.10s'", p);
                ara_matrix_free(m);
                return NULL;
            }
            ara_matrix_set(m, i, k, v);
            p = end;
            if (*p == ',') p++;
        }
        if (*p == ']' ) p++;
        if (*p == ',') p++;
        if (*p == '[') p++;
    }
    return m;
}

AraMatrix *ara_matrix_add(const AraMatrix *a, const AraMatrix *b, char *err, size_t errn) {
    if (a->rows != b->rows || a->cols != b->cols) {
        snprintf(err, errn, "dimensões incompatíveis para soma: %dx%d e %dx%d",
                 a->rows, a->cols, b->rows, b->cols);
        return NULL;
    }
    AraMatrix *o = ara_matrix_new(a->rows, a->cols);
    for (int i = 0; i < a->rows; i++)
        for (int k = 0; k < a->cols; k++)
            ara_matrix_set(o, i, k, ara_matrix_get(a, i, k) + ara_matrix_get(b, i, k));
    return o;
}

AraMatrix *ara_matrix_mul(const AraMatrix *a, const AraMatrix *b, char *err, size_t errn) {
    if (a->cols != b->rows) {
        snprintf(err, errn, "não é possível multiplicar %dx%d por %dx%d",
                 a->rows, a->cols, b->rows, b->cols);
        return NULL;
    }
    AraMatrix *o = ara_matrix_new(a->rows, b->cols);
    for (int i = 0; i < a->rows; i++) {
        for (int k = 0; k < b->cols; k++) {
            double s = 0;
            for (int t = 0; t < a->cols; t++)
                s += ara_matrix_get(a, i, t) * ara_matrix_get(b, t, k);
            ara_matrix_set(o, i, k, s);
        }
    }
    return o;
}

AraMatrix *ara_matrix_transpose(const AraMatrix *m) {
    AraMatrix *o = ara_matrix_new(m->cols, m->rows);
    for (int i = 0; i < m->rows; i++)
        for (int k = 0; k < m->cols; k++)
            ara_matrix_set(o, k, i, ara_matrix_get(m, i, k));
    return o;
}

/* Cópia mutável dos dados, para eliminação. */
static double *copy_data(const AraMatrix *m) {
    double *a = malloc(sizeof(double) * (size_t)m->rows * (size_t)m->cols);
    memcpy(a, m->data, sizeof(double) * (size_t)m->rows * (size_t)m->cols);
    return a;
}

int ara_matrix_det(const AraMatrix *m, double *out, char *err, size_t errn) {
    if (m->rows != m->cols) {
        snprintf(err, errn, "determinante exige matriz quadrada, recebi %dx%d", m->rows, m->cols);
        return -1;
    }
    int n = m->rows;
    double *a = copy_data(m);
    double det = 1;
    for (int col = 0; col < n; col++) {
        int piv = col;
        for (int r = col + 1; r < n; r++)
            if (fabs(a[r * n + col]) > fabs(a[piv * n + col])) piv = r;
        if (fabs(a[piv * n + col]) < 1e-12) { free(a); *out = 0; return 0; }
        if (piv != col) {
            for (int c = 0; c < n; c++) {
                double tmp = a[col * n + c];
                a[col * n + c] = a[piv * n + c];
                a[piv * n + c] = tmp;
            }
            det = -det;
        }
        det *= a[col * n + col];
        for (int r = col + 1; r < n; r++) {
            double f = a[r * n + col] / a[col * n + col];
            for (int c = col; c < n; c++) a[r * n + c] -= f * a[col * n + c];
        }
    }
    free(a);
    *out = det;
    return 0;
}

AraMatrix *ara_matrix_inverse(const AraMatrix *m, char *err, size_t errn) {
    if (m->rows != m->cols) {
        snprintf(err, errn, "inversa exige matriz quadrada, recebi %dx%d", m->rows, m->cols);
        return NULL;
    }
    int n = m->rows;
    /* Matriz aumentada [A | I], n x 2n. */
    double *a = malloc(sizeof(double) * (size_t)n * (size_t)(2 * n));
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) a[i * 2 * n + k] = ara_matrix_get(m, i, k);
        for (int k = 0; k < n; k++) a[i * 2 * n + n + k] = (i == k) ? 1 : 0;
    }
    for (int col = 0; col < n; col++) {
        int piv = col;
        for (int r = col + 1; r < n; r++)
            if (fabs(a[r * 2 * n + col]) > fabs(a[piv * 2 * n + col])) piv = r;
        if (fabs(a[piv * 2 * n + col]) < 1e-12) {
            free(a);
            snprintf(err, errn, "matriz singular — não possui inversa");
            return NULL;
        }
        if (piv != col)
            for (int c = 0; c < 2 * n; c++) {
                double tmp = a[col * 2 * n + c];
                a[col * 2 * n + c] = a[piv * 2 * n + c];
                a[piv * 2 * n + c] = tmp;
            }
        double d = a[col * 2 * n + col];
        for (int c = 0; c < 2 * n; c++) a[col * 2 * n + c] /= d;
        for (int r = 0; r < n; r++) {
            if (r == col) continue;
            double f = a[r * 2 * n + col];
            for (int c = 0; c < 2 * n; c++) a[r * 2 * n + c] -= f * a[col * 2 * n + c];
        }
    }
    AraMatrix *o = ara_matrix_new(n, n);
    for (int i = 0; i < n; i++)
        for (int k = 0; k < n; k++)
            ara_matrix_set(o, i, k, a[i * 2 * n + n + k]);
    free(a);
    return o;
}

double *ara_solve_linear(const AraMatrix *a, const double *b, char *err, size_t errn) {
    if (a->rows != a->cols) {
        snprintf(err, errn, "o sistema precisa de matriz quadrada, recebi %dx%d", a->rows, a->cols);
        return NULL;
    }
    int n = a->rows;
    double *m = malloc(sizeof(double) * (size_t)n * (size_t)(n + 1));
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) m[i * (n + 1) + k] = ara_matrix_get(a, i, k);
        m[i * (n + 1) + n] = b[i];
    }
    for (int col = 0; col < n; col++) {
        int piv = col;
        for (int r = col + 1; r < n; r++)
            if (fabs(m[r * (n + 1) + col]) > fabs(m[piv * (n + 1) + col])) piv = r;
        if (fabs(m[piv * (n + 1) + col]) < 1e-12) {
            free(m);
            snprintf(err, errn, "sistema sem solução única (matriz singular)");
            return NULL;
        }
        if (piv != col)
            for (int c = 0; c <= n; c++) {
                double tmp = m[col * (n + 1) + c];
                m[col * (n + 1) + c] = m[piv * (n + 1) + c];
                m[piv * (n + 1) + c] = tmp;
            }
        for (int r = col + 1; r < n; r++) {
            double f = m[r * (n + 1) + col] / m[col * (n + 1) + col];
            for (int c = col; c <= n; c++) m[r * (n + 1) + c] -= f * m[col * (n + 1) + c];
        }
    }
    double *x = malloc(sizeof(double) * (size_t)n);
    for (int i = n - 1; i >= 0; i--) {
        double s = m[i * (n + 1) + n];
        for (int k = i + 1; k < n; k++) s -= m[i * (n + 1) + k] * x[k];
        x[i] = s / m[i * (n + 1) + i];
    }
    free(m);
    return x;
}

void ara_matrix_print(const AraMatrix *m, char *out, size_t n) {
    size_t o = 0;
    for (int i = 0; i < m->rows; i++) {
        o += (size_t)snprintf(out + o, n - o, "[");
        for (int k = 0; k < m->cols; k++)
            o += (size_t)snprintf(out + o, n - o, "%s%8.4f", k ? "  " : "", ara_matrix_get(m, i, k));
        o += (size_t)snprintf(out + o, n - o, "]");
        if (i < m->rows - 1) o += (size_t)snprintf(out + o, n - o, "\n");
    }
}
