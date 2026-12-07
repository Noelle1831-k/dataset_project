#include "common.h"

void reg_init(Registry *registry)
{
    registry->items = NULL;
    registry->len = 0;
    registry->cap = 0;
}

void reg_free(Registry *registry)
{
    free(registry->items);
    reg_init(registry);
}

static bool reserve(Registry *registry, int needed)
{
    Task *grown;
    int capacity;
    if (needed <= registry->cap) {
        return true;
    }
    capacity = registry->cap == 0 ? 16 : registry->cap * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    grown = (Task *)realloc(registry->items, (size_t)capacity * sizeof(Task));
    if (grown == NULL) {
        return false;
    }
    registry->items = grown;
    registry->cap = capacity;
    return true;
}

Task *reg_get(Registry *registry, const char *id)
{
    int index;
    for (index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

const Task *reg_get_const(const Registry *registry, const char *id)
{
    int index;
    for (index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const Task *task)
{
    if (reg_get(registry, task->id) != NULL || !reserve(registry, registry->len + 1)) {
        return false;
    }
    registry->items[registry->len] = *task;
    registry->len++;
    return true;
}

int reg_count_status(const Registry *registry, const char *status)
{
    int count = 0;
    int index;
    for (index = 0; index < registry->len; ++index) {
        if (strcmp(dom_status(registry->items[index].progress), status) == 0) {
            ++count;
        }
    }
    return count;
}

bool reg_snapshot(const Registry *registry, State *state)
{
    int index;
    state->items = NULL;
    state->len = 0;
    state->cap = 0;
    if (registry->len == 0) {
        return true;
    }
    state->items = (TaskSnapshot *)malloc((size_t)registry->len * sizeof(TaskSnapshot));
    if (state->items == NULL) {
        return false;
    }
    for (index = 0; index < registry->len; ++index) {
        const Task *source = &registry->items[index];
        TaskSnapshot *saved = &state->items[index];
        strcpy(saved->id, source->id);
        strcpy(saved->owner, source->owner);
        saved->priority = source->priority;
        saved->effort = source->effort;
        saved->due = source->due;
        saved->progress = source->progress;
    }
    state->len = registry->len;
    state->cap = registry->len;
    return true;
}

void state_free(State *state)
{
    free(state->items);
    state->items = NULL;
    state->len = 0;
    state->cap = 0;
}

void reg_restore(Registry *registry, const State *state)
{
    int index;
    reg_free(registry);
    if (!reserve(registry, state->len)) {
        return;
    }
    for (index = 0; index < state->len; ++index) {
        const TaskSnapshot *saved = &state->items[index];
        Task task;
        strcpy(task.id, saved->id);
        strcpy(task.owner, saved->owner);
        task.priority = saved->priority;
        task.effort = saved->effort;
        task.due = saved->due;
        task.progress = saved->progress;
        registry->items[registry->len] = task;
        registry->len++;
    }
}
