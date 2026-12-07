#include "app.h"

State *create_state(void) {
    State *state = (State *)calloc(1, sizeof(State));
    if (state == NULL) {
        return NULL;
    }
    state->tasks = (Task *)calloc(CAPACITY, sizeof(Task));
    if (state->tasks == NULL) {
        free(state);
        return NULL;
    }
    state->count = 0;
    state->history_count = 0;
    state->last_start = 0;
    state->last_end = 0;
    state->last_used = 0;
    state->has_plan = false;
    return state;
}

void destroy_state(State *state) {
    if (state == NULL) {
        return;
    }
    for (int index = 0; index < state->history_count; index += 1) {
        free(state->history[index].tasks);
    }
    free(state->tasks);
    free(state);
}

int find_index(const State *state, const char *id) {
    int index = 0;
    while (index < state->count) {
        if (strcmp(state->tasks[index].id, id) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Task *find_task(State *state, const char *id) {
    int index = find_index(state, id);
    if (index < 0) {
        return NULL;
    }
    return &state->tasks[index];
}

bool insert_task(State *state, const Task *task) {
    if (state->count >= CAPACITY) {
        return false;
    }
    state->tasks[state->count] = *task;
    state->count += 1;
    return true;
}

bool remove_task(State *state, const char *id) {
    int index = find_index(state, id);
    if (index < 0) {
        return false;
    }
    for (int move = index; move + 1 < state->count; move += 1) {
        state->tasks[move] = state->tasks[move + 1];
    }
    state->count -= 1;
    return true;
}

void clear_schedule(State *state) {
    for (int index = 0; index < state->count; index += 1) {
        state->tasks[index].start = -1;
        state->tasks[index].end = -1;
    }
}

int snapshot_tasks(const State *state, Task **out) {
    if (state->count == 0) {
        *out = NULL;
        return 0;
    }
    Task *copy = (Task *)malloc(sizeof(Task) * (size_t)state->count);
    if (copy == NULL) {
        *out = NULL;
        return 0;
    }
    memcpy(copy, state->tasks, sizeof(Task) * (size_t)state->count);
    *out = copy;
    return state->count;
}

void restore_state(State *state, const HistoryEntry *entry) {
    if (entry->task_count > 0 && entry->tasks != NULL) {
        memcpy(state->tasks, entry->tasks,
               sizeof(Task) * (size_t)entry->task_count);
    }
    state->count = entry->task_count;
    state->last_start = entry->last_start;
    state->last_end = entry->last_end;
    state->last_used = entry->last_used;
    state->has_plan = entry->has_plan;
}
