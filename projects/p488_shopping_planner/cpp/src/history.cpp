#include "app.hpp"

vector<HistoryEntry> undoStack;

static void recordEntry(const HistoryEntry &entry) {
    if ((int)undoStack.size() >= MAX_HISTORY) {
        undoStack.erase(undoStack.begin());
    }
    undoStack.push_back(entry);
}

void resetHistory() {
    undoStack.clear();
}

void pushListAdd(int listId) {
    HistoryEntry entry;
    entry.kind = "LIST_ADD";
    entry.list_id = listId;
    recordEntry(entry);
}

void pushItemAdd(int itemId) {
    HistoryEntry entry;
    entry.kind = "ITEM_ADD";
    entry.item_id = itemId;
    recordEntry(entry);
}

void pushItemUpdate(const Item &item) {
    HistoryEntry entry;
    entry.kind = "ITEM_UPDATE";
    entry.item_id = item.id;
    entry.qty = item.qty;
    entry.price = item.price;
    entry.priority = item.priority;
    recordEntry(entry);
}

void pushItemRemove(const Item &item) {
    HistoryEntry entry;
    entry.kind = "ITEM_REMOVE";
    entry.item_id = item.id;
    entry.record = item;
    recordEntry(entry);
}

void pushCheck(int itemId) {
    HistoryEntry entry;
    entry.kind = "CHECK";
    entry.item_id = itemId;
    recordEntry(entry);
}

void undoCommand() {
    if (undoStack.empty()) {
        printf("ERR EMPTY_HISTORY\n");
        return;
    }
    HistoryEntry entry = undoStack.back();
    undoStack.pop_back();
    if (entry.kind == "LIST_ADD") {
        removeListById(entry.list_id);
    } else if (entry.kind == "ITEM_ADD") {
        removeItemById(entry.item_id);
    } else if (entry.kind == "ITEM_UPDATE") {
        Item *target = findItem(entry.item_id);
        if (target != NULL) {
            target->qty = entry.qty;
            target->price = entry.price;
            target->priority = entry.priority;
        }
    } else if (entry.kind == "ITEM_REMOVE") {
        addItem(entry.record);
    } else if (entry.kind == "CHECK") {
        Item *target = findItem(entry.item_id);
        if (target != NULL) {
            target->done = 0;
        }
    }
    printf("OK UNDO %s\n", entry.kind.c_str());
}
