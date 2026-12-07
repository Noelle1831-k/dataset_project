#include "app.hpp"

void Store::reset() {
    roster.clear();
    party.clear();
}

int Store::find(int id) const {
    for (std::size_t i = 0; i < roster.size(); i += 1) {
        if (roster[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

Character *Store::get(int id) {
    int index = find(id);
    if (index < 0) {
        return NULL;
    }
    return &roster[static_cast<std::size_t>(index)];
}

bool Store::remove(int id) {
    int index = find(id);
    if (index < 0) {
        return false;
    }
    roster.erase(roster.begin() + index);
    for (std::size_t i = 0; i < party.size(); i += 1) {
        if (party[i] == id) {
            party.erase(party.begin() + static_cast<std::ptrdiff_t>(i));
            break;
        }
    }
    return true;
}

std::vector<int> Store::partySorted() const {
    std::vector<int> ids = party;
    std::sort(ids.begin(), ids.end());
    return ids;
}
