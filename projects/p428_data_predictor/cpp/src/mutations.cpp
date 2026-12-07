#include "app.hpp"

std::string mut_add(Store &store, History &history, int record_id,
                    int x1, int x2, int y) {
    if (store_find(store, record_id) != NULL) {
        return "ERR DUP";
    }
    if (store_size(store) >= kCapacity) {
        return "ERR CAP";
    }
    Row row(record_id, x1, x2, y);
    if (!store_add(store, row)) {
        return "ERR CAP";
    }
    history_record_add(history, record_id);
    return "";
}

std::string mut_update(Store &store, History &history, int record_id,
                       int x1, int x2, int y) {
    Row *old = store_find(store, record_id);
    if (old == NULL) {
        return "ERR ID";
    }
    history_record_update(history, *old);
    Row row(record_id, x1, x2, y);
    if (!store_replace(store, row)) {
        return "ERR ID";
    }
    return "";
}

std::string mut_delete(Store &store, History &history, int record_id) {
    Row *old = store_find(store, record_id);
    if (old == NULL) {
        return "ERR ID";
    }
    history_record_delete(history, *old);
    if (!store_remove(store, record_id)) {
        return "ERR ID";
    }
    return "";
}
