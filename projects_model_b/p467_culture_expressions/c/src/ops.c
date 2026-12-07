#include "common.h"

static const char *REG_KEYS[] = {"id", "kind", "region", "duration", "score", "title"};
static const char *UPD_KEYS[] = {"id", "score", "duration", "status"};
static const char *REM_KEYS[] = {"id"};
static const char *ROL_KEYS[] = {"n"};

static void ops_fail(StatusCode code) {
    printf("ERR %s\n", lex_code(code));
}

void ops_register(Registry *reg, Journal *journal, const Args *args) {
    Expression expr;
    StatusCode status;
    memset(&expr, 0, sizeof(expr));
    if (lex_unknown(args, REG_KEYS, 6)) { ops_fail(ST_BAD_ARG); return; }
    status = dom_build(args, &expr);
    if (status != ST_OK) { ops_fail(status); return; }
    if (reg_contains(reg, expr.id)) { ops_fail(ST_DUP); return; }
    if (reg_size(reg) >= MAX_REG) { ops_fail(ST_STATE); return; }
    jrn_record(journal, reg);
    reg_add(reg, &expr);
    printf("OK id=%s total=%d\n", expr.id, reg_size(reg));
}

void ops_update(Registry *reg, Journal *journal, const Args *args) {
    char id[25];
    Expression work;
    Expression *old;
    StatusCode status;
    if (lex_unknown(args, UPD_KEYS, 4)) { ops_fail(ST_BAD_ARG); return; }
    status = lex_text(args, "id", 24, true, "", id);
    if (status != ST_OK) { ops_fail(status); return; }
    old = reg_find(reg, id);
    if (old == NULL) { ops_fail(ST_NOT_FOUND); return; }
    work = *old;
    status = dom_mutate(&work, args);
    if (status != ST_OK) { ops_fail(status); return; }
    jrn_record(journal, reg);
    reg_replace(reg, &work);
    printf("OK id=%s score=%" PRId64 " status=%s\n", id, work.score, dom_status(&work));
}

void ops_remove(Registry *reg, Journal *journal, const Args *args) {
    char id[25];
    StatusCode status;
    if (lex_unknown(args, REM_KEYS, 1)) { ops_fail(ST_BAD_ARG); return; }
    status = lex_text(args, "id", 24, true, "", id);
    if (status != ST_OK) { ops_fail(status); return; }
    if (!reg_contains(reg, id)) { ops_fail(ST_NOT_FOUND); return; }
    jrn_record(journal, reg);
    reg_remove(reg, id);
    printf("OK id=%s total=%d\n", id, reg_size(reg));
}

void ops_rollback(Registry *reg, Journal *journal, const Args *args) {
    int64_t count = 0;
    StatusCode status;
    if (lex_unknown(args, ROL_KEYS, 1)) { ops_fail(ST_BAD_ARG); return; }
    status = lex_int(args, "n", 1, 256, true, 0, &count);
    if (status != ST_OK) { ops_fail(status); return; }
    if (jrn_empty(journal)) { ops_fail(ST_EMPTY); return; }
    if (count > jrn_checkpoint(journal)) { ops_fail(ST_BAD_ARG); return; }
    jrn_rollback(journal, reg, (int)count);
    printf("OK undone=%" PRId64 " total=%d\n", count, reg_size(reg));
}
