#include "common.h"

static const char *ROSTER_KEYS[] = {
    "role", "active", "min_power", "max_power", "sort", "order", "limit"
};
static char srch_key[8];
static int srch_descending;

static void lower_copy(char *out, size_t capacity, const char *text) {
    size_t i = 0;
    while (text[i] != '\0' && i + 1 < capacity) {
        out[i] = (char)tolower((unsigned char)text[i]);
        i++;
    }
    out[i] = '\0';
}

static int srch_compare(const void *left_ptr, const void *right_ptr) {
    const Unit *left = *(const Unit *const *)left_ptr;
    const Unit *right = *(const Unit *const *)right_ptr;
    if (strcmp(srch_key, "id") == 0) {
        int order = strcmp(left->id, right->id);
        return srch_descending ? -order : order;
    }
    int64_t left_value = left->cost;
    int64_t right_value = right->cost;
    if (strcmp(srch_key, "power") == 0) {
        left_value = left->power;
        right_value = right->power;
    } else if (strcmp(srch_key, "stamina") == 0) {
        left_value = left->stamina;
        right_value = right->stamina;
    }
    if (left_value != right_value) {
        if (srch_descending) {
            return left_value > right_value ? -1 : 1;
        }
        return left_value < right_value ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

StatusCode srch_parse(const Fields *fields, RosterQuery *query) {
    StatusCode status = lex_require_keys(fields, ROSTER_KEYS, 7);
    if (status != ST_OK) {
        return status;
    }
    memset(query, 0, sizeof(*query));
    query->min_power = 0;
    query->max_power = 999;
    strcpy(query->sort, "id");
    strcpy(query->order, "asc");
    query->limit = 100;
    if (lex_has(fields, "role")) {
        query->has_role = 1;
        if ((status = lex_role(fields, &query->role)) != ST_OK) return status;
    }
    if (lex_has(fields, "active")) {
        int64_t value = 0;
        int present = 0;
        if ((status = lex_int(fields, "active", 0, 1, 1, &value, &present)) != ST_OK) return status;
        query->has_active = 1;
        query->active = (int)value;
    }
    if (lex_has(fields, "min_power")) {
        int present = 0;
        if ((status = lex_int(fields, "min_power", 0, 999, 1, &query->min_power, &present)) != ST_OK) return status;
    }
    if (lex_has(fields, "max_power")) {
        int present = 0;
        if ((status = lex_int(fields, "max_power", 0, 999, 1, &query->max_power, &present)) != ST_OK) return status;
    }
    if (query->min_power > query->max_power) {
        return ST_VALUE;
    }
    if (lex_has(fields, "sort")) {
        lower_copy(query->sort, sizeof(query->sort), lex_get(fields, "sort"));
        if (strcmp(query->sort, "id") != 0 && strcmp(query->sort, "power") != 0 &&
            strcmp(query->sort, "stamina") != 0 && strcmp(query->sort, "cost") != 0) {
            return ST_VALUE;
        }
    }
    if (lex_has(fields, "order")) {
        lower_copy(query->order, sizeof(query->order), lex_get(fields, "order"));
        if (strcmp(query->order, "asc") != 0 && strcmp(query->order, "desc") != 0) {
            return ST_VALUE;
        }
    }
    if (lex_has(fields, "limit")) {
        int64_t value = 0;
        int present = 0;
        if ((status = lex_int(fields, "limit", 1, 100, 1, &value, &present)) != ST_OK) return status;
        query->limit = (int)value;
    }
    return ST_OK;
}

StatusCode srch_run_roster(const Registry *reg, const Fields *fields) {
    RosterQuery query;
    StatusCode status = srch_parse(fields, &query);
    if (status != ST_OK) {
        return status;
    }
    const Unit *selected[MAX_UNITS];
    int amount = 0;
    for (int i = 0; i < reg->count; i++) {
        const Unit *unit = &reg->units[i];
        if (query.has_role && unit->role != query.role) {
            continue;
        }
        if (query.has_active && unit->active != query.active) {
            continue;
        }
        if (unit->power < query.min_power || unit->power > query.max_power) {
            continue;
        }
        selected[amount] = unit;
        amount++;
    }
    strcpy(srch_key, query.sort);
    srch_descending = strcmp(query.order, "desc") == 0;
    qsort(selected, (size_t)amount, sizeof(selected[0]), srch_compare);
    if (amount > query.limit) {
        amount = query.limit;
    }
    int64_t total = 0;
    for (int i = 0; i < amount; i++) {
        total += selected[i]->power;
    }
    printf("ROSTER count=%d total_power=%" PRId64 "\n", amount, total);
    char line[256];
    for (int i = 0; i < amount; i++) {
        dom_line(selected[i], line, sizeof(line));
        printf("%s\n", line);
    }
    return ST_OK;
}
