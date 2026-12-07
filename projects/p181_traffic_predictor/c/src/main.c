#include "app.h"

void dispatch(Store *st, History *hist, const char *word, char *tokens[], int ntok, char *out, int cap) {
    if (!known_command(word)) {
        out_add(out, cap, "ERR CMD");
        return;
    }
    int need = arity_of(word);
    if (ntok - 1 != need) {
        out_add(out, cap, "ERR ARG");
        return;
    }
    if (strcmp(word, "ADD") == 0) {
        cmd_add(st, hist, tokens, out, cap);
        return;
    }
    if (strcmp(word, "OBS") == 0) {
        cmd_obs(st, hist, tokens, out, cap);
        return;
    }
    if (strcmp(word, "DEL") == 0) {
        cmd_del(st, hist, tokens, out, cap);
        return;
    }
    if (strcmp(word, "PREDICT") == 0) {
        cmd_predict(st, tokens, out, cap);
        return;
    }
    if (strcmp(word, "RANK") == 0) {
        cmd_rank(st, tokens, out, cap);
        return;
    }
    if (strcmp(word, "QUERY") == 0) {
        cmd_query(st, tokens, out, cap);
        return;
    }
    if (strcmp(word, "STATS") == 0) {
        cmd_stats(st, tokens, out, cap);
        return;
    }
    cmd_undo(st, hist, out, cap);
}

int main(void) {
    Store *st = (Store *)calloc(1, sizeof(Store));
    History *hist = (History *)calloc(1, sizeof(History));
    if (st == NULL || hist == NULL) {
        return 0;
    }
    store_init(st);
    char line[4096];
    char *tokens[64];
    char out[OUT_CAP];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        if (is_blank(line)) {
            continue;
        }
        int ntok = split_line(line, tokens, 64);
        if (ntok <= 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        out[0] = '\0';
        dispatch(st, hist, tokens[0], tokens, ntok, out, OUT_CAP);
        printf("%s\n", out);
    }
    free(st);
    free(hist);
    return 0;
}
