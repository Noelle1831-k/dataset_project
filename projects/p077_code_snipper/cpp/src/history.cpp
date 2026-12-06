#include "app.hpp"

static void history_push(History &hist, const UndoEntry &entry) {
    hist.entries.push_back(entry);
    while (hist.entries.size() > 256) {
        hist.entries.erase(hist.entries.begin());
    }
}

void history_record_add(History &hist, const std::string &id) {
    UndoEntry entry;
    entry.kind = "add";
    entry.id = id;
    entry.has_before = false;
    history_push(hist, entry);
}

void history_record_update(History &hist, const std::string &id,
                           const Snippet &before) {
    UndoEntry entry;
    entry.kind = "update";
    entry.id = id;
    entry.has_before = true;
    entry.before = before;
    history_push(hist, entry);
}

void history_record_delete(History &hist, const std::string &id,
                           const Snippet &before) {
    UndoEntry entry;
    entry.kind = "delete";
    entry.id = id;
    entry.has_before = true;
    entry.before = before;
    history_push(hist, entry);
}

int history_size(const History &hist) {
    return static_cast<int>(hist.entries.size());
}

static void history_restore(Store &st, const UndoEntry &entry) {
    store_remove(st, entry.id);
    if (!entry.has_before) {
        return;
    }
    Snippet snip = entry.before;
    store_put(st, snip);
}

int history_undo(History &hist, Store &st, int count) {
    int applied = 0;
    while (applied < count && !hist.entries.empty()) {
        UndoEntry entry = hist.entries.back();
        hist.entries.pop_back();
        history_restore(st, entry);
        applied += 1;
    }
    return applied;
}
