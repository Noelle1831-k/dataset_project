#include "common.h"

StatusCode srch_field_value(const Sniper *sniper, const char *field, int *out) {
    if (strcmp(field, "skill") == 0) *out = sniper->skill;
    else if (strcmp(field, "stealth") == 0) *out = sniper->stealth;
    else if (strcmp(field, "cleared") == 0) *out = sniper->cleared;
    else return ST_RANGE;
    return ST_OK;
}

static bool comes_before(const Sniper *left, const Sniper *right, const char *field,
                         bool descending) {
    int left_value = 0;
    int right_value = 0;
    srch_field_value(left, field, &left_value);
    srch_field_value(right, field, &right_value);
    if (left_value != right_value) {
        return descending ? left_value > right_value : left_value < right_value;
    }
    return strcmp(left->id, right->id) < 0;
}

static void stable_sort(Sniper *items, int count, const char *field, bool descending) {
    for (int index = 1; index < count; ++index) {
        Sniper key = items[index];
        int prior = index - 1;
        while (prior >= 0 && comes_before(&key, &items[prior], field, descending)) {
            items[prior + 1] = items[prior];
            prior--;
        }
        items[prior + 1] = key;
    }
}

StatusCode srch_select(const Registry *registry, const char *field, int low, int high,
                       bool descending, int limit, Selection *out) {
    int probe = 0;
    if (srch_field_value(&registry->snipers[0], field, &probe) != ST_OK &&
        registry->sniper_count > 0) {
        return ST_RANGE;
    }
    out->total = 0;
    out->count = 0;
    for (int index = 0; index < registry->sniper_count; ++index) {
        int value = 0;
        if (srch_field_value(&registry->snipers[index], field, &value) != ST_OK) return ST_RANGE;
        if (value >= low && value <= high) {
            out->items[out->total] = registry->snipers[index];
            out->total++;
        }
    }
    stable_sort(out->items, out->total, field, descending);
    out->count = out->total < limit ? out->total : limit;
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *registry, const char *field, int limit,
                            Selection *out) {
    int probe = 0;
    if (srch_field_value(&registry->snipers[0], field, &probe) != ST_OK &&
        registry->sniper_count > 0) {
        return ST_RANGE;
    }
    for (int index = 0; index < registry->sniper_count; ++index) {
        out->items[index] = registry->snipers[index];
    }
    out->total = registry->sniper_count;
    stable_sort(out->items, out->total, field, true);
    out->count = out->total < limit ? out->total : limit;
    return ST_OK;
}
