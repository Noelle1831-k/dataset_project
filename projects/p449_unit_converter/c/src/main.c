#include "app.h"

static bool parse_count(const char *tok, long long limit, long long *out) {
    long long value = 0;
    if (!parse_signed_int(tok, &value)) {
        return false;
    }
    if (value < 0) {
        return false;
    }
    if (value > limit) {
        return false;
    }
    *out = value;
    return true;
}

static void handle_define(Store *store, UnitHistory *hist, char toks[][TOK_LEN],
                          int ntok, char *out, size_t cap) {
    if (ntok != 5) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    char name[TOK_LEN];
    char dim[TOK_LEN];
    if (!parse_name(toks[1], name) || !parse_dim(toks[2], dim)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    long long factor = 0;
    long long offset = 0;
    if (!parse_signed_int(toks[3], &factor) || !parse_signed_int(toks[4], &offset)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    define_unit(out, cap, store, name, dim, factor, offset);
    if (strncmp(out, "OK ", 3) == 0) {
        Unit *rec = store_get(store, name);
        if (rec != NULL) {
            history_push_define(hist, rec);
        }
    }
}

static void handle_remove(Store *store, UnitHistory *hist, char toks[][TOK_LEN],
                          int ntok, char *out, size_t cap) {
    if (ntok != 2) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    char name[TOK_LEN];
    if (!parse_name(toks[1], name)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (!store_exists(store, name)) {
        snprintf(out, cap, "ERR UNKNOWN_UNIT");
        return;
    }
    if (store_is_builtin(store, name)) {
        snprintf(out, cap, "ERR BUILTIN");
        return;
    }
    Unit rec = *store_get(store, name);
    remove_unit(out, cap, store, name);
    history_push_remove(hist, &rec);
}

static void handle_convert(Store *store, UnitHistory *hist, char toks[][TOK_LEN],
                           int ntok, char *out, size_t cap) {
    if (ntok != 4) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    long long value = 0;
    char src[TOK_LEN];
    char dst[TOK_LEN];
    if (!parse_signed_int(toks[1], &value) || !parse_name(toks[2], src) ||
        !parse_name(toks[3], dst)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    long long result = 0;
    const char *err = NULL;
    if (!convert_value(store, value, src, dst, &result, &err)) {
        snprintf(out, cap, "%s", err);
        return;
    }
    history_record_conv(hist, src, dst, value, result);
    snprintf(out, cap, "OK %lld", result);
}

static void handle_batch(Store *store, UnitHistory *hist, char toks[][TOK_LEN],
                         int ntok, char *out, size_t cap) {
    if (ntok < 3) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    char src[TOK_LEN];
    char dst[TOK_LEN];
    if (!parse_name(toks[1], src) || !parse_name(toks[2], dst)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    long long values[TOK_MAX];
    int n = 0;
    int i = 3;
    while (i < ntok) {
        long long value = 0;
        if (!parse_signed_int(toks[i], &value)) {
            snprintf(out, cap, "ERR ARG");
            return;
        }
        values[n] = value;
        n += 1;
        i += 1;
    }
    if (n > BATCH_MAX) {
        snprintf(out, cap, "ERR TOO_MANY");
        return;
    }
    long long results[TOK_MAX];
    const char *err = NULL;
    if (!batch_values(store, src, dst, values, n, results, &err)) {
        snprintf(out, cap, "%s", err);
        return;
    }
    snprintf(out, cap, "OK %d", n);
    i = 0;
    while (i < n) {
        buf_append(out, cap, " %lld", results[i]);
        i += 1;
    }
    i = 0;
    while (i < n) {
        history_record_conv(hist, src, dst, values[i], results[i]);
        i += 1;
    }
}

static void handle_history(UnitHistory *hist, char toks[][TOK_LEN], int ntok,
                           char *out, size_t cap) {
    if (ntok != 2) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    long long count = 0;
    if (!parse_count(toks[1], 1000LL, &count)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    int take = (int)count;
    if (take > hist->conv_count) {
        take = hist->conv_count;
    }
    snprintf(out, cap, "OK %d", take);
    int index = hist->conv_count - 1;
    int written = 0;
    while (index >= 0 && written < take) {
        ConvRecord *row = &hist->convs[index];
        buf_append(out, cap, " %s:%s:%lld->%lld", row->src, row->dst, row->value, row->out);
        index -= 1;
        written += 1;
    }
}

static void handle_undo(Store *store, UnitHistory *hist, char toks[][TOK_LEN],
                        int ntok, char *out, size_t cap) {
    if (ntok != 2) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    long long count = 0;
    if (!parse_count(toks[1], 1000LL, &count)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    int done = history_undo(hist, store, (int)count);
    snprintf(out, cap, "OK %d", done);
}

static void handle_list(Store *store, char toks[][TOK_LEN], int ntok, char *out,
                        size_t cap) {
    if (ntok == 1) {
        list_units(out, cap, store, "", false);
        return;
    }
    if (ntok != 2) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    char dim[TOK_LEN];
    if (!parse_dim(toks[1], dim)) {
        snprintf(out, cap, "ERR QUERY");
        return;
    }
    list_units(out, cap, store, dim, true);
}

static void handle_scan(Store *store, char toks[][TOK_LEN], int ntok, char *out,
                        size_t cap) {
    if (ntok != 4) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    char dim[TOK_LEN];
    long long low = 0;
    long long high = 0;
    if (!parse_dim(toks[1], dim) || !parse_signed_int(toks[2], &low) ||
        !parse_signed_int(toks[3], &high)) {
        snprintf(out, cap, "ERR QUERY");
        return;
    }
    if (low < 0 || high < low) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    int hits = count_matches(store, dim, low, high);
    Unit rows[UNIT_CAP];
    int found = scan_factor(store, dim, low, high, rows, UNIT_CAP);
    snprintf(out, cap, "OK %d", hits);
    int i = 0;
    while (i < found) {
        buf_append(out, cap, " %s:%lld", rows[i].name, rows[i].factor);
        i += 1;
    }
}

static void handle_stats(Store *store, UnitHistory *hist, char toks[][TOK_LEN],
                         int ntok, char *out, size_t cap) {
    if (ntok == 1) {
        format_stats(out, cap, store, hist);
        return;
    }
    if (ntok == 2 && strcmp(toks[1], "dims") == 0) {
        format_dim_report(out, cap, store);
        return;
    }
    snprintf(out, cap, "ERR ARG");
}

int dispatch(Store *store, UnitHistory *hist, const char *line, char *out, size_t cap) {
    char toks[TOK_MAX][TOK_LEN];
    int ntok = 0;
    split_line(line, toks, &ntok, TOK_MAX);
    out[0] = '\0';
    if (ntok == 0) {
        return 0;
    }
    const char *cmd = toks[0];
    if (strcmp(cmd, "QUIT") == 0) {
        return 1;
    }
    if (strcmp(cmd, "DEFINE") == 0) {
        handle_define(store, hist, toks, ntok, out, cap);
    } else if (strcmp(cmd, "REMOVE") == 0) {
        handle_remove(store, hist, toks, ntok, out, cap);
    } else if (strcmp(cmd, "CONVERT") == 0) {
        handle_convert(store, hist, toks, ntok, out, cap);
    } else if (strcmp(cmd, "BATCH") == 0) {
        handle_batch(store, hist, toks, ntok, out, cap);
    } else if (strcmp(cmd, "HISTORY") == 0) {
        handle_history(hist, toks, ntok, out, cap);
    } else if (strcmp(cmd, "UNDO") == 0) {
        handle_undo(store, hist, toks, ntok, out, cap);
    } else if (strcmp(cmd, "LIST") == 0) {
        handle_list(store, toks, ntok, out, cap);
    } else if (strcmp(cmd, "SCAN") == 0) {
        handle_scan(store, toks, ntok, out, cap);
    } else if (strcmp(cmd, "STATS") == 0) {
        handle_stats(store, hist, toks, ntok, out, cap);
    } else {
        snprintf(out, cap, "ERR SYNTAX");
    }
    return 0;
}

int main(void) {
    Store store;
    UnitHistory hist;
    store_init(&store);
    history_init(&hist);
    char line[8192];
    char out[16384];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int quit = dispatch(&store, &hist, line, out, sizeof(out));
        if (quit) {
            return 0;
        }
        if (out[0] == '\0') {
            continue;
        }
        printf("%s\n", out);
    }
    return 0;
}
