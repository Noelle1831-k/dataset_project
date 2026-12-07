#include "common.h"

static int grow_dishes(DishVec *vec, size_t needed) {
    if (needed <= vec->cap) return 1;
    size_t next = vec->cap == 0 ? 8 : vec->cap * 2;
    while (next < needed) next *= 2;
    Dish *rows = (Dish *)realloc(vec->rows, next * sizeof(Dish));
    if (rows == NULL) return 0;
    vec->rows = rows;
    vec->cap = next;
    return 1;
}

static int grow_plans(PlanVec *vec, size_t needed) {
    if (needed <= vec->cap) return 1;
    size_t next = vec->cap == 0 ? 4 : vec->cap * 2;
    while (next < needed) next *= 2;
    Plan *rows = (Plan *)realloc(vec->rows, next * sizeof(Plan));
    if (rows == NULL) return 0;
    vec->rows = rows;
    vec->cap = next;
    return 1;
}

static size_t dish_position(const Registry *reg, const char *id, bool *found) {
    size_t low = 0;
    size_t high = reg->dishes.count;
    while (low < high) {
        size_t mid = low + (high - low) / 2;
        int order = strcmp(reg->dishes.rows[mid].id, id);
        if (order < 0) low = mid + 1;
        else high = mid;
    }
    *found = low < reg->dishes.count && strcmp(reg->dishes.rows[low].id, id) == 0;
    return low;
}

int reg_add(Registry *reg, const Dish *dish) {
    bool found = false;
    size_t pos = dish_position(reg, dish->id, &found);
    if (found) return 0;
    if (!grow_dishes(&reg->dishes, reg->dishes.count + 1)) return 0;
    memmove(&reg->dishes.rows[pos + 1], &reg->dishes.rows[pos],
            (reg->dishes.count - pos) * sizeof(Dish));
    reg->dishes.rows[pos] = *dish;
    ++reg->dishes.count;
    ++reg->mutations;
    return 1;
}

Dish *reg_find(Registry *reg, const char *id) {
    bool found = false;
    size_t pos = dish_position(reg, id, &found);
    return found ? &reg->dishes.rows[pos] : NULL;
}

int reg_remove(Registry *reg, const char *id) {
    bool found = false;
    size_t pos = dish_position(reg, id, &found);
    if (!found) return 0;
    memmove(&reg->dishes.rows[pos], &reg->dishes.rows[pos + 1],
            (reg->dishes.count - pos - 1) * sizeof(Dish));
    --reg->dishes.count;
    ++reg->mutations;
    return 1;
}

int reg_set_plan(Registry *reg, const Plan *plan) {
    size_t pos = 0;
    while (pos < reg->plans.count && strcmp(reg->plans.rows[pos].user, plan->user) < 0) {
        ++pos;
    }
    if (pos < reg->plans.count && strcmp(reg->plans.rows[pos].user, plan->user) == 0) {
        reg->plans.rows[pos] = *plan;
    } else {
        if (!grow_plans(&reg->plans, reg->plans.count + 1)) return 0;
        memmove(&reg->plans.rows[pos + 1], &reg->plans.rows[pos],
                (reg->plans.count - pos) * sizeof(Plan));
        reg->plans.rows[pos] = *plan;
        ++reg->plans.count;
    }
    ++reg->mutations;
    return 1;
}

size_t reg_dish_count(const Registry *reg) { return reg->dishes.count; }
size_t reg_plan_count(const Registry *reg) { return reg->plans.count; }
void reg_note_command(Registry *reg) { ++reg->commands; }
void reg_note_mutation(Registry *reg) { ++reg->mutations; }

int reg_capture(const Registry *reg, Snapshot *out) {
    Dish *dishes = NULL;
    Plan *plans = NULL;
    if (reg->dishes.count > 0) {
        dishes = (Dish *)malloc(reg->dishes.count * sizeof(Dish));
        if (dishes == NULL) return 0;
        memcpy(dishes, reg->dishes.rows, reg->dishes.count * sizeof(Dish));
    }
    if (reg->plans.count > 0) {
        plans = (Plan *)malloc(reg->plans.count * sizeof(Plan));
        if (plans == NULL) {
            free(dishes);
            return 0;
        }
        memcpy(plans, reg->plans.rows, reg->plans.count * sizeof(Plan));
    }
    out->dishes = dishes;
    out->dish_count = reg->dishes.count;
    out->plans = plans;
    out->plan_count = reg->plans.count;
    return 1;
}

void reg_restore(Registry *reg, const Snapshot *snapshot) {
    Dish *dishes = NULL;
    Plan *plans = NULL;
    if (snapshot->dish_count > 0) {
        dishes = (Dish *)malloc(snapshot->dish_count * sizeof(Dish));
        if (dishes != NULL) {
            memcpy(dishes, snapshot->dishes, snapshot->dish_count * sizeof(Dish));
        }
    }
    if (snapshot->plan_count > 0) {
        plans = (Plan *)malloc(snapshot->plan_count * sizeof(Plan));
        if (plans != NULL) {
            memcpy(plans, snapshot->plans, snapshot->plan_count * sizeof(Plan));
        }
    }
    free(reg->dishes.rows);
    free(reg->plans.rows);
    reg->dishes.rows = dishes;
    reg->dishes.count = dishes == NULL ? 0 : snapshot->dish_count;
    reg->dishes.cap = reg->dishes.count;
    reg->plans.rows = plans;
    reg->plans.count = plans == NULL ? 0 : snapshot->plan_count;
    reg->plans.cap = reg->plans.count;
}

void reg_free(Registry *reg) {
    free(reg->dishes.rows);
    free(reg->plans.rows);
    memset(reg, 0, sizeof(*reg));
}
