#include "app.h"

void history_clear(History *history) {
    history->size = 0;
    strcpy(history->last_kind, "NONE");
}

void history_record_place(History *history, int pid, int slot, int rot) {
    if (history->size >= HISTORY_MAX) {
        return;
    }
    history->entries[history->size].kind = ACTION_PLACE;
    history->entries[history->size].pid = pid;
    history->entries[history->size].slot = slot;
    history->entries[history->size].rot = rot;
    history->size += 1;
    history->total_records += 1;
    strcpy(history->last_kind, "PLACE");
}

void history_record_rotate(History *history, int pid, int old_rot) {
    if (history->size >= HISTORY_MAX) {
        return;
    }
    history->entries[history->size].kind = ACTION_ROTATE;
    history->entries[history->size].pid = pid;
    history->entries[history->size].slot = -1;
    history->entries[history->size].rot = old_rot;
    history->size += 1;
    history->total_records += 1;
    strcpy(history->last_kind, "ROTATE");
}

void history_record_hint(History *history, int pid) {
    if (history->size >= HISTORY_MAX) {
        return;
    }
    history->entries[history->size].kind = ACTION_HINT;
    history->entries[history->size].pid = pid;
    history->entries[history->size].slot = -1;
    history->entries[history->size].rot = 0;
    history->size += 1;
    history->total_records += 1;
    strcpy(history->last_kind, "HINT");
}

int history_replay(Board *board, History *history, int count) {
    int reverted = 0;
    int remaining = count;
    while (remaining > 0) {
        HistoryEntry entry;
        if (history->size <= 0) {
            break;
        }
        history->size -= 1;
        entry = history->entries[history->size];
        if (entry.kind == ACTION_PLACE) {
            reverse_place(board, &entry);
        } else if (entry.kind == ACTION_ROTATE) {
            reverse_rotate(board, &entry);
        } else if (entry.kind == ACTION_HINT) {
            /* Hints are reversible no-ops but still consume undo budget. */
        } else {
            continue;
        }
        reverted += 1;
        remaining -= 1;
    }
    return reverted;
}
