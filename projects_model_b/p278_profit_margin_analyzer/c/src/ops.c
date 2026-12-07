#include "common.h"

static const char *resolve_id(const ParsedLine *line) {
    const char *id = lex_param(line, "id");
    return dom_valid_id(id) ? id : NULL;
}

StatusCode ops_register(Registry *registry, Journal *journal, const ParsedLine *line) {
    const char *const allowed[] = {"id", "revenue", "cost"};
    const char *id;
    int64_t revenue = 0;
    int64_t cost = 0;
    int64_t profit;
    int64_t bps;
    Entity entity;
    StatusCode status = lex_check_keys(line, allowed, 3);
    if (status != ST_OK) {
        return status;
    }
    id = resolve_id(line);
    if (id == NULL) {
        return ST_BAD_ARG;
    }
    status = lex_read_i64(line, "revenue", true, 0, 0, MAX_AMOUNT, &revenue);
    if (status != ST_OK) {
        return status;
    }
    status = lex_read_i64(line, "cost", true, 0, 0, MAX_AMOUNT, &cost);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(registry, id) != NULL) {
        return ST_DUPLICATE;
    }
    if (reg_count(registry) >= MAX_ENTITIES) {
        return ST_CAPACITY;
    }
    if (!dom_build_entity(&entity, id, revenue, cost)) {
        return ST_BAD_ARG;
    }
    reg_add(registry, &entity);
    jrn_record_register(journal, &entity);
    profit = entity.revenue - entity.cost;
    bps = dom_margin_bps(entity.revenue, entity.cost);
    printf("OK REGISTER id=%s revenue=%" PRId64 " cost=%" PRId64 " profit=%" PRId64
           " margin_bps=%" PRId64 " grade=%s alert=%s\n",
           entity.id, entity.revenue, entity.cost, profit, bps,
           dom_grade(profit, bps), dom_alert(profit, bps));
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, const ParsedLine *line) {
    const char *const allowed[] = {"id", "revenue", "cost"};
    const char *id;
    Entity *current;
    Entity old_entity;
    Entity updated;
    int64_t revenue;
    int64_t cost;
    int64_t profit;
    int64_t bps;
    StatusCode status = lex_check_keys(line, allowed, 3);
    if (status != ST_OK) {
        return status;
    }
    id = resolve_id(line);
    if (id == NULL) {
        return ST_BAD_ARG;
    }
    if (lex_param(line, "revenue") == NULL && lex_param(line, "cost") == NULL) {
        return ST_BAD_ARG;
    }
    current = reg_find(registry, id);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    old_entity = *current;
    revenue = old_entity.revenue;
    cost = old_entity.cost;
    status = lex_read_i64(line, "revenue", false, old_entity.revenue,
                          0, MAX_AMOUNT, &revenue);
    if (status != ST_OK) {
        return status;
    }
    status = lex_read_i64(line, "cost", false, old_entity.cost, 0, MAX_AMOUNT, &cost);
    if (status != ST_OK) {
        return status;
    }
    if (!dom_build_entity(&updated, id, revenue, cost)) {
        return ST_BAD_ARG;
    }
    jrn_record_update(journal, &old_entity, &updated);
    reg_replace(registry, &updated);
    profit = updated.revenue - updated.cost;
    bps = dom_margin_bps(updated.revenue, updated.cost);
    printf("OK UPDATE id=%s revenue=%" PRId64 " cost=%" PRId64 " profit=%" PRId64
           " margin_bps=%" PRId64 " grade=%s alert=%s\n",
           updated.id, updated.revenue, updated.cost, profit, bps,
           dom_grade(profit, bps), dom_alert(profit, bps));
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal, const ParsedLine *line) {
    const char *const allowed[] = {"id"};
    const char *id;
    Entity *current;
    StatusCode status = lex_check_keys(line, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    id = resolve_id(line);
    if (id == NULL) {
        return ST_BAD_ARG;
    }
    current = reg_find(registry, id);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    jrn_record_remove(journal, current);
    reg_remove(registry, id);
    printf("OK REMOVE id=%s\n", id);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, const ParsedLine *line) {
    const char *const allowed[] = {"steps"};
    int64_t steps = 1;
    StatusCode status = lex_check_keys(line, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_read_i64(line, "steps", false, 1, 1, MAX_JOURNAL, &steps);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_rollback(journal, registry, steps);
    if (status != ST_OK) {
        return status;
    }
    printf("OK ROLLBACK steps=%" PRId64 " remaining=%d\n",
           steps, (int)reg_count(registry));
    return ST_OK;
}
