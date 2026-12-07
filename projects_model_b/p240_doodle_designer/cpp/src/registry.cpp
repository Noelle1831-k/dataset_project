#include "common.hpp"

using namespace std;
using namespace engine;

Layer *Registry::get(const string &layer_id) {
    auto found = layers_.find(layer_id);
    return found == layers_.end() ? nullptr : &found->second;
}

const Layer *Registry::get(const string &layer_id) const {
    auto found = layers_.find(layer_id);
    return found == layers_.end() ? nullptr : &found->second;
}

bool Registry::has(const string &layer_id) const {
    return layers_.find(layer_id) != layers_.end();
}

bool Registry::add(const Layer &layer) {
    if (static_cast<i64>(layers_.size()) >= MAX_LAYERS) return false;
    layers_[layer.layer_id] = layer;
    return true;
}

void Registry::remove(const string &layer_id) {
    layers_.erase(layer_id);
}

void Registry::restore(const Layer &layer) {
    layers_[layer.layer_id] = layer;
}

i64 Registry::count() const {
    return static_cast<i64>(layers_.size());
}

i64 Registry::next_z() const {
    i64 largest = -1;
    for (const auto &row : layers_) {
        largest = max(largest, row.second.z);
    }
    return largest + 1;
}

Totals Registry::totals() const {
    Totals totals;
    for (const auto &row : layers_) {
        totals.strokes += row.second.strokes;
        totals.erases += row.second.erases;
        totals.coverage += row.second.coverage;
    }
    return totals;
}

const unordered_map<string, Layer> &Registry::all() const {
    return layers_;
}
