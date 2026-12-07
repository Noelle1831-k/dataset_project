#include "common.h"

static StatusCode fail_result(Result *result, StatusCode status) {
    result_fail(result, status);
    return status;
}

static StatusCode parse_field(const Command *command, const char *key, int64_t *value) {
    const char *text = lex_get(command, key);
    return text == NULL ? ST_SYNTAX : lex_parse_uint(text, value);
}

StatusCode ops_register(Registry *registry, Journal *journal, int64_t *turns,
                        const Command *command, Result *result) {
    const char *const required[] = {"id", "name", "gold", "food", "troops", "pop"};
    StatusCode status = lex_check_keys(command, required, 6, NULL, 0);
    if (status != ST_OK) return fail_result(result, status);
    const char *kid = lex_get(command, "id");
    const char *name = lex_get(command, "name");
    if (!lex_valid_atom(kid, 16) || !lex_valid_atom(name, 20)) {
        return fail_result(result, ST_BAD_ARG);
    }
    int64_t gold, food, troops, pop;
    status = parse_field(command, "gold", &gold);
    if (status == ST_OK) status = parse_field(command, "food", &food);
    if (status == ST_OK) status = parse_field(command, "troops", &troops);
    if (status == ST_OK) status = parse_field(command, "pop", &pop);
    if (status != ST_OK) return fail_result(result, status);
    if (gold > MAX_RESOURCE || food > MAX_RESOURCE || troops > MAX_RESOURCE ||
        pop < 1 || pop > MAX_POP) return fail_result(result, ST_BAD_ARG);
    if (reg_index(registry, kid) >= 0) return fail_result(result, ST_DUPLICATE);
    if (registry->count >= REG_CAP) return fail_result(result, ST_LIMIT);
    jrn_capture(journal, registry, *turns);
    Kingdom kingdom = dom_make_kingdom(kid, name, gold, food, troops, pop);
    reg_add(registry, &kingdom);
    result_ok(result);
    char line[128];
    snprintf(line, sizeof(line), "OK REGISTER id=%s", kid);
    result_add(result, line);
    return ST_OK;
}

StatusCode ops_build(Registry *registry, Journal *journal, int64_t *turns,
                     const Command *command, Result *result) {
    const char *const required[] = {"id", "type"};
    StatusCode status = lex_check_keys(command, required, 2, NULL, 0);
    if (status != ST_OK) return fail_result(result, status);
    const char *kid = lex_get(command, "id");
    Kingdom *kingdom = reg_get(registry, kid);
    if (kingdom == NULL) return fail_result(result, ST_NOT_FOUND);
    const char *kind = lex_get(command, "type");
    int64_t gold_cost, food_cost;
    if (strcmp(kind, "farm") == 0) { gold_cost = 50; food_cost = 20; }
    else if (strcmp(kind, "barracks") == 0) { gold_cost = 70; food_cost = 30; }
    else if (strcmp(kind, "market") == 0) { gold_cost = 60; food_cost = 10; }
    else if (strcmp(kind, "wall") == 0) { gold_cost = 90; food_cost = 40; }
    else return fail_result(result, ST_BAD_ARG);
    if (kingdom->gold < gold_cost || kingdom->food < food_cost) {
        return fail_result(result, ST_INSUFFICIENT);
    }
    jrn_capture(journal, registry, *turns);
    kingdom->gold -= gold_cost;
    kingdom->food -= food_cost;
    if (strcmp(kind, "farm") == 0) kingdom->farm += 1;
    else if (strcmp(kind, "barracks") == 0) kingdom->barracks += 1;
    else if (strcmp(kind, "market") == 0) kingdom->market += 1;
    else kingdom->wall += 1;
    kingdom->stability = dom_clamp(kingdom->stability + 2, 0, 100);
    result_ok(result);
    char line[128];
    snprintf(line, sizeof(line), "OK BUILD id=%s type=%s", kid, kind);
    result_add(result, line);
    return ST_OK;
}

StatusCode ops_act(Registry *registry, Journal *journal, int64_t *turns,
                   const Command *command, Result *result) {
    const char *const required[] = {"id", "action", "amount"};
    StatusCode status = lex_check_keys(command, required, 3, NULL, 0);
    if (status != ST_OK) return fail_result(result, status);
    const char *kid = lex_get(command, "id");
    const char *action = lex_get(command, "action");
    Kingdom *kingdom = reg_get(registry, kid);
    if (kingdom == NULL) return fail_result(result, ST_NOT_FOUND);
    bool known = strcmp(action, "harvest") == 0 || strcmp(action, "train") == 0 ||
                 strcmp(action, "trade") == 0 || strcmp(action, "patrol") == 0;
    if (!known) return fail_result(result, ST_BAD_ARG);
    int64_t amount;
    status = parse_field(command, "amount", &amount);
    if (status != ST_OK) return fail_result(result, status);
    if (amount < 1 || amount > 500) return fail_result(result, ST_BAD_ARG);
    if (strcmp(action, "train") == 0 &&
        (kingdom->gold < amount * 2 || kingdom->food < amount)) {
        return fail_result(result, ST_INSUFFICIENT);
    }
    if (strcmp(action, "trade") == 0 && kingdom->food < amount * 2) {
        return fail_result(result, ST_INSUFFICIENT);
    }
    if (strcmp(action, "patrol") == 0 && kingdom->food < amount) {
        return fail_result(result, ST_INSUFFICIENT);
    }
    jrn_capture(journal, registry, *turns);
    if (strcmp(action, "harvest") == 0) {
        kingdom->food = dom_clamp(kingdom->food + amount * (1 + kingdom->farm / 2),
                                  0, MAX_RESOURCE);
    } else if (strcmp(action, "train") == 0) {
        kingdom->gold -= amount * 2;
        kingdom->food -= amount;
        kingdom->troops = dom_clamp(kingdom->troops + amount, 0, MAX_RESOURCE);
    } else if (strcmp(action, "trade") == 0) {
        kingdom->food -= amount * 2;
        kingdom->gold = dom_clamp(kingdom->gold + amount + kingdom->market * 2, 0, MAX_RESOURCE);
    } else {
        kingdom->food -= amount;
        kingdom->stability = dom_clamp(kingdom->stability + amount / 10 + 1, 0, 100);
    }
    result_ok(result);
    char line[160];
    snprintf(line, sizeof(line), "OK ACT id=%s action=%s amount=%" PRId64, kid, action, amount);
    result_add(result, line);
    return ST_OK;
}

