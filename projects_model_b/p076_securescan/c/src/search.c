#include "common.h"

static void copy_text(char *dst, size_t cap, const char *src)
{
    size_t len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
}

typedef struct {
    int active;
    int field;
    int op;
    int64_t number;
    char text[LEX_TOKEN_MAX];
} SearchFilter;

static int op_code(const char *op)
{
    if (strcmp(op, "=") == 0) {
        return 0;
    }
    if (strcmp(op, ">") == 0) {
        return 1;
    }
    if (strcmp(op, ">=") == 0) {
        return 2;
    }
    if (strcmp(op, "<") == 0) {
        return 3;
    }
    if (strcmp(op, "<=") == 0) {
        return 4;
    }
    return 5;
}

static int compare_int(int64_t actual, int op, int64_t expected)
{
    switch (op) {
    case 0:
        return actual == expected;
    case 1:
        return actual > expected;
    case 2:
        return actual >= expected;
    case 3:
        return actual < expected;
    case 4:
        return actual <= expected;
    default:
        return 0;
    }
}

static StatusCode build_filter(const char *token, SearchFilter *filter)
{
    char field[LEX_TOKEN_MAX];
    char op[LEX_TOKEN_MAX];
    char value[LEX_TOKEN_MAX];
    memset(filter, 0, sizeof *filter);
    filter->active = 1;
    if (!lex_split_predicate(token, field, sizeof field, op, sizeof op,
                             value, sizeof value)) {
        return ST_BAD_ARG;
    }
    int code = op_code(op);
    if (strcmp(field, "risk") == 0) {
        filter->field = 0;
        filter->op = code;
        if (!lex_parse_int(value, 0, 1000, &filter->number)) {
            return ST_BAD_RISK;
        }
        return ST_OK;
    }
    if (strcmp(field, "category") == 0) {
        filter->field = 1;
        if (code != 0) {
            return ST_BAD_OP;
        }
        if (dom_category_from_name(value) < 0) {
            return ST_BAD_CATEGORY;
        }
        copy_text(filter->text, sizeof filter->text, value);
        return ST_OK;
    }
    if (strcmp(field, "status") == 0) {
        filter->field = 2;
        if (code != 0) {
            return ST_BAD_OP;
        }
        if (dom_status_from_name(value) < 0) {
            return ST_BAD_STATUS;
        }
        copy_text(filter->text, sizeof filter->text, value);
        return ST_OK;
    }
    return ST_BAD_FIELD;
}

static int filter_matches(const Entity *entity, const SearchFilter *filter)
{
    if (!filter->active) {
        return 1;
    }
    if (filter->field == 0) {
        return compare_int(entity->risk, filter->op, filter->number);
    }
    if (filter->field == 1) {
        return strcmp(dom_category_name(entity->category), filter->text) == 0;
    }
    return strcmp(dom_status_name(entity->status), filter->text) == 0;
}

static int risk_before(const Entity *left, const Entity *right)
{
    if (left->risk != right->risk) {
        return left->risk > right->risk;
    }
    return strcmp(left->id, right->id) < 0;
}

static int leader_before(const Entity *left, const Entity *right)
{
    int64_t left_threat = dom_threat(left->risk, left->category);
    int64_t right_threat = dom_threat(right->risk, right->category);
    if (left_threat != right_threat) {
        return left_threat > right_threat;
    }
    if (left->risk != right->risk) {
        return left->risk > right->risk;
    }
    return strcmp(left->id, right->id) < 0;
}

static void insertion_sort(const Entity **items, int count,
                           int (*before)(const Entity *, const Entity *))
{
    for (int i = 1; i < count; i += 1) {
        const Entity *current = items[i];
        int j = i - 1;
        while (j >= 0 && !before(items[j], current)) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = current;
    }
}

StatusCode srch_filter(const Registry *reg,
                       char tokens[][LEX_TOKEN_MAX], int n, FILE *out)
{
    if (n > 2) {
        return ST_SYNTAX;
    }
    SearchFilter filter;
    filter.active = (n == 2);
    if (filter.active) {
        StatusCode status = build_filter(tokens[1], &filter);
        if (status != ST_OK) {
            return status;
        }
    }
    const Entity *items[REG_CAP];
    int count = 0;
    for (int i = 0; i < reg->count; i += 1) {
        if (filter_matches(&reg->items[i], &filter)) {
            items[count] = &reg->items[i];
            count += 1;
        }
    }
    insertion_sort(items, count, risk_before);
    for (int i = 0; i < count; i += 1) {
        const Entity *entity = items[i];
        fprintf(out, "REC %s %s %" PRId64 " %s %" PRId64 " %s\n",
                entity->id, entity->target, entity->risk,
                dom_status_name(entity->status),
                dom_threat(entity->risk, entity->category),
                dom_severity(entity->risk));
    }
    fprintf(out, "TOTAL %d\n", count);
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *reg,
                            char tokens[][LEX_TOKEN_MAX], int n,
                            FILE *out)
{
    if (n > 2) {
        return ST_SYNTAX;
    }
    int64_t limit = 10;
    if (n == 2 && !lex_parse_int(tokens[1], 1, 50, &limit)) {
        return ST_BAD_K;
    }
    const Entity *items[REG_CAP];
    int count = 0;
    for (int i = 0; i < reg->count; i += 1) {
        items[count] = &reg->items[i];
        count += 1;
    }
    insertion_sort(items, count, leader_before);
    int64_t shown = limit < count ? limit : (int64_t)count;
    fprintf(out, "LEADERBOARD n=%" PRId64 "\n", shown);
    for (int64_t i = 0; i < shown; i += 1) {
        const Entity *entity = items[i];
        fprintf(out, "RANK %" PRId64 " %s %" PRId64 " %s\n", i + 1,
                entity->id, dom_threat(entity->risk, entity->category),
                dom_severity(entity->risk));
    }
    return ST_OK;
}
