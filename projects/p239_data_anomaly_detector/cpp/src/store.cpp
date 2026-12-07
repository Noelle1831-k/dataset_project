#include "app.hpp"

void datasetInit(Dataset &dataset) {
    dataset.records.clear();
    dataset.capacity = kCapacity;
    dataset.version = 0;
}

int dsCount(const Dataset &dataset) {
    return static_cast<int>(dataset.records.size());
}

bool dsHas(const Dataset &dataset, const std::string &ident) {
    return dataset.records.find(ident) != dataset.records.end();
}

bool dsGet(const Dataset &dataset, const std::string &ident, int &out) {
    std::map<std::string, int>::const_iterator it = dataset.records.find(ident);
    if (it == dataset.records.end()) {
        return false;
    }
    out = it->second;
    return true;
}

void dsPut(Dataset &dataset, const std::string &ident, int value) {
    dataset.records[ident] = value;
}

void dsRemove(Dataset &dataset, const std::string &ident) {
    dataset.records.erase(ident);
}

bool dsCanInsert(const Dataset &dataset, int extra) {
    int total = static_cast<int>(dataset.records.size()) + extra;
    return total <= dataset.capacity;
}

void dsTouch(Dataset &dataset) {
    dataset.version += 1;
}

std::vector<Record> dsPairs(const Dataset &dataset) {
    std::vector<Record> pairs;
    std::map<std::string, int>::const_iterator it = dataset.records.begin();
    while (it != dataset.records.end()) {
        Record record;
        record.id = it->first;
        record.value = it->second;
        pairs.push_back(record);
        ++it;
    }
    return pairs;
}

std::vector<int> dsValues(const Dataset &dataset) {
    std::vector<int> values;
    std::map<std::string, int>::const_iterator it = dataset.records.begin();
    while (it != dataset.records.end()) {
        values.push_back(it->second);
        ++it;
    }
    return values;
}
