#include "app.hpp"

#include <algorithm>

using namespace std;

Tx *LedgerStore::find(int ident) {
    for (size_t index = 0; index < items.size(); index++) {
        if (items[index].id == ident) {
            return &items[index];
        }
    }
    return nullptr;
}

bool LedgerStore::insert(const Tx &item) {
    if (find(item.id) != nullptr) {
        return false;
    }
    items.push_back(item);
    return true;
}

bool LedgerStore::replace(const Tx &item) {
    Tx *target = find(item.id);
    if (target == nullptr) {
        return false;
    }
    *target = item;
    return true;
}

bool LedgerStore::remove(int ident, Tx &removed) {
    for (size_t index = 0; index < items.size(); index++) {
        if (items[index].id == ident) {
            removed = items[index];
            items.erase(items.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}

void LedgerStore::restore(const Tx &item) {
    Tx *target = find(item.id);
    if (target != nullptr) {
        *target = item;
    } else {
        items.push_back(item);
    }
}

vector<Tx> LedgerStore::ordered() const {
    vector<Tx> result = items;
    sort(result.begin(), result.end(), [](const Tx &left, const Tx &right) {
        if (left.date != right.date) {
            return left.date < right.date;
        }
        return left.id < right.id;
    });
    return result;
}

int LedgerStore::count() const {
    return static_cast<int>(items.size());
}
