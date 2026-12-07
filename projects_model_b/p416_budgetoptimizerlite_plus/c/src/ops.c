#include "common.h"

static const char *const REGISTER_ALLOWED[] = {"id", "income", "goal"};
static const char *const UPDATE_ALLOWED[] = {"id", "income", "goal"};
static const char *const UPDATE_REQUIRED[] = {"id"};
static const char *const RECORD_ALLOWED[] = {"id", "kind", "category", "amount"};
static const char *const ID_ONLY[] = {"id"};
static const char *const RANK_ALLOWED[] = {"metric", "limit", "order", "min", "max"};
static const char *const RANK_REQUIRED[] = {"metric"};
static const char *const ROLLBACK_ALLOWED[] = {"steps"};

StatusCode ops_register(OperationEngine *engine, const ParsedLine *parsed, LineBuffer *out) {
    StatusCode status = lex_require(parsed, REGISTER_ALLOWED, 3, REGISTER_ALLOWED, 3);
    char id[25];
    int64_t income = 0;
    int64_t goal = 0;
    if (status == ST_OK) status = lex_id(parsed, id, sizeof(id));
    if (status == ST_OK) status = lex_int(parsed, "income", 0, MAX_MONEY, &income);
    if (status == ST_OK) status = lex_int(parsed, "goal", 0, MAX_MONEY, &goal);
    if (status != ST_OK) return status;
    if (reg_find(engine->registry, id) != NULL) return ST_DUP;
    jrn_capture(engine->journal, engine->registry, "REGISTER");
    status = reg_add(engine->registry, id, income, goal);
    if (status != ST_OK) return status;
    return lb_push(out, "OK REGISTER id=%s income=%" PRId64 " goal=%" PRId64,
                   id, income, goal);
}

StatusCode ops_record(OperationEngine *engine, const ParsedLine *parsed, LineBuffer *out) {
    StatusCode status = lex_require(parsed, RECORD_ALLOWED, 4, RECORD_ALLOWED, 4);
    char id[25];
    char category[21];
    char kind[8];
    int64_t amount = 0;
    static const char *const kinds[] = {"expense", "income"};
    if (status == ST_OK) status = lex_id(parsed, id, sizeof(id));
    if (status == ST_OK) status = lex_enum(parsed, "kind", kinds, 2, kind, sizeof(kind));
    if (status == ST_OK) status = lex_category(parsed, category, sizeof(category));
    if (status == ST_OK) status = lex_int(parsed, "amount", 1, MAX_MONEY, &amount);
    if (status != ST_OK) return status;
    Plan *plan = reg_find(engine->registry, id);
    if (plan == NULL) return ST_NOT_FOUND;
    jrn_capture(engine->journal, engine->registry, "RECORD");
    dom_add_record(plan, kind, category, amount);
    int64_t sequence = reg_take_sequence(engine->registry);
    return lb_push(out, "OK RECORD id=%s seq=%" PRId64 " kind=%s category=%s amount=%" PRId64,
                   id, sequence, kind, category, amount);
}

StatusCode ops_update(OperationEngine *engine, const ParsedLine *parsed, LineBuffer *out) {
    StatusCode status = lex_require(parsed, UPDATE_ALLOWED, 3, UPDATE_REQUIRED, 1);
    if (status == ST_OK && lex_value(parsed, "income") == NULL &&
        lex_value(parsed, "goal") == NULL) {
        return ST_BAD_ARG;
    }
    char id[25];
    if (status == ST_OK) status = lex_id(parsed, id, sizeof(id));
    if (status != ST_OK) return status;
    Plan *plan = reg_find(engine->registry, id);
    if (plan == NULL) return ST_NOT_FOUND;
    int64_t income = plan->income;
    int64_t goal = plan->goal;
    status = lex_int_default(parsed, "income", 0, MAX_MONEY, plan->income, &income);
    if (status == ST_OK) status = lex_int_default(parsed, "goal", 0, MAX_MONEY, plan->goal, &goal);
    if (status != ST_OK) return status;
    jrn_capture(engine->journal, engine->registry, "UPDATE");
    plan->income = income;
    plan->goal = goal;
    return lb_push(out, "OK UPDATE id=%s income=%" PRId64 " goal=%" PRId64,
                   id, income, goal);
}

StatusCode ops_remove(OperationEngine *engine, const ParsedLine *parsed, LineBuffer *out) {
    StatusCode status = lex_require(parsed, ID_ONLY, 1, ID_ONLY, 1);
    char id[25];
    if (status == ST_OK) status = lex_id(parsed, id, sizeof(id));
    if (status != ST_OK) return status;
    if (reg_find(engine->registry, id) == NULL) return ST_NOT_FOUND;
    jrn_capture(engine->journal, engine->registry, "REMOVE");
    if (!reg_remove(engine->registry, id)) return ST_NOT_FOUND;
    return lb_push(out, "OK REMOVE id=%s", id);
}

StatusCode ops_report(OperationEngine *engine, const ParsedLine *parsed, LineBuffer *out) {
    StatusCode status = lex_require(parsed, ID_ONLY, 1, ID_ONLY, 1);
    char id[25];
    if (status == ST_OK) status = lex_id(parsed, id, sizeof(id));
    if (status != ST_OK) return status;
    Plan *plan = reg_find(engine->registry, id);
    if (plan == NULL) return ST_NOT_FOUND;
    return met_report(plan, out);
}

StatusCode ops_rank(OperationEngine *engine, const ParsedLine *parsed, LineBuffer *out) {
    StatusCode status = lex_require(parsed, RANK_ALLOWED, 5, RANK_REQUIRED, 1);
    if (status != ST_OK) return status;
    return srch_rank(engine->registry, parsed, out);
}

StatusCode ops_rollback(OperationEngine *engine, const ParsedLine *parsed, LineBuffer *out) {
    StatusCode status = lex_require(parsed, ROLLBACK_ALLOWED, 1, NULL, 0);
    int64_t steps = 1;
    if (status == ST_OK) status = lex_int_default(parsed, "steps", 1, 20, 1, &steps);
    if (status != ST_OK) return status;
    int restored = 0;
    int64_t revision = 0;
    status = jrn_rollback(engine->journal, engine->registry, (int)steps,
                          &restored, &revision);
    if (status != ST_OK) return status;
    return lb_push(out, "OK ROLLBACK requested=%" PRId64 " restored=%d revision=%" PRId64,
                   steps, restored, revision);
}
