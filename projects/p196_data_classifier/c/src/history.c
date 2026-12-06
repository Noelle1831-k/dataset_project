#include "app.h"

bool history_can_record(const State *state) {
    return state->history_count < MAX_HISTORY;
}

static HistoryEntry *history_push(State *state) {
    HistoryEntry *entry = &state->history[state->history_count];
    memset(entry, 0, sizeof(HistoryEntry));
    state->history_count += 1;
    return entry;
}

void history_record_create(State *state, const char *dataset_id) {
    HistoryEntry *entry = history_push(state);
    entry->action = ACT_CREATE;
    size_t length = strlen(dataset_id);
    memcpy(entry->dataset_id, dataset_id, length + 1);
}

void history_record_set(State *state, const char *dataset_id, const char *sample_id,
                        const Sample *old_sample) {
    HistoryEntry *entry = history_push(state);
    entry->action = ACT_SET;
    size_t length = strlen(dataset_id);
    memcpy(entry->dataset_id, dataset_id, length + 1);
    length = strlen(sample_id);
    memcpy(entry->sample_id, sample_id, length + 1);
    if (old_sample != NULL) {
        entry->has_old = 1;
        entry->old_sample = *old_sample;
    }
}

void history_record_del(State *state, const char *dataset_id, const Sample *old_sample) {
    HistoryEntry *entry = history_push(state);
    entry->action = ACT_DEL;
    size_t length = strlen(dataset_id);
    memcpy(entry->dataset_id, dataset_id, length + 1);
    length = strlen(old_sample->id);
    memcpy(entry->sample_id, old_sample->id, length + 1);
    entry->has_old = 1;
    entry->old_sample = *old_sample;
}

void history_record_train(State *state, const char *dataset_id, int old_k) {
    HistoryEntry *entry = history_push(state);
    entry->action = ACT_TRAIN;
    size_t length = strlen(dataset_id);
    memcpy(entry->dataset_id, dataset_id, length + 1);
    entry->old_k = old_k;
}

const char *history_action_name(int action) {
    if (action == ACT_CREATE) {
        return "CREATE";
    }
    if (action == ACT_SET) {
        return "SET";
    }
    if (action == ACT_DEL) {
        return "DEL";
    }
    if (action == ACT_TRAIN) {
        return "TRAIN";
    }
    return "UNKNOWN";
}

void command_undo(State *state) {
    if (state->history_count == 0) {
        printf("ERR NOHIST\n");
        return;
    }
    state->history_count -= 1;
    HistoryEntry entry = state->history[state->history_count];
    Dataset *dataset = store_find_dataset(state, entry.dataset_id);
    if (entry.action == ACT_CREATE) {
        store_remove_dataset(state, entry.dataset_id);
        printf("OK UNDO CREATE\n");
        return;
    }
    if (dataset == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    if (entry.action == ACT_SET) {
        if (entry.has_old) {
            store_set_sample(dataset, &entry.old_sample);
        } else {
            store_remove_sample(dataset, entry.sample_id);
        }
    } else if (entry.action == ACT_DEL) {
        store_set_sample(dataset, &entry.old_sample);
    } else if (entry.action == ACT_TRAIN) {
        dataset->model_k = entry.old_k;
    }
    printf("OK UNDO %s\n", history_action_name(entry.action));
}
