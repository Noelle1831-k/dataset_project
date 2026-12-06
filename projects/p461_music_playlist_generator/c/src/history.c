#include "app.h"

void hist_record(Store *st, const HistoryEntry *entry) {
    if (st->hist_n >= MAX_HISTORY) {
        for (int i = 1; i < MAX_HISTORY; i += 1) {
            st->history[i - 1] = st->history[i];
        }
        st->hist_n = MAX_HISTORY - 1;
    }
    st->history[st->hist_n] = *entry;
    st->hist_n += 1;
}

int hist_depth(const Store *st) {
    return st->hist_n;
}

static void drop_song(Store *st, const char *id) {
    for (int i = 0; i < st->song_n; i += 1) {
        if (strcmp(st->songs[i].id, id) == 0) {
            for (int j = i; j + 1 < st->song_n; j += 1) {
                st->songs[j] = st->songs[j + 1];
            }
            st->song_n -= 1;
            break;
        }
    }
}

void cmd_undo(Store *st, int argc, char **argv) {
    (void)argv;
    if (argc != 1) {
        printf("ERR ARGS\n");
        return;
    }
    if (st->hist_n == 0) {
        printf("ERR EMPTY\n");
        return;
    }
    st->hist_n -= 1;
    HistoryEntry *entry = &st->history[st->hist_n];
    const char *name = "GEN";
    if (entry->op == 1) {
        name = "ADD";
        drop_song(st, entry->id);
    } else if (entry->op == 2) {
        name = "UPD";
        Song *song = store_song(st, entry->id);
        if (song != NULL) {
            bool numeric = strcmp(entry->field, "energy") == 0 ||
                           strcmp(entry->field, "dur") == 0 ||
                           strcmp(entry->field, "pop") == 0;
            if (numeric) {
                store_set_num(song, entry->field, entry->old_num);
            } else {
                store_set_word(song, entry->field, entry->old_word);
            }
        }
    } else if (entry->op == 3) {
        name = "DEL";
        store_restore_song(st, &entry->song, entry->pl_ids, entry->pl_idx,
                           entry->pl_n);
    } else if (entry->op == 4) {
        name = "GEN";
        store_remove_playlist(st, entry->pid);
    }
    printf("OK UNDO %s\n", name);
}
