#include "app.hpp"

using namespace std;

Entry Entry::clone() const {
    Entry copy;
    copy.id = id;
    copy.kind = kind;
    copy.amount = amount;
    copy.day = day;
    copy.category = category;
    return copy;
}

string Entry::line() const {
    return id + " " + kind + " " + to_string(amount) + " " + to_string(day) + " " + category;
}

Store make_store() {
    Store store;
    store.capacity = kCapacity;
    return store;
}

size_t row_count(const Store &store) {
    return store.rows.size();
}

bool has_room(const Store &store) {
    return row_count(store) < store.capacity;
}

int find_index(const Store &store, const string &ident) {
    for (size_t index = 0; index < store.rows.size(); ++index) {
        if (store.rows[index].id == ident) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

Entry *find_row(Store &store, const string &ident) {
    int index = find_index(store, ident);
    if (index < 0) {
        return nullptr;
    }
    return &store.rows[static_cast<size_t>(index)];
}

void put_row(Store &store, const Entry &entry) {
    int index = find_index(store, entry.id);
    if (index >= 0) {
        store.rows[static_cast<size_t>(index)] = entry;
        return;
    }
    store.rows.push_back(entry);
}

bool drop_row(Store &store, const string &ident, Entry &out) {
    int index = find_index(store, ident);
    if (index < 0) {
        return false;
    }
    size_t position = static_cast<size_t>(index);
    out = store.rows[position];
    store.rows.erase(store.rows.begin() + static_cast<long>(position));
    return true;
}
