#include "common.h"

static const char *const FILTER_KEYS[] = {
    "region", "rep", "status", "min_potential", "max_potential",
    "min_score", "max_score", "sort", "order", "limit"
};

static bool key_allowed(const char *key) {
    for (size_t index = 0; index < sizeof(FILTER_KEYS) / sizeof(FILTER_KEYS[0]); index++) {
        if (strcmp(key, FILTER_KEYS[index]) == 0) {
            return true;
        }
    }
    return false;
}

bool srch_parse_filter(char **tokens, int count, FilterSpec *spec) {
    memset(spec, 0, sizeof(*spec));
    snprintf(spec->status, sizeof(spec->status), "%s", "active");
    snprintf(spec->sort, sizeof(spec->sort), "%s", "id");
    snprintf(spec->order, sizeof(spec->order), "%s", "asc");
    char *seen[16];
    int seen_count = 0;
    for (int index = 0; index < count; index++) {
        char *key = NULL;
        char *value = NULL;
        if (!lex_parse_kv(tokens[index], &key, &value) || !key_allowed(key)) {
            return false;
        }
        for (int prior = 0; prior < seen_count; prior++) {
            if (strcmp(seen[prior], key) == 0) {
                return false;
            }
        }
        if (seen_count >= 16) {
            return false;
        }
        seen[seen_count++] = key;
        if (strcmp(key, "region") == 0) {
            if (!lex_normalize_region(value, spec->region, sizeof(spec->region))) {
                return false;
            }
            spec->has_region = true;
        } else if (strcmp(key, "rep") == 0) {
            if (!lex_valid_ident(value)) {
                return false;
            }
            snprintf(spec->rep, sizeof(spec->rep), "%s", value);
            spec->has_rep = true;
        } else if (strcmp(key, "status") == 0) {
            const char *allowed[] = {"active", "inactive", "all"};
            if (!lex_parse_enum(value, allowed, 3, spec->status, sizeof(spec->status))) {
                return false;
            }
        } else if (strcmp(key, "sort") == 0) {
            const char *allowed[] = {"id", "potential", "target", "actual", "score"};
            if (!lex_parse_enum(value, allowed, 5, spec->sort, sizeof(spec->sort))) {
                return false;
            }
        } else if (strcmp(key, "order") == 0) {
            const char *allowed[] = {"asc", "desc"};
            if (!lex_parse_enum(value, allowed, 2, spec->order, sizeof(spec->order))) {
                return false;
            }
        } else {
            int64_t number = 0;
            if (!lex_parse_uint(value, &number) ||
                (strcmp(key, "limit") == 0 && number > 200)) {
                return false;
            }
            if (strcmp(key, "min_potential") == 0) {
                spec->min_potential = number;
                spec->has_min_potential = true;
            } else if (strcmp(key, "max_potential") == 0) {
                spec->max_potential = number;
                spec->has_max_potential = true;
            } else if (strcmp(key, "min_score") == 0) {
                spec->min_score = number;
                spec->has_min_score = true;
            } else if (strcmp(key, "max_score") == 0) {
                spec->max_score = number;
                spec->has_max_score = true;
            } else {
                spec->limit = (int)number;
            }
        }
    }
    if (spec->has_min_potential && spec->has_max_potential &&
        spec->min_potential > spec->max_potential) {
        return false;
    }
    if (spec->has_min_score && spec->has_max_score &&
        spec->min_score > spec->max_score) {
        return false;
    }
    return true;
}

bool srch_matches(const Territory *territory, const FilterSpec *spec) {
    int64_t score = dom_score(territory);
    if (spec->has_region && strcmp(territory->region, spec->region) != 0) {
        return false;
    }
    if (spec->has_rep && strcmp(territory->rep_id, spec->rep) != 0) {
        return false;
    }
    if (strcmp(spec->status, "all") != 0 &&
        strcmp(territory->status, spec->status) != 0) {
        return false;
    }
    if (spec->has_min_potential && territory->potential < spec->min_potential) {
        return false;
    }
    if (spec->has_max_potential && territory->potential > spec->max_potential) {
        return false;
    }
    if (spec->has_min_score && score < spec->min_score) {
        return false;
    }
    if (spec->has_max_score && score > spec->max_score) {
        return false;
    }
    return true;
}

static int g_sort_kind;
static bool g_sort_desc;

static int64_t primary_value(const Territory *territory) {
    if (g_sort_kind == 1) {
        return territory->potential;
    }
    if (g_sort_kind == 2) {
        return territory->target;
    }
    if (g_sort_kind == 3) {
        return territory->actual;
    }
    return dom_score(territory);
}

static int compare_territory(const void *left_ptr, const void *right_ptr) {
    const Territory *left = (const Territory *)left_ptr;
    const Territory *right = (const Territory *)right_ptr;
    int ids = strcmp(left->territory_id, right->territory_id);
    if (g_sort_kind == 0) {
        return g_sort_desc ? -ids : ids;
    }
    int64_t left_value = primary_value(left);
    int64_t right_value = primary_value(right);
    if (left_value != right_value) {
        if (g_sort_desc) {
            return left_value < right_value ? 1 : -1;
        }
        return left_value < right_value ? -1 : 1;
    }
    return ids;
}

int srch_select(const Territory *all, int count, const FilterSpec *spec,
                Territory *out, int cap) {
    int chosen = 0;
    for (int index = 0; index < count && chosen < cap; index++) {
        if (srch_matches(&all[index], spec)) {
            out[chosen++] = all[index];
        }
    }
    if (strcmp(spec->sort, "id") == 0) {
        g_sort_kind = 0;
    } else if (strcmp(spec->sort, "potential") == 0) {
        g_sort_kind = 1;
    } else if (strcmp(spec->sort, "target") == 0) {
        g_sort_kind = 2;
    } else if (strcmp(spec->sort, "actual") == 0) {
        g_sort_kind = 3;
    } else {
        g_sort_kind = 4;
    }
    g_sort_desc = strcmp(spec->order, "desc") == 0;
    qsort(out, (size_t)chosen, sizeof(Territory), compare_territory);
    if (spec->limit > 0 && chosen > spec->limit) {
        chosen = spec->limit;
    }
    return chosen;
}
