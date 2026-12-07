#include "app.h"

int dispatch(Store *st, const TokenList *tokens, char *out, int cap) {
    const char *name = tokens->tok[0];
    if (strcmp(name, "CREATE") == 0) {
        return cmd_create(st, tokens, out);
    }
    if (strcmp(name, "FRAME") == 0) {
        return cmd_frame(st, tokens, out);
    }
    if (strcmp(name, "MOVE") == 0) {
        return cmd_move(st, tokens, out);
    }
    if (strcmp(name, "RESIZE") == 0) {
        return cmd_resize(st, tokens, out);
    }
    if (strcmp(name, "EFFECT") == 0) {
        return cmd_effect(st, tokens, out);
    }
    if (strcmp(name, "DELETE") == 0) {
        return cmd_delete(st, tokens, out);
    }
    if (strcmp(name, "UNDO") == 0) {
        if (tokens->n != 1) {
            strcpy(out, "ERR ARG");
            return 0;
        }
        return cmd_undo(st, out);
    }
    if (strcmp(name, "LIST") == 0) {
        return cmd_list(st, tokens, out, cap);
    }
    if (strcmp(name, "STATS") == 0) {
        if (tokens->n != 1) {
            strcpy(out, "ERR ARG");
            return 0;
        }
        return cmd_stats(st, out);
    }
    strcpy(out, "ERR CMD");
    return 0;
}

int run(void) {
    Store st;
    char line[4096];
    char out[65536];
    store_init(&st);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        TokenList tokens;
        tokenize(line, &tokens);
        if (tokens.n == 0) {
            continue;
        }
        if (strcmp(tokens.tok[0], "QUIT") == 0) {
            if (tokens.n == 1) {
                break;
            }
            printf("ERR ARG\n");
            continue;
        }
        out[0] = '\0';
        dispatch(&st, &tokens, out, 65536);
        printf("%s\n", out);
    }
    store_free(&st);
    return 0;
}

int main(void) {
    return run();
}
