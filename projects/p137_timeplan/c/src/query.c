#include "app.h"

int task_matches(const Task *task, const char *mode, int low, int high) {
    if (task->deadline < low || task->deadline > high) {
        return 0;
    }
    if (strcmp(mode, "open") == 0) {
        return !task->done;
    }
    if (strcmp(mode, "done") == 0) {
        return task->done;
    }
    return 1;
}

void format_task(const Task *task, char *buffer) {
    snprintf(buffer, LINE_LEN, "%d %d %d %d %d %s", task->id, task->deadline,
        task->duration, task->priority, task->progress,
        task->done ? "DONE" : "OPEN");
}

void list_rows(const Store *store, const char *mode, int low, int high, Rows *rows) {
    int selected = 0;
    int index = 0;
    char buffer[LINE_LEN];
    while (index < store->task_count) {
        const Task *task = &store->tasks[index];
        if (task_matches(task, mode, low, high)) {
            format_task(task, buffer);
            rows_add(rows, buffer);
            selected += 1;
        }
        index += 1;
    }
    snprintf(buffer, LINE_LEN, "END %d", selected);
    rows_add(rows, buffer);
}
