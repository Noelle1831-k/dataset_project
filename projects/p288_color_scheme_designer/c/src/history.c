#include "app.h"

int verify_record(const HistoryRecord *record) {
    if (strcmp(record->op, "ADD") != 0 && strcmp(record->op, "SET") != 0 &&
        strcmp(record->op, "DEL") != 0) {
        return 0;
    }
    if (record->id[0] == '\0') {
        return 0;
    }
    if (strcmp(record->op, "ADD") != 0 && !record->has_prev) {
        return 0;
    }
    return 1;
}

const char *apply_inverse(Store *store, const HistoryRecord *record) {
    if (strcmp(record->op, "ADD") == 0) {
        Item removed;
        store_remove(store, record->id, &removed);
        return "ADD";
    }
    store_insert(store, &record->prev);
    if (strcmp(record->op, "DEL") == 0) {
        return "DEL";
    }
    return "SET";
}

void undo(Store *store, Output *out) {
    HistoryRecord record;
    if (!pop_history(store, &record)) {
        out_push(out, "ERR EMPTY_HISTORY");
        return;
    }
    if (!verify_record(&record)) {
        out_push(out, "ERR HISTORY_CORRUPT");
        return;
    }
    const char *op = apply_inverse(store, &record);
    out_push(out, "OK UNDO %s", op);
}
