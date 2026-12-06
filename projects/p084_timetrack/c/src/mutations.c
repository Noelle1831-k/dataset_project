#include "app.h"

void mutation_add(Store *store, History *history, const char *entry_id, const char *category,
                  int minutes, char *out, int out_size) {
    if (store_contains(store, entry_id)) {
        copy_text(out, "ERR DUP", out_size);
        return;
    }
    if (!store_put(store, entry_id, category, minutes)) {
        copy_text(out, "ERR FULL", out_size);
        return;
    }
    history_record(history, entry_id, "", 0, 0);
    snprintf(out, (size_t)out_size, "OK ADD %s", entry_id);
}

void mutation_update(Store *store, History *history, const char *entry_id, const char *category,
                     int minutes, char *out, int out_size) {
    Entry *current = store_find(store, entry_id);
    if (current == NULL) {
        copy_text(out, "ERR NOID", out_size);
        return;
    }
    char previous_category[MAX_TOKEN];
    int previous_minutes = current->minutes;
    copy_text(previous_category, current->category, MAX_TOKEN);
    if (!store_put(store, entry_id, category, minutes)) {
        copy_text(out, "ERR FULL", out_size);
        return;
    }
    history_record(history, entry_id, previous_category, previous_minutes, 1);
    snprintf(out, (size_t)out_size, "OK UPDATE %s", entry_id);
}

void mutation_delete(Store *store, History *history, const char *entry_id, char *out,
                     int out_size) {
    Entry *current = store_find(store, entry_id);
    if (current == NULL) {
        copy_text(out, "ERR NOID", out_size);
        return;
    }
    char previous_category[MAX_TOKEN];
    int previous_minutes = current->minutes;
    copy_text(previous_category, current->category, MAX_TOKEN);
    history_record(history, entry_id, previous_category, previous_minutes, 1);
    store_remove(store, entry_id);
    snprintf(out, (size_t)out_size, "OK DEL %s", entry_id);
}
