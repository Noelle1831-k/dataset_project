#include "common.h"

enum SortField {
    SORT_ID = 0,
    SORT_OWNER,
    SORT_TERRAIN,
    SORT_INCOME,
    SORT_TROOPS,
    SORT_DEFENSE,
    SORT_FORT,
    SORT_DEVELOP,
    SORT_GOLD
};

static int g_sort_field = SORT_ID;
static int g_sort_desc = 0;

static int sort_field_index(const char *name, bool *valid) {
    *valid = true;
    if (strcmp(name, "id") == 0) return SORT_ID;
    if (strcmp(name, "owner") == 0) return SORT_OWNER;
    if (strcmp(name, "terrain") == 0) return SORT_TERRAIN;
    if (strcmp(name, "income") == 0) return SORT_INCOME;
    if (strcmp(name, "troops") == 0) return SORT_TROOPS;
    if (strcmp(name, "defense") == 0) return SORT_DEFENSE;
    if (strcmp(name, "fort") == 0) return SORT_FORT;
    if (strcmp(name, "develop") == 0) return SORT_DEVELOP;
    if (strcmp(name, "gold") == 0) return SORT_GOLD;
    *valid = false;
    return SORT_ID;
}

static int64_t numeric_field(const Territory *territory, int field) {
    switch (field) {
        case SORT_INCOME: return territory->income;
        case SORT_TROOPS: return territory->troops;
        case SORT_DEFENSE: return territory->defense;
        case SORT_FORT: return territory->fort;
        case SORT_DEVELOP: return territory->develop;
        case SORT_GOLD: return territory->gold;
        default: return 0;
    }
}

static int cmp_territory(const void *left_ptr, const void *right_ptr) {
    const Territory *left = (const Territory *)left_ptr;
    const Territory *right = (const Territory *)right_ptr;
    int order = 0;
    if (g_sort_field == SORT_ID) {
        order = strcmp(left->id, right->id);
    } else if (g_sort_field == SORT_OWNER) {
        order = strcmp(left->owner, right->owner);
    } else if (g_sort_field == SORT_TERRAIN) {
        order = strcmp(dom_terrain_name(left->terrain),
                       dom_terrain_name(right->terrain));
    } else {
        int64_t left_value = numeric_field(left, g_sort_field);
        int64_t right_value = numeric_field(right, g_sort_field);
        order = left_value < right_value ? -1 : (left_value > right_value);
    }
    if (g_sort_desc) {
        order = -order;
    }
    if (order != 0) {
        return order < 0 ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

static int cmp_score(const void *left_ptr, const void *right_ptr) {
    const OwnerScore *left = (const OwnerScore *)left_ptr;
    const OwnerScore *right = (const OwnerScore *)right_ptr;
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    if (left->total.troops != right->total.troops) {
        return left->total.troops > right->total.troops ? -1 : 1;
    }
    return strcmp(left->total.owner, right->total.owner);
}

StatusCode srch_filter(const Registry *registry, const ParsedLine *line,
                       Territory *rows, int *out_count) {
    static const char *const allowed[] = {
        "mode", "owner", "terrain", "min_income", "max_income", "min_troops",
        "max_troops", "sort", "dir", "limit"
    };
    char owner_filter[ID_CAP] = "";
    int terrain_filter = -1;
    int64_t min_income;
    int64_t max_income;
    int64_t min_troops;
    int64_t max_troops;
    int64_t limit;
    int index;
    int dir_index;
    StatusCode status = lex_allow_only(line, allowed, 10);
    if (status != ST_OK) {
        return status;
    }
    index = lex_find_arg(line, "owner");
    if (index >= 0) {
        status = lex_text_arg(line, "owner", owner_filter, sizeof(owner_filter));
        if (status != ST_OK) {
            return status;
        }
    }
    index = lex_find_arg(line, "terrain");
    if (index >= 0) {
        terrain_filter = dom_terrain_index(line->args[index].value);
        if (terrain_filter < 0) {
            return ST_BAD_ARG;
        }
    }
    status = lex_optional_int(line, "min_income", -1, 0, MAX_INCOME,
                              &min_income);
    if (status != ST_OK) return status;
    status = lex_optional_int(line, "max_income", -1, 0, MAX_INCOME,
                              &max_income);
    if (status != ST_OK) return status;
    status = lex_optional_int(line, "min_troops", -1, 0, MAX_TROOPS,
                              &min_troops);
    if (status != ST_OK) return status;
    status = lex_optional_int(line, "max_troops", -1, 0, MAX_TROOPS,
                              &max_troops);
    if (status != ST_OK) return status;
    g_sort_field = SORT_ID;
    index = lex_find_arg(line, "sort");
    if (index >= 0) {
        bool valid;
        g_sort_field = sort_field_index(line->args[index].value, &valid);
        if (!valid) {
            return ST_BAD_ARG;
        }
    }
    g_sort_desc = 0;
    index = lex_find_arg(line, "dir");
    if (index >= 0) {
        if (strcmp(line->args[index].value, "asc") == 0) {
            g_sort_desc = 0;
        } else if (strcmp(line->args[index].value, "desc") == 0) {
            g_sort_desc = 1;
        } else {
            return ST_BAD_ARG;
        }
    }
    status = lex_optional_int(line, "limit", 1000, 0, 1000, &limit);
    if (status != ST_OK) return status;
    dir_index = 0;
    for (int item = 0; item < registry->count; ++item) {
        const Territory *territory = &registry->items[item];
        if (owner_filter[0] != '\0'
            && strcmp(territory->owner, owner_filter) != 0) {
            continue;
        }
        if (terrain_filter >= 0 && territory->terrain != terrain_filter) {
            continue;
        }
        if (min_income >= 0 && territory->income < min_income) continue;
        if (max_income >= 0 && territory->income > max_income) continue;
        if (min_troops >= 0 && territory->troops < min_troops) continue;
        if (max_troops >= 0 && territory->troops > max_troops) continue;
        rows[dir_index] = *territory;
        dir_index += 1;
    }
    qsort(rows, (size_t)dir_index, sizeof(Territory), cmp_territory);
    if (dir_index > (int)limit) {
        dir_index = (int)limit;
    }
    *out_count = dir_index;
    return ST_OK;
}

StatusCode srch_leaderboard(const OwnerTotal *totals, int total_count,
                            const ParsedLine *line, OwnerScore *rows,
                            int *out_count) {
    static const char *const allowed[] = {"mode", "k"};
    int64_t k;
    StatusCode status = lex_allow_only(line, allowed, 2);
    if (status != ST_OK) {
        return status;
    }
    status = lex_optional_int(line, "k", 1000, 1, 1000, &k);
    if (status != ST_OK) {
        return status;
    }
    for (int index = 0; index < total_count; ++index) {
        rows[index].total = totals[index];
        rows[index].score = totals[index].income * 10
            + totals[index].troops * 3 + totals[index].defense * 2
            + totals[index].fort * 100 + totals[index].develop * 150;
    }
    qsort(rows, (size_t)total_count, sizeof(OwnerScore), cmp_score);
    *out_count = total_count > (int)k ? (int)k : total_count;
    return ST_OK;
}
