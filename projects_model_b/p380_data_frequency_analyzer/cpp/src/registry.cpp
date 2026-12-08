#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::has(const string &ds_id) const {
    return datasets_.find(ds_id) != datasets_.end();
}

const Dataset *Registry::find(const string &ds_id) const {
    auto found = datasets_.find(ds_id);
    if (found == datasets_.end()) {
        return nullptr;
    }
    return &found->second;
}

Dataset *Registry::find_mut(const string &ds_id) {
    auto found = datasets_.find(ds_id);
    if (found == datasets_.end()) {
        return nullptr;
    }
    return &found->second;
}

size_t Registry::size() const {
    return datasets_.size();
}

Dataset *Registry::create(const string &ds_id, const string &label) {
    if (datasets_.size() >= kMaxDatasets) {
        return nullptr;
    }
    Dataset dataset;
    dataset.ds_id = ds_id;
    dataset.label = label;
    dataset.created = next_seq_;
    next_seq_ += 1;
    datasets_[ds_id] = dataset;
    return &datasets_[ds_id];
}

bool Registry::add_value(Dataset &dataset, i64 value) {
    if (dataset.values.size() >= kMaxObservations) {
        return false;
    }
    dataset.values.push_back(value);
    observations_ += 1;
    return true;
}

Snapshot Registry::snapshot() const {
    Snapshot snap;
    snap.datasets = datasets_;
    snap.observations = observations_;
    snap.revision = revision_;
    snap.next_seq = next_seq_;
    return snap;
}

void Registry::restore(const Snapshot &snap) {
    datasets_ = snap.datasets;
    observations_ = snap.observations;
    revision_ = snap.revision;
    next_seq_ = snap.next_seq;
}
