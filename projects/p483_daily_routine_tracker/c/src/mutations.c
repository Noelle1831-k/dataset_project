#include "app.h"

int cmd_add(Store *store, History *history, char **argv, int argc, char *out, int cap, Error *err) {
    if (!need_args(argc, 5, err)) {
        return 0;
    }
    char rid[17];
    char name[33];
    int duration = 0;
    int priority = 0;
    int energy = 0;
    if (!parse_id(argv[0], rid, err)) {
        return 0;
    }
    if (!parse_name(argv[1], name, err)) {
        return 0;
    }
    if (!parse_int(argv[2], 1, 1440, &duration, err)) {
        return 0;
    }
    if (!parse_int(argv[3], 1, 5, &priority, err)) {
        return 0;
    }
    if (!parse_int(argv[4], 1, 100, &energy, err)) {
        return 0;
    }
    if (store_find(store, rid) >= 0) {
        return set_error(err, "ERR DUP");
    }
    if (store->count >= MAX_ROUTINES) {
        return set_error(err, "ERR RANGE");
    }
    Routine item;
    memset(&item, 0, sizeof(item));
    snprintf(item.rid, sizeof(item.rid), "%s", rid);
    snprintf(item.name, sizeof(item.name), "%s", name);
    item.duration = duration;
    item.priority = priority;
    item.energy = energy;
    if (!history_record(history, store, "ADD")) {
        return set_error(err, "ERR RANGE");
    }
    store_insert(store, &item, err);
    snprintf(out, (size_t)cap, "OK ADD %s", rid);
    return 1;
}

int cmd_update(Store *store, History *history, char **argv, int argc, char *out, int cap, Error *err) {
    if (!need_args(argc, 4, err)) {
        return 0;
    }
    int index = store_get(store, argv[0], err);
    if (index < 0) {
        return 0;
    }
    int duration = 0;
    int priority = 0;
    int energy = 0;
    if (!parse_int(argv[1], 1, 1440, &duration, err)) {
        return 0;
    }
    if (!parse_int(argv[2], 1, 5, &priority, err)) {
        return 0;
    }
    if (!parse_int(argv[3], 1, 100, &energy, err)) {
        return 0;
    }
    if (!history_record(history, store, "UPD")) {
        return set_error(err, "ERR RANGE");
    }
    store->items[index].duration = duration;
    store->items[index].priority = priority;
    store->items[index].energy = energy;
    snprintf(out, (size_t)cap, "OK UPD %s", store->items[index].rid);
    return 1;
}

int cmd_delete(Store *store, History *history, char **argv, int argc, char *out, int cap, Error *err) {
    if (!need_args(argc, 1, err)) {
        return 0;
    }
    int index = store_get(store, argv[0], err);
    if (index < 0) {
        return 0;
    }
    char rid[17];
    snprintf(rid, sizeof(rid), "%s", store->items[index].rid);
    if (!history_record(history, store, "DEL")) {
        return set_error(err, "ERR RANGE");
    }
    store_remove(store, index);
    snprintf(out, (size_t)cap, "OK DEL %s", rid);
    return 1;
}

int cmd_log(Store *store, History *history, char **argv, int argc, char *out, int cap, Error *err) {
    if (!need_args(argc, 3, err)) {
        return 0;
    }
    int index = store_get(store, argv[0], err);
    if (index < 0) {
        return 0;
    }
    int completed = 0;
    int actual = 0;
    if (!parse_status(argv[1], &completed, err)) {
        return 0;
    }
    if (!parse_int(argv[2], 0, 1440, &actual, err)) {
        return 0;
    }
    if (!history_record(history, store, "LOG")) {
        return set_error(err, "ERR RANGE");
    }
    Routine *item = &store->items[index];
    if (completed) {
        item->ok += 1;
        item->streak += 1;
        item->total_min += actual;
    } else {
        item->skip += 1;
        item->streak = 0;
    }
    snprintf(out, (size_t)cap, "OK LOG %s %d", item->rid, item->streak);
    return 1;
}

int cmd_undo(Store *store, History *history, char *out, int cap, Error *err) {
    char label[8];
    if (!history_undo(history, store, label, (int)sizeof(label))) {
        return set_error(err, "ERR EMPTY");
    }
    snprintf(out, (size_t)cap, "OK UNDO %s", label);
    return 1;
}
