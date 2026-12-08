#include "common.hpp"

#include <stdexcept>

using namespace std;

namespace engine {
namespace {
constexpr size_t kMaxSnapshots = 256;
}

void Journal::clear() {
    entries_.clear();
}

void Journal::record(const string &label, const Mission &mission,
                     const Registry &registry) {
    if (entries_.size() >= kMaxSnapshots) {
        entries_.pop_front();
    }
    Snapshot snapshot;
    snapshot.label = label;
    snapshot.mission = mission;
    snapshot.items = registry.snapshot();
    snapshot.added = registry.added();
    snapshot.eliminated = registry.eliminated();
    entries_.push_back(snapshot);
}

Snapshot Journal::undo() {
    if (entries_.empty()) {
        throw runtime_error("EMPTY_HISTORY");
    }
    Snapshot snapshot = entries_.back();
    entries_.pop_back();
    return snapshot;
}

i64 Journal::depth() const {
    return static_cast<i64>(entries_.size());
}

}  // namespace engine
