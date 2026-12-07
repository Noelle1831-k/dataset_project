#include "app.h"

void cmd_init(Store *store, History *history, char tokens[][TOKEN_MAX],
        int token_count, Result *result) {
    if (!valid_arity(token_count, 2)) {
        result_add(result, "ERR SYNTAX");
        return;
    }
    long long today = 0;
    if (!parse_bounded(tokens[1], 0, DAY_LIMIT, &today)) {
        result_add(result, "ERR RANGE");
        return;
    }
    store_reset(store, (int)today);
    history_clear(history);
    result_add(result, "OK INIT %d", (int)today);
}

void cmd_add(Store *store, History *history, char tokens[][TOKEN_MAX],
        int token_count, Result *result) {
    if (!valid_arity(token_count, 5)) {
        result_add(result, "ERR SYNTAX");
        return;
    }
    long long tid = 0;
    long long deadline = 0;
    long long priority = 0;
    long long effort = 0;
    if (!parse_bounded(tokens[1], 1, 1000000, &tid) ||
            !parse_bounded(tokens[2], 0, DAY_LIMIT, &deadline) ||
            !parse_bounded(tokens[3], 1, 5, &priority) ||
            !parse_bounded(tokens[4], 1, UNIT_LIMIT, &effort)) {
        result_add(result, "ERR RANGE");
        return;
    }
    if (store_get(store, (int)tid) != NULL) {
        result_add(result, "ERR DUP_ID");
        return;
    }
    if (store_count(store) >= MAX_TASKS) {
        result_add(result, "ERR CAPACITY");
        return;
    }
    history_record(history, store);
    Task task;
    task_init(&task, (int)tid, (int)deadline, (int)priority, (int)effort);
    store_insert(store, &task);
    result_add(result, "OK ADD %d", (int)tid);
}

void cmd_log(Store *store, History *history, char tokens[][TOKEN_MAX],
        int token_count, Result *result) {
    if (!valid_arity(token_count, 3)) {
        result_add(result, "ERR SYNTAX");
        return;
    }
    long long tid = 0;
    long long units = 0;
    if (!parse_bounded(tokens[1], 1, 1000000, &tid) ||
            !parse_bounded(tokens[2], 1, UNIT_LIMIT, &units)) {
        result_add(result, "ERR RANGE");
        return;
    }
    Task *task = store_get(store, (int)tid);
    if (task == NULL) {
        result_add(result, "ERR NO_TASK");
        return;
    }
    if (task->done_day >= 0) {
        result_add(result, "ERR ALREADY_DONE");
        return;
    }
    history_record(history, store);
    task->progress += (int)units;
    if (task->progress >= task->effort) {
        task->progress = task->effort;
        task->done_day = store->today;
    }
    result_add(result, "OK LOG %d %d %s", (int)tid, task->progress,
        task_status(task, store->today));
}

void cmd_del(Store *store, History *history, char tokens[][TOKEN_MAX],
        int token_count, Result *result) {
    if (!valid_arity(token_count, 2)) {
        result_add(result, "ERR SYNTAX");
        return;
    }
    long long tid = 0;
    if (!parse_bounded(tokens[1], 1, 1000000, &tid)) {
        result_add(result, "ERR RANGE");
        return;
    }
    if (store_get(store, (int)tid) == NULL) {
        result_add(result, "ERR NO_TASK");
        return;
    }
    history_record(history, store);
    store_remove(store, (int)tid);
    result_add(result, "OK DEL %d", (int)tid);
}

void cmd_day(Store *store, History *history, char tokens[][TOKEN_MAX],
        int token_count, Result *result) {
    if (!valid_arity(token_count, 2)) {
        result_add(result, "ERR SYNTAX");
        return;
    }
    long long delta = 0;
    if (!parse_bounded(tokens[1], 1, UNIT_LIMIT, &delta)) {
        result_add(result, "ERR RANGE");
        return;
    }
    if ((long long)store->today + delta > DAY_LIMIT) {
        result_add(result, "ERR RANGE");
        return;
    }
    history_record(history, store);
    store->today += (int)delta;
    result_add(result, "OK DAY %d", store->today);
}
