#include "common.h"

static StatusCode op_register(OperationEngine *engine, const Command *cmd, FILE *out) {
    int64_t amount;
    int64_t flag_value;
    Expense expense;
    StatusCode status;
    if (cmd->argc != 4) {
        return ST_BAD_ARG;
    }
    if (!lex_valid_name(cmd->args[0], ID_MAX) ||
        !lex_valid_name(cmd->args[1], CATEGORY_MAX)) {
        return ST_DOMAIN;
    }
    status = lex_parse_int(cmd->args[2], 1, AMOUNT_MAX, &amount);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(cmd->args[3], 0, 1, &flag_value);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(&engine->registry, cmd->args[0]) != NULL) {
        return ST_CONFLICT;
    }
    if (reg_size(&engine->registry) >= CAPACITY_MAX) {
        return ST_LIMIT;
    }
    if (!jrn_remember(&engine->journal, &engine->registry, engine->budget)) {
        return ST_LIMIT;
    }
    status = dom_make_expense(cmd->args[0], cmd->args[1], amount,
                              (int)flag_value, &expense);
    if (status != ST_OK) {
        return status;
    }
    if (!reg_add(&engine->registry, &expense)) {
        return ST_LIMIT;
    }
    fprintf(out, "OK REGISTERED %s\n", cmd->args[0]);
    return ST_OK;
}

static StatusCode op_update(OperationEngine *engine, const Command *cmd, FILE *out) {
    int64_t amount;
    Expense *old;
    Expense next;
    StatusCode status;
    if (cmd->argc != 2) {
        return ST_BAD_ARG;
    }
    if (!lex_valid_name(cmd->args[0], ID_MAX)) {
        return ST_DOMAIN;
    }
    status = lex_parse_int(cmd->args[1], 1, AMOUNT_MAX, &amount);
    if (status != ST_OK) {
        return status;
    }
    old = reg_find(&engine->registry, cmd->args[0]);
    if (old == NULL) {
        return ST_NOT_FOUND;
    }
    if (!jrn_remember(&engine->journal, &engine->registry, engine->budget)) {
        return ST_LIMIT;
    }
    status = dom_make_expense(old->id, old->category, amount, old->essential, &next);
    if (status != ST_OK) {
        return status;
    }
    reg_put(&engine->registry, &next);
    fprintf(out, "OK UPDATED %s\n", cmd->args[0]);
    return ST_OK;
}

static StatusCode op_remove(OperationEngine *engine, const Command *cmd, FILE *out) {
    Expense *found;
    if (cmd->argc != 1) {
        return ST_BAD_ARG;
    }
    if (!lex_valid_name(cmd->args[0], ID_MAX)) {
        return ST_DOMAIN;
    }
    found = reg_find(&engine->registry, cmd->args[0]);
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    if (!jrn_remember(&engine->journal, &engine->registry, engine->budget)) {
        return ST_LIMIT;
    }
    reg_remove(&engine->registry, cmd->args[0]);
    fprintf(out, "OK REMOVED %s\n", cmd->args[0]);
    return ST_OK;
}

static StatusCode op_inspect(OperationEngine *engine, const Command *cmd, FILE *out) {
    Expense *item;
    if (cmd->argc != 1) {
        return ST_BAD_ARG;
    }
    if (!lex_valid_name(cmd->args[0], ID_MAX)) {
        return ST_DOMAIN;
    }
    item = reg_find(&engine->registry, cmd->args[0]);
    if (item == NULL) {
        return ST_NOT_FOUND;
    }
    met_print_record(out, item);
    return ST_OK;
}

static StatusCode op_filter(OperationEngine *engine, const Command *cmd, FILE *out) {
    int64_t low;
    int64_t high;
    Expense *rows;
    size_t count = 0;
    StatusCode status;
    if (cmd->argc != 3) {
        return ST_BAD_ARG;
    }
    if (strcmp(cmd->args[0], "*") != 0 &&
        !lex_valid_name(cmd->args[0], CATEGORY_MAX)) {
        return ST_DOMAIN;
    }
    status = lex_parse_int(cmd->args[1], 0, BUDGET_MAX, &low);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(cmd->args[2], 0, BUDGET_MAX, &high);
    if (status != ST_OK) {
        return status;
    }
    if (low > high) {
        return ST_DOMAIN;
    }
    rows = srch_filter(&engine->registry, cmd->args[0], low, high, &count);
    met_print_filter(out, rows, count);
    free(rows);
    return ST_OK;
}

