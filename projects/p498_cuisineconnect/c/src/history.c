/* Undo stack: records typed action frames and replays their inverse. */

#include "app.h"

void history_push(History *history, const char *kind, int target, const Order *snapshot) {
    Frame *frame = NULL;
    if (history->count >= MAX_HIST) {
        return;
    }
    frame = &history->frames[history->count];
    copy_str(frame->kind, kind, CODE_CAP);
    frame->target = target;
    frame->has_snapshot = snapshot != NULL;
    if (snapshot != NULL) {
        frame->snapshot = *snapshot;
    }
    history->count += 1;
}

int history_undo(History *history, Store *store, char *kind_out, int *target_out) {
    Frame frame;
    if (history->count <= 0) {
        err_set("EMPTY");
        return -1;
    }
    frame = history->frames[history->count - 1];
    history->count -= 1;
    if (strcmp(frame.kind, "RESTAURANT") == 0) {
        remove_restaurant(store, frame.target);
    } else if (strcmp(frame.kind, "DISH") == 0) {
        remove_dish(store, frame.target);
    } else if (strcmp(frame.kind, "ORDER") == 0) {
        remove_order(store, frame.target);
    } else {
        Order *order = find_order(store, frame.target);
        if (!frame.has_snapshot || order == NULL) {
            err_set("STATE");
            return -1;
        }
        *order = frame.snapshot;
    }
    copy_str(kind_out, frame.kind, CODE_CAP);
    *target_out = frame.target;
    return 0;
}
