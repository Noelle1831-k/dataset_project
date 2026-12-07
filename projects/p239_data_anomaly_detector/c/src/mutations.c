#include "app.h"

const char *add_record(Dataset *ds, History *history, const char *id, int value) {
    if (ds_index(ds, id) >= 0) {
        return "DUP_ID";
    }
    if (!ds_can_insert(ds, 1)) {
        return "CAP";
    }
    ds_put(ds, id, value);
    ds_touch(ds);
    InverseOp op;
    make_del(&op, id);
    hist_push(history, &op, 1);
    return NULL;
}

const char *set_record(Dataset *ds, History *history, const char *id, int value) {
    int previous = 0;
    if (!ds_get(ds, id, &previous)) {
        return "NO_ID";
    }
    if (previous == value) {
        return NULL;
    }
    ds_put(ds, id, value);
    ds_touch(ds);
    InverseOp op;
    make_set(&op, id, previous);
    hist_push(history, &op, 1);
    return NULL;
}

const char *del_record(Dataset *ds, History *history, const char *id) {
    int previous = 0;
    if (!ds_get(ds, id, &previous)) {
        return "NO_ID";
    }
    ds_remove(ds, id);
    ds_touch(ds);
    InverseOp op;
    make_set(&op, id, previous);
    hist_push(history, &op, 1);
    return NULL;
}

int batch_limit_ok(int size) {
    return size >= 1 && size <= BATCH_MAX;
}

const char *batch_apply(Dataset *ds, History *history, const Record *entries, int count) {
    int fresh = 0;
    int index = 0;
    while (index < count) {
        int probe = 0;
        int duplicate = 0;
        while (probe < index) {
            if (strcmp(entries[probe].id, entries[index].id) == 0) {
                duplicate = 1;
                break;
            }
            probe += 1;
        }
        if (!duplicate && ds_index(ds, entries[index].id) < 0) {
            fresh += 1;
        }
        index += 1;
    }
    if (!ds_can_insert(ds, fresh)) {
        return "CAP";
    }
    InverseOp inverse[BATCH_MAX];
    int used = 0;
    index = 0;
    while (index < count) {
        int previous = 0;
        if (ds_get(ds, entries[index].id, &previous)) {
            make_set(&inverse[used], entries[index].id, previous);
        } else {
            make_del(&inverse[used], entries[index].id);
        }
        used += 1;
        ds_put(ds, entries[index].id, entries[index].value);
        index += 1;
    }
    ds_touch(ds);
    hist_push(history, inverse, used);
    return NULL;
}
