#include "common.h"

static const char *FLT_KEYS[] = {"kind", "region", "status", "min_score", "max_score"};
static const char *LDR_KEYS[] = {"k", "kind", "region"};

static int kind_ok(const char *kind) {
    return strcmp(kind, "art") == 0 || strcmp(kind, "music") == 0 ||
           strcmp(kind, "dance") == 0 || strcmp(kind, "story") == 0;
}

static int cmp_rank(const void *left, const void *right) {
    const Expression *a = (const Expression *)left;
    const Expression *b = (const Expression *)right;
    if (a->score != b->score) return a->score > b->score ? -1 : 1;
    return strcmp(a->id, b->id);
}

void srch_filter(const Registry *reg, const Args *args) {
    Expression ordered[MAX_REG];
    Expression chosen[MAX_REG];
    int total, count = 0, i;
    char kind[9], region[17], state[9];
    int64_t low = 0, high = 10000;
    StatusCode status;
    if (lex_unknown(args, FLT_KEYS, 5)) { printf("ERR ARG\n"); return; }
    status = lex_text(args, "kind", 8, false, "", kind);
    if (status != ST_OK) { printf("ERR %s\n", lex_code(status)); return; }
    if (lex_get(args, "kind") != NULL && !kind_ok(kind)) { printf("ERR ARG\n"); return; }
    status = lex_text(args, "region", 16, false, "", region);
    if (status != ST_OK) { printf("ERR %s\n", lex_code(status)); return; }
    status = lex_text(args, "status", 8, false, "", state);
    if (status != ST_OK) { printf("ERR %s\n", lex_code(status)); return; }
    if (lex_get(args, "status") != NULL &&
        (strcmp(state, "active") != 0 && strcmp(state, "archived") != 0)) {
        printf("ERR ARG\n"); return;
    }
    status = lex_int(args, "min_score", 0, 10000, false, 0, &low);
    if (status != ST_OK) { printf("ERR %s\n", lex_code(status)); return; }
    status = lex_int(args, "max_score", 0, 10000, false, 10000, &high);
    if (status != ST_OK) { printf("ERR %s\n", lex_code(status)); return; }
    if (low > high) { printf("ERR RANGE\n"); return; }
    total = reg_ordered(reg, ordered);
    for (i = 0; i < total; ++i) {
        const Expression *expr = &ordered[i];
        if (lex_get(args, "kind") != NULL && strcmp(expr->kind, kind) != 0) continue;
        if (lex_get(args, "region") != NULL && strcmp(expr->region, region) != 0) continue;
        if (lex_get(args, "status") != NULL && strcmp(dom_status(expr), state) != 0) continue;
        if (expr->score < low || expr->score > high) continue;
        chosen[count++] = *expr;
    }
    qsort(chosen, (size_t)count, sizeof(Expression), cmp_rank);
    printf("FILTER COUNT=%d\n", count);
    for (i = 0; i < count; ++i) {
        char line[160];
        dom_line(&chosen[i], line);
        printf("%s\n", line);
    }
}

void srch_leaderboard(const Registry *reg, const Args *args) {
    Expression ordered[MAX_REG];
    Expression chosen[MAX_REG];
    int total, count = 0, i, limit;
    char kind[9], region[17];
    int64_t k = 5;
    StatusCode status;
    if (lex_unknown(args, LDR_KEYS, 3)) { printf("ERR ARG\n"); return; }
    status = lex_int(args, "k", 1, 100, false, 5, &k);
    if (status != ST_OK) { printf("ERR %s\n", lex_code(status)); return; }
    status = lex_text(args, "kind", 8, false, "", kind);
    if (status != ST_OK) { printf("ERR %s\n", lex_code(status)); return; }
    if (lex_get(args, "kind") != NULL && !kind_ok(kind)) { printf("ERR ARG\n"); return; }
    status = lex_text(args, "region", 16, false, "", region);
    if (status != ST_OK) { printf("ERR %s\n", lex_code(status)); return; }
    total = reg_ordered(reg, ordered);
    for (i = 0; i < total; ++i) {
        const Expression *expr = &ordered[i];
        if (expr->archived) continue;
        if (lex_get(args, "kind") != NULL && strcmp(expr->kind, kind) != 0) continue;
        if (lex_get(args, "region") != NULL && strcmp(expr->region, region) != 0) continue;
        chosen[count++] = *expr;
    }
    qsort(chosen, (size_t)count, sizeof(Expression), cmp_rank);
    limit = (int)k;
    if (count > limit) count = limit;
    printf("LEADERBOARD COUNT=%d\n", count);
    for (i = 0; i < count; ++i) {
        printf("RANK %d id=%s score=%" PRId64 " kind=%s region=%s\n", i + 1,
               chosen[i].id, chosen[i].score, chosen[i].kind, chosen[i].region);
    }
}
