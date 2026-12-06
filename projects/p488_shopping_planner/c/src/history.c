#include "app.h"

HistoryEntry g_undo[MAX_HISTORY];
int g_undo_count = 0;

static const char *kind_name(int kind) {
    if (kind == KIND_LIST_ADD) {
        return "LIST_ADD";
    }
    if (kind == KIND_ITEM_ADD) {
        return "ITEM_ADD";
    }
    if (kind == KIND_ITEM_UPDATE) {
        return "ITEM_UPDATE";
    }
    if (kind == KIND_ITEM_REMOVE) {
        return "ITEM_REMOVE";
    }
    return "CHECK";
}

static void record_entry(const HistoryEntry *entry) {
    int pos = 0;
    if (g_undo_count >= MAX_HISTORY) {
        for (pos = 0; pos + 1 < g_undo_count; ++pos) {
            g_undo[pos] = g_undo[pos + 1];
        }
        g_undo_count -= 1;
    }
    g_undo[g_undo_count] = *entry;
    g_undo_count += 1;
}

void reset_history(void) {
    g_undo_count = 0;
}

void push_list_add(int list_id) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(HistoryEntry));
    entry.kind = KIND_LIST_ADD;
    entry.list_id = list_id;
    record_entry(&entry);
}

void push_item_add(int item_id) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(HistoryEntry));
    entry.kind = KIND_ITEM_ADD;
    entry.item_id = item_id;
    record_entry(&entry);
}

void push_item_update(const Item *item) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(HistoryEntry));
    entry.kind = KIND_ITEM_UPDATE;
    entry.item_id = item->id;
    entry.qty = item->qty;
    entry.price = item->price;
    entry.priority = item->priority;
    record_entry(&entry);
}

void push_item_remove(const Item *item) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(HistoryEntry));
    entry.kind = KIND_ITEM_REMOVE;
    entry.item_id = item->id;
    entry.record = *item;
    record_entry(&entry);
}

void push_check(int item_id) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(HistoryEntry));
    entry.kind = KIND_CHECK;
    entry.item_id = item_id;
    record_entry(&entry);
}

void undo_command(void) {
    HistoryEntry entry;
    Item *target = NULL;
    if (g_undo_count <= 0) {
        printf("ERR EMPTY_HISTORY\n");
        return;
    }
    g_undo_count -= 1;
    entry = g_undo[g_undo_count];
    if (entry.kind == KIND_LIST_ADD) {
        remove_list(entry.list_id);
    } else if (entry.kind == KIND_ITEM_ADD) {
        remove_item(entry.item_id);
    } else if (entry.kind == KIND_ITEM_UPDATE) {
        target = find_item(entry.item_id);
        if (target != NULL) {
            target->qty = entry.qty;
            target->price = entry.price;
            target->priority = entry.priority;
        }
    } else if (entry.kind == KIND_ITEM_REMOVE) {
        add_item(&entry.record);
    } else if (entry.kind == KIND_CHECK) {
        target = find_item(entry.item_id);
        if (target != NULL) {
            target->done = 0;
        }
    }
    printf("OK UNDO %s\n", kind_name(entry.kind));
}
