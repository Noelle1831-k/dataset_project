#include "app.h"

static const char *action_name(int kind) {
    if (kind == ACT_CREATE) {
        return "CREATE";
    }
    if (kind == ACT_ADD) {
        return "ADD";
    }
    if (kind == ACT_MOVE) {
        return "MOVE";
    }
    if (kind == ACT_UPDATE) {
        return "UPDATE";
    }
    return "REMOVE";
}

int history_record(Store *store, int kind, const char *pid, const char *cid,
                   const Clip *prior, int prior_index, Err *err) {
    if (store->history_count >= MAX_HISTORY) {
        return fail(err, "FULL");
    }
    HistoryEntry *entry = &store->history[store->history_count];
    entry->kind = kind;
    copy_id(entry->project_id, pid);
    copy_id(entry->clip_id, cid);
    entry->has_prior = prior != NULL;
    entry->prior_index = prior_index;
    if (prior != NULL) {
        entry->prior = *prior;
    }
    store->history_count += 1;
    return 1;
}

const char *history_undo(Store *store, Err *err) {
    if (store->history_count == 0) {
        fail(err, "UNDO_EMPTY");
        return NULL;
    }
    HistoryEntry *entry = &store->history[store->history_count - 1];
    store->history_count -= 1;
    if (entry->kind == ACT_CREATE) {
        int project_index = find_project_index(store, entry->project_id);
        if (project_index >= 0) {
            store->projects[project_index].active = 0;
        }
    } else if (entry->kind == ACT_ADD) {
        int clip_index = find_clip_index(store, entry->clip_id);
        if (clip_index >= 0) {
            store->clips[clip_index].active = 0;
        }
    } else if (entry->has_prior &&
               entry->prior_index >= 0 &&
               entry->prior_index < store->clip_count) {
        store->clips[entry->prior_index] = entry->prior;
        store->clips[entry->prior_index].active = 1;
    }
    return action_name(entry->kind);
}
