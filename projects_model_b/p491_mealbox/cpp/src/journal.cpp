#include "common.hpp"

namespace engine {

void JournalLog::capture(const Subscriber& user) {
    Snapshot snapshot;
    snapshot.version = user.version;
    snapshot.day = user.day;
    snapshot.window = user.window;
    snapshot.selections = user.selections;
    histories[user.uid].push_back(snapshot);
}

void JournalLog::restore(Subscriber& user) {
    auto found = histories.find(user.uid);
    if (found == histories.end() || found->second.empty()) {
        throw DomainError{Status::Empty};
    }
    const Snapshot& snapshot = found->second.back();
    user.version = snapshot.version;
    user.day = snapshot.day;
    user.window = snapshot.window;
    user.selections = snapshot.selections;
    found->second.pop_back();
}

size_t JournalLog::depth(const string& uid) const {
    auto found = histories.find(uid);
    if (found == histories.end()) {
        return 0;
    }
    return found->second.size();
}

}  // namespace engine
