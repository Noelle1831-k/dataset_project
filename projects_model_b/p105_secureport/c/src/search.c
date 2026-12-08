#include "common.h"

static int srch_compare_ident(const void *left, const void *right) {
    const DomEntry *a = (const DomEntry *)left;
    const DomEntry *b = (const DomEntry *)right;
    return strcmp(a->ident, b->ident);
}

static int srch_compare_rank(const void *left, const void *right) {
    const DomEntry *a = (const DomEntry *)left;
    const DomEntry *b = (const DomEntry *)right;
    if (a->risk != b->risk) return a->risk > b->risk ? -1 : 1;
    if (a->port != b->port) return a->port < b->port ? -1 : 1;
    return strcmp(a->ident, b->ident);
}

static bool srch_field_ok(const char *field) {
    return strcmp(field, "PORT") == 0 || strcmp(field, "PROTO") == 0
        || strcmp(field, "PEER") == 0 || strcmp(field, "TIER") == 0
        || strcmp(field, "RISK") == 0 || strcmp(field, "STATUS") == 0;
}

static bool srch_op_ok(const char *op) {
    return strcmp(op, "=") == 0 || strcmp(op, ">=") == 0 || strcmp(op, "<=") == 0
        || strcmp(op, ">") == 0 || strcmp(op, "<") == 0;
}

static bool srch_compare(int64_t actual, const char *op, int64_t target) {
    if (strcmp(op, "=") == 0) return actual == target;
    if (strcmp(op, ">=") == 0) return actual >= target;
    if (strcmp(op, "<=") == 0) return actual <= target;
    if (strcmp(op, ">") == 0) return actual > target;
    return actual < target;
}

bool srch_filter(DomEntry *rows, size_t count, const char *field,
                 const char *op, const char *value, size_t *matched) {
    char fld[DOM_ENUM_CAP];
    snprintf(fld, sizeof(fld), "%s", field);
    lex_upper(fld);
    if (!srch_field_ok(fld) || !srch_op_ok(op)) return false;
    bool numeric = strcmp(fld, "PORT") == 0 || strcmp(fld, "RISK") == 0;
    bool ok = false;
    int64_t target = 0;
    char target_text[DOM_PEER_CAP];
    if (numeric) {
        target = lex_parse_int(value, -1000000, 1000000, &ok);
        if (!ok) return false;
    } else if (strcmp(fld, "PEER") == 0) {
        snprintf(target_text, sizeof(target_text), "%s", value);
    } else {
        snprintf(target_text, sizeof(target_text), "%s", value);
        lex_upper(target_text);
    }
    size_t hits = 0;
    for (size_t index = 0; index < count; index++) {
        bool hit = false;
        if (strcmp(fld, "PORT") == 0) hit = srch_compare(rows[index].port, op, target);
        else if (strcmp(fld, "RISK") == 0) hit = srch_compare(rows[index].risk, op, target);
        else {
            const char *actual = strcmp(fld, "PEER") == 0 ? rows[index].peer
                : strcmp(fld, "PROTO") == 0 ? rows[index].proto
                : strcmp(fld, "TIER") == 0 ? rows[index].tier
                : (rows[index].active ? "ACTIVE" : "REMOVED");
            int compared = strcmp(actual, target_text);
            hit = srch_compare(compared, op, 0);
        }
        if (hit) rows[hits++] = rows[index];
    }
    qsort(rows, hits, sizeof(DomEntry), srch_compare_ident);
    *matched = hits;
    return true;
}

size_t srch_leaderboard(DomEntry *rows, size_t count, int64_t limit) {
    qsort(rows, count, sizeof(DomEntry), srch_compare_rank);
    if (limit < 0) return 0;
    if ((size_t)limit < count) return (size_t)limit;
    return count;
}
