#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_push(History *history, const HistoryEntry *entry) {
    if (history->count >= HISTORY_CAP) {
        for (int i = 1; i < HISTORY_CAP; i += 1) {
            history->records[i - 1] = history->records[i];
        }
        history->count = HISTORY_CAP - 1;
    }
    history->records[history->count] = *entry;
    history->count += 1;
}

bool history_pop(History *history, HistoryEntry *out) {
    if (history->count == 0) {
        return false;
    }
    *out = history->records[history->count - 1];
    history->count -= 1;
    return true;
}

void command_undo(Vault *vault, History *history, TokenList *tokens, Out *out) {
    if (tokens->count != 1) {
        out_add(out, "%s", ERR_ARGS);
        return;
    }
    HistoryEntry entry;
    if (!history_pop(history, &entry)) {
        out_add(out, "UNDO empty");
        return;
    }
    Volume *vol = vault_find(vault, entry.vid);
    if (vol == NULL) {
        out_add(out, "UNDO failed");
        return;
    }
    if (strcmp(entry.op, "CREATE") == 0) {
        vault_remove(vault, entry.vid);
        out_add(out, "UNDO ok");
        return;
    }
    if (strcmp(entry.op, "BACKUP") == 0 || strcmp(entry.op, "SNAP") == 0) {
        volume_truncate(vol, entry.sid);
        out_add(out, "UNDO ok");
        return;
    }
    out_add(out, "UNDO failed");
}
