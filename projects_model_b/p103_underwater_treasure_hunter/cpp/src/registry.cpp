#include "common.hpp"
using namespace std;
using namespace engine;

Registry::Registry(Expedition *state) : state_(state) {}

void Registry::bind(Expedition *state) { state_ = state; }

Artifact *Registry::find(int id) {
    for (Artifact &item : state_->finds) { if (item.id == id) { return &item; } }
    return nullptr;
}

Artifact &Registry::add(const Artifact &artifact) {
    state_->finds.push_back(artifact);
    return state_->finds.back();
}

void Registry::collect(Artifact &artifact) {
    artifact.collected = true;
    state_->cargo_count += 1;
    state_->cargo_weight += artifact.weight;
    state_->cargo_value += artifact.value;
}

void Registry::archive(const RunRecord &record) { state_->runs.push_back(record); }

Counters Registry::counters() const {
    return {static_cast<i64>(state_->finds.size()), static_cast<i64>(state_->runs.size()),
            state_->dives, state_->cargo_count, state_->cargo_weight, state_->cargo_value};
}
