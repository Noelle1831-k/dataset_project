#include "app.h"

static void emit_list(Store *st) {
    int ids[MAX_ROWS];
    int n = store_sorted_ids(st, ids, MAX_ROWS);
    int i = 0;
    while (i < n) {
        Item *item = store_get(st, ids[i]);
        if (item != NULL) {
            printf("ITEM %d %s %lld %d\n", item->id, item->category,
                   item->amount, item->day);
        }
        i++;
    }
    printf("TOTAL %d %lld\n", n, query_total(st));
}

static void emit_rank(Store *st, int k) {
    Row rows[MAX_ROWS];
    int n = query_rows(st, rows, MAX_ROWS);
    int keep = rank_top(rows, n, k);
    int i = 0;
    while (i < keep) {
        printf("RANK %s %lld %lld %lld\n", rows[i].name, rows[i].spend,
               rows[i].budget, rows[i].delta);
        i++;
    }
}

static void emit_report(Store *st) {
    Row rows[MAX_ROWS];
    int n = query_rows(st, rows, MAX_ROWS);
    rank_sort(rows, n);
    long long total = query_total(st);
    Header h = analytics_header(rows, n, total);
    char line[OUT_MAX];
    analytics_format_header(&h, line, sizeof(line));
    printf("%s\n", line);
    int i = 0;
    while (i < n) {
        analytics_format_cat(&rows[i], total, line, sizeof(line));
        printf("%s\n", line);
        i++;
    }
    i = 0;
    while (i < n) {
        printf("TIP %s %s\n", rows[i].name,
               analytics_advice(rows[i].spend, rows[i].budget));
        i++;
    }
}

static int handle_command(Store *st, History *h, char *toks[], int ntok,
                          const char *cmd) {
    if (strcmp(cmd, "ADD") == 0) {
        if (ntok != 5) {
            printf("ERR ARG_COUNT\n");
            return 0;
        }
        int id = 0;
        long long amount = 0;
        int day = 0;
        if (!parse_id(toks[1], &id) || !parse_amount(toks[3], &amount) ||
            !parse_day(toks[4], &day)) {
            printf("ERR BAD_ARG\n");
            return 0;
        }
        if (!valid_category(toks[2])) {
            printf("ERR BAD_CAT\n");
            return 0;
        }
        printf("%s\n", mut_add(st, h, id, toks[2], amount, day));
        return 0;
    }
    if (strcmp(cmd, "UPDATE") == 0) {
        if (ntok != 4) {
            printf("ERR ARG_COUNT\n");
            return 0;
        }
        int id = 0;
        long long amount = 0;
        int day = 0;
        if (!parse_id(toks[1], &id) || !parse_amount(toks[2], &amount) ||
            !parse_day(toks[3], &day)) {
            printf("ERR BAD_ARG\n");
            return 0;
        }
        printf("%s\n", mut_update(st, h, id, amount, day));
        return 0;
    }
    if (strcmp(cmd, "DEL") == 0) {
        if (ntok != 2) {
            printf("ERR ARG_COUNT\n");
            return 0;
        }
        int id = 0;
        if (!parse_id(toks[1], &id)) {
            printf("ERR BAD_ARG\n");
            return 0;
        }
        printf("%s\n", mut_del(st, h, id));
        return 0;
    }
    if (strcmp(cmd, "BUDGET") == 0) {
        if (ntok != 3) {
            printf("ERR ARG_COUNT\n");
            return 0;
        }
        if (!valid_category(toks[1])) {
            printf("ERR BAD_CAT\n");
            return 0;
        }
        long long cents = 0;
        if (!parse_budget(toks[2], &cents)) {
            printf("ERR BAD_ARG\n");
            return 0;
        }
        printf("%s\n", mut_budget(st, h, toks[1], cents));
        return 0;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        int count = history_undo(st, h);
        printf("OK UNDO %d\n", count);
        return 0;
    }
    if (strcmp(cmd, "LIST") == 0) {
        emit_list(st);
        return 0;
    }
    if (strcmp(cmd, "RANK") == 0) {
        int k = 0;
        if (ntok != 2) {
            printf("ERR ARG_COUNT\n");
            return 0;
        }
        if (!parse_rank_k(toks[1], &k)) {
            printf("ERR BAD_ARG\n");
            return 0;
        }
        emit_rank(st, k);
        return 0;
    }
    if (strcmp(cmd, "REPORT") == 0) {
        emit_report(st);
        return 0;
    }
    printf("ERR UNKNOWN\n");
    return 0;
}

int dispatch(Store *st, History *h, const char *line) {
    char buf[LINE_MAX_LEN];
    strncpy(buf, line, LINE_MAX_LEN - 1);
    buf[LINE_MAX_LEN - 1] = '\0';
    char *toks[TOK_MAX];
    int ntok = tokenize(buf, toks, TOK_MAX);
    if (ntok == 0) {
        return 0;
    }
    char cmd[CAT_MAX];
    upper_copy(toks[0], cmd, CAT_MAX);
    handle_command(st, h, toks, ntok, cmd);
    return 0;
}

int run_stream(void) {
    Store st;
    History h;
    store_init(&st);
    history_init(&h);
    char buf[LINE_MAX_LEN];
    while (fgets(buf, (int)sizeof(buf), stdin) != NULL) {
        char raw[LINE_MAX_LEN];
        strncpy(raw, buf, LINE_MAX_LEN - 1);
        raw[LINE_MAX_LEN - 1] = '\0';
        size_t len = strlen(raw);
        while (len > 0 && (raw[len - 1] == '\n' || raw[len - 1] == '\r')) {
            raw[len - 1] = '\0';
            len--;
        }
        char *toks[TOK_MAX];
        int ntok = tokenize(raw, toks, TOK_MAX);
        if (ntok == 0) {
            continue;
        }
        char cmd[CAT_MAX];
        upper_copy(toks[0], cmd, CAT_MAX);
        if (strcmp(cmd, "QUIT") == 0 || strcmp(cmd, "EOF") == 0) {
            break;
        }
        dispatch(&st, &h, buf);
    }
    history_free(&h);
    store_free(&st);
    return 0;
}

int main(void) {
    return run_stream();
}
