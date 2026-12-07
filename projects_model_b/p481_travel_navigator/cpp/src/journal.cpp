#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record_add(const Route &route) {
    entries_.push_back(Entry{"ADD", route, ""});
}

void Journal::record_update(const Route &route) {
    entries_.push_back(Entry{"UPDATE", route, ""});
}

void Journal::record_remove(const string &id) {
    entries_.push_back(Entry{"REMOVE", Route{}, id});
}

size_t Journal::version() const {
    return entries_.size();
}

Status Journal::restore(Registry &registry, i64 target) {
    if (target < 0 || static_cast<size_t>(target) > entries_.size()) {
        return Status::Version;
    }
    map<string, Route> rebuilt;
    for (size_t index = 0; index < static_cast<size_t>(target); ++index) {
        const Entry &entry = entries_[index];
        if (entry.op == "REMOVE") {
            rebuilt.erase(entry.id);
        } else {
            rebuilt[entry.route.id] = entry.route;
        }
    }
    registry.replace_all(rebuilt);
    entries_.resize(static_cast<size_t>(target));
    return Status::Ok;
}

string Journal::last_operation() const {
    return entries_.empty() ? "EMPTY" : entries_.back().op;
}
