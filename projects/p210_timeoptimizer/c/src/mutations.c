#include "app.h"

static const char *mut_ok(const char *tag, int id) {
    static char buffer[64];
    snprintf(buffer, sizeof(buffer), "OK %s %d", tag, id);
    return buffer;
}

int mut_check_fields(char **raw, int nraw, int self_id, Task *out) {
    int dur = 0;
    int prio = 0;
    int deadline = 0;
    if (raw == NULL || out == NULL || nraw != 5) {
        return 0;
    }
    if (!parse_uint(raw[1], &dur)) {
        return 0;
    }
    if (!parse_uint(raw[2], &prio)) {
        return 0;
    }
    if (!parse_uint(raw[3], &deadline)) {
        return 0;
    }
    if (!in_range(dur, 1, MAX_DUR)) {
        return 0;
    }
    if (!in_range(prio, 1, 100)) {
        return 0;
    }
    if (!in_range(deadline, 0, MAX_DEADLINE)) {
        return 0;
    }
    out->dur = dur;
    out->prio = prio;
    out->deadline = deadline;
    if (!parse_deps(raw[4], self_id, out->deps, &out->ndeps)) {
        return 0;
    }
    return 1;
}

static int mut_deps_live(const Store *store, const Task *task) {
    int index = 0;
    while (index < task->ndeps) {
        if (!store_has(store, task->deps[index])) {
            return 0;
        }
        index += 1;
    }
    return 1;
}

const char *mut_add(Store *store, History *history, char **raw, int nraw) {
    Task task;
    int id = 0;
    memset(&task, 0, sizeof(task));
    if (nraw != 5) {
        return "ERR SYNTAX";
    }
    if (!parse_uint(raw[0], &id)) {
        return "ERR ARG";
    }
    if (!in_range(id, 1, MAX_ID)) {
        return "ERR ARG";
    }
    if (!mut_check_fields(raw, nraw, id, &task)) {
        return "ERR ARG";
    }
    task.id = id;
    if (!mut_deps_live(store, &task)) {
        return "ERR DEP";
    }
    if (store_has(store, id)) {
        return "ERR DUP";
    }
    if (store_count(store) >= CAP_TASKS) {
        return "ERR CAP";
    }
    history_record(history, store);
    if (!store_insert(store, &task)) {
        return "ERR CAP";
    }
    return mut_ok("ADD", id);
}

const char *mut_update(Store *store, History *history, char **raw, int nraw) {
    Task task;
    int id = 0;
    memset(&task, 0, sizeof(task));
    if (nraw != 5) {
        return "ERR SYNTAX";
    }
    if (!parse_uint(raw[0], &id)) {
        return "ERR ARG";
    }
    if (!in_range(id, 1, MAX_ID)) {
        return "ERR ARG";
    }
    if (!store_has(store, id)) {
        return "ERR NOTFOUND";
    }
    if (!mut_check_fields(raw, nraw, id, &task)) {
        return "ERR ARG";
    }
    task.id = id;
    if (!mut_deps_live(store, &task)) {
        return "ERR DEP";
    }
    history_record(history, store);
    store_replace(store, store_index(store, id), &task);
    return mut_ok("UPD", id);
}

const char *mut_delete(Store *store, History *history, char **raw, int nraw) {
    int id = 0;
    if (nraw != 1) {
        return "ERR SYNTAX";
    }
    if (!parse_uint(raw[0], &id)) {
        return "ERR ARG";
    }
    if (!in_range(id, 1, MAX_ID)) {
        return "ERR ARG";
    }
    if (!store_has(store, id)) {
        return "ERR NOTFOUND";
    }
    history_record(history, store);
    store_remove(store, id);
    return mut_ok("DEL", id);
}
