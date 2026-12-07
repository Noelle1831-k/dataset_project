#include "app.hpp"

History::History() {
    depthLimit = 64;
}

void History::push(const std::string &cmd, Store &store) {
    if ((int)entries.size() >= depthLimit) {
        entries.erase(entries.begin());
    }
    entries.push_back(std::make_pair(cmd, store.snapshot()));
}

bool History::empty() const {
    return entries.empty();
}

std::string History::undo(Store &store) {
    if (empty()) {
        return "ERR E_EMPTY";
    }
    std::pair<std::string, Snapshot> entry = entries.back();
    entries.pop_back();
    store.restore(entry.second);
    return "OK " + entry.first;
}

int History::depth() const {
    return (int)entries.size();
}
