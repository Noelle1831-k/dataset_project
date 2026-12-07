#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(const string &record_id, const Record *snapshot) {
    if (snapshot == nullptr) {
        stacks_[record_id].push_back(nullopt);
    } else {
        stacks_[record_id].push_back(optional<Record>(*snapshot));
    }
}

size_t JournalLog::depth(const string &record_id) const {
    auto found = stacks_.find(record_id);
    if (found == stacks_.end()) {
        return 0;
    }
    return found->second.size();
}

vector<optional<Record>> JournalLog::consume(const string &record_id, i64 steps) {
    vector<optional<Record>> result;
    auto found = stacks_.find(record_id);
    if (found == stacks_.end() || steps < 1 ||
        static_cast<size_t>(steps) > found->second.size()) {
        return result;
    }
    for (i64 index = 0; index < steps; ++index) {
        result.push_back(found->second.back());
        found->second.pop_back();
    }
    return result;
}

size_t JournalLog::snapshot_depth_total() const {
    size_t total = 0;
    for (const auto &entry : stacks_) {
        total += entry.second.size();
    }
    return total;
}
