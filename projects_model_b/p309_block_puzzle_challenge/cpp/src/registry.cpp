#include "common.hpp"

using namespace std;
using namespace engine;

Run *Registry::create(i64 level, i64 target) {
    i64 id = next_id_++;
    auto result = runs_.emplace(id, make_run(id, level, target));
    active_id_ = id;
    return &result.first->second;
}

Run *Registry::get(i64 id) {
    auto it = runs_.find(id);
    return it == runs_.end() ? nullptr : &it->second;
}

Run *Registry::active() {
    if (active_id_ < 0) return nullptr;
    return get(active_id_);
}

i64 Registry::abandon_active() {
    Run *run = active();
    if (run != nullptr && run->status == "active") {
        run->status = "abandoned";
        return run->id;
    }
    return -1;
}

vector<Run *> Registry::ordered() {
    vector<Run *> result;
    for (auto &entry : runs_) result.push_back(&entry.second);
    return result;
}

size_t Registry::total() const {
    return runs_.size();
}

size_t Registry::status_count(const string &status) const {
    size_t count = 0;
    for (const auto &entry : runs_) {
        if (entry.second.status == status) ++count;
    }
    return count;
}

Status Registry::probe(i64 id) const {
    return runs_.find(id) == runs_.end() ? Status::NotFound : Status::Ok;
}
