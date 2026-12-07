#include "app.hpp"
#include <algorithm>
using namespace std;

ClassRec *Store::get(const string &ident) {
    for (ClassRec &rec : items) {
        if (rec.id == ident) { return &rec; }
    }
    return nullptr;
}

void Store::put(const ClassRec &rec) {
    auto it = lower_bound(items.begin(), items.end(), rec.id,
        [](const ClassRec &item, const string &key) { return item.id < key; });
    if (it != items.end() && it->id == rec.id) {
        *it = rec;
    } else {
        items.insert(it, rec);
    }
}

bool Store::remove(const string &ident) {
    for (size_t index = 0; index < items.size(); index += 1) {
        if (items[index].id == ident) {
            items.erase(items.begin() + static_cast<long long>(index));
            return true;
        }
    }
    return false;
}

int Store::count() const {
    return static_cast<int>(items.size());
}

vector<ClassRec> Store::ordered() const {
    return items;
}
