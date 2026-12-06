#include "app.h"

int history_init(History *history, int capacity) {
    int i;
    history->count = 0;
    history->head = 0;
    for (i = 0; i < MAX_HISTORY; i++) {
        history->entries[i].tasks = calloc((size_t)capacity, sizeof(Task));
        history->entries[i].count = 0;
        if (history->entries[i].tasks == NULL) {
            return 0;
        }
    }
    return 1;
}

void history_destroy(History *history) {
    int i;
    for (i = 0; i < MAX_HISTORY; i++) {
        free(history->entries[i].tasks);
        history->entries[i].tasks = NULL;
    }
    history->count = 0;
    history->head = 0;
}

int history_push(History *history, const Store *store, const char *op) {
    int slot;
    int i;
    Snapshot *entry;
    if (history->count == MAX_HISTORY) {
        history->head = (history->head + 1) % MAX_HISTORY;
        history->count--;
    }
    slot = (history->head + history->count) % MAX_HISTORY;
    entry = &history->entries[slot];
    snprintf(entry->op, sizeof(entry->op), "%s", op);
    entry->count = store->count;
    for (i = 0; i < store->count; i++) {
        entry->tasks[i] = store->tasks[i];
    }
    history->count++;
    return 1;
}

int history_pop(History *history, Store *store, char *op, int op_size) {
    int slot;
    int i;
    Snapshot *entry;
    if (history->count == 0) {
        return 0;
    }
    slot = (history->head + history->count - 1) % MAX_HISTORY;
    entry = &history->entries[slot];
    snprintf(op, (size_t)op_size, "%s", entry->op);
    store->count = entry->count;
    for (i = 0; i < entry->count; i++) {
        store->tasks[i] = entry->tasks[i];
    }
    history->count--;
    return 1;
}

void cmd_undo(Store *store, History *history, const TokenList *tokens) {
    char op[16];
    if (tokens->count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    if (!history_pop(history, store, op, (int)sizeof(op))) {
        printf("ERR EMPTY\n");
        return;
    }
    printf("UNDO %s\n", op);
}
