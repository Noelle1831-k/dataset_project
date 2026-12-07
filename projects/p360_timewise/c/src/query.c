#include "app.h"

int matches(const Task *task, const char *status, int low, int high) {
    if (strcmp(status, "ALL") != 0) {
        if (strcmp(status, "TODO") == 0 && task->done) {
            return 0;
        }
        if (strcmp(status, "DONE") == 0 && !task->done) {
            return 0;
        }
    }
    if (task->priority < low || task->priority > high) {
        return 0;
    }
    return 1;
}

int filter_tasks(Store *db, const char *status, int low, int high, Task *out) {
    int found = 0;
    int ids[MAX_TASKS];
    int total = sort_ids(db, ids);
    for (int index = 0; index < total; index++) {
        Task *task = find_task(db, ids[index]);
        if (task == NULL) {
            continue;
        }
        if (matches(task, status, low, high)) {
            out[found] = *task;
            found += 1;
        }
    }
    return found;
}

void handle_query(Store *db, char tokens[][TOKEN_LEN], int count) {
    if (count != 3) {
        printf("ERR ARG\n");
        return;
    }
    char status[8];
    int low = 0;
    int high = 0;
    if (!parse_status(tokens[0], status)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_int(tokens[1], &low) || !parse_int(tokens[2], &high)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(low, 1, 5) || !in_range(high, 1, 5) || low > high) {
        printf("ERR ARG\n");
        return;
    }
    Task hits[MAX_TASKS];
    int found = filter_tasks(db, status, low, high, hits);
    printf("QUERY %d\n", found);
    for (int index = 0; index < found; index++) {
        Task *task = &hits[index];
        printf("ITEM %d %d %d %d %s %s\n", task->id, task->priority, task->duration, task->deadline,
               task->done ? "DONE" : "TODO", task->title);
    }
}
