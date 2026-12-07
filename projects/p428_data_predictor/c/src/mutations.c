#include "app.h"

const char *mut_add(Store *store, History *history, int record_id,
                    int x1, int x2, int y) {
    if (store_find(store, record_id) != NULL) {
        return "ERR DUP";
    }
    if (store_size(store) >= APP_CAPACITY) {
        return "ERR CAP";
    }
    Row row;
    row.id = record_id;
    row.x1 = x1;
    row.x2 = x2;
    row.y = y;
    if (!store_add(store, &row)) {
        return "ERR CAP";
    }
    if (!history_record_add(history, record_id)) {
        store_remove(store, record_id);
        return "ERR CAP";
    }
    return NULL;
}

const char *mut_update(Store *store, History *history, int record_id,
                       int x1, int x2, int y) {
    Row *old = store_find(store, record_id);
    if (old == NULL) {
        return "ERR ID";
    }
    if (!history_record_update(history, old)) {
        return "ERR CAP";
    }
    Row row;
    row.id = record_id;
    row.x1 = x1;
    row.x2 = x2;
    row.y = y;
    if (!store_replace(store, &row)) {
        return "ERR ID";
    }
    return NULL;
}

const char *mut_delete(Store *store, History *history, int record_id) {
    Row *old = store_find(store, record_id);
    if (old == NULL) {
        return "ERR ID";
    }
    if (!history_record_delete(history, old)) {
        return "ERR CAP";
    }
    if (!store_remove(store, record_id)) {
        return "ERR ID";
    }
    return NULL;
}
