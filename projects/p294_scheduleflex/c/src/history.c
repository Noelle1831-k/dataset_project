#include "app.h"

void record_undo(Store *st, const UndoEntry *entry) {
    if (st->history_count >= MAX_HISTORY) {
        return;
    }
    st->history[st->history_count] = *entry;
    st->history_count += 1;
}

int history_depth(Store *st) {
    return st->history_count;
}

const char *undo_last(Store *st) {
    if (st->history_count == 0) {
        return NULL;
    }
    UndoEntry *entry = &st->history[st->history_count - 1];
    st->history_count -= 1;
    if (strcmp(entry->op, "ADD") == 0) {
        int index = find_index(st, entry->id);
        if (index >= 0) {
            for (int i = index; i + 1 < st->task_count; i += 1) {
                st->tasks[i] = st->tasks[i + 1];
            }
            st->task_count -= 1;
        }
    } else if (strcmp(entry->op, "DEL") == 0) {
        if (st->task_count < MAX_TASKS) {
            Task *task = &st->tasks[st->task_count];
            memset(task, 0, sizeof(Task));
            memcpy(task->id, entry->id, ID_LEN);
            memcpy(task->title, entry->title, TITLE_LEN);
            task->priority = entry->priority;
            task->duration = entry->duration;
            task->deadline = entry->deadline;
            task->start = entry->start;
            st->task_count += 1;
        }
    } else if (strcmp(entry->op, "SCHED") == 0 || strcmp(entry->op, "AUTO") == 0) {
        Task *task = find_task(st, entry->id);
        if (task != NULL) {
            task->start = entry->start;
        }
    } else if (strcmp(entry->op, "HOURS") == 0) {
        st->open_min = entry->open_min;
        st->close_min = entry->close_min;
    } else if (strcmp(entry->op, "BREAK") == 0) {
        if (entry->index >= 0 && entry->index < st->break_count) {
            for (int i = entry->index; i + 1 < st->break_count; i += 1) {
                st->breaks[i] = st->breaks[i + 1];
            }
            st->break_count -= 1;
        }
    }
    return entry->op;
}
