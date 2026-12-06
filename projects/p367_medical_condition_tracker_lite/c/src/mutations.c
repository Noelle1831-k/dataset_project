#include "app.h"

void handle_add(Store *store, History *history, char **tokens, int count, Result *res) {
    if (!need_args(count, 5)) {
        res_err(res, "ARGS");
        return;
    }
    if (!is_token(tokens[1])) {
        res_err(res, "NAME");
        return;
    }
    int severity = 0;
    int duration = 0;
    if (!parse_strict_int(tokens[2], SEV_MIN, SEV_MAX, &severity)) {
        res_err(res, "RANGE");
        return;
    }
    if (!parse_strict_int(tokens[3], DUR_MIN, DUR_MAX, &duration)) {
        res_err(res, "RANGE");
        return;
    }
    if (!is_token(tokens[4])) {
        res_err(res, "SYMPTOM");
        return;
    }
    if (store_name_taken(store, tokens[1])) {
        res_err(res, "DUP");
        return;
    }
    history_record(store, history, "ADD");
    int cid = store->nextId;
    store->nextId += 1;
    Condition cond;
    memset(&cond, 0, sizeof(cond));
    cond.id = cid;
    strcpy(cond.name, tokens[1]);
    cond.severity = severity;
    cond.duration = duration;
    strcpy(cond.symptom, tokens[4]);
    cond.status = STATUS_ACTIVE;
    store_insert(store, &cond);
    cond_free(&cond);
    res_add(res, "OK %d", cid);
}

void handle_log(Store *store, History *history, char **tokens, int count, Result *res) {
    if (!need_args(count, 5)) {
        res_err(res, "ARGS");
        return;
    }
    int cid = 0;
    if (!parse_positive(tokens[1], &cid)) {
        res_err(res, "ID");
        return;
    }
    int idx = store_find(store, cid);
    if (idx < 0) {
        res_err(res, "ID");
        return;
    }
    int severity = 0;
    int duration = 0;
    if (!parse_strict_int(tokens[2], SEV_MIN, SEV_MAX, &severity)) {
        res_err(res, "RANGE");
        return;
    }
    if (!parse_strict_int(tokens[3], DUR_MIN, DUR_MAX, &duration)) {
        res_err(res, "RANGE");
        return;
    }
    if (!is_token(tokens[4])) {
        res_err(res, "SYMPTOM");
        return;
    }
    history_record(store, history, "LOG");
    Condition *cond = &store->items[idx];
    if (cond->logCount >= cond->logCap) {
        int nextCap = cond->logCap == 0 ? 4 : cond->logCap * 2;
        LogEntry *grown = (LogEntry *)realloc(cond->logs, sizeof(LogEntry) * (size_t)nextCap);
        if (grown == NULL) {
            res_err(res, "FULL");
            return;
        }
        cond->logs = grown;
        cond->logCap = nextCap;
    }
    LogEntry *entry = &cond->logs[cond->logCount];
    entry->severity = severity;
    entry->duration = duration;
    strcpy(entry->symptom, tokens[4]);
    cond->logCount += 1;
    if (cond->status == STATUS_ACTIVE) {
        cond->severity = severity;
        cond->duration = duration;
        strcpy(cond->symptom, tokens[4]);
    }
    res_add(res, "OK %d %d", cid, cond->logCount);
}

void handle_update(Store *store, History *history, char **tokens, int count, Result *res) {
    if (!need_args(count, 4)) {
        res_err(res, "ARGS");
        return;
    }
    int cid = 0;
    if (!parse_positive(tokens[1], &cid)) {
        res_err(res, "ID");
        return;
    }
    int idx = store_find(store, cid);
    if (idx < 0) {
        res_err(res, "ID");
        return;
    }
    int severity = 0;
    int duration = 0;
    if (!parse_strict_int(tokens[2], SEV_MIN, SEV_MAX, &severity)) {
        res_err(res, "RANGE");
        return;
    }
    if (!parse_strict_int(tokens[3], DUR_MIN, DUR_MAX, &duration)) {
        res_err(res, "RANGE");
        return;
    }
    history_record(store, history, "UPDATE");
    Condition *cond = &store->items[idx];
    cond->severity = severity;
    cond->duration = duration;
    if (cond->severity > SEV_MAX) {
        cond->severity = SEV_MAX;
    }
    res_add(res, "OK %d", cid);
}

void handle_resolve(Store *store, History *history, char **tokens, int count, Result *res) {
    if (!need_args(count, 2)) {
        res_err(res, "ARGS");
        return;
    }
    int cid = 0;
    if (!parse_positive(tokens[1], &cid)) {
        res_err(res, "ID");
        return;
    }
    int idx = store_find(store, cid);
    if (idx < 0) {
        res_err(res, "ID");
        return;
    }
    history_record(store, history, "RESOLVE");
    Condition *cond = &store->items[idx];
    if (cond->status != STATUS_RESOLVED) {
        cond->status = STATUS_RESOLVED;
    }
    res_add(res, "OK %d", cid);
}

void handle_del(Store *store, History *history, char **tokens, int count, Result *res) {
    if (!need_args(count, 2)) {
        res_err(res, "ARGS");
        return;
    }
    int cid = 0;
    if (!parse_positive(tokens[1], &cid)) {
        res_err(res, "ID");
        return;
    }
    int idx = store_find(store, cid);
    if (idx < 0) {
        res_err(res, "ID");
        return;
    }
    history_record(store, history, "DEL");
    store_remove(store, cid);
    res_add(res, "OK %d", cid);
}
