#include "common.h"

void reg_init(Registry *registry) {
    registry->plans = NULL;
    registry->count = 0;
    registry->capacity = 0;
    registry->next_sequence = 1;
}

void reg_free(Registry *registry) {
    for (size_t index = 0; index < registry->count; index++) {
        dom_plan_free(&registry->plans[index]);
    }
    free(registry->plans);
    registry->plans = NULL;
    registry->count = 0;
    registry->capacity = 0;
    registry->next_sequence = 1;
}

Plan *reg_find(Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->plans[index].id, id) == 0) return &registry->plans[index];
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, const char *id, int64_t income, int64_t goal) {
    if (reg_find(registry, id) != NULL) return ST_DUP;
    if (registry->count == registry->capacity) {
        size_t capacity = registry->capacity == 0 ? 4 : registry->capacity * 2;
        Plan *grown = realloc(registry->plans, capacity * sizeof(Plan));
        if (grown == NULL) exit(1);
        registry->plans = grown;
        registry->capacity = capacity;
    }
    dom_plan_init(&registry->plans[registry->count], id, income, goal);
    registry->count++;
    return ST_OK;
}

bool reg_remove(Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->plans[index].id, id) == 0) {
            dom_plan_free(&registry->plans[index]);
            if (index + 1 < registry->count) {
                memmove(&registry->plans[index], &registry->plans[index + 1],
                        (registry->count - index - 1) * sizeof(Plan));
            }
            registry->count--;
            return true;
        }
    }
    return false;
}

void reg_snapshot(const Registry *registry, Registry *out) {
    reg_init(out);
    out->next_sequence = registry->next_sequence;
    if (registry->count == 0) return;
    out->plans = malloc(registry->count * sizeof(Plan));
    if (out->plans == NULL) exit(1);
    out->capacity = registry->count;
    for (size_t index = 0; index < registry->count; index++) {
        dom_plan_clone(&registry->plans[index], &out->plans[index]);
        out->count++;
    }
}

void reg_restore(Registry *registry, const Registry *snapshot) {
    Registry copy;
    reg_snapshot(snapshot, &copy);
    reg_free(registry);
    *registry = copy;
}

int64_t reg_take_sequence(Registry *registry) {
    int64_t current = registry->next_sequence;
    registry->next_sequence++;
    return current;
}

size_t reg_record_count(const Registry *registry) {
    size_t total = 0;
    for (size_t index = 0; index < registry->count; index++) {
        total += registry->plans[index].record_count;
    }
    return total;
}
