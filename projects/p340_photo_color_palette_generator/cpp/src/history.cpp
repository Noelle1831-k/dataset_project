#include "app.hpp"

void recordEntry(Store &state, const std::string &kind, const std::string &ident,
                 const std::vector<int> &indices, const std::vector<int> &oldValues) {
    HistoryEntry entry;
    entry.kind = kind;
    entry.ident = ident;
    entry.indices = indices;
    entry.oldValues = oldValues;
    state.history.push_back(entry);
    while (static_cast<int>(state.history.size()) > MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
}

int historyDepth(Store &state) {
    return static_cast<int>(state.history.size());
}

std::string peekKind(Store &state) {
    if (state.history.empty()) {
        return "NONE";
    }
    return state.history.back().kind;
}

bool applyUndo(Store &state, std::string &kind, std::string &ident, int &restored) {
    if (state.history.empty()) {
        return false;
    }
    HistoryEntry entry = state.history.back();
    state.history.pop_back();
    kind = entry.kind;
    ident = entry.ident;
    restored = 0;
    if (entry.kind == "IMG") {
        dropImage(state, entry.ident);
        return true;
    }
    Image *image = findImage(state, entry.ident);
    if (image != NULL) {
        for (size_t i = 0; i < entry.indices.size(); i += 1) {
            image->cells[entry.indices[i]] = entry.oldValues[i];
            restored += 1;
        }
    }
    return true;
}
