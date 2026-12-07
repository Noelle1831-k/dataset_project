#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal(size_t limit) : limit_(limit == 0 ? 1 : limit) {}

void Journal::record(const Registry& registry) {
    history_.push_back(clone_notes(registry.notes()));
    if (history_.size() > limit_) {
        history_.erase(history_.begin());
    }
}

Status Journal::rollback(size_t steps, Registry& registry) {
    if (steps == 0 || steps > history_.size()) {
        return Status::Range;
    }
    Snapshot target = history_[history_.size() - steps];
    history_.erase(history_.end() - static_cast<ptrdiff_t>(steps), history_.end());
    registry.restore(target);
    return Status::Ok;
}

size_t Journal::depth() const {
    return history_.size();
}

void Journal::clear() {
    history_.clear();
}
