#include "common.h"

static bool decode_metric(const Lexed *lexed, const char **metric, Err *err)
{
    const char *raw = lex_find(lexed, "metric");
    if (raw == NULL) {
        err_set(err, ST_SYNTAX, "");
        return false;
    }
    if (strcmp(raw, "count") != 0 && strcmp(raw, "dwell") != 0 && strcmp(raw, "motion") != 0) {
        err_set(err, ST_BAD_ARG, "field=metric");
        return false;
    }
    *metric = raw;
    return true;
}

static bool run_filter(Registry *registry, const Lexed *lexed, Err *err)
{
    static const char *const keys[] = {"zone", "cls", "min_dwell", "max_conf"};
    FilterRow rows[MAX_FEEDS];
    char zone_store[MAX_LABEL];
    char cls_store[MAX_LABEL];
    char text[MAX_LINE_TEXT];
    const char *raw;
    const char *zone = NULL;
    const char *cls = NULL;
    int64_t dwell_store = 0;
    int64_t conf_store = 0;
    int64_t *min_dwell = NULL;
    int64_t *max_conf = NULL;
    int count;
    int index;
    if (!lex_check_keys(lexed, keys, 4, err)) {
        return false;
    }
    raw = lex_find(lexed, "zone");
    if (raw != NULL) {
        if (!lex_label(raw, "zone", zone_store, sizeof(zone_store), err)) {
            return false;
        }
        zone = zone_store;
    }
    raw = lex_find(lexed, "cls");
    if (raw != NULL) {
        if (!lex_label(raw, "cls", cls_store, sizeof(cls_store), err)) {
            return false;
        }
        cls = cls_store;
    }
    raw = lex_find(lexed, "min_dwell");
    if (raw != NULL) {
        if (!lex_int(raw, 0, DWELL_MAX, "min_dwell", &dwell_store, err)) {
            return false;
        }
        min_dwell = &dwell_store;
    }
    raw = lex_find(lexed, "max_conf");
    if (raw != NULL) {
        if (!lex_int(raw, 0, CONF_MAX, "max_conf", &conf_store, err)) {
            return false;
        }
        max_conf = &conf_store;
    }
    count = srch_filter(registry, zone, cls, min_dwell, max_conf, rows, MAX_FEEDS);
    met_filter_header((int64_t)count, text, sizeof(text));
    printf("%s\n", text);
    for (index = 0; index < count; index += 1) {
        met_feed_row(rows[index].feed, rows[index].count, rows[index].dwell,
                     rows[index].motion, text, sizeof(text));
        printf("%s\n", text);
    }
    return true;
}

static bool run_leaderboard(Registry *registry, const Lexed *lexed, Err *err)
{
    static const char *const keys[] = {"metric", "k", "zone", "cls"};
    RankRow rows[MAX_FEEDS];
    char zone_store[MAX_LABEL];
    char cls_store[MAX_LABEL];
    char text[MAX_LINE_TEXT];
    const char *metric = NULL;
    const char *raw;
    const char *zone = NULL;
    const char *cls = NULL;
    int64_t k = 0;
    int count;
    int index;
    if (!lex_check_keys(lexed, keys, 4, err)) {
        return false;
    }
    if (!decode_metric(lexed, &metric, err)) {
        return false;
    }
    if (!lex_take(lexed, "k", &raw, err)) {
        return false;
    }
    if (!lex_int(raw, 1, 10, "k", &k, err)) {
        return false;
    }
    raw = lex_find(lexed, "zone");
    if (raw != NULL) {
        if (!lex_label(raw, "zone", zone_store, sizeof(zone_store), err)) {
            return false;
        }
        zone = zone_store;
    }
    raw = lex_find(lexed, "cls");
    if (raw != NULL) {
        if (!lex_label(raw, "cls", cls_store, sizeof(cls_store), err)) {
            return false;
        }
        cls = cls_store;
    }
    count = srch_leaderboard(registry, metric, k, zone, cls, rows, MAX_FEEDS);
    met_leaderboard_header(metric, (int64_t)count, text, sizeof(text));
    printf("%s\n", text);
    for (index = 0; index < count; index += 1) {
        met_rank((int64_t)index + 1, &rows[index], text, sizeof(text));
        printf("%s\n", text);
    }
    return true;
}

