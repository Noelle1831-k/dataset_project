#include "common.h"

static const Pair *find_pair(const Pair *pairs, int count, const char *key) {
    for (int index = 0; index < count; ++index) {
        if (strcmp(pairs[index].key, key) == 0) return &pairs[index];
    }
    return NULL;
}

static int has_key(const Pair *pairs, int count, const char *key) {
    return find_pair(pairs, count, key) != NULL;
}

const char *status_name(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_DUP_ID: return "DUP_ID";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY_JOURNAL: return "EMPTY_JOURNAL";
        case ST_BUDGET: return "BUDGET";
        case ST_NO_MATCH: return "NO_MATCH";
        case ST_INTERNAL: return "INTERNAL";
    }
    return "INTERNAL";
}

static StatusCode op_register(Registry *reg, Journal *journal, const Pair *pairs, int count,
                              Output *out) {
    static const char *const allowed[] = {
        "id", "restaurant", "price", "rating", "prep", "cuisine", "diet"};
    if (!lex_only_keys(pairs, count, allowed, 7)) return ST_BAD_ARG;
    Dish dish;
    if (!dom_build_dish(pairs, count, &dish)) return ST_BAD_ARG;
    if (reg_find(reg, dish.id) != NULL) return ST_DUP_ID;
    Snapshot snapshot;
    if (!reg_capture(reg, &snapshot)) return ST_INTERNAL;
    if (!reg_add(reg, &dish)) return ST_INTERNAL;
    if (!jrn_record(journal, &snapshot)) {
        free(snapshot.dishes);
        free(snapshot.plans);
        return ST_INTERNAL;
    }
    out_add(out, "OK REGISTER id=%s total=%zu", dish.id, reg_dish_count(reg));
    return ST_OK;
}

static StatusCode op_update(Registry *reg, Journal *journal, const Pair *pairs, int count,
                            Output *out) {
    static const char *const allowed[] = {"id", "price", "rating", "prep", "active"};
    if (!lex_only_keys(pairs, count, allowed, 5) || !has_key(pairs, count, "id")) {
        return ST_BAD_ARG;
    }
    char id[TOKEN_ID_CAP];
    if (!lex_decode_token(find_pair(pairs, count, "id")->value, 1, 16, id, sizeof(id))) {
        return ST_BAD_ARG;
    }
    static const char *const field_names[] = {"price", "rating", "prep", "active"};
    int field_count = 0;
    int64_t values[4] = {0, 0, 0, 0};
    for (int index = 0; index < 4; ++index) {
        if (has_key(pairs, count, field_names[index])) ++field_count;
    }
    if (field_count == 0) return ST_BAD_ARG;
    Dish *dish = reg_find(reg, id);
    if (dish == NULL) return ST_NOT_FOUND;
    for (int index = 0; index < 4; ++index) {
        if (!has_key(pairs, count, field_names[index])) continue;
        const char *text = find_pair(pairs, count, field_names[index])->value;
        int valid = 0;
        if (index == 0) valid = lex_decode_int(text, 0, 200000, &values[index]);
        else if (index == 1) valid = lex_decode_int(text, 0, 10000, &values[index]);
        else if (index == 2) valid = lex_decode_int(text, 1, 180, &values[index]);
        else valid = lex_decode_int(text, 0, 1, &values[index]);
        if (!valid) return ST_BAD_ARG;
    }
    Snapshot snapshot;
    if (!reg_capture(reg, &snapshot)) return ST_INTERNAL;
    for (int index = 0; index < 4; ++index) {
        if (!has_key(pairs, count, field_names[index])) continue;
        if (index == 0) dish->price = values[index];
        else if (index == 1) dish->rating = values[index];
        else if (index == 2) dish->prep = values[index];
        else dish->active = (int)values[index];
    }
    reg_note_mutation(reg);
    if (!jrn_record(journal, &snapshot)) {
        free(snapshot.dishes);
        free(snapshot.plans);
        return ST_INTERNAL;
    }
    out_add(out, "OK UPDATE id=%s restaurant=%s price=%" PRId64 " rating=%" PRId64
            " prep=%" PRId64 " cuisine=%s diet=%s active=%d value=%" PRId64,
            dish->id, dish->restaurant, dish->price, dish->rating, dish->prep,
            dish->cuisine, dish->diet, dish->active, dom_value(dish));
    return ST_OK;
}

