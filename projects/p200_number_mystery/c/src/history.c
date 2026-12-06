#include "app.h"

Snapshot snapshot_of(const Level *level) {
    Snapshot snap;
    snap.solved = level->solved;
    snap.attempts = level->attempts;
    snap.hints = level->hints;
    snap.score = level->score;
    return snap;
}

void restore_level(Level *level, const Snapshot *snap) {
    level->solved = snap->solved;
    level->attempts = snap->attempts;
    level->hints = snap->hints;
    level->score = snap->score;
}

void history_push(Store *st, const char *kind, const char *id, const Snapshot *snap) {
    HistoryEntry *entry;
    int i;
    if (st->depth >= MAX_UNDO) {
        for (i = 0; i + 1 < st->depth; i += 1) {
            st->history[i] = st->history[i + 1];
        }
        st->depth -= 1;
    }
    entry = &st->history[st->depth];
    memset(entry, 0, sizeof(HistoryEntry));
    strncpy(entry->kind, kind, 7);
    entry->kind[7] = '\0';
    strncpy(entry->id, id, MAX_ID_LEN);
    entry->id[MAX_ID_LEN] = '\0';
    entry->has_snap = snap != NULL ? 1 : 0;
    if (snap != NULL) {
        entry->snap = *snap;
    }
    st->depth += 1;
}

void cmd_undo(Store *st, char **toks, int ntok) {
    HistoryEntry entry;
    Level *level;
    (void)toks;
    if (ntok != 1) {
        print_err("SYNTAX");
        return;
    }
    if (st->depth == 0) {
        print_err("NO_UNDO");
        return;
    }
    st->depth -= 1;
    entry = st->history[st->depth];
    if (strcmp(entry.kind, "LEVEL") == 0) {
        store_remove(st, entry.id);
        printf("UNDO LEVEL %s\n", entry.id);
        return;
    }
    level = store_get(st, entry.id);
    if (level == NULL) {
        print_err("NO_LEVEL");
        return;
    }
    restore_level(level, &entry.snap);
    if (strcmp(entry.kind, "ANSWER") == 0) {
        printf("UNDO ANSWER %s\n", entry.id);
    } else {
        printf("UNDO HINT %s\n", entry.id);
    }
}
