#include "app.hpp"

void historyPush(History &history, const Store &store) {
    history.stack.push_back(cloneStore(store));
    if (static_cast<int>(history.stack.size()) > history.limit) {
        history.stack.erase(history.stack.begin());
    }
}

void historyDiscard(History &history) {
    if (!history.stack.empty()) {
        history.stack.pop_back();
    }
}

std::string historyUndo(History &history, Store &store) {
    if (history.stack.empty()) {
        return "ERR EMPTY_HISTORY";
    }
    store = history.stack.back();
    history.stack.pop_back();
    return "OK UNDO";
}
