#include "app.hpp"

namespace dsx {

std::size_t Store::count() const {
    return datasets.size();
}

Dataset *Store::find(const std::string &name) {
    std::map<std::string, Dataset>::iterator it = datasets.find(name);
    if (it == datasets.end()) {
        return nullptr;
    }
    return &it->second;
}

Dataset *Store::create(const std::string &name) {
    std::pair<std::map<std::string, Dataset>::iterator, bool> placed =
        datasets.emplace(name, Dataset(name));
    if (!placed.second) {
        return nullptr;
    }
    order.push_back(name);
    return &placed.first->second;
}

int Store::rowIndex(const Dataset &dataset, int rid) const {
    int index = 0;
    while (index < static_cast<int>(dataset.records.size())) {
        if (dataset.records[static_cast<std::size_t>(index)].rid == rid) {
            return index;
        }
        index += 1;
    }
    return -1;
}

bool Store::removeAt(Dataset &dataset, int index, Record &out) {
    if (index < 0 || index >= static_cast<int>(dataset.records.size())) {
        return false;
    }
    std::size_t at = static_cast<std::size_t>(index);
    out = dataset.records[at];
    dataset.records.erase(dataset.records.begin() + at);
    return true;
}

void Store::insertAt(Dataset &dataset, const Record &record, int index) {
    int at = index;
    if (at < 0 || at > static_cast<int>(dataset.records.size())) {
        at = static_cast<int>(dataset.records.size());
    }
    dataset.records.insert(dataset.records.begin() + at, record);
}

int Store::allocate(Dataset &dataset) {
    int rid = dataset.nextId;
    dataset.nextId += 1;
    return rid;
}

}  // namespace dsx
