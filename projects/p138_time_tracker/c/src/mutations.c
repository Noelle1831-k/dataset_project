#include "app.h"

int cmd_create(Store *store, char tokens[][TOKEN_LEN], int count) {
    if (count != 4) {
        printf("ERR ARGS\n");
        return 0;
    }
    int tid = 0;
    const char *error = NULL;
    if (!parse_id(tokens[1], &tid, &error)) {
        printf("%s\n", error);
        return 0;
    }
    if (!valid_name(tokens[2])) {
        printf("ERR ARGS\n");
        return 0;
    }
    long long budget = 0;
    if (!parse_range(tokens[3], 0, MAX_BUDGET, &budget, &error)) {
        printf("%s\n", error);
        return 0;
    }
    if (store_get(store, tid) != NULL) {
        printf("ERR DUP\n");
        return 0;
    }
    Task task;
    task.tid = tid;
    strcpy(task.name, tokens[2]);
    task.budget = budget;
    task.elapsed = 0;
    task.since = -1;
    task.alarm_count = 0;
    if (!store_add(store, &task)) {
        printf("ERR LIMIT\n");
        return 0;
    }
    printf("OK TASK %d %s %lld\n", tid, task.name, budget);
    return 1;
}

int cmd_delete(Store *store, char tokens[][TOKEN_LEN], int count) {
    if (count != 2) {
        printf("ERR ARGS\n");
        return 0;
    }
    int tid = 0;
    const char *error = NULL;
    if (!parse_id(tokens[1], &tid, &error)) {
        printf("%s\n", error);
        return 0;
    }
    if (store_get(store, tid) == NULL) {
        printf("ERR MISSING\n");
        return 0;
    }
    store_remove(store, tid);
    printf("OK DEL %d\n", tid);
    return 1;
}

int cmd_start(Store *store, char tokens[][TOKEN_LEN], int count) {
    if (count != 3) {
        printf("ERR ARGS\n");
        return 0;
    }
    int tid = 0;
    const char *error = NULL;
    if (!parse_id(tokens[1], &tid, &error)) {
        printf("%s\n", error);
        return 0;
    }
    long long stamp = 0;
    if (!parse_range(tokens[2], 0, MAX_BUDGET, &stamp, &error)) {
        printf("%s\n", error);
        return 0;
    }
    Task *task = store_get(store, tid);
    if (task == NULL) {
        printf("ERR MISSING\n");
        return 0;
    }
    if (task->since >= 0) {
        printf("ERR RUNNING\n");
        return 0;
    }
    task->since = stamp;
    printf("OK START %d\n", tid);
    return 1;
}

int cmd_stop(Store *store, char tokens[][TOKEN_LEN], int count) {
    if (count != 3) {
        printf("ERR ARGS\n");
        return 0;
    }
    int tid = 0;
    const char *error = NULL;
    if (!parse_id(tokens[1], &tid, &error)) {
        printf("%s\n", error);
        return 0;
    }
    long long stamp = 0;
    if (!parse_range(tokens[2], 0, MAX_BUDGET, &stamp, &error)) {
        printf("%s\n", error);
        return 0;
    }
    Task *task = store_get(store, tid);
    if (task == NULL) {
        printf("ERR MISSING\n");
        return 0;
    }
    if (task->since < 0) {
        printf("ERR NOTRUNNING\n");
        return 0;
    }
    if (stamp < task->since) {
        printf("ERR TIME\n");
        return 0;
    }
    task->elapsed += stamp - task->since;
    task->since = -1;
    printf("OK STOP %d %lld\n", tid, task->elapsed);
    return 1;
}

int cmd_alarm(Store *store, char tokens[][TOKEN_LEN], int count) {
    if (count != 3) {
        printf("ERR ARGS\n");
        return 0;
    }
    int tid = 0;
    const char *error = NULL;
    if (!parse_id(tokens[1], &tid, &error)) {
        printf("%s\n", error);
        return 0;
    }
    long long at = 0;
    if (!parse_range(tokens[2], 0, MAX_BUDGET, &at, &error)) {
        printf("%s\n", error);
        return 0;
    }
    Task *task = store_get(store, tid);
    if (task == NULL) {
        printf("ERR MISSING\n");
        return 0;
    }
    for (int index = 0; index < task->alarm_count; index += 1) {
        if (task->alarms[index] == at) {
            printf("ERR DUP\n");
            return 0;
        }
    }
    if (task->alarm_count >= MAX_ALARMS) {
        printf("ERR LIMIT\n");
        return 0;
    }
    int slot = task->alarm_count;
    while (slot > 0 && task->alarms[slot - 1] > at) {
        task->alarms[slot] = task->alarms[slot - 1];
        slot -= 1;
    }
    task->alarms[slot] = at;
    task->alarm_count += 1;
    printf("OK ALARM %d %lld\n", tid, at);
    return 1;
}
