#include "common.hpp"

namespace engine {

void Journal::record(const std::string &cid, const Snapshot &snapshot) {
    history_[cid].push_back(snapshot);
    depths_[cid] = depths_.count(cid) == 0 ? 1 : depths_[cid] + 1;
}

bool Journal::rollback(const std::string &cid, Snapshot &out) {
    auto found = history_.find(cid);
    if (found == history_.end() || found->second.empty()) return false;
    out = found->second.back();
    found->second.pop_back();
    depths_[cid] = static_cast<int>(found->second.size());
    return true;
}

int Journal::depth(const std::string &cid) const {
    auto found = depths_.find(cid);
    return found == depths_.end() ? 0 : found->second;
}

bool Journal::has_history(const std::string &cid) const {
    auto found = history_.find(cid);
    return found != history_.end() && !found->second.empty();
}

void Journal::discard(const std::string &cid) {
    history_.erase(cid);
    depths_.erase(cid);
}

}  // namespace engine
