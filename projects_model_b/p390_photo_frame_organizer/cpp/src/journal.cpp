#include "common.hpp"

using namespace std;

namespace engine {

JournalLog::JournalLog() {
    snapshots_.push_back({});
    kinds_.push_back("init");
}

i64 JournalLog::version() const {
    return static_cast<i64>(snapshots_.size()) - 1;
}

i64 JournalLog::record(Registry &registry, const string &kind) {
    snapshots_.push_back(registry.snapshot());
    kinds_.push_back(kind);
    return version();
}

i64 JournalLog::history_size() const {
    return static_cast<i64>(snapshots_.size());
}

const vector<Frame> *JournalLog::read(i64 version_number) const {
    if (version_number < 0 || version_number >= static_cast<i64>(snapshots_.size())) {
        return nullptr;
    }
    return &snapshots_[static_cast<size_t>(version_number)];
}

string JournalLog::operation(i64 version_number) const {
    if (version_number < 0 || version_number >= static_cast<i64>(kinds_.size())) {
        return "unknown";
    }
    return kinds_[static_cast<size_t>(version_number)];
}

optional<i64> JournalLog::rollback(Registry &registry, i64 target) {
    const vector<Frame> *snap = read(target);
    if (snap == nullptr) return nullopt;
    registry.restore(*snap);
    if (target == version()) return target;
    return record(registry, "rollback");
}

} // namespace engine
