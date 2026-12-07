#include "common.h"

void ops_init(OpsEngine *engine, Registry *reg, JournalLog *journal)
{
    engine->reg = reg;
    engine->journal = journal;
}

static StatusCode commit(OpsEngine *engine, const char *operation,
                         const char *ident)
{
    if (engine->reg->count >= MAX_PROJECTS) {
        return ST_FULL;
    }
    return jrn_record(engine->journal, operation, ident, engine->reg);
}

StatusCode ops_register(OpsEngine *engine, char **args, int count)
{
    if (count < 1) {
        return ST_BAD_SYNTAX;
    }
    char ident[ID_CAP];
    StatusCode status = lex_decode_id(args[0], ident);
    if (status != ST_OK) {
        return status;
    }
    LexFields fields;
    status = lex_decode_assignments(&args[1], count - 1, &fields);
    if (status != ST_OK) {
        return status;
    }
    if (fields.count == 0) {
        return ST_MISSING_FIELD;
    }
    status = lex_validate_build(&fields, true);
    if (status != ST_OK) {
        return status;
    }
    DomProject project;
    status = dom_build(ident, &fields, &project);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(engine->reg, ident) != NULL) {
        return ST_EXISTS;
    }
    status = commit(engine, "REGISTER", ident);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add(engine->reg, &project);
    if (status != ST_OK) {
        return status;
    }
    DomEstimate estimate = dom_estimate(&project);
    printf("OK REGISTER id=%s total=%" PRId64 " status=%s\n",
           ident, estimate.total, dom_status_for(estimate.total));
    return ST_OK;
}

StatusCode ops_update(OpsEngine *engine, char **args, int count)
{
    if (count < 1) {
        return ST_BAD_SYNTAX;
    }
    char ident[ID_CAP];
    StatusCode status = lex_decode_id(args[0], ident);
    if (status != ST_OK) {
        return status;
    }
    LexFields fields;
    status = lex_decode_assignments(&args[1], count - 1, &fields);
    if (status != ST_OK) {
        return status;
    }
    if (fields.count == 0) {
        return ST_MISSING_FIELD;
    }
    status = lex_validate_build(&fields, false);
    if (status != ST_OK) {
        return status;
    }
    DomProject *current = reg_find(engine->reg, ident);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    DomProject changed = *current;
    status = dom_apply(&changed, &fields);
    if (status != ST_OK) {
        return status;
    }
    status = commit(engine, "UPDATE", ident);
    if (status != ST_OK) {
        return status;
    }
    status = reg_put(engine->reg, &changed);
    if (status != ST_OK) {
        return status;
    }
    DomEstimate estimate = dom_estimate(&changed);
    printf("OK UPDATE id=%s total=%" PRId64 " status=%s\n",
           ident, estimate.total, dom_status_for(estimate.total));
    return ST_OK;
}

StatusCode ops_remove(OpsEngine *engine, char **args, int count)
{
    if (count != 1) {
        return ST_BAD_SYNTAX;
    }
    char ident[ID_CAP];
    StatusCode status = lex_decode_id(args[0], ident);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(engine->reg, ident) == NULL) {
        return ST_NOT_FOUND;
    }
    status = jrn_record(engine->journal, "REMOVE", ident, engine->reg);
    if (status != ST_OK) {
        return status;
    }
    status = reg_remove(engine->reg, ident);
    if (status != ST_OK) {
        return status;
    }
    printf("OK REMOVE id=%s count=%d\n", ident, engine->reg->count);
    return ST_OK;
}

StatusCode ops_rollback(OpsEngine *engine, char **args, int count)
{
    if (count > 1) {
        return ST_BAD_SYNTAX;
    }
    int64_t steps = 1;
    if (count == 1) {
        StatusCode status = lex_decode_uint(args[0], &steps);
        if (status != ST_OK) {
            return status;
        }
    }
    if (steps == 0) {
        return ST_BAD_ARG;
    }
    if (engine->journal->count == 0) {
        return ST_NO_HISTORY;
    }
    if (steps > engine->journal->count) {
        return ST_UNDERFLOW;
    }
    Registry target;
    StatusCode status = ST_OK;
    jrn_revert(engine->journal, (int)steps, &target, &status);
    if (status != ST_OK) {
        return status;
    }
    reg_restore(engine->reg, &target);
    printf("OK ROLLBACK reverted=%" PRId64 " count=%d\n",
           steps, engine->reg->count);
    return ST_OK;
}

StatusCode ops_filter(OpsEngine *engine, char **args, int count)
{
    LexFields fields;
    StatusCode status = lex_decode_assignments(args, count, &fields);
    if (status != ST_OK) {
        return status;
    }
    status = lex_validate_filter(&fields);
    if (status != ST_OK) {
        return status;
    }
    return srch_filter(engine->reg, &fields);
}

StatusCode ops_leaderboard(OpsEngine *engine, char **args, int count)
{
    if (count > 1) {
        return ST_BAD_SYNTAX;
    }
    int64_t limit = 5;
    if (count == 1) {
        StatusCode status = lex_decode_uint(args[0], &limit);
        if (status != ST_OK) {
            return status;
        }
        if (limit == 0 || limit > 1000) {
            return ST_BAD_VALUE;
        }
    }
    return srch_leaderboard(engine->reg, limit);
}

StatusCode ops_report(OpsEngine *engine, char **args, int count)
{
    (void)args;
    if (count != 0) {
        return ST_BAD_SYNTAX;
    }
    return met_report(engine->reg);
}
