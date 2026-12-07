#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::push(const string& uid, const User& snapshot) {
    history[uid].push_back(snapshot);
}

int Journal::depth(const string& uid) const {
    auto found = history.find(uid);
    if (found == history.end()) return 0;
    return static_cast<int>(found->second.size());
}

RollbackResult Journal::rollback(const string& uid, int steps) {
    auto found = history.find(uid);
    if (found == history.end() || found->second.empty()) {
        fail(Status::Empty, "EMPTY");
    }
    if (static_cast<size_t>(steps) > found->second.size()) {
        fail(Status::BadArg, "RANGE");
    }
    const size_t at = found->second.size() - static_cast<size_t>(steps);
    RollbackResult result;
    result.snapshot = found->second[at];
    found->second.erase(found->second.begin() + static_cast<long>(at),
                        found->second.end());
    result.remaining = static_cast<int>(found->second.size());
    return result;
}
