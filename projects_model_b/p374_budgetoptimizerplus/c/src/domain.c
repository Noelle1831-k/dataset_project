#include "common.h"

#define MAX_MONEY 1000000000LL
#define MAX_FILTER 1000000000000LL

StatusCode dom_category(const char *raw, char *out, const char **err) {
    char upper[TOKEN_LEN];
    if (strlen(raw) >= sizeof(upper)) {
        *err = "ARG";
        return ST_BAD_ARG;
    }
    strcpy(upper, raw);
    lex_upper(upper);
    return lex_word(upper, out, 16, 1, 12, err);
}

StatusCode dom_user(const Pairs *pairs, User *user, const char **err) {
    static const char *const required[] = {"id", "name", "income", "savings"};
    StatusCode status = lex_check_keys(pairs, required, 4, NULL, 0, err);
    if (status != ST_OK) return status;
    memset(user, 0, sizeof(*user));
    status = lex_word(lex_get(pairs, "id"), user->id, sizeof(user->id), 1, 12, err);
    if (status != ST_OK) return status;
    status = lex_word(lex_get(pairs, "name"), user->name, sizeof(user->name), 1, 24, err);
    if (status != ST_OK) return status;
    status = lex_int(lex_get(pairs, "income"), 1, MAX_MONEY, &user->income, err);
    if (status != ST_OK) return status;
    status = lex_int(lex_get(pairs, "savings"), 0, 10000, &user->savings, err);
    return status;
}

StatusCode dom_budget(const Pairs *pairs, BudgetArgs *args, const char **err) {
    static const char *const required[] = {"id", "category", "limit"};
    StatusCode status = lex_check_keys(pairs, required, 3, NULL, 0, err);
    if (status != ST_OK) return status;
    status = lex_word(lex_get(pairs, "id"), args->uid, sizeof(args->uid), 1, 12, err);
    if (status != ST_OK) return status;
    status = dom_category(lex_get(pairs, "category"), args->category, err);
    if (status != ST_OK) return status;
    return lex_int(lex_get(pairs, "limit"), 0, MAX_MONEY, &args->limit, err);
}

StatusCode dom_spend(const Pairs *pairs, SpendArgs *args, const char **err) {
    static const char *const required[] = {"id", "category", "amount"};
    StatusCode status = lex_check_keys(pairs, required, 3, NULL, 0, err);
    if (status != ST_OK) return status;
    status = lex_word(lex_get(pairs, "id"), args->uid, sizeof(args->uid), 1, 12, err);
    if (status != ST_OK) return status;
    status = dom_category(lex_get(pairs, "category"), args->category, err);
    if (status != ST_OK) return status;
    return lex_int(lex_get(pairs, "amount"), 1, MAX_MONEY, &args->amount, err);
}

StatusCode dom_rollback(const Pairs *pairs, RollbackArgs *args, const char **err) {
    static const char *const required[] = {"id", "steps"};
    int64_t steps = 0;
    StatusCode status = lex_check_keys(pairs, required, 2, NULL, 0, err);
    if (status != ST_OK) return status;
    status = lex_word(lex_get(pairs, "id"), args->uid, sizeof(args->uid), 1, 12, err);
    if (status != ST_OK) return status;
    status = lex_int(lex_get(pairs, "steps"), 1, 1000, &steps, err);
    if (status != ST_OK) return status;
    args->steps = (int)steps;
    return ST_OK;
}

StatusCode dom_filter(const Pairs *pairs, FilterQuery *query, const char **err) {
    static const char *const required[] = {"category"};
    static const char *const optional[] = {"min", "max", "sort", "order"};
    StatusCode status = lex_check_keys(pairs, required, 1, optional, 4, err);
    if (status != ST_OK) return status;
    status = dom_category(lex_get(pairs, "category"), query->category, err);
    if (status != ST_OK) return status;
    const char *min_raw = lex_get(pairs, "min");
    const char *max_raw = lex_get(pairs, "max");
    status = lex_int(min_raw == NULL ? "0" : min_raw, 0, MAX_FILTER, &query->minimum, err);
    if (status != ST_OK) return status;
    status = lex_int(max_raw == NULL ? "1000000000000" : max_raw, 0, MAX_FILTER,
                     &query->maximum, err);
    if (status != ST_OK) return status;
    if (query->minimum > query->maximum) {
        *err = "RANGE";
        return ST_BAD_ARG;
    }
    const char *sort = lex_get(pairs, "sort");
    if (sort == NULL || strcmp(sort, "spent") == 0) query->sort = SORT_SPENT;
    else if (strcmp(sort, "budget") == 0) query->sort = SORT_BUDGET;
    else if (strcmp(sort, "id") == 0) query->sort = SORT_ID;
    else if (strcmp(sort, "name") == 0) query->sort = SORT_NAME;
    else { *err = "ARG"; return ST_BAD_ARG; }
    const char *order = lex_get(pairs, "order");
    if (order == NULL || strcmp(order, "asc") == 0) query->order = ORDER_ASC;
    else if (strcmp(order, "desc") == 0) query->order = ORDER_DESC;
    else { *err = "ARG"; return ST_BAD_ARG; }
    return ST_OK;
}

StatusCode dom_top(const Pairs *pairs, TopQuery *query, const char **err) {
    static const char *const required[] = {"n"};
    static const char *const optional[] = {"category"};
    int64_t count = 0;
    StatusCode status = lex_check_keys(pairs, required, 1, optional, 1, err);
    if (status != ST_OK) return status;
    status = lex_int(lex_get(pairs, "n"), 1, 50, &count, err);
    if (status != ST_OK) return status;
    query->count = (int)count;
    query->has_category = false;
    const char *category = lex_get(pairs, "category");
    if (category != NULL) {
        query->has_category = true;
        status = dom_category(category, query->category, err);
    }
    return status;
}
