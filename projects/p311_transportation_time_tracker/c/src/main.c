#include "app.h"

static void handle_rank(Store *st, char *tokens[], int n, char *out, int cap) {
    char mode[MAX_MODE];
    int k = 0;
    if (n != 3) {
        snprintf(out, (size_t)cap, "ERR ARGS");
        return;
    }
    int code = mode_or_all(tokens[1], mode);
    if (code != ERR_NONE) {
        snprintf(out, (size_t)cap, "ERR %s", err_name(code));
        return;
    }
    code = parse_int(tokens[2], 0, 1000, &k);
    if (code != ERR_NONE) {
        snprintf(out, (size_t)cap, "ERR %s", err_name(code));
        return;
    }
    Record all[MAX_RECORDS];
    int total = store_all(st, all);
    Record picked[MAX_RECORDS];
    int kept = query_select(all, total, mode, picked);
    Record ordered[MAX_RECORDS];
    int shown = ranking_rank(picked, kept, k, ordered);
    ranking_format(ordered, shown, out, cap);
}

static void handle_stats(Store *st, char *tokens[], int n, char *out, int cap) {
    char mode[MAX_MODE];
    if (n != 2) {
        snprintf(out, (size_t)cap, "ERR ARGS");
        return;
    }
    int code = mode_or_all(tokens[1], mode);
    if (code != ERR_NONE) {
        snprintf(out, (size_t)cap, "ERR %s", err_name(code));
        return;
    }
    Record all[MAX_RECORDS];
    int total = store_all(st, all);
    Record picked[MAX_RECORDS];
    int kept = query_select(all, total, mode, picked);
    analytics_format_stats(picked, kept, out, cap);
}

static void dispatch(char *tokens[], int n, Store *st, History *hist, char *out, int cap) {
    char word[16];
    cmd_word(tokens[0], word);
    if (strcmp(word, "ADD") == 0) {
        mutations_add(st, hist, tokens, n, out, cap);
        return;
    }
    if (strcmp(word, "UPD") == 0) {
        mutations_upd(st, hist, tokens, n, out, cap);
        return;
    }
    if (strcmp(word, "DEL") == 0) {
        mutations_del(st, hist, tokens, n, out, cap);
        return;
    }
    if (strcmp(word, "DONE") == 0) {
        mutations_done(st, hist, tokens, n, out, cap);
        return;
    }
    if (strcmp(word, "UNDO") == 0) {
        if (n != 1) {
            snprintf(out, (size_t)cap, "ERR ARGS");
            return;
        }
        int left = 0;
        if (!history_undo(hist, st, &left)) {
            snprintf(out, (size_t)cap, "ERR EMPTY");
            return;
        }
        snprintf(out, (size_t)cap, "OK %d", left);
        return;
    }
    if (strcmp(word, "RANK") == 0) {
        handle_rank(st, tokens, n, out, cap);
        return;
    }
    if (strcmp(word, "STATS") == 0) {
        handle_stats(st, tokens, n, out, cap);
        return;
    }
    snprintf(out, (size_t)cap, "ERR CMD");
}

int main(void) {
    Store st;
    History hist;
    store_init(&st);
    history_init(&hist);
    char line[4096];
    char out[OUT_MAX];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char *tokens[TOKEN_MAX];
        int n = split_tokens(line, tokens, TOKEN_MAX);
        if (n == 0) {
            continue;
        }
        char word[16];
        cmd_word(tokens[0], word);
        if (strcmp(word, "QUIT") == 0 && n == 1) {
            break;
        }
        out[0] = '\0';
        dispatch(tokens, n, &st, &hist, out, OUT_MAX);
        printf("%s\n", out);
    }
    return 0;
}
