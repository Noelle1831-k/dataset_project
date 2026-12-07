#include "app.hpp"

int Dataset::size() const {
    return (int)xs.size();
}

int Store::count() const {
    return (int)items.size();
}

bool Store::atLimit() const {
    return (int)items.size() >= MAX_DATASETS;
}

Dataset *Store::find(const std::string &dsId) {
    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i].id == dsId) {
            return &items[i];
        }
    }
    return NULL;
}

void Store::create(const std::string &dsId, const std::string &name) {
    Dataset item;
    item.id = dsId;
    item.name = name;
    items.push_back(item);
}

void Store::drop(const std::string &dsId) {
    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i].id == dsId) {
            items.erase(items.begin() + (long)i);
            return;
        }
    }
}

std::vector<std::string> Store::sortedIds() const {
    std::vector<std::string> ids;
    for (size_t i = 0; i < items.size(); ++i) {
        ids.push_back(items[i].id);
    }
    std::sort(ids.begin(), ids.end());
    return ids;
}

void History::push(const UndoRec &rec) {
    if ((int)stack.size() >= UNDO_LIMIT) {
        stack.erase(stack.begin());
    }
    stack.push_back(rec);
}

bool History::pop(UndoRec &out) {
    if (stack.empty()) {
        return false;
    }
    out = stack.back();
    stack.pop_back();
    return true;
}
