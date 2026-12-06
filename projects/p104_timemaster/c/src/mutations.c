#include "app.h"

const char *add_task(Store *db, char args[][TOKEN_CAP], int nargs) {
    if (nargs != 5) {
        return "ARGS";
    }
    if (!is_id(args[0]) || !is_name(args[1])) {
        return "ARG";
    }
    int priority = 0;
    int duration = 0;
    int slot = 0;
    if (!parse_ranged(args[2], 1, 5, &priority)) {
        return "RANGE";
    }
    if (!parse_ranged(args[3], 1, 480, &duration)) {
        return "RANGE";
    }
    if (!parse_ranged(args[4], 0, 1439, &slot)) {
        return "RANGE";
    }
    if (find_task(db, args[0]) != NULL) {
        return "DUPLICATE";
    }
    Task task;
    make_task(&task, args[0], args[1], priority, duration, slot);
    if (!insert_task(db, &task)) {
        return "FULL";
    }
    Record entry;
    memset(&entry, 0, sizeof(entry));
    snprintf(entry.kind, sizeof(entry.kind), "ADD");
    snprintf(entry.id, sizeof(entry.id), "%s", args[0]);
    entry.has_prev = 0;
    record_action(db, &entry);
    return NULL;
}

const char *update_task(Store *db, char args[][TOKEN_CAP], int nargs) {
    if (nargs != 4) {
        return "ARGS";
    }
    if (!is_id(args[0])) {
        return "ARG";
    }
    int priority = 0;
    int duration = 0;
    int slot = 0;
    if (!parse_ranged(args[1], 1, 5, &priority)) {
        return "RANGE";
    }
    if (!parse_ranged(args[2], 1, 480, &duration)) {
        return "RANGE";
    }
    if (!parse_ranged(args[3], 0, 1439, &slot)) {
        return "RANGE";
    }
    Task *task = find_task(db, args[0]);
    if (task == NULL) {
        return "NOENT";
    }
    Record entry;
    memset(&entry, 0, sizeof(entry));
    snprintf(entry.kind, sizeof(entry.kind), "UPDATE");
    snprintf(entry.id, sizeof(entry.id), "%s", args[0]);
    entry.has_prev = 1;
    entry.prev = *task;
    task->priority = priority;
    task->duration = duration;
    task->slot = slot;
    record_action(db, &entry);
    return NULL;
}

const char *delete_task(Store *db, char args[][TOKEN_CAP], int nargs) {
    if (nargs != 1) {
        return "ARGS";
    }
    if (!is_id(args[0])) {
        return "ARG";
    }
    Task *task = find_task(db, args[0]);
    if (task == NULL) {
        return "NOENT";
    }
    Record entry;
    memset(&entry, 0, sizeof(entry));
    snprintf(entry.kind, sizeof(entry.kind), "DEL");
    snprintf(entry.id, sizeof(entry.id), "%s", args[0]);
    entry.has_prev = 1;
    entry.prev = *task;
    remove_task(db, args[0]);
    record_action(db, &entry);
    return NULL;
}
