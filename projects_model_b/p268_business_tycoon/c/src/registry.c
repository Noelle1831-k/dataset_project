#include "common.h"

void reg_init(Registry *registry, State *state) {
    registry->state = state;
}

Employee *reg_find(Registry *registry, const char *id) {
    for (int index = 0; index < registry->state->staff_count; ++index) {
        if (strcmp(registry->state->staff[index].id, id) == 0) {
            return &registry->state->staff[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const Employee *employee) {
    State *state = registry->state;
    if (state->staff_count >= STAFF_LIMIT || reg_find(registry, employee->id) != NULL) {
        return false;
    }
    state->staff[state->staff_count] = *employee;
    ++state->staff_count;
    return true;
}

bool reg_remove(Registry *registry, const char *id, Employee *removed) {
    State *state = registry->state;
    for (int index = 0; index < state->staff_count; ++index) {
        if (strcmp(state->staff[index].id, id) == 0) {
            if (removed != NULL) {
                *removed = state->staff[index];
            }
            for (int next = index + 1; next < state->staff_count; ++next) {
                state->staff[next - 1] = state->staff[next];
            }
            --state->staff_count;
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *registry) {
    return registry->state->staff_count;
}

int64_t reg_payroll(const Registry *registry) {
    int64_t total = 0;
    for (int index = 0; index < registry->state->staff_count; ++index) {
        total += registry->state->staff[index].salary;
    }
    return total;
}

int reg_role_count(const Registry *registry, const char *role_name) {
    int total = 0;
    for (int index = 0; index < registry->state->staff_count; ++index) {
        if (strcmp(dom_role_name(registry->state->staff[index].role), role_name) == 0) {
            ++total;
        }
    }
    return total;
}

static int compare_ids(const void *left, const void *right) {
    const Employee *a = (const Employee *)left;
    const Employee *b = (const Employee *)right;
    return strcmp(a->id, b->id);
}

int reg_collect(const Registry *registry, Employee *out) {
    int count = registry->state->staff_count;
    for (int index = 0; index < count; ++index) {
        out[index] = registry->state->staff[index];
    }
    qsort(out, (size_t)count, sizeof(Employee), compare_ids);
    return count;
}
