#include "app.h"

static bool parse_three(char **parts, int start, int *first,
                        int *second, int *third) {
    if (!parse_integer(parts[start], first)) {
        return false;
    }
    if (!parse_integer(parts[start + 1], second)) {
        return false;
    }
    if (!parse_integer(parts[start + 2], third)) {
        return false;
    }
    return true;
}

static bool valid_fields(int priority, int duration, int deadline) {
    if (priority < 1 || priority > 5) {
        return false;
    }
    if (duration < 1 || duration > 480) {
        return false;
    }
    if (deadline < 0 || deadline > 1000000) {
        return false;
    }
    return true;
}

void cmd_add(Store *store, History *history, char **parts, int nparts) {
    Task task;
    int priority = 0;
    int duration = 0;
    int deadline = 0;
    if (nparts != 6) {
        printf("ERR ARGS\n");
        return;
    }
    if (!valid_id(parts[1]) || !valid_title(parts[2])) {
        printf("ERR NUM\n");
        return;
    }
    if (!parse_three(parts, 3, &priority, &duration, &deadline)) {
        printf("ERR NUM\n");
        return;
    }
    if (!valid_fields(priority, duration, deadline)) {
        printf("ERR DOMAIN\n");
        return;
    }
    if (store_exists(store, parts[1])) {
        printf("ERR EXISTS\n");
        return;
    }
    copy_text(task.task_id, sizeof(task.task_id), parts[1]);
    copy_text(task.title, sizeof(task.title), parts[2]);
    task.priority = priority;
    task.duration = duration;
    task.deadline = deadline;
    task.progress = 0;
    if (!store_insert(store, &task)) {
        printf("ERR CAPACITY\n");
        return;
    }
    history_record(history, ACTION_ADD, NULL, parts[1]);
    printf("OK ADD %s\n", parts[1]);
}

void cmd_update(Store *store, History *history, char **parts, int nparts) {
    Task *task = NULL;
    Task before;
    int priority = 0;
    int duration = 0;
    int deadline = 0;
    if (nparts != 5) {
        printf("ERR ARGS\n");
        return;
    }
    if (!valid_id(parts[1])) {
        printf("ERR NUM\n");
        return;
    }
    if (!parse_three(parts, 2, &priority, &duration, &deadline)) {
        printf("ERR NUM\n");
        return;
    }
    if (!valid_fields(priority, duration, deadline)) {
        printf("ERR DOMAIN\n");
        return;
    }
    task = store_find(store, parts[1]);
    if (task == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    before = *task;
    task->priority = priority;
    task->duration = duration;
    task->deadline = deadline;
    history_record(history, ACTION_UPDATE, &before, parts[1]);
    printf("OK UPDATE %s\n", parts[1]);
}

void cmd_delete(Store *store, History *history, char **parts, int nparts) {
    Task *task = NULL;
    Task before;
    if (nparts != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!valid_id(parts[1])) {
        printf("ERR NUM\n");
        return;
    }
    task = store_find(store, parts[1]);
    if (task == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    before = *task;
    store_remove(store, parts[1]);
    history_record(history, ACTION_DEL, &before, parts[1]);
    printf("OK DEL %s\n", parts[1]);
}

void cmd_progress(Store *store, History *history, char **parts, int nparts) {
    Task *task = NULL;
    Task before;
    int percent = 0;
    if (nparts != 3) {
        printf("ERR ARGS\n");
        return;
    }
    if (!valid_id(parts[1])) {
        printf("ERR NUM\n");
        return;
    }
    if (!parse_integer(parts[2], &percent)) {
        printf("ERR NUM\n");
        return;
    }
    if (percent < 0 || percent > 100) {
        printf("ERR DOMAIN\n");
        return;
    }
    task = store_find(store, parts[1]);
    if (task == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    before = *task;
    task->progress = percent;
    history_record(history, ACTION_PROGRESS, &before, parts[1]);
    if (percent == 0) {
        printf("OK PROGRESS %s %d PENDING\n", parts[1], percent);
    } else if (percent == 100) {
        printf("OK PROGRESS %s %d DONE\n", parts[1], percent);
    } else {
        printf("OK PROGRESS %s %d ACTIVE\n", parts[1], percent);
    }
}
