#include "app.hpp"

#include <algorithm>

using namespace std;

int Store::size() const {
    return (int)items.size();
}

bool Store::has(const string &wid) const {
    for (size_t i = 0; i < items.size(); i += 1) {
        if (items[i].id == wid) {
            return true;
        }
    }
    return false;
}

Item *Store::get(const string &wid) {
    for (size_t i = 0; i < items.size(); i += 1) {
        if (items[i].id == wid) {
            return &items[i];
        }
    }
    return nullptr;
}

void Store::put(const Item &rec) {
    for (size_t i = 0; i < items.size(); i += 1) {
        if (items[i].id == rec.id) {
            items[i] = rec;
            return;
        }
    }
    items.push_back(rec);
}

bool Store::remove(const string &wid) {
    for (size_t i = 0; i < items.size(); i += 1) {
        if (items[i].id == wid) {
            items.erase(items.begin() + (long)i);
            return true;
        }
    }
    return false;
}

vector<Item> Store::ordered() const {
    vector<Item> out = items;
    sort(out.begin(), out.end(), [](const Item &a, const Item &b) {
        return a.id < b.id;
    });
    return out;
}

int Store::cultureCount() const {
    vector<string> seen;
    for (size_t i = 0; i < items.size(); i += 1) {
        bool found = false;
        for (size_t j = 0; j < seen.size(); j += 1) {
            if (seen[j] == items[i].culture) {
                found = true;
                break;
            }
        }
        if (!found) {
            seen.push_back(items[i].culture);
        }
    }
    return (int)seen.size();
}
