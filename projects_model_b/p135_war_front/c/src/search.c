#include "common.h"

static int key_index(const char *key) {
    static const char *const NAMES[6] = {
        "kind", "front", "status", "id", "min_power", "max_power"
    };
    for (int i = 0; i < 6; i++) {
        if (strcmp(NAMES[i], key) == 0) {
            return i;
        }
    }
    return -1;
}

const char *srch_criteria(const TokenList *list, int start, Criteria *crit) {
    memset(crit, 0, sizeof *crit);
    unsigned seen = 0;
    const char *err = NULL;
    for (int i = start; i < list->count; i++) {
        const char *token = list->items[i];
        const char *eq = strchr(token, '=');
        if (eq == NULL || eq == token || eq[1] == '\0') {
            return "BAD_FILTER";
        }
        char key[32];
        size_t key_len = (size_t)(eq - token);
        if (key_len >= sizeof key) {
            return "BAD_FILTER";
        }
        memcpy(key, token, key_len);
        key[key_len] = '\0';
        int idx = key_index(key);
        if (idx < 0) {
            return "BAD_FILTER";
        }
        unsigned bit = 1u << (unsigned)idx;
        if ((seen & bit) != 0) {
            return "BAD_FILTER";
        }
        seen |= bit;
        const char *value = eq + 1;
        if (idx == 0) {
            crit->has_kind = true;
            if (!lex_kind(value, crit->kind, sizeof crit->kind, &err)) {
                return err;
            }
        } else if (idx == 1) {
            crit->has_front = true;
            if (!lex_front(value, crit->front, sizeof crit->front, &err)) {
                return err;
            }
        } else if (idx == 2) {
            if (!dom_valid_status(value)) {
                return "BAD_FILTER";
            }
            crit->has_status = true;
            snprintf(crit->status, sizeof crit->status, "%s", value);
        } else if (idx == 3) {
            crit->has_id = true;
            if (!lex_id(value, crit->id, sizeof crit->id, &err)) {
                return err;
            }
        } else if (idx == 4) {
            crit->has_min = true;
            if (!lex_uint(value, 0, 20000, &crit->min_power, &err)) {
                return err;
            }
        } else {
            crit->has_max = true;
            if (!lex_uint(value, 0, 20000, &crit->max_power, &err)) {
                return err;
            }
        }
    }
    if (crit->has_min && crit->has_max && crit->min_power > crit->max_power) {
        return "BAD_FILTER";
    }
    return NULL;
}

bool srch_matches(const Unit *unit, const Criteria *crit) {
    if (crit->has_id && strcmp(unit->uid, crit->id) != 0) {
        return false;
    }
    if (crit->has_kind && strcmp(unit->kind, crit->kind) != 0) {
        return false;
    }
    if (crit->has_status && strcmp(unit->status, crit->status) != 0) {
        return false;
    }
    if (crit->has_front && strcmp(unit->front, crit->front) != 0) {
        return false;
    }
    int64_t power = dom_power(unit);
    if (crit->has_min && power < crit->min_power) {
        return false;
    }
    if (crit->has_max && power > crit->max_power) {
        return false;
    }
    return true;
}

static int compare_units(const void *left, const void *right) {
    const Unit *a = (const Unit *)left;
    const Unit *b = (const Unit *)right;
    int64_t pa = dom_power(a);
    int64_t pb = dom_power(b);
    if (pa != pb) {
        return pa > pb ? -1 : 1;
    }
    return strcmp(a->uid, b->uid);
}

int srch_filter(const Registry *reg, const Criteria *crit, Unit *rows,
                int max_rows) {
    int count = 0;
    for (int64_t i = 0; i < reg->count && count < max_rows; i++) {
        if (srch_matches(&reg->units[i], crit)) {
            rows[count] = reg->units[i];
            count++;
        }
    }
    qsort(rows, (size_t)count, sizeof(Unit), compare_units);
    return count;
}

int srch_top(const Registry *reg, int64_t count, Unit *rows, int max_rows) {
    int found = 0;
    for (int64_t i = 0; i < reg->count && found < max_rows; i++) {
        if (dom_is_live(&reg->units[i])) {
            rows[found] = reg->units[i];
            found++;
        }
    }
    qsort(rows, (size_t)found, sizeof(Unit), compare_units);
    if (count < (int64_t)found) {
        return (int)count;
    }
    return found;
}
