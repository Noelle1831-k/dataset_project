#include "common.hpp"

using namespace std;

namespace engine {

void JournalLog::record(const Image& image) {
    history_[image.id].push_back(cloneImage(image));
}

i64 JournalLog::depth(const string& id) const {
    auto found = history_.find(id);
    return found == history_.end() ? 0 : static_cast<i64>(found->second.size());
}

void JournalLog::clear(const string& id) {
    history_.erase(id);
}

string JournalLog::rewind(Registry& registry, const string& id, i64 steps) {
    auto found = history_.find(id);
    if (found == history_.end() || found->second.empty()) {
        return "EMPTY";
    }
    if (steps < 1) {
        return "RANGE";
    }
    if (steps > static_cast<i64>(found->second.size())) {
        return "LIMIT";
    }
    size_t offset = found->second.size() - static_cast<size_t>(steps);
    Image snapshot = cloneImage(found->second[offset]);
    found->second.erase(found->second.begin() + static_cast<long>(offset),
                        found->second.end());
    registry.replace(snapshot);
    return "";
}

}  // namespace engine
