#include "common.hpp"

namespace engine {

void Registry::add(const Runner &runner) {
    index_[runner.rid] = items_.size();
    items_.push_back(runner);
}

Runner *Registry::get(const std::string &rid) {
    auto it = index_.find(rid);
    if (it == index_.end()) {
        return nullptr;
    }
    return &items_[it->second];
}

const Runner *Registry::get(const std::string &rid) const {
    auto it = index_.find(rid);
    if (it == index_.end()) {
        return nullptr;
    }
    return &items_[it->second];
}

std::vector<Runner> &Registry::items() {
    return items_;
}

const std::vector<Runner> &Registry::items() const {
    return items_;
}

size_t Registry::count() const {
    return items_.size();
}

StatusCounts Registry::status_counts() const {
    StatusCounts counts;
    for (const Runner &runner : items_) {
        if (runner.status == "ACTIVE") {
            counts.active += 1;
        } else if (runner.status == "DOWNED") {
            counts.downed += 1;
        } else {
            counts.extracted += 1;
        }
    }
    return counts;
}

Snapshot Registry::snapshot() const {
    Snapshot snap;
    snap.tick = tick;
    snap.runners.reserve(items_.size());
    for (const Runner &runner : items_) {
        snap.runners.push_back(clone_runner(runner));
    }
    return snap;
}

void Registry::restore(const Snapshot &snapshot) {
    tick = snapshot.tick;
    items_ = snapshot.runners;
    index_.clear();
    for (size_t position = 0; position < items_.size(); ++position) {
        index_[items_[position].rid] = position;
    }
}

}  // namespace engine
