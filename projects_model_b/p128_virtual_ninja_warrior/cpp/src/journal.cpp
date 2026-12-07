#include "common.hpp"

using namespace std;

namespace engine {

void Journal::record(MutationKind kind, const string& ident,
                     const Ninja* previous) {
    Entry entry;
    entry.kind = kind;
    entry.ident = ident;
    if (previous != nullptr) {
        entry.previous = clone_ninja(*previous);
    }
    entries_.push_back(entry);
}

size_t Journal::depth() const {
    return entries_.size();
}

i64 Journal::rollback(i64 steps, Registry& registry) {
    if (entries_.empty()) {
        throw ProtocolError{"EMPTY"};
    }
    if (steps > static_cast<i64>(entries_.size())) {
        throw ProtocolError{"RANGE"};
    }
    for (i64 index = 0; index < steps; ++index) {
        Entry entry = entries_.back();
        entries_.pop_back();
        if (entry.kind == MutationKind::ADD) {
            registry.remove(entry.ident);
            continue;
        }
        if (entry.previous.has_value()) {
            registry.put(*entry.previous);
        }
    }
    return steps;
}

}  // namespace engine
