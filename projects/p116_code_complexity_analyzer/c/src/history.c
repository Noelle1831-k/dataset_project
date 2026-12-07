#include "app.h"

void history_init(History *hist) {
    hist->size = 0;
}

static void drop_oldest(History *hist) {
    int idx = 0;
    if (hist->size == 0) {
        return;
    }
    if (hist->entries[0].kind == ACT_DEL) {
        item_free(hist->entries[0].snapshot);
    }
    idx = 0;
    while (idx + 1 < hist->size) {
        hist->entries[idx] = hist->entries[idx + 1];
        idx += 1;
    }
    hist->size -= 1;
}

void history_push(History *hist, Action action) {
    while (hist->size >= HIST_MAX) {
        drop_oldest(hist);
    }
    hist->entries[hist->size] = action;
    hist->size += 1;
}

int history_pop(History *hist, Action *out) {
    if (hist->size == 0) {
        return 0;
    }
    hist->size -= 1;
    *out = hist->entries[hist->size];
    hist->entries[hist->size].snapshot = NULL;
    return 1;
}

void history_clear(History *hist) {
    int idx = 0;
    for (idx = 0; idx < hist->size; idx += 1) {
        if (hist->entries[idx].kind == ACT_DEL) {
            item_free(hist->entries[idx].snapshot);
            hist->entries[idx].snapshot = NULL;
        }
    }
    hist->size = 0;
}

void cmd_undo(Store *store, History *hist) {
    Action action;
    Item *item = NULL;
    int ok = 0;
    memset(&action, 0, sizeof(action));
    ok = history_pop(hist, &action);
    if (!ok) {
        printf("ERR NO_HISTORY\n");
        return;
    }
    if (action.kind == ACT_ADD) {
        store_remove(store, action.id);
    } else if (action.kind == ACT_UPDATE) {
        item = store_get(store, action.id);
        if (item != NULL) {
            item_set_field(item, action.field, action.old_value);
        }
    } else if (action.kind == ACT_DEL) {
        if (!store_put(store, action.snapshot)) {
            item_free(action.snapshot);
        }
        action.snapshot = NULL;
    } else {
        printf("ERR NO_HISTORY\n");
        return;
    }
    printf("OK UNDO %s\n", action.id);
}
