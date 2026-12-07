#include "app.h"

static void handle_init(Store *s, History *h, char args[][TOKEN_MAX],
                        int nargs, char *out) {
    long long count = 0;
    if (nargs != 1) {
        strcpy(out, "ERR ARGS");
        return;
    }
    if (!parse_int(args[0], &count)) {
        strcpy(out, "ERR ARGS");
        return;
    }
    if (count < 1 || count > MAX_DUELS) {
        strcpy(out, "ERR RANGE");
        return;
    }
    store_init(s, (int)count);
    hist_clear(h);
    snprintf(out, OUT_MAX, "OK INIT %d", (int)count);
}

static void dispatch(Store *s, History *h, char tokens[][TOKEN_MAX],
                     int ntok, char *out) {
    int nargs = ntok - 1;
    if (strcmp(tokens[0], "INIT") == 0) {
        handle_init(s, h, tokens + 1, nargs, out);
    } else if (strcmp(tokens[0], "SPAWN") == 0) {
        mut_spawn(s, h, tokens + 1, nargs, out);
    } else if (strcmp(tokens[0], "MOVE") == 0) {
        mut_move(s, h, tokens + 1, nargs, out);
    } else if (strcmp(tokens[0], "STRIKE") == 0) {
        mut_strike(s, h, tokens + 1, nargs, out);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        if (nargs != 0) {
            strcpy(out, "ERR ARGS");
        } else {
            hist_undo_line(h, s, out);
        }
    } else if (strcmp(tokens[0], "STATE") == 0) {
        query_state(s, tokens + 1, nargs, out);
    } else if (strcmp(tokens[0], "TOP") == 0) {
        ranking_top(s, tokens + 1, nargs, out);
    } else if (strcmp(tokens[0], "STATS") == 0) {
        if (nargs != 0) {
            strcpy(out, "ERR ARGS");
        } else {
            analytics_stats(s, h, out);
        }
    } else if (strcmp(tokens[0], "RESET") == 0) {
        mut_reset(s, h, nargs, out);
    } else {
        strcpy(out, "ERR CMD");
    }
}

int main(void) {
    Store *s = malloc(sizeof(Store));
    History *h = malloc(sizeof(History));
    char line[8192];
    if (s == NULL || h == NULL) {
        free(s);
        free(h);
        return 0;
    }
    store_init(s, 0);
    hist_init(h);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[TOKEN_MAX_COUNT][TOKEN_MAX];
        char out[OUT_MAX];
        int ntok = tokenize(line, tokens, TOKEN_MAX_COUNT);
        if (ntok == 0) {
            continue;
        }
        for (int i = 0; tokens[0][i] != '\0'; i++) {
            if (tokens[0][i] >= 'a' && tokens[0][i] <= 'z') {
                tokens[0][i] = (char)(tokens[0][i] - 32);
            }
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(s, h, tokens, ntok, out);
        printf("%s\n", out);
    }
    free(s);
    free(h);
    return 0;
}
