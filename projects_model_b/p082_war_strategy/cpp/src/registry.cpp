#include "common.hpp"

using namespace std;

namespace engine {

void Registry::clear() {
    items.clear();
}

bool Registry::has(const string &id) const {
    for (const Territory &territory : items) {
        if (territory.id == id) {
            return true;
        }
    }
    return false;
}

void Registry::add(const Territory &territory) {
    if (has(territory.id)) {
        fail(Status::Duplicate, territory.id);
    }
    items.push_back(territory);
}

Territory &Registry::require(const string &id) {
    for (Territory &territory : items) {
        if (territory.id == id) {
            return territory;
        }
    }
    fail(Status::NotFound, id);
}

vector<Territory> Registry::allItems() const {
    vector<Territory> rows = items;
    sort(rows.begin(), rows.end(), [](const Territory &left,
                                      const Territory &right) {
        return left.id < right.id;
    });
    return rows;
}

vector<OwnerTotal> Registry::ownerTotals() const {
    unordered_map<string, size_t> index;
    vector<OwnerTotal> totals;
    for (const Territory &territory : items) {
        auto found = index.find(territory.owner);
        if (found == index.end()) {
            index[territory.owner] = totals.size();
            OwnerTotal row;
            row.owner = territory.owner;
            totals.push_back(row);
            found = index.find(territory.owner);
        }
        OwnerTotal &row = totals[found->second];
        row.territories += 1;
        row.troops += territory.troops;
        row.income += territory.income;
        row.gold += territory.gold;
        row.defense += territory.defense;
        row.fort += territory.fort;
        row.develop += territory.develop;
    }
    sort(totals.begin(), totals.end(), [](const OwnerTotal &left,
                                          const OwnerTotal &right) {
        return left.owner < right.owner;
    });
    return totals;
}

void Registry::restore(const vector<Territory> &frameItems) {
    items = frameItems;
}

size_t Registry::count() const {
    return items.size();
}

}  // namespace engine
