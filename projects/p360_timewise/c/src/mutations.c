#include "app.h"

void add_task(Store *db, History *hist, char tokens[][TOKEN_LEN], int count) {
    Task task;
    if (!parse_add(tokens, count, &task)) {
        printf("ERR ARG\n");
        return;
    }
    if (has_task(db, task.id)) {
        printf("ERR DUP\n");
        return;
    }
    if (!insert_task(db, &task)) {
        printf("ERR FULL\n");
        return;
    }
    record(hist, KIND_ADD, task.id, NULL);
    printf("OK ADD %d\n", task.id);
}

void update_task(Store *db, History *hist, char tokens[][TOKEN_LEN], int count) {
    int id = 0;
    int priority = 0;
    int duration = 0;
    int deadline = 0;
    if (!parse_update(tokens, count, &id, &priority, &duration, &deadline)) {
        printf("ERR ARG\n");
        return;
    }
    Task *current = find_task(db, id);
    if (current == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    Task old = *current;
    current->priority = priority;
    current->duration = duration;
    current->deadline = deadline;
    record(hist, KIND_UPDATE, id, &old);
    printf("OK UPDATE %d\n", id);
}

void delete_task(Store *db, History *hist, char tokens[][TOKEN_LEN], int count) {
    int id = 0;
    if (!parse_id_arg(tokens, count, &id)) {
        printf("ERR ARG\n");
        return;
    }
    Task removed;
    if (!remove_task(db, id, &removed)) {
        printf("ERR NOTFOUND\n");
        return;
    }
    record(hist, KIND_DEL, id, &removed);
    printf("OK DEL %d\n", id);
}

void complete_task(Store *db, History *hist, char tokens[][TOKEN_LEN], int count) {
    int id = 0;
    if (!parse_id_arg(tokens, count, &id)) {
        printf("ERR ARG\n");
        return;
    }
    Task *current = find_task(db, id);
    if (current == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    if (current->done) {
        printf("ERR STATE\n");
        return;
    }
    Task old = *current;
    current->done = 1;
    record(hist, KIND_DONE, id, &old);
    printf("OK DONE %d\n", id);
}
