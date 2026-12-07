#include "app.h"

void history_init(History *hist) {
    hist->depth = 0;
    hist->log_count = 0;
    hist->counter = 0;
}

const char *label_for_kind(int kind) {
    if (kind == KIND_TEAM_NEW || kind == KIND_TEAM_UPDATE) {
        return "TEAM";
    }
    if (kind == KIND_FIXTURE) {
        return "FIXTURE";
    }
    if (kind == KIND_PREDICT) {
        return "PREDICT";
    }
    if (kind == KIND_EVAL) {
        return "EVAL";
    }
    return "UNKNOWN";
}

void record_action(History *hist, int kind, const char *key, const Team *payload) {
    if (hist->depth >= MAX_HISTORY) {
        return;
    }
    HistoryEntry *entry = &hist->entries[hist->depth];
    entry->kind = kind;
    snprintf(entry->key, ID_LEN, "%s", key);
    if (payload != NULL) {
        entry->payload = *payload;
        entry->has_payload = true;
    } else {
        memset(&entry->payload, 0, sizeof(Team));
        entry->has_payload = false;
    }
    hist->depth += 1;
    hist->counter += 1;
    if (hist->log_count < MAX_HISTORY) {
        Action *action = &hist->log[hist->log_count];
        action->seq = hist->counter;
        action->kind = kind;
        snprintf(action->key, ID_LEN, "%s", key);
        hist->log_count += 1;
    }
}

bool undo_action(History *hist, Store *store, char *label, char *key, size_t cap) {
    if (hist->depth <= 0) {
        return false;
    }
    hist->depth -= 1;
    HistoryEntry *entry = &hist->entries[hist->depth];
    if (entry->kind == KIND_TEAM_NEW) {
        remove_team(store, entry->key);
    } else if (entry->kind == KIND_TEAM_UPDATE) {
        int idx = find_team(store, entry->key);
        if (idx >= 0) {
            store->teams[idx] = entry->payload;
        }
    } else if (entry->kind == KIND_FIXTURE) {
        remove_fixture(store, entry->key);
    } else if (entry->kind == KIND_PREDICT) {
        clear_prediction(store, entry->key);
    } else if (entry->kind == KIND_EVAL) {
        clear_evaluation(store, entry->key);
    }
    snprintf(label, cap, "%s", label_for_kind(entry->kind));
    snprintf(key, cap, "%s", entry->key);
    return true;
}

int recent_actions(const History *hist, long long limit, Action *out, int max_out) {
    if (limit <= 0) {
        return 0;
    }
    long long start = (long long)hist->log_count - limit;
    if (start < 0) {
        start = 0;
    }
    int count = 0;
    long long idx = start;
    while (idx < (long long)hist->log_count && count < max_out) {
        out[count] = hist->log[idx];
        count += 1;
        idx += 1;
    }
    return count;
}
