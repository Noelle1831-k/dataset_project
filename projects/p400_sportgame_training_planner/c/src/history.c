#include "app.h"

static void fill_action(Action *slot, int kind, int item_id, const char *name, int sets, int reps, int load) {
    slot->kind = kind;
    slot->item_id = item_id;
    snprintf(slot->name, sizeof(slot->name), "%s", name);
    slot->sets = sets;
    slot->reps = reps;
    slot->load = load;
}

void history_init(History *history) {
    history->start = 0;
    history->count = 0;
}

void history_clear(History *history) {
    history->start = 0;
    history->count = 0;
}

void history_record(History *history, int kind, int item_id, const char *name, int sets, int reps, int load) {
    if (history->count < MAX_DEPTH) {
        int pos = (history->start + history->count) % MAX_DEPTH;
        fill_action(&history->entries[pos], kind, item_id, name, sets, reps, load);
        history->count += 1;
        return;
    }
    fill_action(&history->entries[history->start], kind, item_id, name, sets, reps, load);
    history->start = (history->start + 1) % MAX_DEPTH;
}

void history_undo(Store *store, History *history) {
    if (history->count == 0) {
        print_err(ERR_NO_UNDO);
        return;
    }
    int pos = (history->start + history->count - 1) % MAX_DEPTH;
    Action action = history->entries[pos];
    history->count -= 1;
    if (action.kind == ADD_KIND) {
        int slot = store_index_of(store, action.item_id);
        if (slot < 0) {
            print_err(ERR_NOTFOUND);
            return;
        }
        store_remove_at(store, slot);
        printf("OK UNDO ADD %d\n", action.item_id);
        return;
    }
    if (action.kind == UPDATE_KIND) {
        int slot = store_index_of(store, action.item_id);
        if (slot < 0) {
            print_err(ERR_NOTFOUND);
            return;
        }
        Item *item = &store->items[slot];
        item->sets = action.sets;
        item->reps = action.reps;
        item->load = action.load;
        printf("OK UNDO UPDATE %d\n", action.item_id);
        return;
    }
    Item restored;
    restored.item_id = action.item_id;
    snprintf(restored.name, sizeof(restored.name), "%s", action.name);
    restored.sets = action.sets;
    restored.reps = action.reps;
    restored.load = action.load;
    store_insert_item(store, &restored);
    printf("OK UNDO DEL %d\n", action.item_id);
}
