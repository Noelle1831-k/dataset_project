#include "app.hpp"

#include <set>

namespace app {

int Store::count() const {
    return static_cast<int>(items.size());
}

Snippet *Store::find(const std::string &sid) {
    for (auto &item : items) {
        if (item.sid == sid) {
            return &item;
        }
    }
    return nullptr;
}

void Store::insert(const Snippet &item) {
    items.push_back(item);
}

bool Store::erase(const std::string &sid) {
    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i].sid == sid) {
            items.erase(items.begin() + static_cast<int>(i));
            return true;
        }
    }
    return false;
}

std::vector<Snippet> Store::snapshot() const {
    return items;
}

void Store::restore(const std::vector<Snippet> &state) {
    items = state;
}

int Store::unique_languages() const {
    std::set<std::string> seen;
    for (const auto &item : items) {
        seen.insert(item.lang);
    }
    return static_cast<int>(seen.size());
}

int Store::unique_tags() const {
    std::set<std::string> seen;
    for (const auto &item : items) {
        for (const auto &tag : item.tags) {
            seen.insert(tag);
        }
    }
    return static_cast<int>(seen.size());
}

}
