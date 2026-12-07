#include "app.hpp"

namespace history {

void push(History &history, const std::string &label, const std::vector<Doc> &snapshot) {
    HistoryEntry entry;
    entry.label = label;
    entry.docs = snapshot;
    history.items.push_back(entry);
}

bool undo(History &history, HistoryEntry &out) {
    if (history.items.empty()) {
        return false;
    }
    out = history.items.back();
    history.items.pop_back();
    return true;
}

bool isEmpty(const History &history) {
    return history.items.empty();
}

size_t depth(const History &history) {
    return history.items.size();
}

void replay(State &state, const std::vector<Doc> &snapshot) {
    state.docs = snapshot;
}

}
