#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

bool Registry::add(const Scale &scale, Status &status) {
    if (items_.count(scale.id) != 0) {
        status = Status::Exists;
        return false;
    }
    if (items_.size() >= 64) {
        status = Status::Full;
        return false;
    }
    items_.emplace(scale.id, scale);
    return true;
}

bool Registry::replace(const Scale &scale, Status &status) {
    auto found = items_.find(scale.id);
    if (found == items_.end()) {
        status = Status::NotFound;
        return false;
    }
    found->second = scale;
    return true;
}

bool Registry::remove(const string &scale_id, Status &status) {
    auto found = items_.find(scale_id);
    if (found == items_.end()) {
        status = Status::NotFound;
        return false;
    }
    items_.erase(found);
    return true;
}

const Scale *Registry::get(const string &scale_id) const {
    auto found = items_.find(scale_id);
    return found == items_.end() ? nullptr : &found->second;
}

vector<Scale> Registry::allScales() const {
    vector<Scale> scales;
    scales.reserve(items_.size());
    for (const auto &entry : items_) {
        scales.push_back(entry.second);
    }
    sort(scales.begin(), scales.end(), [](const Scale &left, const Scale &right) {
        return left.id < right.id;
    });
    return scales;
}

size_t Registry::count() const {
    return items_.size();
}

RegistryState Registry::exportState() const {
    RegistryState state;
    state.revision = revision;
    for (const Scale &scale : allScales()) {
        state.scales.push_back(scale.toState());
    }
    return state;
}

void Registry::loadState(const RegistryState &state) {
    items_.clear();
    for (const ScaleState &row : state.scales) {
        Scale scale = Scale::fromState(row);
        items_.emplace(scale.id, scale);
    }
    revision = state.revision;
}

} // namespace engine
