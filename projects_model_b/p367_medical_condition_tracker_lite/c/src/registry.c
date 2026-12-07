#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

Condition *reg_find(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

const Condition *reg_find_const(const Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_contains(const Registry *registry, const char *id) {
    return reg_find_const(registry, id) != NULL;
}

bool reg_insert(Registry *registry, const Condition *condition) {
    if (registry->count >= MAX_CONDITIONS) {
        return false;
    }
    dom_clone(condition, &registry->items[registry->count]);
    registry->count += 1;
    return true;
}

bool reg_replace(Registry *registry, const Condition *condition) {
    Condition *existing = reg_find(registry, condition->id);
    if (existing != NULL) {
        dom_clone(condition, existing);
        return true;
    }
    return reg_insert(registry, condition);
}

bool reg_remove(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) != 0) {
            continue;
        }
        int remaining = registry->count - index - 1;
        if (remaining > 0) {
            memmove(&registry->items[index], &registry->items[index + 1],
                    (size_t)remaining * sizeof(Condition));
        }
        registry->count -= 1;
        return true;
    }
    return false;
}

int reg_all_sorted(const Registry *registry, Condition **out) {
    for (int index = 0; index < registry->count; ++index) {
        out[index] = (Condition *)&registry->items[index];
    }
    for (int index = 1; index < registry->count; ++index) {
        Condition *key = out[index];
        int position = index - 1;
        while (position >= 0 && strcmp(out[position]->id, key->id) > 0) {
            out[position + 1] = out[position];
            position -= 1;
        }
        out[position + 1] = key;
    }
    return registry->count;
}

Totals reg_totals(const Registry *registry) {
    Totals result;
    memset(&result, 0, sizeof(result));
    for (int index = 0; index < registry->count; ++index) {
        const Condition *record = &registry->items[index];
        const char *band = dom_band(record->severity);
        result.count += 1;
        result.logs += record->symptom_count;
        result.minutes += dom_symptom_minutes_sum(record);
        result.severity_sum += record->severity;
        if (strcmp(band, "HIGH") == 0) {
            result.high += 1;
        } else if (strcmp(band, "MODERATE") == 0) {
            result.moderate += 1;
        } else {
            result.low += 1;
        }
    }
    return result;
}
