#include "app.h"

void history_init(Store *state) {
    state->history_count = 0;
}

void history_record(Store *state, const HistoryEntry *entry, int has_entry) {
    if (has_entry == 0) {
        return;
    }
    if (state->history_count >= MAX_HISTORY) {
        for (int index = 1; index < MAX_HISTORY; index += 1) {
            state->history[index - 1] = state->history[index];
        }
        state->history_count = MAX_HISTORY - 1;
    }
    state->history[state->history_count] = *entry;
    state->history_count += 1;
}

static void restore_value(Monster *mon, const char *field, const char *raw) {
    if (strcmp(field, "name") == 0) {
        copy_token(mon->name, sizeof(mon->name), raw);
        return;
    }
    if (strcmp(field, "family") == 0) {
        copy_token(mon->family, sizeof(mon->family), raw);
        return;
    }
    if (strcmp(field, "weakness") == 0) {
        copy_token(mon->weakness, sizeof(mon->weakness), raw);
        return;
    }
    int value = 0;
    if (parse_uint(raw, &value) == 0) {
        return;
    }
    if (strcmp(field, "tier") == 0) {
        mon->tier = value;
    } else if (strcmp(field, "hp") == 0) {
        mon->hp = value;
    } else if (strcmp(field, "atk") == 0) {
        mon->atk = value;
    } else if (strcmp(field, "def") == 0) {
        mon->dfn = value;
    } else {
        mon->reward = value;
    }
}

ResultCode history_undo(Store *state, char *out) {
    if (state->history_count == 0) {
        return RC_UNDO;
    }
    state->history_count -= 1;
    HistoryEntry entry = state->history[state->history_count];
    int remaining = state->history_count;
    if (strcmp(entry.op, "ADD") == 0) {
        store_remove(state, entry.mid);
    } else {
        Monster *mon = store_find(state, entry.mid);
        if (mon == NULL) {
            return RC_NOENT;
        }
        if (strcmp(entry.op, "UPDATE") == 0) {
            restore_value(mon, entry.field, entry.old_value);
        } else {
            mon->defeated = 0;
            state->defeats -= 1;
            state->total_reward -= entry.reward;
        }
    }
    state->version += 1;
    buf_append(out, "UNDO %s %d %d", entry.op, entry.mid, remaining);
    return RC_OK;
}
