#include "common.hpp"

namespace engine {
using namespace std;

void Journal::record(const string &kind, const Segment &before) {
    Change change;
    change.kind = kind;
    change.before = before;
    entries_.push_back(change);
}

size_t Journal::depth() const {
    return entries_.size();
}

vector<Change> Journal::takeLast(i64 steps) {
    if (steps < 1 || static_cast<size_t>(steps) > entries_.size()) {
        throw ProtocolError(Status::BadArg);
    }
    vector<Change> taken;
    taken.reserve(static_cast<size_t>(steps));
    for (i64 index = 0; index < steps; ++index) {
        taken.push_back(entries_.back());
        entries_.pop_back();
    }
    return taken;
}

pair<size_t, size_t> Journal::replay(Registry &registry, i64 steps) {
    if (entries_.empty()) {
        throw ProtocolError(Status::Empty);
    }
    vector<Change> taken = takeLast(steps);
    for (const Change &change : taken) {
        if (change.kind == "REGISTER") {
            registry.remove(change.before.id);
        } else if (change.kind == "UPDATE" || change.kind == "REMOVE") {
            registry.restore(change.before);
        } else {
            throw ProtocolError(Status::Syntax);
        }
    }
    return make_pair(taken.size(), entries_.size());
}

}  // namespace engine
