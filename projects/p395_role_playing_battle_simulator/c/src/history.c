#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_record(History *history, const Battle *battle, const char *label) {
    if (history->count >= MAX_HISTORY) {
        int index = 1;
        while (index < MAX_HISTORY) {
            history->entries[index - 1] = history->entries[index];
            index += 1;
        }
        history->count -= 1;
    }
    Snapshot *slot = &history->entries[history->count];
    battle_clone(&slot->battle, battle);
    strncpy(slot->label, label, LABEL_LEN - 1);
    slot->label[LABEL_LEN - 1] = '\0';
    history->count += 1;
}

int history_pop(History *history, Snapshot *out) {
    if (history->count <= 0) {
        return 0;
    }
    history->count -= 1;
    *out = history->entries[history->count];
    return 1;
}

const char *undo_command(Battle *battle, History *history,
                         char **tokens, int count, char *out, size_t cap) {
    (void)tokens;
    if (count != 0) {
        return "ERR_ARG_COUNT";
    }
    Snapshot saved;
    if (!history_pop(history, &saved)) {
        return "ERR_EMPTY_HISTORY";
    }
    battle_restore(battle, &saved.battle);
    snprintf(out, cap, "OK UNDO %s", saved.label);
    return NULL;
}
