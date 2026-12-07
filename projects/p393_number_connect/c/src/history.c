#include "app.h"

void history_init(History *hist) {
    hist->len = 0;
    hist->undos = 0;
    hist->steps = 0;
}

void history_clear(History *hist) {
    hist->len = 0;
    hist->undos = 0;
    hist->steps = 0;
}

int history_can_push(const History *hist) {
    return hist->len < MAX_HISTORY;
}

int history_record_set(History *hist, int r, int c, int old_value) {
    if (!history_can_push(hist)) {
        return 0;
    }
    Action action = {ACTION_SET, r, c, old_value};
    hist->items[hist->len] = action;
    hist->len += 1;
    return 1;
}

int history_record_step(History *hist, int r, int c, int value) {
    if (!history_can_push(hist)) {
        return 0;
    }
    Action action = {ACTION_STEP, r, c, value};
    hist->items[hist->len] = action;
    hist->len += 1;
    hist->steps += 1;
    return 1;
}

const char *history_undo_last(Store *store, History *hist, int *kind) {
    if (kind != NULL) {
        *kind = 0;
    }
    if (hist->len == 0) {
        return "ERR HISTORY_EMPTY";
    }
    hist->len -= 1;
    Action action = hist->items[hist->len];
    if (action.type == ACTION_SET) {
        store_put(store, action.r, action.c, action.old_value);
    } else {
        store_pop_path(store);
        hist->steps -= 1;
    }
    hist->undos += 1;
    if (kind != NULL) {
        *kind = action.type;
    }
    return NULL;
}
