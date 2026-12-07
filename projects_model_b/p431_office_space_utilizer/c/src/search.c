#include "common.h"

static int compare_by_id(const void *left, const void *right) {
    const Workspace *a = (const Workspace *)left;
    const Workspace *b = (const Workspace *)right;
    return strcmp(a->wid, b->wid);
}

static int compare_rank(const void *left, const void *right) {
    const Workspace *a = (const Workspace *)left;
    const Workspace *b = (const Workspace *)right;
    int64_t util_a = dom_utilization_bps(a);
    int64_t util_b = dom_utilization_bps(b);
    if (util_a != util_b) {
        return util_a > util_b ? -1 : 1;
    }
    if (a->occupied != b->occupied) {
        return a->occupied > b->occupied ? -1 : 1;
    }
    return strcmp(a->wid, b->wid);
}

static bool matches(const Workspace *workspace, const FilterCriteria *criteria) {
    if (criteria->has_zone && strcmp(workspace->zone, criteria->zone) != 0) {
        return false;
    }
    int64_t util = dom_utilization_bps(workspace);
    if (criteria->has_min_util && util < criteria->min_util) {
        return false;
    }
    if (criteria->has_max_util && util > criteria->max_util) {
        return false;
    }
    if (criteria->has_min_seats && workspace->seats < criteria->min_seats) {
        return false;
    }
    if (criteria->has_max_seats && workspace->seats > criteria->max_seats) {
        return false;
    }
    return true;
}

void srch_init_criteria(FilterCriteria *criteria) {
    memset(criteria, 0, sizeof(*criteria));
}

StatusCode srch_validate(const KeyValue *fields, int count, FilterCriteria *criteria) {
    for (int index = 0; index < count; index++) {
        const char *key = fields[index].key;
        const char *value = fields[index].value;
        int64_t parsed = 0;
        if (strcmp(key, "zone") == 0) {
            if (lex_valid_identifier(value) != ST_OK) {
                return ST_BAD_ID;
            }
            criteria->has_zone = true;
            snprintf(criteria->zone, sizeof(criteria->zone), "%s", value);
        } else if (strcmp(key, "min_util") == 0 || strcmp(key, "max_util") == 0) {
            if (lex_parse_int(value, 0, 10000, &parsed) != ST_OK) {
                return ST_BAD_INT;
            }
            if (strncmp(key, "min", 3) == 0) {
                criteria->has_min_util = true;
                criteria->min_util = parsed;
            } else {
                criteria->has_max_util = true;
                criteria->max_util = parsed;
            }
        } else if (strcmp(key, "min_seats") == 0 || strcmp(key, "max_seats") == 0) {
            if (lex_parse_int(value, 1, 1000, &parsed) != ST_OK) {
                return ST_BAD_INT;
            }
            if (strncmp(key, "min", 3) == 0) {
                criteria->has_min_seats = true;
                criteria->min_seats = parsed;
            } else {
                criteria->has_max_seats = true;
                criteria->max_seats = parsed;
            }
        } else {
            return ST_BAD_FIELD;
        }
    }
    if (criteria->has_min_util && criteria->has_max_util &&
        criteria->min_util > criteria->max_util) {
        return ST_BAD_INT;
    }
    if (criteria->has_min_seats && criteria->has_max_seats &&
        criteria->min_seats > criteria->max_seats) {
        return ST_BAD_INT;
    }
    return ST_OK;
}

int srch_filter(const Workspace *records, int count, const FilterCriteria *criteria,
                Workspace *out, int capacity) {
    int used = 0;
    for (int index = 0; index < count && used < capacity; index++) {
        if (matches(&records[index], criteria)) {
            out[used++] = records[index];
        }
    }
    qsort(out, (size_t)used, sizeof(Workspace), compare_by_id);
    return used;
}

int srch_leaderboard(const Workspace *records, int count, int limit,
                     Workspace *out, int capacity) {
    int copied = count < capacity ? count : capacity;
    for (int index = 0; index < copied; index++) {
        out[index] = records[index];
    }
    qsort(out, (size_t)copied, sizeof(Workspace), compare_rank);
    return copied < limit ? copied : limit;
}
