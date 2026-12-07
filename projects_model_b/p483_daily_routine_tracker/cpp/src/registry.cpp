#include "common.hpp"

#include <algorithm>

using namespace std;

namespace engine {

Routine *Registry::find(const string &id) {
    auto found = index_.find(id);
    if (found == index_.end()) {
        return nullptr;
    }
    return &routines_[found->second];
}

bool Registry::contains(const string &id) const {
    return index_.count(id) != 0;
}

void Registry::add(const Routine &routine) {
    index_[routine.id] = routines_.size();
    routines_.push_back(routine);
}

bool Registry::remove(const string &id) {
    auto found = index_.find(id);
    if (found == index_.end()) {
        return false;
    }
    routines_.erase(routines_.begin() + static_cast<long>(found->second));
    index_.clear();
    for (size_t index = 0; index < routines_.size(); ++index) {
        index_[routines_[index].id] = index;
    }
    return true;
}

i64 Registry::bump_version() {
    version_ += 1;
    return version_;
}

i64 Registry::version() const {
    return version_;
}

size_t Registry::count() const {
    return routines_.size();
}

const vector<Routine> &Registry::routines() const {
    return routines_;
}

Snapshot Registry::snapshot() const {
    Snapshot copy;
    copy.version = version_;
    copy.routines = routines_;
    return copy;
}

void Registry::restore(const Snapshot &snapshot) {
    version_ = snapshot.version;
    routines_ = snapshot.routines;
    index_.clear();
    for (size_t index = 0; index < routines_.size(); ++index) {
        index_[routines_[index].id] = index;
    }
}

} // namespace engine
