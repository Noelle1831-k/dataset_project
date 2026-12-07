#include "common.hpp"

namespace engine {

Registry::Registry() {
    for (int i = 0; i < KIND_COUNT; ++i) {
        counts_[KINDS[i]] = 0;
    }
}

i64 Registry::count() const {
    return static_cast<i64>(bodies_.size());
}

bool Registry::has(const std::string &id) const {
    return bodies_.find(id) != bodies_.end();
}

const Body *Registry::get(const std::string &id) const {
    std::unordered_map<std::string, Body>::const_iterator it = bodies_.find(id);
    if (it == bodies_.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Registry::add(const Body &body) {
    if (bodies_.find(body.id) != bodies_.end()) {
        return false;
    }
    bodies_[body.id] = body;
    counts_[body.kind] += 1;
    return true;
}

void Registry::replace(const Body &body) {
    std::unordered_map<std::string, Body>::iterator it = bodies_.find(body.id);
    if (it != bodies_.end()) {
        counts_[it->second.kind] -= 1;
    }
    counts_[body.kind] += 1;
    bodies_[body.id] = body;
}

bool Registry::remove(const std::string &id, Body &out) {
    std::unordered_map<std::string, Body>::iterator it = bodies_.find(id);
    if (it == bodies_.end()) {
        return false;
    }
    out = it->second;
    counts_[out.kind] -= 1;
    bodies_.erase(it);
    return true;
}

std::vector<Body> Registry::values() const {
    std::vector<Body> out;
    out.reserve(bodies_.size());
    for (std::unordered_map<std::string, Body>::const_iterator it = bodies_.begin();
         it != bodies_.end(); ++it) {
        out.push_back(it->second);
    }
    return out;
}

i64 Registry::kind_count(const std::string &kind) const {
    std::unordered_map<std::string, i64>::const_iterator it = counts_.find(kind);
    if (it == counts_.end()) {
        return 0;
    }
    return it->second;
}

}  // namespace engine
