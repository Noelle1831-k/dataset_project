#include "app.hpp"

using namespace std;

int Dataset::total() const {
    return (int)tokens.size();
}

map<string, int> Dataset::token_counts() const {
    map<string, int> counts;
    for (const string &token : tokens) {
        counts[token] += 1;
    }
    return counts;
}

Store::Store() {
}

Dataset *Store::get(const string &ds_id) {
    map<string, Dataset>::iterator found = data.find(ds_id);
    if (found == data.end()) {
        return nullptr;
    }
    return &found->second;
}

int Store::count() const {
    return (int)data.size();
}

vector<string> Store::sorted_ids() const {
    vector<string> ids;
    for (const auto &entry : data) {
        ids.push_back(entry.first);
    }
    return ids;
}

bool Store::can_create() const {
    return (int)data.size() < MAX_DATASETS;
}

Dataset *Store::create(const string &ds_id) {
    if (!can_create()) {
        return nullptr;
    }
    Dataset dataset;
    dataset.ds_id = ds_id;
    data[ds_id] = dataset;
    return &data[ds_id];
}

void Store::remove(const string &ds_id) {
    data.erase(ds_id);
}
