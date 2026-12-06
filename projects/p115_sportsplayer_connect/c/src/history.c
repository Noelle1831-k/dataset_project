#include "app.h"

void history_init(History *history) {
    memset(history, 0, sizeof(History));
    history->count = 0;
}

void history_push(History *history, const Entry *entry) {
    if (history->count >= HISTORY_LIMIT) {
        for (int i = 0; i + 1 < HISTORY_LIMIT; i++) {
            history->entries[i] = history->entries[i + 1];
        }
        history->count = HISTORY_LIMIT - 1;
    }
    history->entries[history->count] = *entry;
    history->count += 1;
}

const char *history_undo(History *history, Store *store) {
    if (history->count <= 0) {
        return "ERR EMPTY_HISTORY";
    }
    history->count -= 1;
    Entry entry = history->entries[history->count];
    if (entry.kind == KIND_ADD) {
        store_remove_player(store, entry.pid);
        return "OK UNDO ADD";
    }
    if (entry.kind == KIND_UPDATE) {
        Player *player = store_find(store, entry.pid);
        if (player == NULL) {
            return "ERR NO_ID";
        }
        if (entry.field == FIELD_SKILL) {
            player->skill = entry.old_int;
        } else if (entry.field == FIELD_SPORT) {
            strcpy(player->sport, entry.old_str);
        } else if (entry.field == FIELD_WINDOW) {
            player->start = entry.old_start;
            player->end = entry.old_end;
        }
        return "OK UNDO UPDATE";
    }
    if (entry.kind == KIND_DEL) {
        Player *restored = store_add_player(store, entry.pid, entry.old_str,
                                            entry.old_int, entry.old_start,
                                            entry.old_end);
        if (restored == NULL) {
            return "ERR CAPACITY";
        }
        return "OK UNDO DEL";
    }
    if (entry.kind == KIND_BOOK) {
        int removed = store_remove_session(store, entry.sid);
        if (removed) {
            Player *first = store_find(store, entry.pid);
            if (first != NULL && first->games > 0) {
                first->games -= 1;
            }
            Player *second = store_find(store, entry.other);
            if (second != NULL && second->games > 0) {
                second->games -= 1;
            }
        }
        return "OK UNDO BOOK";
    }
    return "ERR UNKNOWN_CMD";
}