static StatusCode op_remove(Registry *reg, Journal *journal, const Pair *pairs, int count,
                            Output *out) {
    static const char *const allowed[] = {"id"};
    if (!lex_only_keys(pairs, count, allowed, 1) || !has_key(pairs, count, "id")) {
        return ST_BAD_ARG;
    }
    char id[TOKEN_ID_CAP];
    if (!lex_decode_token(find_pair(pairs, count, "id")->value, 1, 16, id, sizeof(id))) {
        return ST_BAD_ARG;
    }
    if (reg_find(reg, id) == NULL) return ST_NOT_FOUND;
    Snapshot snapshot;
    if (!reg_capture(reg, &snapshot)) return ST_INTERNAL;
    reg_remove(reg, id);
    if (!jrn_record(journal, &snapshot)) {
        free(snapshot.dishes);
        free(snapshot.plans);
        return ST_INTERNAL;
    }
    out_add(out, "OK REMOVE id=%s total=%zu", id, reg_dish_count(reg));
    return ST_OK;
}

static StatusCode op_filter(Registry *reg, const Pair *pairs, int count, Output *out) {
    static const char *const allowed[] = {
        "max_price", "min_rating", "cuisine", "diet", "active", "sort", "order", "limit"};
    if (!lex_only_keys(pairs, count, allowed, 8)) return ST_BAD_ARG;
    FilterSpec spec;
    memset(&spec, 0, sizeof(spec));
    spec.max_price = 200000;
    spec.min_rating = 0;
    spec.active = 1;
    spec.sort_kind = SORT_VALUE;
    int64_t limit = 10;
    if (has_key(pairs, count, "max_price") &&
        !lex_decode_int(find_pair(pairs, count, "max_price")->value, 0, 200000, &spec.max_price)) {
        return ST_BAD_ARG;
    }
    if (has_key(pairs, count, "min_rating") &&
        !lex_decode_int(find_pair(pairs, count, "min_rating")->value, 0, 10000, &spec.min_rating)) {
        return ST_BAD_ARG;
    }
    if (has_key(pairs, count, "active")) {
        int64_t active = 0;
        if (!lex_decode_int(find_pair(pairs, count, "active")->value, 0, 1, &active)) {
            return ST_BAD_ARG;
        }
        spec.active = (int)active;
    }
    if (has_key(pairs, count, "limit") &&
        !lex_decode_int(find_pair(pairs, count, "limit")->value, 1, 50, &limit)) {
        return ST_BAD_ARG;
    }
    if (has_key(pairs, count, "cuisine")) {
        if (!lex_decode_token(find_pair(pairs, count, "cuisine")->value, 1, 20,
                              spec.cuisine, sizeof(spec.cuisine))) {
            return ST_BAD_ARG;
        }
        spec.has_cuisine = 1;
    }
    if (has_key(pairs, count, "diet")) {
        if (!lex_decode_token(find_pair(pairs, count, "diet")->value, 1, 20,
                              spec.diet, sizeof(spec.diet))) {
            return ST_BAD_ARG;
        }
        spec.has_diet = 1;
    }
    char sort_name[13] = "value";
    char order[13] = "desc";
    if (has_key(pairs, count, "sort") &&
        !lex_decode_token(find_pair(pairs, count, "sort")->value, 1, 12,
                          sort_name, sizeof(sort_name))) {
        return ST_BAD_ARG;
    }
    if (has_key(pairs, count, "order") &&
        !lex_decode_token(find_pair(pairs, count, "order")->value, 1, 12,
                          order, sizeof(order))) {
        return ST_BAD_ARG;
    }
    if (strcmp(sort_name, "value") == 0) spec.sort_kind = SORT_VALUE;
    else if (strcmp(sort_name, "rating") == 0) spec.sort_kind = SORT_RATING;
    else if (strcmp(sort_name, "price") == 0) spec.sort_kind = SORT_PRICE;
    else if (strcmp(sort_name, "prep") == 0) spec.sort_kind = SORT_PREP;
    else if (strcmp(sort_name, "id") == 0) spec.sort_kind = SORT_ID;
    else return ST_BAD_ARG;
    if (strcmp(order, "desc") == 0) spec.descending = 1;
    else if (strcmp(order, "asc") == 0) spec.descending = 0;
    else return ST_BAD_ARG;
    DishVec matches;
    if (!srch_filter(reg, &spec, &matches)) return ST_INTERNAL;
    if (matches.count == 0) {
        out_add(out, "EMPTY FILTER matched=0");
        srch_free(&matches);
        return ST_OK;
    }
    int64_t shown = (int64_t)matches.count < limit ? (int64_t)matches.count : limit;
    for (int64_t index = 0; index < shown; ++index) {
        const Dish *dish = &matches.rows[index];
        out_add(out, "RESULT rank=%" PRId64 " id=%s restaurant=%s price=%" PRId64
                " rating=%" PRId64 " prep=%" PRId64 " cuisine=%s diet=%s active=%d value=%" PRId64,
                index + 1, dish->id, dish->restaurant, dish->price, dish->rating,
                dish->prep, dish->cuisine, dish->diet, dish->active, dom_value(dish));
    }
    out_add(out, "END FILTER matched=%zu shown=%" PRId64, matches.count, shown);
    srch_free(&matches);
    return ST_OK;
}

