#include "common.h"

StatusCode ops_register(Registry *reg, JournalLog *journal, int64_t *alerts,
                        const char *id, const char *limit_token) {
    int64_t limit = 0;
    Envelope env;
    if (!lex_is_id(id)) {
        met_err_bad_arg("id");
        return ST_BAD_ARG;
    }
    if (lex_int(limit_token, MIN_LIMIT, MAX_LIMIT, &limit) != ST_OK) {
        met_err_bad_arg("limit");
        return ST_BAD_ARG;
    }
    if (reg_find(reg, id) != NULL) {
        met_err_dup_id(id);
        return ST_BAD_ARG;
    }
    if (reg_count(reg) >= MAX_ENVELOPES) {
        met_err_bad_arg("capacity");
        return ST_BAD_ARG;
    }
    jrn_record(journal, reg, *alerts);
    memset(&env, 0, sizeof(env));
    snprintf(env.id, sizeof(env.id), "%s", id);
    env.limit = limit;
    env.spent = 0;
    if (!reg_add(reg, &env)) {
        met_err_bad_arg("capacity");
        return ST_BAD_ARG;
    }
    printf("OK REGISTER id=%s limit=%" PRId64 " spent=0\n", id, limit);
    return ST_OK;
}

StatusCode ops_spend(Registry *reg, JournalLog *journal, int64_t *alerts,
                     const char *id, const char *amount_token) {
    int64_t amount = 0;
    Envelope *env;
    bool was_over;
    if (!lex_is_id(id)) {
        met_err_bad_arg("id");
        return ST_BAD_ARG;
    }
    if (lex_int(amount_token, MIN_AMOUNT, MAX_AMOUNT, &amount) != ST_OK) {
        met_err_bad_arg("amount");
        return ST_BAD_ARG;
    }
    env = reg_find(reg, id);
    if (env == NULL) {
        met_err_no_id(id);
        return ST_NOT_FOUND;
    }
    was_over = env->spent > env->limit;
    jrn_record(journal, reg, *alerts);
    env->spent += amount;
    printf("OK SPEND id=%s amount=%" PRId64 " spent=%" PRId64 " remaining=%" PRId64
           " util=%" PRId64 " status=%s\n",
           id, amount, env->spent, dom_remaining(env), dom_util_bps(env), dom_status(env));
    if (!was_over && env->spent > env->limit) {
        *alerts += 1;
        printf("ALERT over id=%s over_by=%" PRId64 "\n", id, env->spent - env->limit);
    }
    return ST_OK;
}

StatusCode ops_adjust(Registry *reg, JournalLog *journal, int64_t *alerts,
                      const char *id, const char *delta_token) {
    int64_t delta = 0;
    int64_t new_limit;
    Envelope *env;
    if (!lex_is_id(id)) {
        met_err_bad_arg("id");
        return ST_BAD_ARG;
    }
    if (lex_int(delta_token, -MAX_LIMIT, MAX_LIMIT, &delta) != ST_OK) {
        met_err_bad_arg("delta");
        return ST_BAD_ARG;
    }
    env = reg_find(reg, id);
    if (env == NULL) {
        met_err_no_id(id);
        return ST_NOT_FOUND;
    }
    new_limit = env->limit + delta;
    if (new_limit < MIN_LIMIT || new_limit > MAX_LIMIT) {
        met_err_bad_arg("limit");
        return ST_BAD_ARG;
    }
    if (new_limit < env->spent) {
        printf("ERR BUDGET_BELOW_SPEND %s\n", id);
        return ST_BAD_ARG;
    }
    jrn_record(journal, reg, *alerts);
    env->limit = new_limit;
    printf("OK ADJUST id=%s limit=%" PRId64 " delta=%" PRId64 " util=%" PRId64
           " status=%s\n",
           id, new_limit, delta, dom_util_bps(env), dom_status(env));
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, JournalLog *journal, int64_t *alerts,
                      const char *id) {
    Envelope *env;
    int64_t limit;
    int64_t spent;
    if (!lex_is_id(id)) {
        met_err_bad_arg("id");
        return ST_BAD_ARG;
    }
    env = reg_find(reg, id);
    if (env == NULL) {
        met_err_no_id(id);
        return ST_NOT_FOUND;
    }
    limit = env->limit;
    spent = env->spent;
    jrn_record(journal, reg, *alerts);
    reg_drop(reg, id);
    printf("OK REMOVE id=%s limit=%" PRId64 " spent=%" PRId64 "\n", id, limit, spent);
    return ST_OK;
}
