#include "common.h"

static char sort_metric[16];
static int sort_descending;

static void lower_metric(void) {
    char *ch;
    for (ch = sort_metric; *ch != '\0'; ++ch) *ch = (char)tolower((unsigned char)*ch);
}

static int cmp_targets(const void *left_ptr, const void *right_ptr) {
    const Target *left = (const Target *)left_ptr;
    const Target *right = (const Target *)right_ptr;
    int64_t lv, rv;
    int cmp;
    if (strcmp(sort_metric, "id") == 0) {
        cmp = strcmp(left->id, right->id);
        return sort_descending ? -cmp : cmp;
    }
    lv = strcmp(sort_metric, "threat") == 0 ? left->threat : (strcmp(sort_metric, "stealth") == 0 ? left->stealth : left->bounty);
    rv = strcmp(sort_metric, "threat") == 0 ? right->threat : (strcmp(sort_metric, "stealth") == 0 ? right->stealth : right->bounty);
    if (lv != rv) return sort_descending ? (lv > rv ? -1 : 1) : (lv < rv ? -1 : 1);
    return strcmp(left->id, right->id);
}

int srch_filter(const Registry *reg, const Tokens *tokens, Lines *out, Err *err) {
    static const char *const ALLOWED[] = {"zone", "min_threat", "max_threat", "status", "sort", "order", "limit", NULL};
    static const char *const SORTS[] = {"ID", "THREAT", "STEALTH", "BOUNTY", NULL};
    static const char *const STATUSES[] = {"ACTIVE", "NEUTRALIZED", "EVADED", NULL};
    static const char *const ORDERS[] = {"ASC", "DESC", NULL};
    Target rows[MAX_TARGETS];
    char zone[16], status[16], order[16], line[256];
    const Target *target;
    int64_t minimum = 0, maximum = 0, raw_limit = 1000;
    int has_zone, has_status, has_min, has_max;
    int count = 0, i;
    if (!lex_validate(tokens, (const char *const[]){NULL}, ALLOWED, err)) return ST_BAD_ARG;
    has_zone = lex_has(tokens, "zone"); has_status = lex_has(tokens, "status");
    has_min = lex_has(tokens, "min_threat"); has_max = lex_has(tokens, "max_threat");
    if (has_zone && !lex_zone(lex_get(tokens, "zone"), zone, err)) return ST_BAD_ARG;
    if (has_status && !lex_choice(lex_get(tokens, "status"), STATUSES, status, err)) return ST_BAD_ARG;
    if (has_min && !lex_uint(lex_get(tokens, "min_threat"), 0, 1000, &minimum, err)) return ST_BAD_ARG;
    if (has_max && !lex_uint(lex_get(tokens, "max_threat"), 0, 1000, &maximum, err)) return ST_BAD_ARG;
    if (has_min && has_max && minimum > maximum) { err_set(err, "RANGE"); return ST_BAD_ARG; }
    if (!lex_choice(lex_has(tokens, "sort") ? lex_get(tokens, "sort") : "id", SORTS, sort_metric, err)) return ST_BAD_ARG;
    lower_metric();
    if (!lex_choice(lex_has(tokens, "order") ? lex_get(tokens, "order") : "asc", ORDERS, order, err)) return ST_BAD_ARG;
    sort_descending = strcmp(order, "DESC") == 0;
    if (lex_has(tokens, "limit") && !lex_uint(lex_get(tokens, "limit"), 1, 1000, &raw_limit, err)) return ST_BAD_ARG;
    for (i = 0; i < reg->count; ++i) {
        target = &reg->items[i];
        if (has_zone && strcmp(target->zone, zone) != 0) continue;
        if (has_status && strcmp(target->status, status) != 0) continue;
        if (has_min && target->threat < minimum) continue;
        if (has_max && target->threat > maximum) continue;
        rows[count++] = *target;
    }
    qsort(rows, (size_t)count, sizeof(Target), cmp_targets);
    if ((int64_t)count > raw_limit) count = (int)raw_limit;
    snprintf(line, sizeof(line), "FILTER count=%d", count);
    lines_push(out, line);
    for (i = 0; i < count; ++i) {
        dom_canonical(&rows[i], line);
        lines_push(out, line);
    }
    return ST_OK;
}

int srch_leaderboard(const Registry *reg, const Tokens *tokens, Lines *out, Err *err) {
    static const char *const ALLOWED[] = {"metric", "k", NULL};
    static const char *const METRICS[] = {"THREAT", "STEALTH", "BOUNTY", NULL};
    Target rows[MAX_TARGETS];
    char line[256];
    int64_t raw_k = 3;
    int count = reg->count, i, k;
    if (!lex_validate(tokens, (const char *const[]){NULL}, ALLOWED, err)) return ST_BAD_ARG;
    if (!lex_choice(lex_has(tokens, "metric") ? lex_get(tokens, "metric") : "bounty", METRICS, sort_metric, err)) return ST_BAD_ARG;
    lower_metric();
    if (lex_has(tokens, "k") && !lex_uint(lex_get(tokens, "k"), 1, 20, &raw_k, err)) return ST_BAD_ARG;
    k = (int)raw_k;
    sort_descending = 1;
    for (i = 0; i < count; ++i) rows[i] = reg->items[i];
    qsort(rows, (size_t)count, sizeof(Target), cmp_targets);
    if (count > k) count = k;
    snprintf(line, sizeof(line), "LEADERBOARD metric=%s k=%d", sort_metric, k);
    lines_push(out, line);
    for (i = 0; i < count; ++i) {
        int64_t value = strcmp(sort_metric, "threat") == 0 ? rows[i].threat :
            (strcmp(sort_metric, "stealth") == 0 ? rows[i].stealth : rows[i].bounty);
        snprintf(line, sizeof(line), "RANK %d id=%s value=%lld", i + 1, rows[i].id, (long long)value);
        lines_push(out, line);
    }
    return ST_OK;
}
