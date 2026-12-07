#include "app.h"

int dispatch(ArenaState *st, History *hist, const Tokens *toks, char (*out)[LINE_LEN], int max_out) {
    char cmd[TOKEN_LEN];
    upper_word(cmd, sizeof(cmd), toks->items[0]);
    if (strcmp(cmd, "INIT") == 0) {
        return do_init(st, hist, toks, out, max_out);
    }
    if (strcmp(cmd, "ADD") == 0) {
        return do_add(st, hist, toks, out, max_out);
    }
    if (strcmp(cmd, "ACT") == 0) {
        return do_act(st, hist, toks, out, max_out);
    }
    if (strcmp(cmd, "TICK") == 0) {
        return do_tick(st, hist, toks, out, max_out);
    }
    if (strcmp(cmd, "UNDO") == 0) {
        return do_undo(st, hist, toks, out, max_out);
    }
    if (strcmp(cmd, "QUERY") == 0) {
        return do_query(st, toks, out, max_out);
    }
    if (strcmp(cmd, "RANK") == 0) {
        return do_rank(st, toks, out, max_out);
    }
    if (strcmp(cmd, "STATS") == 0) {
        return do_stats(st, toks, out, max_out);
    }
    if (strcmp(cmd, "STATE") == 0) {
        return do_state(st, toks, out, max_out);
    }
    fmt_line(out[0], "ERR UNKNOWN_CMD");
    return 1;
}

int main(void) {
    ArenaState *st = (ArenaState *)malloc(sizeof(ArenaState));
    History *hist = (History *)malloc(sizeof(History));
    char (*out)[LINE_LEN] = (char (*)[LINE_LEN])malloc(sizeof(char) * LINE_LEN * OUT_MAX);
    char line[1024];
    char cmd[TOKEN_LEN];
    Tokens toks;
    if (st == NULL || hist == NULL || out == NULL) {
        return 0;
    }
    store_reset(st);
    hist->depth = 0;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int used;
        int i;
        tokenize(line, &toks);
        if (toks.count == 0) {
            continue;
        }
        upper_word(cmd, sizeof(cmd), toks.items[0]);
        if (strcmp(cmd, "QUIT") == 0) {
            break;
        }
        used = dispatch(st, hist, &toks, out, OUT_MAX);
        for (i = 0; i < used; i += 1) {
            printf("%s\n", out[i]);
        }
    }
    free(out);
    free(hist);
    free(st);
    return 0;
}
