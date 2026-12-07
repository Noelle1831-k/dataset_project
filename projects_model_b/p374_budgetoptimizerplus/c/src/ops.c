#include "common.h"

const char *ops_state(int64_t spent, int64_t limit) {
    if (spent > limit) return "OVER";
    if (limit > 0 && spent * 10000 >= limit * 9000) return "WARN";
    return "OK";
}

StatusCode ops_register(Registry *reg, const Pairs *pairs, const char **err) {
    User user;
    StatusCode status = dom_user(pairs, &user, err);
    if (status != ST_OK) return status;
    status = reg_add(reg, &user, err);
    if (status != ST_OK) return status;
    printf("OK REGISTER id=%s name=%s\n", user.id, user.name);
    return ST_OK;
}

StatusCode ops_budget(Registry *reg, Journal *journal, const Pairs *pairs,
                      const char **err) {
    BudgetArgs args;
    StatusCode status = dom_budget(pairs, &args, err);
    if (status != ST_OK) return status;
    int index = reg_find(reg, args.uid);
    if (index < 0) {
        *err = "NOT_FOUND";
        return ST_NOT_FOUND;
    }
    User *user = &reg->users[index];
    int slot = -1;
    for (int i = 0; i < user->nb; i++) {
        if (strcmp(user->bcat[i], args.category) == 0) slot = i;
    }
    if (slot < 0 && user->nb >= MAX_CATS) {
        *err = "RANGE";
        return ST_BAD_ARG;
    }
    jrn_push(journal, reg, index);
    if (slot < 0) {
        slot = user->nb;
        user->nb++;
        strcpy(user->bcat[slot], args.category);
        user->bspent[slot] = 0;
    }
    user->blimit[slot] = args.limit;
    printf("OK BUDGET id=%s category=%s limit=%" PRId64 "\n",
           args.uid, args.category, args.limit);
    return ST_OK;
}

StatusCode ops_spend(Registry *reg, Journal *journal, const Pairs *pairs,
                     const char **err) {
    SpendArgs args;
    StatusCode status = dom_spend(pairs, &args, err);
    if (status != ST_OK) return status;
    int index = reg_find(reg, args.uid);
    if (index < 0) {
        *err = "NOT_FOUND";
        return ST_NOT_FOUND;
    }
    User *user = &reg->users[index];
    int slot = -1;
    for (int i = 0; i < user->nb; i++) {
        if (strcmp(user->bcat[i], args.category) == 0) slot = i;
    }
    if (slot < 0) {
        *err = "NO_BUDGET";
        return ST_NOT_FOUND;
    }
    jrn_push(journal, reg, index);
    user->bspent[slot] += args.amount;
    int64_t spent = user->bspent[slot];
    int64_t limit = user->blimit[slot];
    printf("OK SPEND id=%s category=%s spent=%" PRId64 " limit=%" PRId64
           " state=%s\n", args.uid, args.category, spent, limit, ops_state(spent, limit));
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, const Pairs *pairs,
                        const char **err) {
    RollbackArgs args;
    StatusCode status = dom_rollback(pairs, &args, err);
    if (status != ST_OK) return status;
    int index = reg_find(reg, args.uid);
    if (index < 0) {
        *err = "NOT_FOUND";
        return ST_NOT_FOUND;
    }
    User restored;
    int remaining = 0;
    status = jrn_rollback(journal, index, args.steps, &restored, &remaining, err);
    if (status != ST_OK) return status;
    reg->users[index] = restored;
    int64_t total = reg_total_spent(&restored);
    printf("OK ROLLBACK id=%s steps=%d spent=%" PRId64 " remaining=%d\n",
           args.uid, args.steps, total, remaining);
    return ST_OK;
}
