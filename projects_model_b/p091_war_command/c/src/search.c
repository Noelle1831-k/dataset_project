/* Predicate filtering, deterministic ordering, and bounded front listings. */
#include "common.h"

static int srch_compare(const Unit *left, const Unit *right, const char *key,
                        int descending) {
    int compared = 0;
    long long left_value;
    long long right_value;
    if (strcmp(key, "id") == 0) {
        compared = strcmp(left->uid, right->uid);
        if (compared == 0) {
            return 0;
        }
        return descending ? -compared : compared;
    }
    if (strcmp(key, "power") == 0) {
        left_value = left->power;
        right_value = right->power;
    } else {
        left_value = left->upkeep;
        right_value = right->upkeep;
    }
    if (left_value != right_value) {
        if (descending) {
            return left_value > right_value ? -1 : 1;
        }
        return left_value < right_value ? -1 : 1;
    }
    return strcmp(left->uid, right->uid);
}

static void srch_sort(Unit **selected, int count, const char *key, int descending) {
    for (int index = 1; index < count; index += 1) {
        Unit *item = selected[index];
        int position = index - 1;
        while (position >= 0 &&
               srch_compare(selected[position], item, key, descending) > 0) {
            selected[position + 1] = selected[position];
            position -= 1;
        }
        selected[position + 1] = item;
    }
}

StatusCode srch_select(Registry *reg, const Parsed *parsed, Unit **selected,
                       int *count, char *error) {
    const char *optional[] = {"type", "status", "sector", "min_power",
                              "sort", "order", "limit"};
    char kind[16] = "";
    char status[16] = "";
    char sort_key[16] = "id";
    char order[8] = "asc";
    const char *sector = NULL;
    long long minimum = 0;
    long long limit = 1000;
    int total = 0;
    error[0] = '\0';
    *count = 0;
    if (lex_require_keys(parsed, NULL, 0, optional, 7) != NULL) {
        snprintf(error, 24, "%s", "SYNTAX");
        return ST_BAD_ARG;
    }
    if (lex_has(parsed, "type")) {
        lex_lower(lex_get(parsed, "type"), kind, sizeof kind);
        if (!dom_type_valid(kind)) {
            snprintf(error, 24, "%s", "UNKNOWN_TYPE");
            return ST_BAD_ARG;
        }
    }
    if (lex_has(parsed, "status")) {
        lex_lower(lex_get(parsed, "status"), status, sizeof status);
        if (!dom_posture_valid(status)) {
            snprintf(error, 24, "%s", "BAD_ARG");
            return ST_BAD_ARG;
        }
    }
    if (lex_has(parsed, "sector")) {
        sector = lex_get(parsed, "sector");
        if (!lex_valid_sector(sector)) {
            snprintf(error, 24, "%s", "BAD_ARG");
            return ST_BAD_ARG;
        }
    }
    if (lex_has(parsed, "min_power") &&
        !lex_parse_int(lex_get(parsed, "min_power"), 0, 9999, &minimum)) {
        snprintf(error, 24, "%s", "BAD_ARG");
        return ST_BAD_ARG;
    }
    if (lex_has(parsed, "sort")) {
        lex_lower(lex_get(parsed, "sort"), sort_key, sizeof sort_key);
    }
    if (lex_has(parsed, "order")) {
        lex_lower(lex_get(parsed, "order"), order, sizeof order);
    }
    if ((strcmp(sort_key, "id") != 0 && strcmp(sort_key, "power") != 0 &&
         strcmp(sort_key, "upkeep") != 0) ||
        (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0)) {
        snprintf(error, 24, "%s", "BAD_ARG");
        return ST_BAD_ARG;
    }
    if (lex_has(parsed, "limit") &&
        !lex_parse_int(lex_get(parsed, "limit"), 1, 1000, &limit)) {
        snprintf(error, 24, "%s", "BAD_ARG");
        return ST_BAD_ARG;
    }
    for (int index = 0; index < reg_count(reg); index += 1) {
        Unit *unit = reg_at(reg, index);
        if (kind[0] != '\0' && strcmp(unit->kind, kind) != 0) {
            continue;
        }
        if (status[0] != '\0' && strcmp(dom_posture_name(unit->status), status) != 0) {
            continue;
        }
        if (sector != NULL && strcmp(unit->sector, sector) != 0) {
            continue;
        }
        if (unit->power < minimum) {
            continue;
        }
        if (total < SELECT_MAX) {
            selected[total] = unit;
        }
        total += 1;
    }
    if (total > SELECT_MAX) {
        total = SELECT_MAX;
    }
    srch_sort(selected, total, sort_key, strcmp(order, "desc") == 0);
    if ((long long)total > limit) {
        total = (int)limit;
    }
    *count = total;
    return total == 0 ? ST_EMPTY : ST_OK;
}
