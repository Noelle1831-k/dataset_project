#include "app.h"

int collect_tasks(const AppState *state, const char *status, Row *rows, int cap) {
    int count = 0;
    for (int index = 0; index < MAX_TASKS && count < cap; index += 1) {
        const Task *task = &state->tasks[index];
        if (!task->used) {
            continue;
        }
        if (status[0] != '\0') {
            const int done = task_is_done(task);
            if (done && strcmp(status, "DONE") != 0) {
                continue;
            }
            if (!done && strcmp(status, "OPEN") != 0) {
                continue;
            }
        }
        Row *row = &rows[count];
        memset(row, 0, sizeof(Row));
        memcpy(row->id, task->id, strlen(task->id) + 1);
        row->task = *task;
        row->left = task_remaining(task);
        count += 1;
    }
    return count;
}

int open_candidates(const AppState *state, Row *rows, int cap) {
    int count = 0;
    for (int index = 0; index < MAX_TASKS && count < cap; index += 1) {
        const Task *task = &state->tasks[index];
        if (!task->used || task_is_done(task)) {
            continue;
        }
        const int left = task_remaining(task);
        if (left <= 0) {
            continue;
        }
        Row *row = &rows[count];
        memset(row, 0, sizeof(Row));
        memcpy(row->id, task->id, strlen(task->id) + 1);
        row->task = *task;
        row->left = left;
        count += 1;
    }
    return count;
}

void compute_totals(const AppState *state, Totals *totals) {
    memset(totals, 0, sizeof(Totals));
    totals->habits = 0;
    for (int index = 0; index < MAX_TASKS; index += 1) {
        const Task *task = &state->tasks[index];
        if (!task->used) {
            continue;
        }
        totals->count += 1;
        totals->total_dur += task->dur;
        totals->total_done += task->done;
        if (totals->count <= MAX_TASKS) {
            totals->durations[totals->count - 1] = task->dur;
        }
        if (task_is_done(task)) {
            totals->done += 1;
        }
    }
    totals->open = totals->count - totals->done;
    for (int index = 0; index < MAX_HABITS; index += 1) {
        const Habit *habit = &state->habits[index];
        if (!habit->used) {
            continue;
        }
        totals->habits += 1;
        totals->habit_sum += habit->count;
        if (habit->best > totals->best_streak) {
            totals->best_streak = habit->best;
        }
    }
}
