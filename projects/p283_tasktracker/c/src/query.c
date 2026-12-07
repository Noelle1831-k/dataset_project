#include "app.h"

static const char *task_status(const Task *task) {
    if (task->progress <= 0) {
        return "PENDING";
    }
    if (task->progress >= 100) {
        return "DONE";
    }
    return "ACTIVE";
}

static bool matches(const Task *task, const char *scope, int minimum) {
    if (task->priority < minimum) {
        return false;
    }
    if (strcmp(scope, "ALL") == 0) {
        return true;
    }
    return strcmp(task_status(task), scope) == 0;
}

void cmd_list(Store *store, char **parts, int nparts) {
    int minimum = 1;
    int chosen[MAX_TASKS];
    int count = 0;
    int index = 0;
    if (nparts != 2 && nparts != 3) {
        printf("ERR ARGS\n");
        return;
    }
    if (strcmp(parts[1], "ALL") != 0 && strcmp(parts[1], "PENDING") != 0 &&
        strcmp(parts[1], "ACTIVE") != 0 && strcmp(parts[1], "DONE") != 0) {
        printf("ERR DOMAIN\n");
        return;
    }
    if (nparts == 3) {
        if (!parse_integer(parts[2], &minimum)) {
            printf("ERR NUM\n");
            return;
        }
        if (minimum < 1 || minimum > 5) {
            printf("ERR DOMAIN\n");
            return;
        }
    }
    while (index < store->count) {
        if (matches(&store->items[index], parts[1], minimum)) {
            chosen[count] = index;
            count += 1;
        }
        index += 1;
    }
    printf("LIST %d\n", count);
    index = 0;
    while (index < count) {
        Task *task = &store->items[chosen[index]];
        printf("TASK %s %s %d %d %d %d %s\n", task->task_id, task->title,
               task->priority, task->duration, task->deadline,
               task->progress, task_status(task));
        index += 1;
    }
}
