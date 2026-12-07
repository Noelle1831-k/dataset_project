#include "app.h"

void append_line(char *out, size_t cap, const char *fmt, ...) {
    size_t used = strlen(out);
    if (used + 2 >= cap) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(out + used, cap - used, fmt, args);
    va_end(args);
    size_t len = strlen(out + used);
    if (used + len + 2 <= cap) {
        out[used + len] = '\n';
        out[used + len + 1] = '\0';
    }
}

static void upper_of(const char *src, char *dst, size_t cap) {
    snprintf(dst, cap, "%s", src);
    for (size_t i = 0; dst[i] != '\0'; i += 1) {
        if (dst[i] >= 'a' && dst[i] <= 'z') {
            dst[i] = (char)(dst[i] - 32);
        }
    }
}

static void cmd_undo(char **tokens, int ntokens, Store *store, History *hist, char *out, size_t cap) {
    (void)tokens;
    if (!arg_count(ntokens, 0)) {
        append_line(out, cap, "ERR ARG_COUNT");
        return;
    }
    char label[ID_LEN];
    char key[ID_LEN];
    if (!undo_action(hist, store, label, key, sizeof(label))) {
        append_line(out, cap, "ERR EMPTY_HISTORY");
        return;
    }
    append_line(out, cap, "UNDO %s %s", label, key);
}

static void cmd_stats(char **tokens, int ntokens, Store *store, History *hist, char *out, size_t cap) {
    (void)hist;
    (void)tokens;
    if (!arg_count(ntokens, 0)) {
        append_line(out, cap, "ERR ARG_COUNT");
        return;
    }
    char report[256];
    stats_report(store, report, sizeof(report));
    append_line(out, cap, "%s", report);
}

static void cmd_history(char **tokens, int ntokens, Store *store, History *hist, char *out, size_t cap) {
    (void)store;
    if (!arg_count(ntokens, 1)) {
        append_line(out, cap, "ERR ARG_COUNT");
        return;
    }
    long long limit = 0;
    if (!parse_nonneg(tokens[1], &limit)) {
        append_line(out, cap, "ERR BAD_INT");
        return;
    }
    static Action rows[MAX_HISTORY];
    int count = recent_actions(hist, limit, rows, MAX_HISTORY);
    append_line(out, cap, "HISTORY %d", count);
    for (int i = 0; i < count; i += 1) {
        append_line(out, cap, "H %lld %s %s", rows[i].seq, label_for_kind(rows[i].kind), rows[i].key);
    }
}

void dispatch(char **tokens, int ntokens, Store *store, History *hist, char *out, size_t cap) {
    char name[32];
    upper_of(tokens[0], name, sizeof(name));
    if (strcmp(name, "TEAM") == 0) {
        cmd_team(tokens, ntokens, store, hist, out, cap);
        return;
    }
    if (strcmp(name, "FIXTURE") == 0) {
        cmd_fixture(tokens, ntokens, store, hist, out, cap);
        return;
    }
    if (strcmp(name, "PREDICT") == 0) {
        cmd_predict(tokens, ntokens, store, hist, out, cap);
        return;
    }
    if (strcmp(name, "EVAL") == 0) {
        cmd_eval(tokens, ntokens, store, hist, out, cap);
        return;
    }
    if (strcmp(name, "UNDO") == 0) {
        cmd_undo(tokens, ntokens, store, hist, out, cap);
        return;
    }
    if (strcmp(name, "QUERY") == 0) {
        cmd_query(tokens, ntokens, store, hist, out, cap);
        return;
    }
    if (strcmp(name, "RANK") == 0) {
        cmd_rank(tokens, ntokens, store, hist, out, cap);
        return;
    }
    if (strcmp(name, "STATS") == 0) {
        cmd_stats(tokens, ntokens, store, hist, out, cap);
        return;
    }
    if (strcmp(name, "HISTORY") == 0) {
        cmd_history(tokens, ntokens, store, hist, out, cap);
        return;
    }
    append_line(out, cap, "ERR UNKNOWN_CMD");
}

int main(void) {
    static Store store;
    static History hist;
    static char out[OUT_CAP];
    static char line[1024];
    char *tokens[MAX_TOKENS];
    store_init(&store);
    history_init(&hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int ntokens = tokenize_line(line, tokens, MAX_TOKENS);
        if (ntokens == 0) {
            continue;
        }
        char name[32];
        upper_of(tokens[0], name, sizeof(name));
        if (strcmp(name, "QUIT") == 0 || strcmp(name, "END") == 0 || strcmp(name, "EXIT") == 0) {
            break;
        }
        out[0] = '\0';
        dispatch(tokens, ntokens, &store, &hist, out, sizeof(out));
        if (out[0] != '\0') {
            printf("%s", out);
        }
    }
    return 0;
}