static StatusCode op_leaderboard(OperationEngine *engine, const Command *cmd, FILE *out) {
    int64_t limit_value;
    CategoryRow *rows;
    size_t count = 0;
    StatusCode status;
    if (cmd->argc != 1) {
        return ST_BAD_ARG;
    }
    status = lex_parse_int(cmd->args[0], 1, 100, &limit_value);
    if (status != ST_OK) {
        return status;
    }
    rows = srch_rank(&engine->registry, (int)limit_value, &count);
    met_print_leaderboard(out, rows, count);
    free(rows);
    return ST_OK;
}

static StatusCode op_report(OperationEngine *engine, const Command *cmd, FILE *out) {
    if (cmd->argc != 0) {
        return ST_BAD_ARG;
    }
    met_print_report(out, &engine->registry, engine->budget);
    return ST_OK;
}

static StatusCode op_budget(OperationEngine *engine, const Command *cmd, FILE *out) {
    int64_t amount;
    StatusCode status;
    if (cmd->argc != 1) {
        return ST_BAD_ARG;
    }
    status = lex_parse_int(cmd->args[0], 0, BUDGET_MAX, &amount);
    if (status != ST_OK) {
        return status;
    }
    if (!jrn_remember(&engine->journal, &engine->registry, engine->budget)) {
        return ST_LIMIT;
    }
    engine->budget = amount;
    fprintf(out, "OK BUDGET %"PRId64"\n", amount);
    return ST_OK;
}

static StatusCode op_rollback(OperationEngine *engine, const Command *cmd, FILE *out) {
    int64_t steps_value;
    Expense *items = NULL;
    size_t count = 0;
    int64_t saved_budget = 0;
    StatusCode status;
    if (cmd->argc != 1) {
        return ST_BAD_ARG;
    }
    status = lex_parse_int(cmd->args[0], 1, 100000, &steps_value);
    if (status != ST_OK) {
        return status;
    }
    if (jrn_depth(&engine->journal) == 0) {
        return ST_EMPTY;
    }
    if (!jrn_rollback(&engine->journal, (int)steps_value, &items, &count, &saved_budget)) {
        return ST_ROLLBACK;
    }
    reg_restore(&engine->registry, items, count);
    engine->budget = saved_budget;
    fprintf(out, "OK ROLLBACK %"PRId64"\n", steps_value);
    return ST_OK;
}

void ops_init(OperationEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
    engine->budget = 0;
}

void ops_free(OperationEngine *engine) {
    reg_free(&engine->registry);
    jrn_free(&engine->journal);
}

StatusCode ops_execute(OperationEngine *engine, const Command *cmd, FILE *out) {
    StatusCode status = ST_SYNTAX;
    if (strcmp(cmd->command, "REGISTER") == 0) {
        status = op_register(engine, cmd, out);
    } else if (strcmp(cmd->command, "UPDATE") == 0) {
        status = op_update(engine, cmd, out);
    } else if (strcmp(cmd->command, "REMOVE") == 0) {
        status = op_remove(engine, cmd, out);
    } else if (strcmp(cmd->command, "INSPECT") == 0) {
        status = op_inspect(engine, cmd, out);
    } else if (strcmp(cmd->command, "FILTER") == 0) {
        status = op_filter(engine, cmd, out);
    } else if (strcmp(cmd->command, "LEADERBOARD") == 0) {
        status = op_leaderboard(engine, cmd, out);
    } else if (strcmp(cmd->command, "REPORT") == 0) {
        status = op_report(engine, cmd, out);
    } else if (strcmp(cmd->command, "BUDGET") == 0) {
        status = op_budget(engine, cmd, out);
    } else if (strcmp(cmd->command, "ROLLBACK") == 0) {
        status = op_rollback(engine, cmd, out);
    }
    if (status != ST_OK) {
        fprintf(out, "ERR %s\n", dom_code_name(status));
    }
    return status;
}
