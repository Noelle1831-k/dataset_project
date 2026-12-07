#include "app.hpp"

static const int MAX_HISTORY = 512;

void history_init(History *hist) {
    hist->entries.clear();
}

void history_push(History *hist, const Action &action) {
    while (static_cast<int>(hist->entries.size()) >= MAX_HISTORY) {
        hist->entries.erase(hist->entries.begin());
    }
    hist->entries.push_back(action);
}

bool history_pop(History *hist, Action *out) {
    if (hist->entries.empty()) {
        return false;
    }
    *out = hist->entries.back();
    hist->entries.pop_back();
    return true;
}

int history_size(const History *hist) {
    return static_cast<int>(hist->entries.size());
}

std::string undo_last(Store *store, History *hist) {
    Action action;
    if (!history_pop(hist, &action)) {
        return "ERR NO_HISTORY";
    }
    if (action.kind == "add") {
        store_remove(store, action.id);
    } else if (action.kind == "update") {
        Item *item = store_get(store, action.id);
        if (item != NULL) {
            if (action.field == "loc") {
                item->loc = action.old_value;
            } else if (action.field == "branches") {
                item->branches = action.old_value;
            } else if (action.field == "loops") {
                item->loops = action.old_value;
            } else if (action.field == "depth") {
                item->depth = action.old_value;
            } else if (action.field == "dupes") {
                item->dupes = action.old_value;
            }
        }
    } else if (action.kind == "del" && action.has_item) {
        store_put(store, action.item);
    } else {
        return "ERR NO_HISTORY";
    }
    return "OK UNDO " + action.id;
}
