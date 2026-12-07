#include "app.h"

void record_event(Store *state, const char *kind, int task_id, const Task *before) {
    if (state->history_size >= HISTORY_LIMIT) {
        for (int index = 1; index < state->history_size; index++) {
            state->history[index - 1] = state->history[index];
        }
        state->history_size--;
        state->dropped++;
    }
    Entry *entry = &state->history[state->history_size];
    memset(entry, 0, sizeof(Entry));
    snprintf(entry->kind, sizeof entry->kind, "%s", kind);
    entry->task_id = task_id;
    if (before != NULL) {
        entry->old_priority = before->priority;
        entry->old_deadline = before->deadline;
        entry->old_effort = before->effort;
        entry->old_progress = before->progress;
        snprintf(entry->old_assignee, sizeof entry->old_assignee, "%s", before->assignee);
        entry->snapshot = *before;
    }
    state->history_size++;
}

void undo(Store *state) {
    if (state->history_size == 0) {
        emit_error("EMPTY");
        return;
    }
    Entry entry = state->history[state->history_size - 1];
    state->history_size--;
    if (strcmp(entry.kind, "ADD") == 0) {
        int index = find_index(state, entry.task_id);
        if (index >= 0) {
            remove_at(state, index);
        }
        printf("OK UNDO ADD %d\n", entry.task_id);
        return;
    }
    if (strcmp(entry.kind, "UPDATE") == 0) {
        Task *task = find_task(state, entry.task_id);
        if (task != NULL) {
            task->priority = entry.old_priority;
            task->deadline = entry.old_deadline;
            task->effort = entry.old_effort;
        }
        printf("OK UNDO UPDATE %d\n", entry.task_id);
        return;
    }
    if (strcmp(entry.kind, "ASSIGN") == 0) {
        Task *task = find_task(state, entry.task_id);
        if (task != NULL) {
            snprintf(task->assignee, sizeof task->assignee, "%s", entry.old_assignee);
        }
        printf("OK UNDO ASSIGN %d\n", entry.task_id);
        return;
    }
    if (strcmp(entry.kind, "PROGRESS") == 0) {
        Task *task = find_task(state, entry.task_id);
        if (task != NULL) {
            task->progress = entry.old_progress;
        }
        printf("OK UNDO PROGRESS %d\n", entry.task_id);
        return;
    }
    if (strcmp(entry.kind, "DEL") == 0) {
        if (find_task(state, entry.task_id) == NULL) {
            insert_task(state, &entry.snapshot);
        }
        printf("OK UNDO DEL %d\n", entry.task_id);
        return;
    }
    emit_error("SYNTAX");
}
