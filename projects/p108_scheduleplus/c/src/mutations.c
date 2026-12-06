#include "app.h"

static void succeed(Output *out, const char *prefix, const char *id) {
    char buf[MAX_OUT_WIDTH];
    snprintf(buf, sizeof(buf), "%s %s", prefix, id);
    out_add(out, buf);
}

void do_add(TaskStore *store, HistoryStack *hist, int argc, char **argv, Output *out) {
    if (argc != 5) {
        out_add(out, "ERR ARG");
        return;
    }
    const char *tid = argv[0];
    if (!check_id(tid) || !check_title(argv[1])) {
        out_add(out, "ERR ARG");
        return;
    }
    int prio = 0;
    int start = 0;
    int dur = 0;
    if (!parse_int(argv[2], &prio) || !parse_int(argv[3], &start) || !parse_int(argv[4], &dur)) {
        out_add(out, "ERR PARSE");
        return;
    }
    if (!check_priority(prio) || !check_slot(start, dur)) {
        out_add(out, "ERR RANGE");
        return;
    }
    if (store_find(store, tid) >= 0) {
        out_add(out, "ERR DUP");
        return;
    }
    Task task;
    strncpy(task.id, tid, MAX_ID_LEN);
    task.id[MAX_ID_LEN] = '\0';
    strncpy(task.title, argv[1], MAX_TITLE_LEN);
    task.title[MAX_TITLE_LEN] = '\0';
    task.priority = prio;
    task.start = start;
    task.duration = dur;
    store_put(store, &task);
    history_push(hist, "ADD", &task);
    succeed(out, "OK ADD", task.id);
}

void do_update(TaskStore *store, HistoryStack *hist, int argc, char **argv, Output *out) {
    if (argc != 4) {
        out_add(out, "ERR ARG");
        return;
    }
    const char *tid = argv[0];
    if (!check_id(tid)) {
        out_add(out, "ERR ARG");
        return;
    }
    int prio = 0;
    int start = 0;
    int dur = 0;
    if (!parse_int(argv[1], &prio) || !parse_int(argv[2], &start) || !parse_int(argv[3], &dur)) {
        out_add(out, "ERR PARSE");
        return;
    }
    if (!check_priority(prio) || !check_slot(start, dur)) {
        out_add(out, "ERR RANGE");
        return;
    }
    Task *old = store_get(store, tid);
    if (old == NULL) {
        out_add(out, "ERR NOENT");
        return;
    }
    Task saved = *old;
    history_push(hist, "UPDATE", &saved);
    Task fresh = saved;
    fresh.priority = prio;
    fresh.start = start;
    fresh.duration = dur;
    store_put(store, &fresh);
    succeed(out, "OK UPDATE", tid);
}

void do_delete(TaskStore *store, HistoryStack *hist, int argc, char **argv, Output *out) {
    if (argc != 1) {
        out_add(out, "ERR ARG");
        return;
    }
    const char *tid = argv[0];
    if (!check_id(tid)) {
        out_add(out, "ERR ARG");
        return;
    }
    Task *task = store_get(store, tid);
    if (task == NULL) {
        out_add(out, "ERR NOENT");
        return;
    }
    history_push(hist, "DEL", task);
    store_remove(store, tid);
    succeed(out, "OK DEL", tid);
}

void do_undo(TaskStore *store, HistoryStack *hist, Output *out) {
    HistoryRecord rec;
    if (!history_pop(hist, &rec)) {
        out_add(out, "ERR STATE");
        return;
    }
    if (strcmp(rec.op, "ADD") == 0) {
        store_remove(store, rec.task.id);
    } else {
        store_put(store, &rec.task);
    }
    char buf[MAX_OUT_WIDTH];
    snprintf(buf, sizeof(buf), "OK UNDO %s %s", rec.task.id, rec.op);
    out_add(out, buf);
}