StatusCode ops_step(Registry *registry, Journal *journal, int64_t *turns,
                    const Command *command, Result *result) {
    const char *const required[] = {"ticks"};
    StatusCode status = lex_check_keys(command, required, 1, NULL, 0);
    if (status != ST_OK) return fail_result(result, status);
    int64_t ticks;
    status = parse_field(command, "ticks", &ticks);
    if (status != ST_OK) return fail_result(result, status);
    if (ticks < 1 || ticks > 50) return fail_result(result, ST_BAD_ARG);
    jrn_capture(journal, registry, *turns);
    for (int64_t tick = 0; tick < ticks; ++tick) {
        for (int i = 0; i < registry->count; ++i) {
            Kingdom *k = &registry->items[i];
            k->gold = dom_clamp(k->gold + k->market * 4 + k->pop / 25, 0, MAX_RESOURCE);
            k->food = dom_clamp(k->food + k->farm * 3 + k->pop / 40, 0, MAX_RESOURCE);
            int64_t upkeep = k->troops / 5 + k->pop / 50;
            if (k->food >= upkeep) {
                k->food -= upkeep;
            } else {
                k->food = 0;
                k->stability = dom_clamp(k->stability - 2, 0, 100);
            }
            k->pop = dom_clamp(k->pop + k->pop / 50 + k->farm / 2, 1, MAX_POP);
            int allies, wars;
            reg_relation_counts(registry, k->kid, &allies, &wars);
            if (wars > 0) k->stability = dom_clamp(k->stability - wars, 0, 100);
            else k->stability = dom_clamp(k->stability + 1, 0, 100);
        }
    }
    *turns += ticks;
    result_ok(result);
    char line[128];
    snprintf(line, sizeof(line), "OK STEP ticks=%" PRId64, ticks);
    result_add(result, line);
    return ST_OK;
}

StatusCode ops_diplomacy(Registry *registry, Journal *journal, int64_t *turns,
                         const Command *command, Result *result) {
    const char *const required[] = {"a", "b", "stance"};
    StatusCode status = lex_check_keys(command, required, 3, NULL, 0);
    if (status != ST_OK) return fail_result(result, status);
    const char *left = lex_get(command, "a");
    const char *right = lex_get(command, "b");
    const char *stance = lex_get(command, "stance");
    if (strcmp(left, right) == 0) return fail_result(result, ST_BAD_ARG);
    if (reg_get(registry, left) == NULL || reg_get(registry, right) == NULL) {
        return fail_result(result, ST_NOT_FOUND);
    }
    if (strcmp(stance, "neutral") != 0 && strcmp(stance, "ally") != 0 &&
        strcmp(stance, "war") != 0) return fail_result(result, ST_BAD_ARG);
    jrn_capture(journal, registry, *turns);
    reg_relation_set(registry, left, right, stance);
    if (strcmp(stance, "war") == 0 || strcmp(stance, "ally") == 0) {
        int64_t delta = strcmp(stance, "war") == 0 ? -5 : 3;
        Kingdom *a = reg_get(registry, left);
        Kingdom *b = reg_get(registry, right);
        a->stability = dom_clamp(a->stability + delta, 0, 100);
        b->stability = dom_clamp(b->stability + delta, 0, 100);
    }
    result_ok(result);
    char line[160];
    snprintf(line, sizeof(line), "OK DIPLOMACY a=%s b=%s stance=%s", left, right, stance);
    result_add(result, line);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, int64_t *turns,
                        const Command *command, Result *result) {
    const char *const required[] = {"steps"};
    StatusCode status = lex_check_keys(command, required, 1, NULL, 0);
    if (status != ST_OK) return fail_result(result, status);
    int64_t steps;
    status = parse_field(command, "steps", &steps);
    if (status != ST_OK) return fail_result(result, status);
    if (steps < 1 || steps > 32) return fail_result(result, ST_BAD_ARG);
    status = jrn_rollback(journal, registry, steps, turns);
    if (status != ST_OK) return fail_result(result, status);
    result_ok(result);
    char line[128];
    snprintf(line, sizeof(line), "OK ROLLBACK steps=%" PRId64, steps);
    result_add(result, line);
    return ST_OK;
}
