#include "app.h"

void history_init(History *history) {
    history->entries = NULL;
    history->count = 0;
    history->cap = 0;
}

void history_free(History *history) {
    size_t index;
    for (index = 0; index < history->count; index += 1) {
        free(history->entries[index].assets);
        free(history->entries[index].alerts);
    }
    free(history->entries);
    history->entries = NULL;
    history->count = 0;
    history->cap = 0;
}

static bool grow_history(History *history) {
    if (history->count < history->cap) {
        return true;
    }
    size_t next = history->cap == 0 ? 8 : history->cap * 2;
    HistoryEntry *grown = (HistoryEntry *)realloc(history->entries, next * sizeof(HistoryEntry));
    if (grown == NULL) {
        return false;
    }
    history->entries = grown;
    history->cap = next;
    return true;
}

bool history_push(History *history, const Store *store,
                  const char *action, int target_id) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    strncpy(entry.action, action, ACTION_SIZE - 1);
    entry.target_id = target_id;
    entry.asset_count = store->asset_count;
    entry.alert_count = store->alert_count;
    entry.next_alert_id = store->next_alert_id;
    if (entry.asset_count > 0) {
        entry.assets = (Asset *)malloc(entry.asset_count * sizeof(Asset));
        if (entry.assets == NULL) {
            return false;
        }
        memcpy(entry.assets, store->assets, entry.asset_count * sizeof(Asset));
    }
    if (entry.alert_count > 0) {
        entry.alerts = (Alert *)malloc(entry.alert_count * sizeof(Alert));
        if (entry.alerts == NULL) {
            free(entry.assets);
            return false;
        }
        memcpy(entry.alerts, store->alerts, entry.alert_count * sizeof(Alert));
    }
    if (!grow_history(history)) {
        free(entry.assets);
        free(entry.alerts);
        return false;
    }
    history->entries[history->count] = entry;
    history->count += 1;
    return true;
}

void history_undo(History *history, Store *store, FILE *out) {
    if (!history_can_undo(history)) {
        fprintf(out, "ERR EMPTY\n");
        return;
    }
    HistoryEntry *entry = &history->entries[history->count - 1];
    char action[ACTION_SIZE];
    int target_id = entry->target_id;
    strncpy(action, entry->action, ACTION_SIZE - 1);
    action[ACTION_SIZE - 1] = '\0';
    Asset *new_assets = NULL;
    Alert *new_alerts = NULL;
    if (entry->asset_count > 0) {
        new_assets = (Asset *)malloc(entry->asset_count * sizeof(Asset));
        if (new_assets == NULL) {
            fprintf(out, "ERR ARG\n");
            return;
        }
        memcpy(new_assets, entry->assets, entry->asset_count * sizeof(Asset));
    }
    if (entry->alert_count > 0) {
        new_alerts = (Alert *)malloc(entry->alert_count * sizeof(Alert));
        if (new_alerts == NULL) {
            free(new_assets);
            fprintf(out, "ERR ARG\n");
            return;
        }
        memcpy(new_alerts, entry->alerts, entry->alert_count * sizeof(Alert));
    }
    free(store->assets);
    free(store->alerts);
    store->assets = new_assets;
    store->asset_count = entry->asset_count;
    store->asset_cap = entry->asset_count;
    store->alerts = new_alerts;
    store->alert_count = entry->alert_count;
    store->alert_cap = entry->alert_count;
    store->next_alert_id = entry->next_alert_id;
    free(entry->assets);
    free(entry->alerts);
    entry->assets = NULL;
    entry->alerts = NULL;
    history->count -= 1;
    fprintf(out, "OK UNDO %s %d\n", action, target_id);
}

bool history_can_undo(const History *history) {
    return history->count > 0;
}

size_t history_depth(const History *history) {
    return history->count;
}
