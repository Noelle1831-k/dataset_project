#include "app.h"

void record_entry(State *st, const HistoryEntry *entry) {
    if (st->hist_count >= MAX_HISTORY) {
        free(st->history[0].records);
        st->history[0].records = NULL;
        int tail = MAX_HISTORY - 1;
        if (tail > 0) {
            memmove(&st->history[0], &st->history[1], (size_t)tail * sizeof(HistoryEntry));
        }
        st->hist_count -= 1;
    }
    st->history[st->hist_count] = *entry;
    st->hist_count += 1;
}

void cmd_undo(State *st) {
    if (st->hist_count == 0) {
        printf("ERR EMPTY\n");
        return;
    }
    st->hist_count -= 1;
    HistoryEntry entry = st->history[st->hist_count];
    st->history[st->hist_count].records = NULL;
    if (entry.kind == 1) {
        int removed = 0;
        for (int i = 0; i < entry.id_count; i += 1) {
            if (find_folder(st, entry.ids[i]) != NULL) {
                remove_folder(st, entry.ids[i]);
                removed += 1;
            }
        }
        printf("OK UNDO ADD %d\n", removed);
        return;
    }
    if (entry.kind == 2) {
        Folder *folder = find_folder(st, entry.id);
        if (folder != NULL) {
            folder->size = entry.size;
            folder->files = entry.files;
        }
        printf("OK UNDO UPD %d\n", entry.id);
        return;
    }
    int restored = 0;
    for (int i = 0; i < entry.record_count; i += 1) {
        if (find_folder(st, entry.records[i].id) == NULL) {
            insert_folder(st, &entry.records[i]);
            restored += 1;
        }
    }
    free(entry.records);
    printf("OK UNDO DEL %d\n", restored);
}
