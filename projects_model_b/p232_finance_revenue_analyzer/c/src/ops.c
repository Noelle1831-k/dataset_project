#include "common.h"

void ops_init(OperationEngine *engine, Registry *reg)
{
    engine->reg = reg;
    jrn_init(&engine->journal);
}

void ops_free(OperationEngine *engine)
{
    jrn_free(&engine->journal);
}

static StatusCode do_register(OperationEngine *engine, const Command *cmd)
{
    const char *const allowed[] = {"id", "name", "category", "target", NULL};
    const char *const required[] = {"id", "name", "category", "target", NULL};
    int64_t target = 0;
    Source source;
    StatusCode status = lex_check(cmd, allowed, required);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(lex_get(cmd, "target"), 0, 1000000000LL, &target);
    if (status != ST_OK) {
        return status;
    }
    status = dom_build(lex_get(cmd, "id"), lex_get(cmd, "name"),
                       lex_get(cmd, "category"), target, &source);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(engine->reg, source.id) >= 0) {
        return ST_DUPLICATE;
    }
    if (!jrn_remember(&engine->journal, engine->reg)) {
        return ST_STATE;
    }
    status = reg_add(engine->reg, &source);
    if (status == ST_OK) {
        printf("OK REGISTER %s\n", source.id);
    }
    return status;
}

static StatusCode do_book(OperationEngine *engine, const Command *cmd)
{
    const char *const allowed[] = {"id", "amount", NULL};
    const char *const required[] = {"id", "amount", NULL};
    int64_t amount = 0;
    int index;
    StatusCode status = lex_check(cmd, allowed, required);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(lex_get(cmd, "amount"), 1, 1000000000LL, &amount);
    if (status != ST_OK) {
        return status;
    }
    index = reg_find(engine->reg, lex_get(cmd, "id"));
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    if (!jrn_remember(&engine->journal, engine->reg)) {
        return ST_STATE;
    }
    engine->reg->items[index].revenue += amount;
    printf("OK BOOK %s %" PRId64 "\n", engine->reg->items[index].id,
           engine->reg->items[index].revenue);
    return ST_OK;
}

static StatusCode do_adjust(OperationEngine *engine, const Command *cmd)
{
    const char *const allowed[] = {"id", "delta", NULL};
    const char *const required[] = {"id", "delta", NULL};
    int64_t delta = 0;
    int index;
    StatusCode status = lex_check(cmd, allowed, required);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(lex_get(cmd, "delta"), -1000000000LL, 1000000000LL, &delta);
    if (status != ST_OK) {
        return status;
    }
    index = reg_find(engine->reg, lex_get(cmd, "id"));
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    if (engine->reg->items[index].revenue + delta < 0) {
        return ST_STATE;
    }
    if (!jrn_remember(&engine->journal, engine->reg)) {
        return ST_STATE;
    }
    engine->reg->items[index].revenue += delta;
    printf("OK ADJUST %s %" PRId64 "\n", engine->reg->items[index].id,
           engine->reg->items[index].revenue);
    return ST_OK;
}

static StatusCode do_remove(OperationEngine *engine, const Command *cmd)
{
    const char *const allowed[] = {"id", NULL};
    const char *const required[] = {"id", NULL};
    StatusCode status = lex_check(cmd, allowed, required);
    int index;
    char removed[33];
    if (status != ST_OK) {
        return status;
    }
    index = reg_find(engine->reg, lex_get(cmd, "id"));
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    strcpy(removed, engine->reg->items[index].id);
    if (!jrn_remember(&engine->journal, engine->reg)) {
        return ST_STATE;
    }
    reg_remove(engine->reg, removed);
    printf("OK REMOVE %s\n", removed);
    return ST_OK;
}

static StatusCode do_filter(OperationEngine *engine, const Command *cmd)
{
    const char *const allowed[] = {"category", "min", "max", NULL};
    const char *category = lex_get(cmd, "category");
    int64_t low = 0;
    int64_t high = 1000000000000LL;
    Source rows[MAX_SOURCES];
    int count;
    StatusCode status = lex_check(cmd, allowed, (const char *const[]){NULL});
    if (status != ST_OK) {
        return status;
    }
    if (category != NULL && strcmp(category, "product") != 0 &&
        strcmp(category, "service") != 0 &&
        strcmp(category, "subscription") != 0 && strcmp(category, "other") != 0) {
        return ST_ARG;
    }
    if (lex_has(cmd, "min")) {
        status = lex_int(lex_get(cmd, "min"), 0, 1000000000000LL, &low);
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_has(cmd, "max")) {
        status = lex_int(lex_get(cmd, "max"), 0, 1000000000000LL, &high);
        if (status != ST_OK) {
            return status;
        }
    }
    if (low > high) {
        return ST_RANGE;
    }
    count = srch_filter(engine->reg->items, engine->reg->count, category,
                        category != NULL, low, high, rows, MAX_SOURCES);
    met_filter(rows, count);
    return ST_OK;
}

static StatusCode do_rollback(OperationEngine *engine, const Command *cmd)
{
    const char *const allowed[] = {NULL};
    int remaining = 0;
    StatusCode status = lex_check(cmd, allowed, allowed);
    if (status != ST_OK) {
        return status;
    }
    if (!jrn_rollback(&engine->journal, engine->reg, &remaining)) {
        return ST_EMPTY;
    }
    printf("OK ROLLBACK %d\n", remaining);
    return ST_OK;
}

StatusCode ops_execute(OperationEngine *engine, const Command *cmd)
{
    const char *const none[] = {NULL};
    if (strcmp(cmd->name, "REGISTER") == 0) return do_register(engine, cmd);
    if (strcmp(cmd->name, "BOOK") == 0) return do_book(engine, cmd);
    if (strcmp(cmd->name, "ADJUST") == 0) return do_adjust(engine, cmd);
    if (strcmp(cmd->name, "REMOVE") == 0) return do_remove(engine, cmd);
    if (strcmp(cmd->name, "FILTER") == 0) return do_filter(engine, cmd);
    if (strcmp(cmd->name, "ROLLBACK") == 0) return do_rollback(engine, cmd);
    if (strcmp(cmd->name, "REPORT") == 0) {
        StatusCode status = lex_check(cmd, none, none);
        if (status != ST_OK) return status;
        met_report(engine->reg->items, engine->reg->count);
        return ST_OK;
    }
    return ST_SYNTAX;
}
