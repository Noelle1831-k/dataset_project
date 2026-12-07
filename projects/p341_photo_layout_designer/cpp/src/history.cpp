// Undo / redo journal built from full-tile snapshots.

#include "app.hpp"

using namespace std;

namespace app {

void history_init(History &hist) {
    hist.undo_stack.clear();
    hist.redo_stack.clear();
}

bool history_record(History &hist, const string &kind, const Snapshot &before,
                    const Snapshot &after) {
    if (static_cast<int>(hist.undo_stack.size()) >= MAX_DEPTH) {
        hist.undo_stack.erase(hist.undo_stack.begin());
    }
    Entry entry;
    entry.kind = kind;
    entry.before = before;
    entry.after = after;
    hist.undo_stack.push_back(entry);
    hist.redo_stack.clear();
    return true;
}

static Entry invert_entry(const Entry &entry) {
    Entry flipped;
    flipped.kind = entry.kind;
    flipped.before = entry.after;
    flipped.after = entry.before;
    return flipped;
}

bool history_take_undo(History &hist, Entry &out) {
    if (hist.undo_stack.empty()) {
        return false;
    }
    Entry entry = hist.undo_stack.back();
    hist.undo_stack.pop_back();
    hist.redo_stack.push_back(entry);
    out = invert_entry(entry);
    return true;
}

bool history_take_redo(History &hist, Entry &out) {
    if (hist.redo_stack.empty()) {
        return false;
    }
    Entry entry = hist.redo_stack.back();
    hist.redo_stack.pop_back();
    hist.undo_stack.push_back(entry);
    out = entry;
    return true;
}

void history_apply(Store &st, const Entry &entry) {
    const Snapshot *ref = NULL;
    if (entry.after.has) {
        ref = &entry.after;
    } else if (entry.before.has) {
        ref = &entry.before;
    }
    if (ref == NULL) {
        return;
    }
    if (!entry.after.has) {
        store_drop(st, ref->tile.tid);
        return;
    }
    store_put(st, entry.after.tile);
}

}
