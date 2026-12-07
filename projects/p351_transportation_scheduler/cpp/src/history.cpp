#include "app.hpp"

void historyPush(History &history, const std::string &kind, const Route &route) {
    HistoryOp op;
    op.kind = kind;
    op.route = routeCopy(route);
    history.ops.push_back(op);
}

std::string historyUndo(History &history, Store &store) {
    if (history.ops.empty()) {
        return "ERR EMPTY_HISTORY";
    }
    HistoryOp op = history.ops.back();
    history.ops.pop_back();
    if (op.kind == "ADD") {
        storeRemove(store, op.route.id);
    } else if (op.kind == "UPDATE") {
        Route *current = storeFind(store, op.route.id);
        if (current != nullptr) {
            current->duration = op.route.duration;
            current->cost = op.route.cost;
            current->traffic = op.route.traffic;
        }
    } else {
        storeAdd(store, op.route);
    }
    return "OK UNDO " + op.kind + " " + op.route.id;
}
