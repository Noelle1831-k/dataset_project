#include "common.hpp"

#include <stdexcept>

using namespace std;

namespace engine {

void Registry::clear() {
    items_.clear();
    added_ = 0;
    eliminated_ = 0;
}

void Registry::add(const Target &target) {
    if (items_.find(target.ident) != items_.end()) {
        throw runtime_error("DUPLICATE");
    }
    if (items_.size() >= 128) {
        throw runtime_error("FULL");
    }
    items_[target.ident] = target;
    ++added_;
}

Target *Registry::find(const string &ident) {
    auto it = items_.find(ident);
    return it == items_.end() ? nullptr : &it->second;
}

Target &Registry::require(const string &ident) {
    Target *target = find(ident);
    if (target == nullptr) {
        throw runtime_error("NOT_FOUND");
    }
    return *target;
}

i64 Registry::active_count() const {
    i64 count = 0;
    for (const auto &entry : items_) {
        if (entry.second.active()) {
            ++count;
        }
    }
    return count;
}

i64 Registry::total() const {
    return static_cast<i64>(items_.size());
}

i64 Registry::added() const {
    return added_;
}

i64 Registry::eliminated() const {
    return eliminated_;
}

void Registry::mark_eliminated() {
    ++eliminated_;
}

const unordered_map<string, Target> &Registry::items() const {
    return items_;
}

unordered_map<string, Target> Registry::snapshot() const {
    return items_;
}

void Registry::restore(const unordered_map<string, Target> &items,
                       i64 added, i64 eliminated) {
    items_ = items;
    added_ = added;
    eliminated_ = eliminated;
}

}  // namespace engine