static StatusCode op_plan(Registry *reg, Journal *journal, const Pair *pairs, int count,
                          Output *out) {
    static const char *const allowed[] = {"user", "budget", "count", "cuisine", "diet", "mode"};
    static const char *const required[] = {"user", "budget", "count"};
    if (!lex_only_keys(pairs, count, allowed, 6) ||
        !lex_require_keys(pairs, count, required, 3)) {
        return ST_BAD_ARG;
    }
    char user[TOKEN_ID_CAP];
    int64_t budget = 0;
    int64_t wanted = 0;
    if (!lex_decode_token(find_pair(pairs, count, "user")->value, 1, 16, user, sizeof(user)) ||
        !lex_decode_int(find_pair(pairs, count, "budget")->value, 0, 1000000, &budget) ||
        !lex_decode_int(find_pair(pairs, count, "count")->value, 1, MAX_PLAN_ITEMS, &wanted)) {
        return ST_BAD_ARG;
    }
    char cuisine[TOKEN_NAME_CAP] = "";
    char diet[TOKEN_NAME_CAP] = "";
    char mode[13] = "pickup";
    int has_cuisine = 0;
    int has_diet = 0;
    if (has_key(pairs, count, "cuisine")) {
        if (!lex_decode_token(find_pair(pairs, count, "cuisine")->value, 1, 20,
                              cuisine, sizeof(cuisine))) return ST_BAD_ARG;
        has_cuisine = 1;
    }
    if (has_key(pairs, count, "diet")) {
        if (!lex_decode_token(find_pair(pairs, count, "diet")->value, 1, 20,
                              diet, sizeof(diet))) return ST_BAD_ARG;
        has_diet = 1;
    }
    if (has_key(pairs, count, "mode") &&
        !lex_decode_token(find_pair(pairs, count, "mode")->value, 1, 12, mode, sizeof(mode))) {
        return ST_BAD_ARG;
    }
    if (strcmp(mode, "pickup") != 0 && strcmp(mode, "delivery") != 0) return ST_BAD_ARG;
    int64_t fee = strcmp(mode, "delivery") == 0 ? 499 : 0;
    if (budget < fee) return ST_BUDGET;
    DishVec chosen;
    int64_t spend = 0;
    int64_t value = 0;
    if (!srch_plan(reg, budget, wanted, has_cuisine, cuisine, has_diet, diet, fee,
                   &chosen, &spend, &value)) {
        return ST_INTERNAL;
    }
    if (chosen.count == 0) {
        srch_free(&chosen);
        return ST_NO_MATCH;
    }
    Plan plan;
    memset(&plan, 0, sizeof(plan));
    strcpy(plan.user, user);
    for (size_t index = 0; index < chosen.count; ++index) {
        strcpy(plan.items[plan.item_count++], chosen.rows[index].id);
    }
    plan.spend = spend;
    plan.fee = fee;
    plan.total = spend + fee;
    plan.value = value;
    strcpy(plan.mode, mode);
    Snapshot snapshot;
    if (!reg_capture(reg, &snapshot)) {
        srch_free(&chosen);
        return ST_INTERNAL;
    }
    reg_set_plan(reg, &plan);
    if (!jrn_record(journal, &snapshot)) {
        free(snapshot.dishes);
        free(snapshot.plans);
        srch_free(&chosen);
        return ST_INTERNAL;
    }
    char item_text[MAX_PLAN_ITEMS * TOKEN_ID_CAP + 1];
    item_text[0] = '\0';
    for (int index = 0; index < plan.item_count; ++index) {
        if (index > 0) strcat(item_text, ",");
        strcat(item_text, plan.items[index]);
    }
    out_add(out, "OK PLAN user=%s items=%s count=%d spend=%" PRId64
            " fee=%" PRId64 " total=%" PRId64 " value=%" PRId64,
            user, item_text, plan.item_count, plan.spend, plan.fee,
            plan.total, plan.value);
    srch_free(&chosen);
    return ST_OK;
}

