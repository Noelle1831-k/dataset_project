#include "app.h"

static void append_line(char *out, int cap, int *used, const char *text) {
    int need = (int)strlen(text);
    if (*used + need < cap) {
        memcpy(out + *used, text, (size_t)need + 1);
        *used += need;
    }
}

void run_command(App *app, char *line, char *out, int cap) {
    char *tokens[MAX_TOKENS];
    int nt = tokenize(line, tokens, MAX_TOKENS);
    int used = 0;
    out[0] = '\0';
    if (nt == 0) {
        return;
    }
    if (strcmp(tokens[0], "ADD") == 0) {
        do_add(&app->store, tokens, nt, out, cap);
        return;
    }
    if (strcmp(tokens[0], "DEL") == 0) {
        do_del(&app->store, &app->history, tokens, nt, out, cap);
        return;
    }
    if (strcmp(tokens[0], "UPDATE") == 0) {
        do_update(&app->store, &app->history, tokens, nt, out, cap);
        return;
    }
    if (strcmp(tokens[0], "TAG") == 0) {
        do_tag(&app->store, tokens, nt, out, cap);
        return;
    }
    if (strcmp(tokens[0], "BATCH") == 0) {
        do_batch(&app->store, &app->history, tokens, nt, out, cap);
        return;
    }
    if (strcmp(tokens[0], "RANK") == 0) {
        int min_sev = 0;
        int n = 0;
        int i = 0;
        RankRow rows[MAX_EVENTS];
        if (nt != 2) {
            snprintf(out, (size_t)cap, "ERR SYNTAX");
            return;
        }
        if (!parse_range(tokens[1], 1, 5, &min_sev)) {
            snprintf(out, (size_t)cap, "ERR ARG");
            return;
        }
        n = rank_rows(&app->store, min_sev, rows, MAX_EVENTS);
        used = snprintf(out, (size_t)cap, "RANK %d %d", min_sev, n);
        for (i = 0; i < n; i += 1) {
            char buf[128];
            char score[32];
            fmt_hundredths(rows[i].score, score, (int)sizeof(score));
            snprintf(buf, sizeof(buf), "\n%s:%s", rows[i].eid, score);
            append_line(out, cap, &used, buf);
        }
        return;
    }
    if (strcmp(tokens[0], "SCORE") == 0) {
        Event *ev = NULL;
        Event *events[MAX_EVENTS];
        char names[MAX_EVENTS][MAX_ID];
        int counts[MAX_EVENTS];
        char score[32];
        int n = 0;
        int uniq = 0;
        int value = 0;
        if (nt != 2) {
            snprintf(out, (size_t)cap, "ERR SYNTAX");
            return;
        }
        ev = store_get(&app->store, tokens[1]);
        if (ev == NULL) {
            snprintf(out, (size_t)cap, "ERR NOENT");
            return;
        }
        n = query_collect(&app->store, events, MAX_EVENTS);
        uniq = src_counts(events, n, names, counts, MAX_EVENTS);
        value = risk_hundredths(ev, names, counts, uniq);
        fmt_hundredths(value, score, (int)sizeof(score));
        snprintf(out, (size_t)cap, "SCORE %s %s %s", ev->eid, score, level_of(value));
        return;
    }
    if (strcmp(tokens[0], "STATS") == 0) {
        Event *events[MAX_EVENTS];
        Stats stats;
        int n = 0;
        char avg[32];
        char high[32];
        char low[32];
        if (nt != 1) {
            snprintf(out, (size_t)cap, "ERR SYNTAX");
            return;
        }
        n = query_collect(&app->store, events, MAX_EVENTS);
        stats = aggregate(events, n);
        fmt_hundredths(stats.avg, avg, (int)sizeof(avg));
        fmt_hundredths(stats.high, high, (int)sizeof(high));
        fmt_hundredths(stats.low, low, (int)sizeof(low));
        snprintf(out, (size_t)cap, "STATS n=%d avg=%s max=%s min=%s src=%d",
                 stats.n, avg, high, low, stats.uniq);
        return;
    }
    if (strcmp(tokens[0], "UNDO") == 0) {
        int size = 0;
        if (nt != 1) {
            snprintf(out, (size_t)cap, "ERR SYNTAX");
            return;
        }
        if (!history_has(&app->history)) {
            snprintf(out, (size_t)cap, "ERR EMPTY");
            return;
        }
        size = history_pop(&app->history, &app->store);
        snprintf(out, (size_t)cap, "OK %d", size);
        return;
    }
    snprintf(out, (size_t)cap, "ERR SYNTAX");
}

int main(void) {
    static App app;
    char line[4096];
    char out[65536];
    store_init(&app.store);
    history_init(&app.history);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char *p = line;
        while (*p == ' ' || *p == '\t') {
            p += 1;
        }
        if (strncmp(p, "QUIT", 4) == 0) {
            char *q = p + 4;
            while (*q == ' ' || *q == '\t' || *q == '\r' || *q == '\n') {
                q += 1;
            }
            if (*q == '\0') {
                break;
            }
        }
        run_command(&app, line, out, (int)sizeof(out));
        if (out[0] != '\0') {
            printf("%s\n", out);
        }
    }
    return 0;
}
