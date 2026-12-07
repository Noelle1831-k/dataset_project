#include "app.h"

void cmd_add(Store *store, History *history, const Tokens *tokens) {
    if (tokens->count != 6) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *tid = tokens->items[1];
    const char *name = tokens->items[2];
    if (!is_valid_id(tid) || !is_valid_name(name)) {
        printf("ERR ARG\n");
        return;
    }
    int dur = 0;
    int deadline = 0;
    int prio = 0;
    if (!parse_strict_int(tokens->items[3], &dur)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_strict_int(tokens->items[4], &deadline) || !parse_strict_int(tokens->items[5], &prio)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(dur, 1, DURATION_LIMIT) || !in_range(deadline, 1, HORIZON_DAYS)) {
        printf("ERR RANGE\n");
        return;
    }
    if (!in_range(prio, 1, 5)) {
        printf("ERR RANGE\n");
        return;
    }
    if (store_index_of(store, tid) >= 0) {
        printf("ERR DUP\n");
        return;
    }
    if (store_is_full(store)) {
        printf("ERR FULL\n");
        return;
    }
    history_record(history, store);
    store_add(store, tid, name, dur, deadline, prio);
    printf("ADD OK %s %d\n", tid, store_count(store));
}

void cmd_update(Store *store, History *history, const Tokens *tokens) {
    if (tokens->count != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *tid = tokens->items[1];
    const char *field = tokens->items[2];
    if (!is_valid_id(tid)) {
        printf("ERR ARG\n");
        return;
    }
    int high = 5;
    if (strcmp(field, "dur") == 0) {
        high = DURATION_LIMIT;
    } else if (strcmp(field, "deadline") == 0) {
        high = HORIZON_DAYS;
    } else if (strcmp(field, "prio") != 0) {
        printf("ERR ARG\n");
        return;
    }
    int value = 0;
    if (!parse_strict_int(tokens->items[3], &value)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(value, 1, high)) {
        printf("ERR RANGE\n");
        return;
    }
    Task *task = store_find(store, tid);
    if (task == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    history_record(history, store);
    if (strcmp(field, "dur") == 0) {
        task->dur = value;
    } else if (strcmp(field, "deadline") == 0) {
        task->deadline = value;
    } else {
        task->prio = value;
    }
    printf("UPD OK %s %d\n", tid, store_count(store));
}

void cmd_delete(Store *store, History *history, const Tokens *tokens) {
    if (tokens->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *tid = tokens->items[1];
    if (!is_valid_id(tid)) {
        printf("ERR ARG\n");
        return;
    }
    int position = store_index_of(store, tid);
    if (position < 0) {
        printf("ERR NOTFOUND\n");
        return;
    }
    history_record(history, store);
    store_remove_at(store, position);
    printf("DEL OK %s %d\n", tid, store_count(store));
}

void cmd_undo(Store *store, History *history, const Tokens *tokens) {
    if (tokens->count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!history_undo(history, store)) {
        printf("ERR NO_HISTORY\n");
        return;
    }
    printf("UNDO OK %d\n", store_count(store));
}
