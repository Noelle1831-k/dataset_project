#include "app.hpp"

void history_push(History &journal, const HistoryEntry &entry) {
    journal.entries.push_back(entry);
    if (static_cast<int>(journal.entries.size()) > journal.limit) {
        journal.entries.erase(journal.entries.begin());
        journal.dropped += 1;
    }
}

const HistoryEntry *history_peek(const History &journal) {
    if (journal.entries.empty()) {
        return NULL;
    }
    return &journal.entries[journal.entries.size() - 1];
}

bool history_pop(History &journal, HistoryEntry &out) {
    if (journal.entries.empty()) {
        return false;
    }
    out = journal.entries[journal.entries.size() - 1];
    journal.entries.pop_back();
    return true;
}

static bool needs_capacity(const std::string &kind) {
    return kind == "DEL" || kind == "PURGE";
}

std::string history_replay(Store &store, History &journal) {
    const HistoryEntry *peeked = history_peek(journal);
    if (peeked == NULL) {
        return "ERR EMPTY_HISTORY";
    }
    if (needs_capacity(peeked->kind) && store_is_full(store)) {
        return "ERR CAPACITY";
    }
    HistoryEntry entry;
    if (!history_pop(journal, entry)) {
        return "ERR EMPTY_HISTORY";
    }
    if (entry.kind == "ADD") {
        store_drop(store, entry.id);
        return "OK UNDO ADD " + std::to_string(entry.id);
    }
    if (entry.kind == "UPDATE") {
        Dir *record = store_find_mut(store, entry.id);
        if (record == NULL) {
            return "ERR NOT_FOUND";
        }
        record->size = entry.before;
        return "OK UNDO UPDATE " + std::to_string(entry.id) + " " + std::to_string(record->size);
    }
    if (entry.kind == "DEL") {
        for (size_t index = 0; index < entry.records.size(); index += 1) {
            store_insert(store, entry.records[index]);
        }
        long long size = entry.records.empty() ? 0 : entry.records[0].size;
        return "OK UNDO DEL " + std::to_string(entry.id) + " " + std::to_string(size);
    }
    long long restored = 0;
    for (size_t index = 0; index < entry.records.size(); index += 1) {
        store_insert(store, entry.records[index]);
        restored += 1;
    }
    return "OK UNDO PURGE " + entry.owner + " " + std::to_string(restored);
}
