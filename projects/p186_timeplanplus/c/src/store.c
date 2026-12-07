#include "app.h"

void state_init(AppState *state) {
    memset(state, 0, sizeof(AppState));
}

int task_is_done(const Task *task) {
    if (task->done >= task->dur) {
        return 1;
    }
    return 0;
}

int task_remaining(const Task *task) {
    const int left = task->dur - task->done;
    if (left < 0) {
        return 0;
    }
    return left;
}

Task *find_task(AppState *state, const char *id) {
    for (int index = 0; index < MAX_TASKS; index += 1) {
        if (state->tasks[index].used && strcmp(state->tasks[index].id, id) == 0) {
            return &state->tasks[index];
        }
    }
    return NULL;
}

Habit *habit_entry(AppState *state, const char *name) {
    for (int index = 0; index < MAX_HABITS; index += 1) {
        if (state->habits[index].used && strcmp(state->habits[index].name, name) == 0) {
            return &state->habits[index];
        }
    }
    for (int index = 0; index < MAX_HABITS; index += 1) {
        if (!state->habits[index].used) {
            Habit *entry = &state->habits[index];
            memset(entry, 0, sizeof(Habit));
            memcpy(entry->name, name, strlen(name) + 1);
            entry->used = 1;
            return entry;
        }
    }
    return NULL;
}

void clone_state(const AppState *state, Snapshot *snapshot) {
    memcpy(snapshot->tasks, state->tasks, sizeof(state->tasks));
    memcpy(snapshot->habits, state->habits, sizeof(state->habits));
}

void restore_state(AppState *state, const Snapshot *snapshot) {
    memcpy(state->tasks, snapshot->tasks, sizeof(state->tasks));
    memcpy(state->habits, snapshot->habits, sizeof(state->habits));
}
