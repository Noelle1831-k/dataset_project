#include "app.h"

static void set_item(Item *item, const char *ident, const char *metric, long long value) {
    size_t i = 0;
    while (ident[i] != '\0' && i < MAX_ID_LEN) {
        item->ident[i] = ident[i];
        i++;
    }
    item->ident[i] = '\0';
    i = 0;
    while (metric[i] != '\0' && i < MAX_METRIC_LEN) {
        item->metric[i] = metric[i];
        i++;
    }
    item->metric[i] = '\0';
    item->value = value;
}

void cmd_add(Store *store, History *history, const char *ident,
             const char *metric, long long value) {
    Item item;
    set_item(&item, ident, metric, value);
    if (!store_add(store, &item)) {
        printf("ERR DUP\n");
        return;
    }
    history_record_add(history, &item);
    printf("OK ADD %s\n", ident);
}

void cmd_update(Store *store, History *history, const char *ident, long long value) {
    long long old_value = 0;
    if (!store_update(store, ident, value, &old_value)) {
        printf("ERR MISSING\n");
        return;
    }
    history_record_update(history, ident, old_value);
    printf("OK UPDATE %s %lld\n", ident, value);
}

void cmd_delete(Store *store, History *history, const char *ident) {
    Item removed;
    if (!store_remove(store, ident, &removed)) {
        printf("ERR MISSING\n");
        return;
    }
    history_record_delete(history, &removed);
    printf("OK DEL %s\n", ident);
}

void cmd_undo(Store *store, History *history) {
    if (history_empty(history)) {
        printf("ERR EMPTY\n");
        return;
    }
    HistoryEntry action;
    if (!history_undo(store, history, &action)) {
        printf("ERR EMPTY\n");
        return;
    }
    printf("OK UNDO %s %s\n", action.kind, action.ident);
}
