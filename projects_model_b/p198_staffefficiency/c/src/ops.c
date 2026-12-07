#include "common.h"

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

static StatusCode ops_hire(OperationEngine *engine, const TokenList *args, FILE *out) {
    const char *ident;
    const char *role;
    int64_t skill = 0;
    Employee employee;
    if (args->count != 3) {
        fprintf(out, "ERR SYNTAX\n");
        return ST_BAD_ARG;
    }
    ident = args->items[0];
    role = args->items[1];
    if (!lex_valid_id(ident)) {
        fprintf(out, "ERR ARG\n");
        return ST_BAD_ARG;
    }
    if (!dom_valid_role(role)) {
        fprintf(out, "ERR ROLE\n");
        return ST_BAD_ARG;
    }
    if (!lex_parse_int(args->items[2], 0, 100, &skill)) {
        fprintf(out, "ERR RANGE\n");
        return ST_BAD_ARG;
    }
    if (reg_find(engine->registry, ident) != NULL) {
        fprintf(out, "ERR EXISTS\n");
        return ST_BAD_ARG;
    }
    if (!jrn_record(engine->journal, engine->registry)) {
        fprintf(out, "ERR ARG\n");
        return ST_BAD_ARG;
    }
    dom_make_employee(&employee, ident, role, (int)skill);
    if (reg_add(engine->registry, &employee) != 1) {
        fprintf(out, "ERR EXISTS\n");
        return ST_BAD_ARG;
    }
    fprintf(out, "OK HIRE id=%s role=%s skill=%" PRId64 " morale=%d load=%d eff=%" PRId64 "\n",
            ident, role, skill, employee.morale, employee.load, dom_efficiency(&employee));
    return ST_OK;
}

static StatusCode ops_assign(OperationEngine *engine, const TokenList *args, FILE *out) {
    const char *ident;
    int64_t units = 0;
    bool parsed;
    Employee *employee;
    if (args->count != 2) {
        fprintf(out, "ERR SYNTAX\n");
        return ST_BAD_ARG;
    }
    ident = args->items[0];
    parsed = lex_parse_int(args->items[1], 1, 100, &units);
    if (!lex_valid_id(ident)) {
        fprintf(out, "ERR ARG\n");
        return ST_BAD_ARG;
    }
    if (!parsed) {
        fprintf(out, "ERR RANGE\n");
        return ST_BAD_ARG;
    }
    employee = reg_find(engine->registry, ident);
    if (employee == NULL) {
        fprintf(out, "ERR NOT_FOUND\n");
        return ST_NOT_FOUND;
    }
    if (!jrn_record(engine->journal, engine->registry)) {
        fprintf(out, "ERR ARG\n");
        return ST_BAD_ARG;
    }
    employee->load = dom_clamp((int64_t)employee->load + units, 0, 100);
    fprintf(out, "OK ASSIGN id=%s units=%" PRId64 " load=%d eff=%" PRId64 " status=%s\n",
            ident, units, employee->load, dom_efficiency(employee),
            dom_load_status(employee));
    return ST_OK;
}

static StatusCode ops_feedback(OperationEngine *engine, const TokenList *args, FILE *out) {
    const char *ident;
    int64_t delta = 0;
    bool parsed;
    Employee *employee;
    if (args->count != 2) {
        fprintf(out, "ERR SYNTAX\n");
        return ST_BAD_ARG;
    }
    ident = args->items[0];
    parsed = lex_parse_int(args->items[1], -20, 20, &delta);
    if (!lex_valid_id(ident)) {
        fprintf(out, "ERR ARG\n");
        return ST_BAD_ARG;
    }
    if (!parsed) {
        fprintf(out, "ERR RANGE\n");
        return ST_BAD_ARG;
    }
    employee = reg_find(engine->registry, ident);
    if (employee == NULL) {
        fprintf(out, "ERR NOT_FOUND\n");
        return ST_NOT_FOUND;
    }
    if (!jrn_record(engine->journal, engine->registry)) {
        fprintf(out, "ERR ARG\n");
        return ST_BAD_ARG;
    }
    employee->morale = dom_clamp((int64_t)employee->morale + delta, 0, 100);
    fprintf(out, "OK FEEDBACK id=%s delta=%" PRId64 " morale=%d eff=%" PRId64 "\n",
            ident, delta, employee->morale, dom_efficiency(employee));
    return ST_OK;
}

static StatusCode ops_train(OperationEngine *engine, const TokenList *args, FILE *out) {
    const char *ident;
    int64_t gain = 0;
    bool parsed;
    Employee *employee;
    if (args->count != 2) {
        fprintf(out, "ERR SYNTAX\n");
        return ST_BAD_ARG;
    }
    ident = args->items[0];
    parsed = lex_parse_int(args->items[1], 1, 20, &gain);
    if (!lex_valid_id(ident)) {
        fprintf(out, "ERR ARG\n");
        return ST_BAD_ARG;
    }
    if (!parsed) {
        fprintf(out, "ERR RANGE\n");
        return ST_BAD_ARG;
    }
    employee = reg_find(engine->registry, ident);
    if (employee == NULL) {
        fprintf(out, "ERR NOT_FOUND\n");
        return ST_NOT_FOUND;
    }
    if (!jrn_record(engine->journal, engine->registry)) {
        fprintf(out, "ERR ARG\n");
        return ST_BAD_ARG;
    }
    employee->skill = dom_clamp((int64_t)employee->skill + gain, 0, 100);
    employee->load = dom_clamp((int64_t)employee->load + 5, 0, 100);
    fprintf(out, "OK TRAIN id=%s gain=%" PRId64 " skill=%d load=%d eff=%" PRId64 "\n",
            ident, gain, employee->skill, employee->load, dom_efficiency(employee));
    return ST_OK;
}

static StatusCode ops_rollback(OperationEngine *engine, const TokenList *args, FILE *out) {
    int64_t steps = 0;
    int actual;
    if (args->count != 1) {
        fprintf(out, "ERR SYNTAX\n");
        return ST_BAD_ARG;
    }
    if (!lex_parse_int(args->items[0], 1, 100, &steps)) {
        fprintf(out, "ERR RANGE\n");
        return ST_BAD_ARG;
    }
    if (jrn_depth(engine->journal) == 0) {
        fprintf(out, "ERR EMPTY\n");
        return ST_EMPTY;
    }
    actual = jrn_restore(engine->journal, engine->registry, (int)steps);
    fprintf(out, "OK ROLLBACK steps=%" PRId64 " restored=%d employees=%zu\n",
            steps, actual, reg_count(engine->registry));
    return ST_OK;
}

StatusCode ops_apply(OperationEngine *engine, const char *command,
                     const TokenList *args, FILE *out) {
    if (strcmp(command, "HIRE") == 0) {
        return ops_hire(engine, args, out);
    }
    if (strcmp(command, "ASSIGN") == 0) {
        return ops_assign(engine, args, out);
    }
    if (strcmp(command, "FEEDBACK") == 0) {
        return ops_feedback(engine, args, out);
    }
    if (strcmp(command, "TRAIN") == 0) {
        return ops_train(engine, args, out);
    }
    return ops_rollback(engine, args, out);
}
