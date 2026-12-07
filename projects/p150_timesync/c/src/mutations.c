// State transitions for add, update and delete with invariant checks.

#include "app.h"

bool check_slot(int prio, int start, int dur, const char **err) {
    if (prio < 0 || prio > 5) {
        *err = "ERR RANGE";
        return false;
    }
    if (start < 0 || start > DAY_MIN - SLOT_MIN) {
        *err = "ERR RANGE";
        return false;
    }
    if (dur < SLOT_MIN || dur > 480) {
        *err = "ERR RANGE";
        return false;
    }
    if (dur % SLOT_MIN != 0) {
        *err = "ERR RANGE";
        return false;
    }
    if (start + dur > DAY_MIN) {
        *err = "ERR RANGE";
        return false;
    }
    return true;
}

void do_add(Store *st, History *hist, char **args, int nargs) {
    if (nargs < 5) {
        printf("ERR ARGS\n");
        return;
    }
    int tid = 0;
    if (!parse_uint(args[0], &tid) || store_exists(st, tid)) {
        printf("ERR ID\n");
        return;
    }
    int prio = 0;
    int start = 0;
    int dur = 0;
    if (!parse_int(args[1], &prio) || !parse_int(args[2], &start) || !parse_int(args[3], &dur)) {
        printf("ERR ARGS\n");
        return;
    }
    const char *err = NULL;
    if (!check_slot(prio, start, dur, &err)) {
        printf("%s\n", err);
        return;
    }
    char title[1024];
    join_title(args, nargs, 4, title, sizeof(title));
    if (!valid_title(title)) {
        printf("ERR TITLE\n");
        return;
    }
    if (st->count >= MAX_TASKS) {
        printf("ERR LIMIT\n");
        return;
    }
    Task task;
    memset(&task, 0, sizeof(task));
    task.tid = tid;
    snprintf(task.title, TITLE_CAP, "%s", title);
    task.prio = prio;
    task.start = start;
    task.dur = dur;
    store_insert(st, &task);
    history_record_add(hist, tid);
    printf("OK ADD %d\n", tid);
}

void do_upd(Store *st, History *hist, char **args, int nargs) {
    if (nargs < 4) {
        printf("ERR ARGS\n");
        return;
    }
    int tid = 0;
    if (!parse_uint(args[0], &tid)) {
        printf("ERR ID\n");
        return;
    }
    Task *task = store_get(st, tid);
    if (task == NULL) {
        printf("ERR ID\n");
        return;
    }
    int prio = 0;
    int start = 0;
    int dur = 0;
    if (!parse_int(args[1], &prio) || !parse_int(args[2], &start) || !parse_int(args[3], &dur)) {
        printf("ERR ARGS\n");
        return;
    }
    const char *err = NULL;
    if (!check_slot(prio, start, dur, &err)) {
        printf("%s\n", err);
        return;
    }
    history_record_restore(hist, task);
    task->prio = prio;
    task->start = start;
    task->dur = dur;
    printf("OK UPD %d\n", tid);
}

void do_del(Store *st, History *hist, char **args, int nargs) {
    if (nargs < 1) {
        printf("ERR ARGS\n");
        return;
    }
    int tid = 0;
    if (!parse_uint(args[0], &tid)) {
        printf("ERR ID\n");
        return;
    }
    Task *task = store_get(st, tid);
    if (task == NULL) {
        printf("ERR ID\n");
        return;
    }
    history_record_restore(hist, task);
    store_remove(st, tid, NULL);
    printf("OK DEL %d\n", tid);
}

void do_undo(Store *st, History *hist, char **args, int nargs) {
    (void)args;
    if (nargs != 0) {
        printf("ERR ARGS\n");
        return;
    }
    if (!history_can_undo(hist)) {
        printf("ERR EMPTY\n");
        return;
    }
    history_undo(hist, st);
    printf("OK UNDO %d\n", hist->undo_count);
}
