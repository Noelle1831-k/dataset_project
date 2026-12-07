#include "app.h"

void store_init(Store *store) {
    store_reset(store, "", 0);
}

void store_reset(Store *store, const char *sport, int capacity) {
    copy_text(store->sport, sizeof(store->sport), sport);
    store->capacity = capacity;
    store->initialized = sport[0] != '\0';
    store->athlete_count = 0;
    store->record_count = 0;
    store->order_count = 0;
    store->history_count = 0;
    if (store->history != NULL) {
        free(store->history);
        store->history = NULL;
    }
    store->history_capacity = 0;
}

Athlete *store_find_athlete(Store *store, const char *ath_id) {
    for (int idx = 0; idx < store->athlete_count; idx += 1) {
        if (strcmp(store->athletes[idx].ath_id, ath_id) == 0) {
            return &store->athletes[idx];
        }
    }
    return NULL;
}

Record *store_find_record(Store *store, int rid) {
    for (int idx = 0; idx < store->record_count; idx += 1) {
        if (store->records[idx].rid == rid) {
            return &store->records[idx];
        }
    }
    return NULL;
}

int store_roster_size(const Store *store) {
    return store->athlete_count;
}

int store_record_size(const Store *store) {
    return store->record_count;
}

void store_attach_record(Store *store, const Record *record) {
    if (store->record_count >= MAX_RECORDS || store->order_count >= MAX_RECORDS) {
        return;
    }
    store->records[store->record_count] = *record;
    store->record_count += 1;
    store->order[store->order_count] = record->rid;
    store->order_count += 1;
}

void store_detach_record(Store *store, int rid) {
    for (int idx = 0; idx < store->record_count; idx += 1) {
        if (store->records[idx].rid == rid) {
            for (int move = idx; move + 1 < store->record_count; move += 1) {
                store->records[move] = store->records[move + 1];
            }
            store->record_count -= 1;
            break;
        }
    }
    for (int idx = 0; idx < store->order_count; idx += 1) {
        if (store->order[idx] == rid) {
            for (int move = idx; move + 1 < store->order_count; move += 1) {
                store->order[move] = store->order[move + 1];
            }
            store->order_count -= 1;
            break;
        }
    }
}
