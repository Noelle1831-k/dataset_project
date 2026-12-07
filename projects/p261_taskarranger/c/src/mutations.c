#include "app.h"

static void fill_task(Task *task, char args[][MAX_TOKEN], int priority, int duration, int start) {
    memset(task, 0, sizeof(Task));
    copy_text(task->task_id, sizeof(task->task_id), args[0]);
    copy_text(task->title, sizeof(task->title), args[1]);
    copy_text(task->category, sizeof(task->category), args[2]);
    task->priority = priority;
    task->duration = duration;
    task->start = start;
}

const char *do_add(Store *store, char args[][MAX_TOKEN], int nargs) {
    if (nargs != 6) {
        return "ARGS";
    }
    if (!valid_id(args[0])) {
        return "ID";
    }
    if (store_find(store, args[0]) != NULL) {
        return "DUP";
    }
    if (!valid_title(args[1])) {
        return "TITLE";
    }
    if (!valid_category(args[2])) {
        return "CAT";
    }
    int priority = 0;
    if (!parse_int(args[3], &priority) || !valid_priority(priority)) {
        return "PRIO";
    }
    int duration = 0;
    if (!parse_int(args[4], &duration) || !valid_duration(duration)) {
        return "DUR";
    }
    int start = 0;
    if (!parse_int(args[5], &start) || !valid_start(start) || !valid_span(start, duration)) {
        return "START";
    }
    if (start >= 0 && store_overlaps(store, start, duration, "")) {
        return "OVERLAP";
    }
    Task task;
    fill_task(&task, args, priority, duration, start);
    if (!store_add(store, &task)) {
        return "FULL";
    }
    return NULL;
}

const char *do_update(Store *store, char args[][MAX_TOKEN], int nargs) {
    if (nargs != 4) {
        return "ARGS";
    }
    if (!valid_id(args[0])) {
        return "ID";
    }
    Task *task = store_find(store, args[0]);
    if (task == NULL) {
        return "NOID";
    }
    int priority = 0;
    if (!parse_int(args[1], &priority) || !valid_priority(priority)) {
        return "PRIO";
    }
    int duration = 0;
    if (!parse_int(args[2], &duration) || !valid_duration(duration)) {
        return "DUR";
    }
    int start = 0;
    if (!parse_int(args[3], &start) || !valid_start(start) || !valid_span(start, duration)) {
        return "START";
    }
    if (start >= 0 && store_overlaps(store, start, duration, args[0])) {
        return "OVERLAP";
    }
    task->priority = priority;
    task->duration = duration;
    task->start = start;
    return NULL;
}

const char *do_delete(Store *store, char args[][MAX_TOKEN], int nargs) {
    if (nargs != 1) {
        return "ARGS";
    }
    if (!valid_id(args[0])) {
        return "ID";
    }
    if (store_find(store, args[0]) == NULL) {
        return "NOID";
    }
    store_remove(store, args[0]);
    return NULL;
}

const char *do_schedule(Store *store, char args[][MAX_TOKEN], int nargs) {
    if (nargs != 2) {
        return "ARGS";
    }
    if (!valid_id(args[0])) {
        return "ID";
    }
    Task *task = store_find(store, args[0]);
    if (task == NULL) {
        return "NOID";
    }
    int start = 0;
    if (!parse_int(args[1], &start) || !valid_start(start) || !valid_span(start, task->duration)) {
        return "START";
    }
    if (start >= 0 && store_overlaps(store, start, task->duration, args[0])) {
        return "OVERLAP";
    }
    task->start = start;
    return NULL;
}
