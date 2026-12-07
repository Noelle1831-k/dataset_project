#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

Journal::Journal(size_t limit) : limit_(limit) {}

void Journal::record(const Colony &colony) {
    snapshots_.push_back({colony.id, colony});
    if (snapshots_.size() > limit_) {
        snapshots_.pop_front();
    }
}

optional<Colony> Journal::undo(Registry &repo, const string &id) {
    for (size_t i = snapshots_.size(); i > 0; --i) {
        size_t index = i - 1;
        if (snapshots_[index].first != id) {
            continue;
        }
        Colony restored = snapshots_[index].second;
        snapshots_.erase(snapshots_.begin() + static_cast<deque<Colony>::difference_type>(index));
        repo.replace(restored);
        return restored;
    }
    return nullopt;
}

size_t Journal::depth() const {
    return snapshots_.size();
}

} // namespace engine
