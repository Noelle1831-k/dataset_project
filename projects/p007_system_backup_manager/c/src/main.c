#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "algo.h"
#include "core.h"

#define OUT_CAP 65536
#define IN_LINE_CAP 512

static int is_quit(const char *line) {
    char tok[MAX_TOKENS][32];
    int ntok = 0;
    const char *want = "QUIT";
    int i = 0;
    if (split_tokens(line, tok, &ntok) != 0 || ntok != 1) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        char ch = tok[0][i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        if (ch != want[i]) {
            return 0;
        }
    }
    return tok[0][4] == '\0';
}

int main(void) {
    Vault *vault = NULL;
    char line[IN_LINE_CAP];
    char *out = NULL;
    vault = vault_create();
    out = (char *)malloc(OUT_CAP);
    if (vault == NULL || out == NULL) {
        free(out);
        vault_free(vault);
        return 0;
    }
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (is_blank(line)) {
            continue;
        }
        if (is_quit(line)) {
            break;
        }
        if (engine_handle(vault, line, out, OUT_CAP)) {
            if (out[0] != '\0') {
                fputs(out, stdout);
                fputc('\n', stdout);
            }
        }
    }
    free(out);
    vault_free(vault);
    return 0;
}
