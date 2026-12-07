#include "app.hpp"

using namespace std;

bool History::record(const string &kind, const FileItem &item) {
    if (actions.size() >= 4096) {
        return false;
    }
    HistoryAction action;
    action.kind = kind;
    action.record = item;
    actions.push_back(action);
    return true;
}

bool History::undo(FileStore &store, HistoryAction &action) {
    if (actions.empty()) {
        return false;
    }
    action = actions.back();
    actions.pop_back();
    FileItem scratch;
    if (action.kind == "ADD") {
        store.remove(action.record.id, scratch);
    } else if (action.kind == "DELETE") {
        store.insert(action.record);
    } else if (action.kind == "UPDATE") {
        store.replace(action.record);
    } else {
        return false;
    }
    return true;
}

size_t History::size() const {
    return actions.size();
}

void History::clear() {
    actions.clear();
}
