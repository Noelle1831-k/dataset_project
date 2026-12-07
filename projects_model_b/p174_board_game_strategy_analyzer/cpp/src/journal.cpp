#include "common.hpp"
using namespace std;
namespace engine {
void JournalLog::record(const Registry& registry) {
    frames_.push_back(registry.snapshot());
}
size_t JournalLog::depth() const {
    return frames_.size();
}
bool JournalLog::empty() const {
    return frames_.empty();
}
i64 JournalLog::rollback(Registry& registry, i64 steps) {
    size_t actual = min(static_cast<size_t>(steps), frames_.size());
    if (actual > 0) {
        registry.restore(frames_[frames_.size() - actual]);
        frames_.erase(frames_.end() - static_cast<ptrdiff_t>(actual), frames_.end());
    }
    return static_cast<i64>(actual);
}
void JournalLog::clear() {
    frames_.clear();
}
}
