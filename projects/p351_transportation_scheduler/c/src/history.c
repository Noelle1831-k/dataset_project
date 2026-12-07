#include "app.h"

int history_push(History *history, int kind, const Route *route) {
    if (history->top >= MAX_HISTORY) {
        return 0;
    }
    HistoryOp *op = &history->ops[history->top];
    op->kind = kind;
    route_copy(&op->route, route);
    history->top += 1;
    return 1;
}

int history_undo(Store *store, History *history, char *message, size_t size) {
    if (history->top == 0) {
        snprintf(message, size, "ERR EMPTY_HISTORY");
        return 4;
    }
    history->top -= 1;
    HistoryOp op = history->ops[history->top];
    const char *kind_name = "DEL";
    if (op.kind == KIND_ADD) {
        kind_name = "ADD";
        store_remove(store, op.route.id);
    } else if (op.kind == KIND_UPDATE) {
        kind_name = "UPDATE";
        Route *current = store_find(store, op.route.id);
        if (current != NULL) {
            current->duration = op.route.duration;
            current->cost = op.route.cost;
            current->traffic = op.route.traffic;
        }
    } else {
        store_add(store, &op.route);
    }
    snprintf(message, size, "OK UNDO %s %s", kind_name, op.route.id);
    return 0;
}
