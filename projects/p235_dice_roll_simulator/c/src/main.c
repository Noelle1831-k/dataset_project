#include "app.h"

void dispatch(State *st, char *toks[], int n, char *out, size_t cap) {
    out_clear(out, cap);
    if (strcmp(toks[0], "INIT") == 0) {
        cmd_init(st, toks, n, out, cap);
        return;
    }
    if (strcmp(toks[0], "ROLL") == 0) {
        cmd_roll(st, toks, n, out, cap);
        return;
    }
    if (strcmp(toks[0], "DROP") == 0) {
        cmd_drop(st, toks, n, out, cap);
        return;
    }
    if (strcmp(toks[0], "UNDO") == 0) {
        cmd_undo(st, toks, n, out, cap);
        return;
    }
    if (strcmp(toks[0], "RANK") == 0) {
        cmd_rank(st, toks, n, out, cap);
        return;
    }
    if (strcmp(toks[0], "QUERY") == 0) {
        cmd_query(st, toks, n, out, cap);
        return;
    }
    if (strcmp(toks[0], "STATS") == 0) {
        cmd_stats(st, toks, n, out, cap);
        return;
    }
    out_line(out, cap, "ERR E_SYNTAX");
}

int main(void) {
    State *st = state_new();
    char line[1024];
    char *toks[16];
    char out[65536];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *text = trim_line(line);
        if (*text == '\0') {
            continue;
        }
        int n = tokenize(text, toks, 16);
        if (n == 0) {
            continue;
        }
        if (strcmp(toks[0], "QUIT") == 0) {
            break;
        }
        dispatch(st, toks, n, out, sizeof(out));
        fputs(out, stdout);
    }
    free(st);
    return 0;
}