static bool run_report(Registry *registry, const Lexed *lexed, Err *err)
{
    static const char *const keys[] = {"metric", "cls"};
    RankRow outliers[MAX_FEEDS];
    MetStats stats;
    char cls_store[MAX_LABEL];
    char text[MAX_LINE_TEXT];
    const char *metric = NULL;
    const char *raw;
    const char *cls = NULL;
    int count = 0;
    int index;
    if (!lex_check_keys(lexed, keys, 2, err)) {
        return false;
    }
    if (!decode_metric(lexed, &metric, err)) {
        return false;
    }
    raw = lex_find(lexed, "cls");
    if (raw != NULL) {
        if (!lex_label(raw, "cls", cls_store, sizeof(cls_store), err)) {
            return false;
        }
        cls = cls_store;
    }
    met_report(registry, metric, cls, &stats, outliers, &count, MAX_FEEDS);
    met_report_line(metric, &stats, text, sizeof(text));
    printf("%s\n", text);
    for (index = 0; index < count; index += 1) {
        met_outlier(&outliers[index], text, sizeof(text));
        printf("%s\n", text);
    }
    return true;
}

static bool dispatch(Registry *registry, Journal *journal, const Lexed *lexed, Err *err)
{
    Lines lines;
    int index;
    lines_reset(&lines);
    if (strcmp(lexed->cmd, "REGISTER") == 0) {
        if (!ops_register(registry, journal, lexed, &lines, err)) {
            return false;
        }
    } else if (strcmp(lexed->cmd, "INGEST") == 0) {
        if (!ops_ingest(registry, journal, lexed, &lines, err)) {
            return false;
        }
    } else if (strcmp(lexed->cmd, "UPDATE") == 0) {
        if (!ops_update(registry, journal, lexed, &lines, err)) {
            return false;
        }
    } else if (strcmp(lexed->cmd, "REMOVE") == 0) {
        if (!ops_remove(registry, journal, lexed, &lines, err)) {
            return false;
        }
    } else if (strcmp(lexed->cmd, "ROLLBACK") == 0) {
        if (!ops_rollback(registry, journal, lexed, &lines, err)) {
            return false;
        }
    } else if (strcmp(lexed->cmd, "FILTER") == 0) {
        return run_filter(registry, lexed, err);
    } else if (strcmp(lexed->cmd, "LEADERBOARD") == 0) {
        return run_leaderboard(registry, lexed, err);
    } else if (strcmp(lexed->cmd, "REPORT") == 0) {
        return run_report(registry, lexed, err);
    } else {
        char detail[96];
        snprintf(detail, sizeof(detail), "cmd=%s", lexed->cmd);
        err_set(err, ST_UNKNOWN, detail);
        return false;
    }
    for (index = 0; index < lines.count; index += 1) {
        printf("%s\n", lines.text[index]);
    }
    return true;
}

int main(void)
{
    Registry registry;
    Journal journal;
    char buffer[MAX_LINE];
    reg_reset(&registry);
    jrn_init(&journal);
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        char *text = buffer;
        size_t length = strlen(text);
        Lexed lexed;
        Err err;
        while (length > 0 && isspace((unsigned char)text[length - 1])) {
            length -= 1;
        }
        text[length] = '\0';
        while (*text != '\0' && isspace((unsigned char)*text)) {
            text += 1;
        }
        if (*text == '\0') {
            continue;
        }
        err_clear(&err);
        if (!lex_split(text, &lexed, &err)) {
            char rendered[MAX_LINE_TEXT];
            lex_render(&err, rendered, sizeof(rendered));
            printf("%s\n", rendered);
            continue;
        }
        if (strcmp(lexed.cmd, "EXIT") == 0 || strcmp(lexed.cmd, "QUIT") == 0) {
            break;
        }
        if (!dispatch(&registry, &journal, &lexed, &err)) {
            char rendered[MAX_LINE_TEXT];
            lex_render(&err, rendered, sizeof(rendered));
            printf("%s\n", rendered);
        }
    }
    return 0;
}
