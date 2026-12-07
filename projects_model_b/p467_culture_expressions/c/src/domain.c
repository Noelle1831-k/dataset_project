#include "common.h"

static int dom_kind_ok(const char *kind) {
    return strcmp(kind, "art") == 0 || strcmp(kind, "music") == 0 ||
           strcmp(kind, "dance") == 0 || strcmp(kind, "story") == 0;
}

const char *dom_status(const Expression *expr) {
    return expr->archived ? "archived" : "active";
}

void dom_line(const Expression *expr, char out[160]) {
    snprintf(out, 160,
             "EXPR id=%s kind=%s region=%s duration=%" PRId64 " score=%" PRId64
             " status=%s title=%s",
             expr->id, expr->kind, expr->region, expr->duration, expr->score,
             dom_status(expr), expr->title);
}

StatusCode dom_build(const Args *args, Expression *expr) {
    StatusCode status = lex_text(args, "id", 24, true, "", expr->id);
    if (status != ST_OK) return status;
    status = lex_text(args, "kind", 8, true, "", expr->kind);
    if (status != ST_OK) return status;
    if (!dom_kind_ok(expr->kind)) return ST_BAD_ARG;
    status = lex_text(args, "region", 16, true, "", expr->region);
    if (status != ST_OK) return status;
    status = lex_int(args, "duration", 1, 600, true, 0, &expr->duration);
    if (status != ST_OK) return status;
    status = lex_int(args, "score", 0, 10000, true, 0, &expr->score);
    if (status != ST_OK) return status;
    status = lex_text(args, "title", 32, false, "-", expr->title);
    if (status != ST_OK) return status;
    expr->archived = STATE_ACTIVE;
    return ST_OK;
}

StatusCode dom_mutate(Expression *expr, const Args *args) {
    int64_t score = expr->score;
    int64_t duration = expr->duration;
    int archived = expr->archived;
    bool changed = false;
    char value[16];
    StatusCode status;
    if (lex_get(args, "score") != NULL) {
        status = lex_int(args, "score", 0, 10000, true, 0, &score);
        if (status != ST_OK) return status;
        changed = true;
    }
    if (lex_get(args, "duration") != NULL) {
        status = lex_int(args, "duration", 1, 600, true, 0, &duration);
        if (status != ST_OK) return status;
        changed = true;
    }
    if (lex_get(args, "status") != NULL) {
        status = lex_text(args, "status", 8, true, "", value);
        if (status != ST_OK) return status;
        if (strcmp(value, "active") != 0 && strcmp(value, "archived") != 0) return ST_BAD_ARG;
        archived = strcmp(value, "archived") == 0 ? STATE_ARCHIVED : STATE_ACTIVE;
        changed = true;
    }
    if (!changed) return ST_BAD_ARG;
    expr->score = score;
    expr->duration = duration;
    expr->archived = archived;
    return ST_OK;
}
