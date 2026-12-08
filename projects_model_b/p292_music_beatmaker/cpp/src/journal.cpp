#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::start(const Registry& repo, const Config& config) {
    base_ = Snapshot{repo, config, "BASE"};
}

void Journal::record(const Registry& repo, const Config& config, const string& label) {
    entries_.push_back(Snapshot{repo, config, label});
}

i64 Journal::depth() const {
    return static_cast<i64>(entries_.size());
}

optional<Snapshot> Journal::rollback(i64 count) {
    if (count < 0) throw InputError("RANGE", "negative rollback");
    if (count > static_cast<i64>(entries_.size())) {
        throw InputError("RANGE", "rollback exceeds history");
    }
    if (count == 0) return nullopt;
    if (!base_) throw InputError("RANGE", "missing journal base");
    Snapshot chosen;
    if (count == static_cast<i64>(entries_.size())) {
        chosen = base_.value();
        entries_.clear();
    } else {
        const i64 keep = static_cast<i64>(entries_.size()) - count - 1;
        chosen = entries_[static_cast<size_t>(keep)];
        entries_.resize(static_cast<size_t>(keep + 1));
    }
    return chosen;
}
