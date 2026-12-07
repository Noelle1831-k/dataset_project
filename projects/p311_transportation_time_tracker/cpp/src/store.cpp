#include "app.hpp"

int Store::count() const {
    return static_cast<int>(items.size());
}

Record *Store::get(const std::string &rid) {
    for (std::size_t i = 0; i < items.size(); i += 1) {
        if (items[i].id == rid) {
            return &items[i];
        }
    }
    return nullptr;
}

bool Store::has(const std::string &rid) const {
    for (std::size_t i = 0; i < items.size(); i += 1) {
        if (items[i].id == rid) {
            return true;
        }
    }
    return false;
}

bool Store::insert(const Record &rec) {
    if (count() >= capacity) {
        return false;
    }
    items.push_back(rec);
    return true;
}

void Store::replace(const Record &rec) {
    for (std::size_t i = 0; i < items.size(); i += 1) {
        if (items[i].id == rec.id) {
            items[i] = rec;
            return;
        }
    }
    items.push_back(rec);
}

bool Store::remove(const std::string &rid) {
    for (std::size_t i = 0; i < items.size(); i += 1) {
        if (items[i].id == rid) {
            items.erase(items.begin() + static_cast<std::ptrdiff_t>(i));
            return true;
        }
    }
    return false;
}

std::vector<Record> Store::all() const {
    std::vector<Record> out = items;
    std::sort(out.begin(), out.end(), [](const Record &a, const Record &b) {
        return a.id < b.id;
    });
    return out;
}
