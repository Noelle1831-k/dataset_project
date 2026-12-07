#include "common.h"

static int fail(char *out, size_t cap, const char *message) {
    snprintf(out, cap, "%s", message);
    return ST_BAD_ARG;
}

StatusCode ops_register(Registry *reg, Journal *journal, const char *id, const char *rep,
                        const char *region, int64_t amount, char *out, size_t cap) {
    Sale sale;
    if (reg_find(reg, id) != NULL) return fail(out, cap, "ERR EXISTS");
    if (dom_build(id, rep, region, amount, &sale) != ST_OK) return fail(out, cap, "ERR ARG");
    jrn_add(journal, &sale);
    reg_add(reg, &sale);
    snprintf(out, cap, "OK REGISTER id=%s status=OPEN amount=%" PRId64, id, amount);
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *journal, const char *id, int64_t amount,
                      char *out, size_t cap) {
    Sale *sale = reg_find(reg, id);
    if (sale == NULL) return fail(out, cap, "ERR NOT_FOUND");
    if (amount < 0 || amount > AMOUNT_MAX) return fail(out, cap, "ERR RANGE");
    jrn_update(journal, sale);
    sale->amount = amount;
    snprintf(out, cap, "OK UPDATE id=%s amount=%" PRId64, id, amount);
    return ST_OK;
}

StatusCode ops_close(Registry *reg, Journal *journal, const char *id, char *out, size_t cap) {
    Sale *sale = reg_find(reg, id);
    if (sale == NULL) return fail(out, cap, "ERR NOT_FOUND");
    if (sale->closed) return fail(out, cap, "ERR STATE");
    jrn_close(journal, sale);
    dom_close(sale);
    snprintf(out, cap, "OK CLOSE id=%s amount=%" PRId64, id, sale->amount);
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const char *id, char *out, size_t cap) {
    Sale removed;
    if (reg_find(reg, id) == NULL) return fail(out, cap, "ERR NOT_FOUND");
    memset(&removed, 0, sizeof(removed));
    jrn_remove(journal, reg_find(reg, id));
    reg_remove(reg, id, &removed);
    snprintf(out, cap, "OK REMOVE id=%s", id);
    return ST_OK;
}

StatusCode ops_goal(Registry *reg, Journal *journal, const char *rep, int64_t target,
                    char *out, size_t cap) {
    int64_t old_goal = 0;
    int had_goal = reg_goal(reg, rep, &old_goal);
    if (!dom_goal_ok(target)) return fail(out, cap, "ERR ARG");
    jrn_goal(journal, rep, had_goal, old_goal);
    reg_set_goal(reg, rep, target);
    snprintf(out, cap, "OK GOAL rep=%s target=%" PRId64, rep, target);
    return ST_OK;
}
