#include "common.h"

static const char *const FILTER_ALLOWED[] = {
    "kind", "verdict", "min", "max", "sort", "order", "limit", NULL
};
static const char *const FILTER_REQUIRED[] = {NULL};
static const char *const RANK_ALLOWED[] = {"k", "kind", NULL};
static const char *const RANK_REQUIRED[] = {NULL};

static const char *arg_value(const ParsedLine *parsed, const char *key) {
    for (int i = 0; i < parsed->argc; i += 1) {
        if (strcmp(parsed->args[i].key, key) == 0) return parsed->args[i].value;
    }
    return NULL;
}

static bool has_arg(const ParsedLine *parsed, const char *key) {
    return arg_value(parsed, key) != NULL;
}

static void lower_copy(char *dest, size_t cap, const char *source) {
    strncpy(dest, source, cap - 1);
    dest[cap - 1] = '\0';
    for (char *ch = dest; *ch != '\0'; ch += 1) {
        *ch = (char)tolower((unsigned char)*ch);
    }
}

static int compare_records(const ThreatRecord *left, const ThreatRecord *right,
                           const char *sort_key, bool descending) {
    int primary = 0;
    if (strcmp(sort_key, "score") == 0) {
        if (left->score < right->score) primary = -1;
        if (left->score > right->score) primary = 1;
    } else if (strcmp(sort_key, "name") == 0) {
        primary = strcmp(left->name, right->name);
    } else {
        primary = strcmp(left->id, right->id);
    }
    if (primary < 0) return descending ? 1 : -1;
    if (primary > 0) return descending ? -1 : 1;
    return strcmp(left->id, right->id);
}

static void stable_sort(ThreatRecord *rows, int count, const char *sort_key,
                        bool descending) {
    for (int i = 1; i < count; i += 1) {
        ThreatRecord key = rows[i];
        int j = i - 1;
        while (j >= 0 && compare_records(&rows[j], &key, sort_key, descending) > 0) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
}

StatusCode srch_filter(const Registry *reg, const ParsedLine *parsed,
                       Output *out) {
    StatusCode status = lex_require_keys(parsed, FILTER_ALLOWED, FILTER_REQUIRED);
    if (status != ST_OK) return status;
    char kind[8];
    char verdict[11];
    bool has_kind = false;
    bool has_verdict = false;
    if (has_arg(parsed, "kind")) {
        status = dom_normalize_enum(arg_value(parsed, "kind"), KIND_VALUES,
                                    ST_KIND, kind, sizeof(kind));
        if (status != ST_OK) return status;
        has_kind = true;
    }
    if (has_arg(parsed, "verdict")) {
        status = dom_normalize_enum(arg_value(parsed, "verdict"), VERDICT_VALUES,
                                    ST_VERDICT, verdict, sizeof(verdict));
        if (status != ST_OK) return status;
        has_verdict = true;
    }
    int64_t minimum = 0;
    int64_t maximum = 10000;
    status = lex_optional_int(parsed, "min", 0, &minimum);
    if (status != ST_OK) return status;
    status = lex_optional_int(parsed, "max", 10000, &maximum);
    if (status != ST_OK) return status;
    if (minimum < 0 || maximum > 10000 || minimum > maximum) return ST_RANGE;
    char sort_key[12] = "id";
    if (has_arg(parsed, "sort")) {
        if (strlen(arg_value(parsed, "sort")) >= sizeof(sort_key)) return ST_SYNTAX;
        lower_copy(sort_key, sizeof(sort_key), arg_value(parsed, "sort"));
        if (strcmp(sort_key, "score") != 0 && strcmp(sort_key, "id") != 0
                && strcmp(sort_key, "name") != 0) {
            return ST_SYNTAX;
        }
    }
    char order[8] = "asc";
    if (has_arg(parsed, "order")) {
        if (strlen(arg_value(parsed, "order")) >= sizeof(order)) return ST_SYNTAX;
        lower_copy(order, sizeof(order), arg_value(parsed, "order"));
        if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) {
            return ST_SYNTAX;
        }
    }
    int64_t limit = 50;
    status = lex_optional_int(parsed, "limit", 50, &limit);
    if (status != ST_OK) return status;
    if (limit < 1 || limit > 100) return ST_RANGE;

    ThreatRecord rows[MAX_RECORDS];
    int count = reg_copy_ordered(reg, rows);
    int selected = 0;
    for (int i = 0; i < count; i += 1) {
        const ThreatRecord *record = &rows[i];
        if (has_kind && strcmp(record->kind, kind) != 0) continue;
        if (has_verdict && strcmp(record->verdict, verdict) != 0) continue;
        if (record->score < minimum || record->score > maximum) continue;
        rows[selected] = *record;
        selected += 1;
    }
    stable_sort(rows, selected, sort_key, strcmp(order, "desc") == 0);
    const int emitted = selected < (int)limit ? selected : (int)limit;
    char line[MAX_OUTPUT_COL];
    snprintf(line, sizeof(line), "ROWS %d", emitted);
    met_output_add(out, line);
    for (int i = 0; i < emitted; i += 1) {
        const ThreatRecord *record = &rows[i];
        snprintf(line, sizeof(line),
                 "ROW id=%s name=%s kind=%s score=%" PRId64
                 " verdict=%s band=%s alert=%d",
                 record->id, record->name, record->kind, record->score,
                 record->verdict, dom_risk_band(record->score),
                 dom_is_alert(record) ? 1 : 0);
        met_output_add(out, line);
    }
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *reg, const ParsedLine *parsed,
                            Output *out) {
    StatusCode status = lex_require_keys(parsed, RANK_ALLOWED, RANK_REQUIRED);
    if (status != ST_OK) return status;
    int64_t top = 5;
    status = lex_optional_int(parsed, "k", 5, &top);
    if (status != ST_OK) return status;
    if (top < 1 || top > 20) return ST_RANGE;
    char kind[8];
    bool has_kind = false;
    if (has_arg(parsed, "kind")) {
        status = dom_normalize_enum(arg_value(parsed, "kind"), KIND_VALUES,
                                    ST_KIND, kind, sizeof(kind));
        if (status != ST_OK) return status;
        has_kind = true;
    }
    ThreatRecord rows[MAX_RECORDS];
    int count = reg_copy_ordered(reg, rows);
    int selected = 0;
    for (int i = 0; i < count; i += 1) {
        if (has_kind && strcmp(rows[i].kind, kind) != 0) continue;
        rows[selected] = rows[i];
        selected += 1;
    }
    stable_sort(rows, selected, "score", true);
    const int emitted = selected < (int)top ? selected : (int)top;
    char line[MAX_OUTPUT_COL];
    snprintf(line, sizeof(line), "RANK %d", emitted);
    met_output_add(out, line);
    for (int i = 0; i < emitted; i += 1) {
        const ThreatRecord *record = &rows[i];
        snprintf(line, sizeof(line),
                 "RANK %d id=%s name=%s score=%" PRId64
                 " verdict=%s band=%s",
                 i + 1, record->id, record->name, record->score,
                 record->verdict, dom_risk_band(record->score));
        met_output_add(out, line);
    }
    return ST_OK;
}
