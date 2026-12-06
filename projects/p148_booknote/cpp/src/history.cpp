#include "app.hpp"

namespace bn {

namespace {

void push(Store &store, const Action &action) {
    if (store.history.size() >= static_cast<std::size_t>(MAX_HISTORY)) {
        store.history.erase(store.history.begin());
    }
    store.history.push_back(action);
}

void applyInverse(Store &store, const Action &action) {
    if (action.kind == ACT_BOOK) {
        const std::string bid = action.book.bid;
        std::vector<std::string> doomed;
        for (std::size_t i = 0; i < store.notes.size(); i += 1) {
            if (store.notes[i].bid == bid) {
                doomed.push_back(store.notes[i].nid);
            }
        }
        for (std::size_t i = 0; i < doomed.size(); i += 1) {
            dropNote(store, doomed[i]);
        }
        dropBook(store, bid);
        std::vector<Action> kept;
        for (std::size_t i = 0; i < store.history.size(); i += 1) {
            const Action &item = store.history[i];
            if (item.hasBook && item.book.bid == bid) {
                continue;
            }
            if (item.hasNote && item.note.bid == bid) {
                continue;
            }
            kept.push_back(item);
        }
        store.history.swap(kept);
    } else if (action.kind == ACT_NOTE) {
        dropNote(store, action.note.nid);
    } else if (action.kind == ACT_REVISE) {
        int at = noteIndex(store, action.note.nid);
        if (at >= 0) {
            store.notes[at].words = action.oldWords;
            store.notes[at].tag = action.oldTag;
        }
    } else if (action.kind == ACT_DEL) {
        if (!hasNote(store, action.note.nid) &&
            store.notes.size() < static_cast<std::size_t>(MAX_NOTES)) {
            addNote(store, action.note);
        }
    }
}

}  // namespace

void recordBook(Store &store, const Book &book) {
    Action action;
    action.kind = ACT_BOOK;
    action.hasBook = true;
    action.hasNote = false;
    action.book = book;
    action.oldWords = 0;
    push(store, action);
}

void recordNote(Store &store, const Note &note) {
    Action action;
    action.kind = ACT_NOTE;
    action.hasBook = false;
    action.hasNote = true;
    action.note = note;
    action.oldWords = 0;
    push(store, action);
}

void recordRevise(Store &store, const Note &note, int oldWords, const std::string &oldTag) {
    Action action;
    action.kind = ACT_REVISE;
    action.hasBook = false;
    action.hasNote = true;
    action.note = note;
    action.oldWords = oldWords;
    action.oldTag = oldTag;
    push(store, action);
}

void recordDel(Store &store, const Note &note) {
    Action action;
    action.kind = ACT_DEL;
    action.hasBook = false;
    action.hasNote = true;
    action.note = note;
    action.oldWords = 0;
    push(store, action);
}

int undo(Store &store, int k) {
    int target = k;
    if (target > static_cast<int>(store.history.size())) {
        target = static_cast<int>(store.history.size());
    }
    int steps = 0;
    while (steps < target && !store.history.empty()) {
        Action action = store.history.back();
        store.history.pop_back();
        applyInverse(store, action);
        steps += 1;
    }
    return steps;
}

int historyDepth(const Store &store) {
    return static_cast<int>(store.history.size());
}

}  // namespace bn