static StatusCode op_rollback(Registry *reg, Journal *journal, const Pair *pairs, int count,
                              Output *out) {
    static const char *const allowed[] = {"steps"};
    if (!lex_only_keys(pairs, count, allowed, 1)) return ST_BAD_ARG;
    int64_t steps = 1;
    if (has_key(pairs, count, "steps") &&
        !lex_decode_int(find_pair(pairs, count, "steps")->value, 1, 50, &steps)) {
        return ST_BAD_ARG;
    }
    size_t actual = jrn_rollback(journal, reg, (size_t)steps);
    if (actual == 0) return ST_EMPTY_JOURNAL;
    out_add(out, "OK ROLLBACK rolled=%zu remaining=%zu dishes=%zu plans=%zu",
            actual, jrn_size(journal), reg_dish_count(reg), reg_plan_count(reg));
    return ST_OK;
}

static StatusCode op_report(const Registry *reg, const Journal *journal, int count, Output *out) {
    if (count != 0) return ST_BAD_ARG;
    met_report(reg, journal, out);
    return ST_OK;
}

StatusCode ops_dispatch(Registry *reg, Journal *journal, const char *command,
                        const Pair *pairs, int count, Output *out) {
    if (strcmp(command, "REGISTER") == 0) return op_register(reg, journal, pairs, count, out);
    if (strcmp(command, "UPDATE") == 0) return op_update(reg, journal, pairs, count, out);
    if (strcmp(command, "REMOVE") == 0) return op_remove(reg, journal, pairs, count, out);
    if (strcmp(command, "FILTER") == 0) return op_filter(reg, pairs, count, out);
    if (strcmp(command, "PLAN") == 0) return op_plan(reg, journal, pairs, count, out);
    if (strcmp(command, "ROLLBACK") == 0) return op_rollback(reg, journal, pairs, count, out);
    if (strcmp(command, "REPORT") == 0) return op_report(reg, journal, count, out);
    return ST_INTERNAL;
}
