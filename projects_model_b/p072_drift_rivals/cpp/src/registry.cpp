#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::add(const Rival &rival) {
    if (rivals_.count(rival.id) != 0) throw CommandError("DUPLICATE");
    rivals_.emplace(rival.id, rival);
}

Rival &Registry::find(const string &id) {
    auto found = rivals_.find(id);
    if (found == rivals_.end()) throw CommandError("NOT_FOUND");
    return found->second;
}

void Registry::remove(const string &id) {
    find(id);
    rivals_.erase(id);
}

Snapshot Registry::snapshot() const {
    return rivals_;
}

void Registry::restore(const Snapshot &image) {
    rivals_ = image;
}

size_t Registry::size() const {
    return rivals_.size();
}

i64 Registry::run_total() const {
    i64 total = 0;
    for (const auto &entry : rivals_) total += entry.second.runs;
    return total;
}

i64 Registry::score_total() const {
    i64 total = 0;
    for (const auto &entry : rivals_) total += entry.second.total;
    return total;
}

const Snapshot &Registry::all() const {
    return rivals_;
}
