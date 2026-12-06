#include "app.hpp"

Entry *Store::find(const std::string &entry_id) {
    for (std::size_t index = 0; index < items.size(); ++index) {
        if (items[index].entry_id == entry_id) {
            return &items[index];
        }
    }
    return NULL;
}

bool Store::contains(const std::string &entry_id) const {
    for (std::size_t index = 0; index < items.size(); ++index) {
        if (items[index].entry_id == entry_id) {
            return true;
        }
    }
    return false;
}

int Store::count() const {
    return static_cast<int>(items.size());
}

bool Store::put(const std::string &entry_id, const std::string &category, int minutes) {
    for (std::size_t index = 0; index < items.size(); ++index) {
        if (items[index].entry_id == entry_id) {
            items[index].category = category;
            items[index].minutes = minutes;
            return true;
        }
    }
    if (static_cast<int>(items.size()) >= MAX_ENTRIES) {
        return false;
    }
    Entry entry;
    entry.entry_id = entry_id;
    entry.category = category;
    entry.minutes = minutes;
    items.push_back(entry);
    return true;
}

bool Store::remove(const std::string &entry_id) {
    for (std::size_t index = 0; index < items.size(); ++index) {
        if (items[index].entry_id == entry_id) {
            items.erase(items.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}

std::vector<Entry> Store::entries_by_id() const {
    std::vector<Entry> rows = items;
    std::sort(rows.begin(), rows.end(), [](const Entry &left, const Entry &right) {
        return left.entry_id < right.entry_id;
    });
    return rows;
}

std::vector<std::string> Store::categories() const {
    std::vector<std::string> names;
    for (std::size_t index = 0; index < items.size(); ++index) {
        bool seen = false;
        for (std::size_t probe = 0; probe < names.size(); ++probe) {
            if (names[probe] == items[index].category) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            names.push_back(items[index].category);
        }
    }
    std::sort(names.begin(), names.end());
    return names;
}

int Store::total_minutes() const {
    int total = 0;
    for (std::size_t index = 0; index < items.size(); ++index) {
        total += items[index].minutes;
    }
    return total;
}
