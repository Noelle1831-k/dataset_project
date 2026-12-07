/* Bounded undo stack recording inverse snapshots of successful mutations. */

#include "app.h"

void history_init(History *history)
{
    int index = 0;
    history->depth = 0;
    for (index = 0; index < HISTORY_LIMIT; index++) {
        history->entries[index].has_vehicle = 0;
        history->entries[index].action[0] = '\0';
        memset(&history->entries[index].vehicle, 0, sizeof(Vehicle));
    }
}

int history_depth(const History *history)
{
    return history->depth;
}

bool history_record(History *history, const char *action, const Vehicle *vehicle)
{
    int index = 0;
    if (strcmp(action, "ADD") != 0 && strcmp(action, "UPDATE") != 0 && strcmp(action, "DEL") != 0) {
        return false;
    }
    if (history->depth >= HISTORY_LIMIT) {
        for (index = 1; index < HISTORY_LIMIT; index++) {
            history->entries[index - 1] = history->entries[index];
        }
        history->depth = HISTORY_LIMIT - 1;
    }
    memset(&history->entries[history->depth], 0, sizeof(Entry));
    strncpy(history->entries[history->depth].action, action, sizeof(history->entries[0].action) - 1);
    if (vehicle != NULL) {
        history->entries[history->depth].vehicle = *vehicle;
        history->entries[history->depth].has_vehicle = 1;
    }
    history->depth++;
    return true;
}

void cmd_undo(Store *store, History *history)
{
    Entry *entry = NULL;
    if (history->depth == 0) {
        printf("ERR EMPTY_HISTORY\n");
        return;
    }
    history->depth--;
    entry = &history->entries[history->depth];
    if (strcmp(entry->action, "ADD") == 0) {
        Vehicle removed;
        memset(&removed, 0, sizeof(removed));
        store_remove(store, entry->vehicle.id, &removed);
        printf("OK UNDO ADD %s\n", entry->vehicle.id);
        return;
    }
    if (strcmp(entry->action, "UPDATE") == 0) {
        store_replace(store, &entry->vehicle);
        printf("OK UNDO UPDATE %s\n", entry->vehicle.id);
        return;
    }
    if (strcmp(entry->action, "DEL") == 0) {
        if (!store_add(store, &entry->vehicle)) {
            printf("ERR CAPACITY\n");
            return;
        }
        printf("OK UNDO DEL %s\n", entry->vehicle.id);
        return;
    }
    printf("ERR EMPTY_HISTORY\n");
}
