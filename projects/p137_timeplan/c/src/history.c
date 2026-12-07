#include "app.h"

void record_action(Store *store, const char *kind, const Task *task) {
    push_action(store, kind, task);
}

int undo_actions(Store *store, int count) {
    if (count < 1 || count > store->action_count) {
        return 0;
    }
    int remaining = count;
    while (remaining > 0) {
        Action action;
        if (!pop_action(store, &action)) {
            return 0;
        }
        if (strcmp(action.kind, "ADD") == 0) {
            int index = find_task(store, action.snapshot.id);
            Task removed;
            if (index >= 0) {
                erase_task_at(store, index, &removed);
            }
        } else {
            restore_task(store, &action.snapshot);
        }
        remaining -= 1;
    }
    return 1;
}
