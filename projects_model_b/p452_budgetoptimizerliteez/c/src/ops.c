#include "common.h"

static bool parse_id_arg(const ArgMap *args, char *ident) {
    const char *value = arg_get(args, "id");
    return value != NULL && lex_parse_id(value, ident, ID_CAP);
}

void ops_create(Engine *engine, char **tokens, int count) {
    const char *allowed[] = {"id", "cat", "limit"};
    ArgMap args;
    char ident[ID_CAP];
    char category[CAT_CAP];
    i64 limit;
    Budget budget;
    if (!lex_parse_args(tokens, count, allowed, 3, &args)) {
        print_error(ST_SYNTAX);
        return;
    }
    if (!parse_id_arg(&args, ident)) {
        print_error(ST_BAD_ARG);
        return;
    }
    const char *category_text = arg_get(&args, "cat");
    const char *limit_text = arg_get(&args, "limit");
    if (category_text == NULL || limit_text == NULL ||
            !lex_parse_category(category_text, category, CAT_CAP) ||
            !lex_parse_i64(limit_text, LIMIT_MAX, &limit) || limit <= 0) {
        print_error(ST_BAD_ARG);
        return;
    }
    snprintf(budget.id, sizeof(budget.id), "%s", ident);
    snprintf(budget.category, sizeof(budget.category), "%s", category);
    budget.limit = limit;
    budget.spent = 0;
    budget.active = true;
    if (!reg_add(&engine->registry, &budget)) {
        print_error(ST_EXISTS);
        return;
    }
    jrn_record(&engine->journal, JK_CREATE, ident, 0, NULL);
    Budget *stored = reg_get(&engine->registry, ident);
    i64 bp = dom_usage_bp(stored);
    printf("OK CREATE id=%s limit=%" PRId64 " usage_bp=%" PRId64 " status=%s\n",
           ident, limit, bp, dom_state_name(dom_state_for(bp)));
}

void ops_spend(Engine *engine, char **tokens, int count) {
    const char *allowed[] = {"id", "amount"};
    ArgMap args;
    char ident[ID_CAP];
    i64 amount;
    if (!lex_parse_args(tokens, count, allowed, 2, &args)) {
        print_error(ST_SYNTAX);
        return;
    }
    const char *amount_text = arg_get(&args, "amount");
    if (!parse_id_arg(&args, ident) || amount_text == NULL ||
            !lex_parse_i64(amount_text, AMOUNT_MAX, &amount) || amount <= 0) {
        print_error(ST_BAD_ARG);
        return;
    }
    Budget *budget = reg_get(&engine->registry, ident);
    if (budget == NULL || !budget->active) {
        print_error(ST_NOT_FOUND);
        return;
    }
    budget->spent += amount;
    jrn_record(&engine->journal, JK_SPEND, ident, amount, NULL);
    i64 bp = dom_usage_bp(budget);
    printf("OK SPEND id=%s spent=%" PRId64 " usage_bp=%" PRId64 " status=%s\n",
           ident, budget->spent, bp, dom_state_name(dom_state_for(bp)));
}

void ops_update(Engine *engine, char **tokens, int count) {
    const char *allowed[] = {"id", "limit"};
    ArgMap args;
    char ident[ID_CAP];
    i64 limit;
    if (!lex_parse_args(tokens, count, allowed, 2, &args)) {
        print_error(ST_SYNTAX);
        return;
    }
    const char *limit_text = arg_get(&args, "limit");
    if (!parse_id_arg(&args, ident) || limit_text == NULL ||
            !lex_parse_i64(limit_text, LIMIT_MAX, &limit) || limit <= 0) {
        print_error(ST_BAD_ARG);
        return;
    }
    Budget *budget = reg_get(&engine->registry, ident);
    if (budget == NULL || !budget->active) {
        print_error(ST_NOT_FOUND);
        return;
    }
    i64 old_limit = budget->limit;
    budget->limit = limit;
    jrn_record(&engine->journal, JK_UPDATE, ident, old_limit, NULL);
    i64 bp = dom_usage_bp(budget);
    printf("OK UPDATE id=%s limit=%" PRId64 " spent=%" PRId64
           " usage_bp=%" PRId64 " status=%s\n",
           ident, limit, budget->spent, bp, dom_state_name(dom_state_for(bp)));
}

void ops_remove(Engine *engine, char **tokens, int count) {
    const char *allowed[] = {"id"};
    ArgMap args;
    char ident[ID_CAP];
    Budget snapshot;
    if (!lex_parse_args(tokens, count, allowed, 1, &args)) {
        print_error(ST_SYNTAX);
        return;
    }
    if (!parse_id_arg(&args, ident)) {
        print_error(ST_BAD_ARG);
        return;
    }
    Budget *budget = reg_get(&engine->registry, ident);
    if (budget == NULL || !budget->active) {
        print_error(ST_NOT_FOUND);
        return;
    }
    snapshot = *budget;
    reg_mark_removed(&engine->registry, ident);
    jrn_record(&engine->journal, JK_REMOVE, ident, 0, &snapshot);
    printf("OK REMOVE id=%s removed=%" PRId64 "\n", ident,
           reg_removed_count(&engine->registry));
}

void ops_rollback(Engine *engine, char **tokens, int count) {
    const char *allowed[] = {"n"};
    ArgMap args;
    i64 requested;
    i64 undone;
    StatusCode status = ST_OK;
    if (!lex_parse_args(tokens, count, allowed, 1, &args)) {
        print_error(ST_SYNTAX);
        return;
    }
    const char *text = arg_get(&args, "n");
    if (text == NULL) {
        text = "1";
    }
    if (!lex_parse_i64(text, 1000, &requested)) {
        print_error(ST_BAD_ARG);
        return;
    }
    if (!jrn_rollback(&engine->registry, &engine->journal, requested, &status)) {
        print_error(status);
        return;
    }
    undone = requested;
    printf("OK ROLLBACK undone=%" PRId64 " journal=%" PRId64 "\n",
           undone, (i64)jrn_remaining(&engine->journal));
}
