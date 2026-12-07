#include "app.h"

void apply_setday(Store *store, History *hist, const Args *args, Lines *out) {
    if (args->count != 2) {
        lines_addf(out, "ERR E_ARG");
        return;
    }
    int work = 0;
    int brk = 0;
    if (!to_int(args->items[0], &work) || !to_int(args->items[1], &brk)) {
        lines_addf(out, "ERR E_ARG");
        return;
    }
    if (work < 0 || brk < 0 || brk > work) {
        lines_addf(out, "ERR E_RANGE");
        return;
    }
    history_push(hist, "SETDAY", store);
    store->work = work;
    store->brk = brk;
    store->applied += 1;
    lines_addf(out, "OK %d %d", work, brk);
}

void apply_add(Store *store, History *hist, const Args *args, Lines *out) {
    if (args->count < 4 || args->count > 5) {
        lines_addf(out, "ERR E_ARG");
        return;
    }
    int tid = 0;
    if (!parse_positive(args->items[0], &tid)) {
        lines_addf(out, "ERR E_ARG");
        return;
    }
    if (!valid_name(args->items[1])) {
        lines_addf(out, "ERR E_ARG");
        return;
    }
    int dur = 0;
    int prio = 0;
    if (!to_int(args->items[2], &dur) || !parse_range(args->items[3], 1, 9, &prio)) {
        lines_addf(out, "ERR E_ARG");
        return;
    }
    int fixed = 0;
    if (args->count == 5 && !parse_flag(args->items[4], &fixed)) {
        lines_addf(out, "ERR E_ARG");
        return;
    }
    if (dur <= 0 || dur > store->work) {
        lines_addf(out, "ERR E_RANGE");
        return;
    }
    if (store_has(store, tid)) {
        lines_addf(out, "ERR E_DUP");
        return;
    }
    if (store->count >= store->limit) {
        lines_addf(out, "ERR E_FULL");
        return;
    }
    Task task;
    task.tid = tid;
    strncpy(task.name, args->items[1], MAX_TOKEN_LEN - 1);
    task.name[MAX_TOKEN_LEN - 1] = '\0';
    task.dur = dur;
    task.prio = prio;
    task.fixed = fixed;
    history_push(hist, "ADD", store);
    if (!store_insert(store, &task)) {
        lines_addf(out, "ERR E_FULL");
        return;
    }
    store->applied += 1;
    lines_addf(out, "OK %d", tid);
}

void apply_upd(Store *store, History *hist, const Args *args, Lines *out) {
    if (args->count != 3) {
        lines_addf(out, "ERR E_ARG");
        return;
    }
    int tid = 0;
    int dur = 0;
    int prio = 0;
    if (!parse_positive(args->items[0], &tid)) {
        lines_addf(out, "ERR E_ARG");
        return;
    }
    if (!to_int(args->items[1], &dur)) {
        lines_addf(out, "ERR E_ARG");
        return;
    }
    if (!parse_range(args->items[2], 1, 9, &prio)) {
        lines_addf(out, "ERR E_ARG");
        return;
    }
    Task *task = store_find(store, tid);
    if (task == NULL) {
        lines_addf(out, "ERR E_NOID");
        return;
    }
    if (dur <= 0 || dur > store->work) {
        lines_addf(out, "ERR E_RANGE");
        return;
    }
    history_push(hist, "UPD", store);
    task->dur = dur;
    task->prio = prio;
    store->applied += 1;
    lines_addf(out, "OK %d", tid);
}

void apply_del(Store *store, History *hist, const Args *args, Lines *out) {
    if (args->count != 1) {
        lines_addf(out, "ERR E_ARG");
        return;
    }
    int tid = 0;
    if (!parse_positive(args->items[0], &tid)) {
        lines_addf(out, "ERR E_ARG");
        return;
    }
    if (!store_has(store, tid)) {
        lines_addf(out, "ERR E_NOID");
        return;
    }
    history_push(hist, "DEL", store);
    store_remove(store, tid);
    store->applied += 1;
    lines_addf(out, "OK %d", tid);
}

int is_mutation(const char *cmd) {
    if (strcmp(cmd, "SETDAY") == 0) {
        return 1;
    }
    if (strcmp(cmd, "ADD") == 0) {
        return 1;
    }
    if (strcmp(cmd, "UPD") == 0) {
        return 1;
    }
    if (strcmp(cmd, "DEL") == 0) {
        return 1;
    }
    return 0;
}

int dispatch_mutation(Store *store, History *hist, const char *cmd, const Args *args, Lines *out) {
    if (strcmp(cmd, "SETDAY") == 0) {
        apply_setday(store, hist, args, out);
        return 1;
    }
    if (strcmp(cmd, "ADD") == 0) {
        apply_add(store, hist, args, out);
        return 1;
    }
    if (strcmp(cmd, "UPD") == 0) {
        apply_upd(store, hist, args, out);
        return 1;
    }
    if (strcmp(cmd, "DEL") == 0) {
        apply_del(store, hist, args, out);
        return 1;
    }
    return 0;
}
