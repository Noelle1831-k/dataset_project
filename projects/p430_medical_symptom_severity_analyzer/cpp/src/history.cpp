#include "app.hpp"

using namespace std;

void History::record(const Action &action) {
    stack_.push_back(action);
}

bool History::empty() const {
    return stack_.empty();
}

UndoResult History::undo(Store &store) {
    UndoResult result;
    result.ok = false;
    result.error.clear();
    result.kind.clear();
    result.id = 0;
    if (stack_.empty()) {
        result.error = "EMPTY_HISTORY";
        return result;
    }
    const Action &action = stack_.back();
    Record rec = action.rec;
    if (action.kind == "LOG") {
        if (!store.remove_id(rec.id)) {
            stack_.pop_back();
            result.error = "NOTFOUND";
            return result;
        }
        stack_.pop_back();
        result.ok = true;
        result.kind = "LOG";
        result.id = rec.id;
        return result;
    }
    if (action.kind == "UPDATE") {
        if (!store.replace(rec)) {
            stack_.pop_back();
            result.error = "NOTFOUND";
            return result;
        }
        stack_.pop_back();
        result.ok = true;
        result.kind = "UPDATE";
        result.id = rec.id;
        return result;
    }
    if (action.kind == "DELETE") {
        if (!store.restore(rec)) {
            result.error = "CONFLICT";
            return result;
        }
        stack_.pop_back();
        result.ok = true;
        result.kind = "DELETE";
        result.id = rec.id;
        return result;
    }
    stack_.pop_back();
    result.error = "SYNTAX";
    return result;
}
