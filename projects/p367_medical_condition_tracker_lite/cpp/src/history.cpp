#include "app.hpp"

void historyRecord(Store &store, History &history, const std::string &command) {
    Snapshot snap = storeSnapshot(store);
    if (static_cast<int>(history.entries.size()) >= history.limit) {
        history.entries.erase(history.entries.begin());
    }
    history.entries.push_back(std::make_pair(command, snap));
}

int historyDepth(const History &history) {
    return static_cast<int>(history.entries.size());
}

Result historyUndo(Store &store, History &history, const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        return makeErr("ARGS");
    }
    if (history.entries.empty()) {
        return makeErr("EMPTY");
    }
    std::string command = history.entries.back().first;
    Snapshot snap = history.entries.back().second;
    history.entries.pop_back();
    storeRestore(store, snap);
    history.applied += 1;
    std::vector<std::string> lines;
    lines.push_back("OK UNDO " + command);
    return makeOk(lines);
}
