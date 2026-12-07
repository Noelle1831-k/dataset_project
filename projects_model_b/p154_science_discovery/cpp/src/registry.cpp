#include "common.hpp"

namespace engine {
bool Registry::add(const Experiment &experiment) {
    if (items_.size() >= 512 || items_.find(experiment.id) != items_.end()) return false;
    items_.emplace(experiment.id, experiment);
    return true;
}

Experiment *Registry::find(const std::string &id) {
    auto it = items_.find(id);
    return it == items_.end() ? nullptr : &it->second;
}

const Experiment *Registry::find(const std::string &id) const {
    auto it = items_.find(id);
    return it == items_.end() ? nullptr : &it->second;
}

void Registry::put(const Experiment &experiment) {
    items_[experiment.id] = experiment;
}

std::vector<Experiment> Registry::all() const {
    std::vector<Experiment> copy;
    copy.reserve(items_.size());
    for (const auto &entry : items_) copy.push_back(entry.second);
    return copy;
}

int Registry::count() const {
    return static_cast<int>(items_.size());
}

int Registry::visibleCount() const {
    int total = 0;
    for (const auto &entry : items_) {
        if (entry.second.state != ExperimentState::Removed) total += 1;
    }
    return total;
}
}  // namespace engine
