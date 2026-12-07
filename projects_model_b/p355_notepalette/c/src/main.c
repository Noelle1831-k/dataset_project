#include "common.h"

static char *trim_line(char *raw) {
    while (*raw != '\0' && isspace((unsigned char)*raw)) raw++;
    size_t length = strlen(raw);
    while (length > 0 && isspace((unsigned char)raw[length - 1])) {
        raw[length - 1] = '\0';
        length--;
    }
    return raw;
}

static int parse_limit(const Options *opts, int64_t *out) {
    const char *text = lex_opt(opts, "limit");
    if (text == NULL) text = "5";
    return lex_parse_uint(text, 1, 20, out);
}

static StatusCode report_detail(Registry *registry, const Options *opts) {
    static const char *req[] = {"mode", "id"};
    if (!lex_check_keys(opts, req, 2, NULL, 0)) return ST_BAD_ARG;
    char pid[16];
    if (!lex_parse_word(lex_opt(opts, "id"), MAX_ID, pid, sizeof(pid))) return ST_BAD_ARG;
    Palette *palette = reg_get(registry, pid);
    if (palette == NULL) return ST_NOT_FOUND;
    Color ordered[MAX_COLORS];
    dom_copy_colors(ordered, palette->colors, palette->count);
    srch_sort_colors(ordered, palette->count);
    Stats stats;
    met_stats(palette, &stats);
    met_render_detail(palette, &stats, ordered, palette->count);
    return ST_OK;
}

static StatusCode report_filter(Registry *registry, const Options *opts) {
    static const char *req[] = {"mode"};
    static const char *opt[] = {"category", "sort", "limit"};
    if (!lex_check_keys(opts, req, 1, opt, 3)) return ST_BAD_ARG;
    const char *category = lex_opt(opts, "category");
    if (category == NULL) category = "all";
    if (strcmp(category, "all") != 0 && !lex_parse_enum(category, DOM_CATEGORIES, 5)) {
        return ST_BAD_ARG;
    }
    const char *sort_key = lex_opt(opts, "sort");
    if (sort_key == NULL) sort_key = "name";
    static const char *const SORTS[4] = {"name", "count", "balance", "contrast"};
    if (!lex_parse_enum(sort_key, SORTS, 4)) return ST_BAD_ARG;
    int64_t limit = 0;
    if (!parse_limit(opts, &limit)) return ST_BAD_ARG;
    FilterRow rows[20];
    int matched = 0;
    int shown = srch_filter(registry, category, sort_key, (int)limit, rows, &matched);
    met_render_filter(category, sort_key, matched, rows, shown);
    return ST_OK;
}

static StatusCode report_rank(Registry *registry, const Options *opts) {
    static const char *req[] = {"mode"};
    static const char *opt[] = {"metric", "limit"};
    if (!lex_check_keys(opts, req, 1, opt, 2)) return ST_BAD_ARG;
    const char *metric = lex_opt(opts, "metric");
    if (metric == NULL) metric = "count";
    static const char *const METRICS[3] = {"count", "contrast", "balance"};
    if (!lex_parse_enum(metric, METRICS, 3)) return ST_BAD_ARG;
    int64_t limit = 0;
    if (!parse_limit(opts, &limit)) return ST_BAD_ARG;
    RankRow rows[20];
    int total = 0;
    int shown = srch_rank(registry, metric, (int)limit, rows, &total);
    met_render_rank(metric, total, rows, shown);
    return ST_OK;
}

static StatusCode handle_report(Registry *registry, const Options *opts) {
    const char *mode = lex_opt(opts, "mode");
    if (mode == NULL) return ST_BAD_ARG;
    if (strcmp(mode, "detail") == 0) return report_detail(registry, opts);
    if (strcmp(mode, "filter") == 0) return report_filter(registry, opts);
    if (strcmp(mode, "rank") == 0) return report_rank(registry, opts);
    return ST_BAD_ARG;
}

static void emit_result(StatusCode status, const char *text) {
    if (status == ST_OK) {
        printf("%s\n", text);
    } else if (status == ST_NOT_FOUND) {
        printf("ERR NOT_FOUND\n");
    } else if (status == ST_EMPTY) {
        printf("ERR EMPTY\n");
    } else if (status == ST_DUP_ID) {
        printf("ERR DUP_ID\n");
    } else if (status == ST_RANGE) {
        printf("ERR RANGE\n");
    } else if (status == ST_LIMIT) {
        printf("ERR LIMIT\n");
    } else {
        printf("ERR BAD_ARG\n");
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    OperationEngine engine;
    engine.registry = &registry;
    engine.journal = &journal;

    char buffer[512];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        char *line = trim_line(buffer);
        if (*line == '\0' || *line == '#') continue;
        Parsed parsed;
        int tokenized = lex_tokenize(line, &parsed);
        if (tokenized == 0) continue;
        if (tokenized < 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (strcmp(parsed.verb, "EXIT") == 0 || strcmp(parsed.verb, "QUIT") == 0) break;
        char text[96];
        text[0] = '\0';
        StatusCode status;
        if (strcmp(parsed.verb, "REPORT") == 0) {
            status = handle_report(&registry, &parsed.opts);
        } else if (strcmp(parsed.verb, "CREATE") == 0) {
            status = ops_create(&engine, &parsed.opts, text);
        } else if (strcmp(parsed.verb, "ADD") == 0) {
            status = ops_add(&engine, &parsed.opts, text);
        } else if (strcmp(parsed.verb, "UPDATE") == 0) {
            status = ops_update(&engine, &parsed.opts, text);
        } else if (strcmp(parsed.verb, "REMOVE") == 0) {
            status = ops_remove(&engine, &parsed.opts, text);
        } else if (strcmp(parsed.verb, "REORDER") == 0) {
            status = ops_reorder(&engine, &parsed.opts, text);
        } else if (strcmp(parsed.verb, "ROLLBACK") == 0) {
            status = ops_rollback(&engine, &parsed.opts, text);
        } else {
            printf("ERR UNKNOWN_CMD\n");
            continue;
        }
        if (status != ST_OK || strcmp(parsed.verb, "REPORT") != 0) {
            emit_result(status, text);
        }
    }
    return 0;
}
