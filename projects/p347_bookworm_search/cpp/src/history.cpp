#include "app.hpp"

using namespace std;

void history_init(History& hist) {
    hist.entries.clear();
    hist.limit = HISTORY_LIMIT;
}

void history_push(History& hist, const Entry& entry) {
    hist.entries.push_back(entry);
    while (static_cast<int>(hist.entries.size()) > hist.limit) {
        hist.entries.erase(hist.entries.begin());
    }
}

void history_record_add(History& hist, const Book& book) {
    Entry entry;
    entry.op = "ADD";
    entry.id = book.id;
    entry.has_old = false;
    entry.old = book;
    history_push(hist, entry);
}

void history_record_update(History& hist, const string& id, const Book& old_book) {
    Entry entry;
    entry.op = "UPDATE";
    entry.id = id;
    entry.has_old = true;
    entry.old = old_book;
    history_push(hist, entry);
}

void history_record_delete(History& hist, const Book& book) {
    Entry entry;
    entry.op = "DEL";
    entry.id = book.id;
    entry.has_old = true;
    entry.old = book;
    history_push(hist, entry);
}

bool history_pop(History& hist, Entry& out) {
    if (hist.entries.empty()) {
        return false;
    }
    out = hist.entries.back();
    hist.entries.pop_back();
    return true;
}

MutationResult perform_undo(Store& lib, History& hist) {
    MutationResult result;
    result.ok = false;
    Entry entry;
    if (!history_pop(hist, entry)) {
        result.message = ERR_EMPTY_HISTORY;
        return result;
    }
    if (entry.op == "ADD") {
        store_drop(lib, entry.id);
    } else if (entry.op == "UPDATE") {
        Book* book = store_get(lib, entry.id);
        if (book == NULL) {
            if (!store_insert(lib, entry.old)) {
                result.message = ERR_LIMIT;
                return result;
            }
        } else {
            *book = entry.old;
        }
    } else if (entry.op == "DEL") {
        if (store_has(lib, entry.id)) {
            store_drop(lib, entry.id);
        }
        if (store_full(lib)) {
            result.message = ERR_LIMIT;
            return result;
        }
        store_reinsert(lib, entry.old);
    }
    result.ok = true;
    result.message = "OK UNDO " + entry.op + "|" + entry.id;
    return result;
}
