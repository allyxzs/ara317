/* ARA 317 — ponto de entrada.
 *
 * Uso:
 *   ara317                       abre o chat interativo
 *   ara317 "2*(3+4)^2"           calcula uma expressão e sai
 *   ara317 --arquivo conta.txt   avalia uma expressão por linha do arquivo
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ara317.h"

static const char *banner =
    "\n"
    " █████╗ ██████╗  █████╗     ██████╗  ██╗███████╗\n"
    "██╔══██╗██╔══██╗██╔══██╗    ╚════██╗███║╚════██║\n"
    "███████║██████╔╝███████║     █████╔╝╚██║███████║\n"
    "██╔══██║██╔══██╗██╔══██║    ╚═══██╗ ██║╚════██║\n"
    "██║  ██║██║  ██║██║  ██║    ██████╔╝ ██║███████║\n"
    "╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝    ╚═════╝  ╚═╝╚══════╝\n"
    "  Agente matemática em C — expressões, equações,\n"
    "  derivadas, integrais, matrizes e estatística.\n";

static int repl(void) {
    printf("%s\n", banner);
    puts("Digite \"ajuda\" para ver tudo que eu sei fazer, ou \"sair\" para encerrar.");
    char *line = NULL;
    size_t cap = 0;
    char out[8192];
    for (;;) {
        printf("\nara317 › ");
        fflush(stdout);
        if (getline(&line, &cap, stdin) < 0) break;
        line[strcspn(line, "\r\n")] = '\0';
        if (ara_agent_handle(line, out, sizeof(out))) {
            puts(out);
            break;
        }
        if (out[0]) puts(out);
    }
    free(line);
    return 0;
}

static int batch(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) {
        fprintf(stderr, "não consegui abrir %s\n", path);
        return 1;
    }
    char *line = NULL;
    size_t cap = 0;
    char out[8192];
    ssize_t n;
    while ((n = getline(&line, &cap, f)) >= 0) {
        line[strcspn(line, "\r\n")] = '\0';
        if (!line[0] || line[0] == '#') continue;
        ara_agent_handle(line, out, sizeof(out));
        printf("%s\n%s\n", line, out);
    }
    free(line);
    fclose(f);
    return 0;
}

int main(int argc, char **argv) {
    if (argc == 3 && strcmp(argv[1], "--arquivo") == 0) return batch(argv[2]);
    if (argc == 2) {
        char out[8192];
        ara_agent_handle(argv[1], out, sizeof(out));
        puts(out);
        return 0;
    }
    if (argc != 1) {
        fprintf(stderr, "uso: %s [\"expressão\" | --arquivo lista.txt]\n", argv[0]);
        return 1;
    }
    return repl();
}
