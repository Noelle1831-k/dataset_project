#include "common.h"

static const char *const SORT_KEYS[] = {
    "ID", "HP", "DAMAGE", "KILLS", "ARMOR", "SCORE"
};

bool srch_is_sort_key(const char *key) {
    for (size_t i = 0; i < sizeof(SORT_KEYS) / sizeof(SORT_KEYS[0]); ++i) {
        if (strcmp(key, SORT_KEYS[i]) == 0) {
            return true;
        }
    }
    return false;
}

int64_t srch_metric_value(const Unit *unit, const char *metric) {
    if (strcmp(metric, "HP") == 0) {
        return unit->hp;
    }
    if (strcmp(metric, "DAMAGE") == 0) {
        return unit->damage;
    }
    if (strcmp(metric, "KILLS") == 0) {
        return unit->kills;
    }
    if (strcmp(metric, "ARMOR") == 0) {
        return unit->armor;
    }
    if (strcmp(metric, "SCORE") == 0) {
        return dom_unit_score(unit);
    }
    return unit->damage;
}

bool srch_matches(const Unit *unit, const UnitFilter *filter) {
    if (filter->use_team && unit->team != filter->team) {
        return false;
    }
    if (filter->use_status && unit->status != filter->status) {
        return false;
    }
    if (filter->use_weapon && unit->weapon != filter->weapon) {
        return false;
    }
    if (filter->use_min_hp && unit->hp < filter->min_hp) {
        return false;
    }
    return true;
}

int srch_filter(const Unit *units, int count, const UnitFilter *filter,
                Unit *out, int capacity) {
    int kept = 0;
    for (int i = 0; i < count && kept < capacity; ++i) {
        if (srch_matches(&units[i], filter)) {
            out[kept] = units[i];
            kept += 1;
        }
    }
    return kept;
}

static int unit_order(const Unit *left, const Unit *right, const char *key,
                      bool descending) {
    int comparison;
    if (strcmp(key, "ID") == 0) {
        comparison = strcmp(left->callsign, right->callsign);
        return descending ? -comparison : comparison;
    }
    int64_t left_value = srch_metric_value(left, key);
    int64_t right_value = srch_metric_value(right, key);
    if (left_value != right_value) {
        if (descending) {
            return left_value > right_value ? -1 : 1;
        }
        return left_value < right_value ? -1 : 1;
    }
    return strcmp(left->callsign, right->callsign);
}

void srch_sort(Unit *units, int count, const char *key, bool descending) {
    for (int i = 1; i < count; ++i) {
        Unit pending = units[i];
        int position = i - 1;
        while (position >= 0
               && unit_order(&pending, &units[position], key, descending) < 0) {
            units[position + 1] = units[position];
            position -= 1;
        }
        units[position + 1] = pending;
    }
}

int srch_rank(const Unit *units, int count, const char *metric, int64_t limit,
              Unit *out, int capacity) {
    Unit ordered[MAX_UNITS];
    int copied = count > MAX_UNITS ? MAX_UNITS : count;
    memcpy(ordered, units, (size_t)copied * sizeof(Unit));
    const char *key = srch_is_sort_key(metric) ? metric : "DAMAGE";
    srch_sort(ordered, copied, key, true);
    int wanted = copied;
    if (limit < 0) {
        wanted = 0;
    } else if (limit < wanted) {
        wanted = (int)limit;
    }
    if (wanted > capacity) {
        wanted = capacity;
    }
    for (int i = 0; i < wanted; ++i) {
        out[i] = ordered[i];
    }
    return wanted;
}
