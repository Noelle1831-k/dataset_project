#include "app.h"

static char message[64];

static const char *action_name(int action) {
    if (action == ACT_CREATE) {
        return "CREATE";
    }
    if (action == ACT_UPDATE) {
        return "UPDATE";
    }
    if (action == ACT_DELETE) {
        return "DELETE";
    }
    return "LINK";
}

const char *undo_last(Store *store) {
    if (store->history_count == 0) {
        return "ERR EMPTY_HISTORY";
    }
    HistoryEntry entry = store->history[store->history_count - 1];
    store->history_count -= 1;
    if (entry.action == ACT_CREATE) {
        Idea removed;
        remove_idea(store, entry.idea.id, &removed);
    } else if (entry.action == ACT_UPDATE) {
        restore_idea(store, &entry.old);
    } else if (entry.action == ACT_DELETE) {
        restore_idea(store, &entry.idea);
    } else if (entry.action == ACT_LINK) {
        if (entry.existed) {
            set_link(store, entry.left, entry.right, entry.old_strength);
        } else {
            remove_link(store, entry.left, entry.right);
        }
    } else {
        return "ERR CMD";
    }
    snprintf(message, sizeof(message), "OK UNDO %s", action_name(entry.action));
    return message;
}
