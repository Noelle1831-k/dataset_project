#include "app.h"

void push_history(Store *store, const HistoryEntry *entry) {
    if (store->history_count >= MAX_HISTORY) {
        for (int i = 0; i + 1 < store->history_count; ++i) {
            store->history[i] = store->history[i + 1];
        }
        store->history_count -= 1;
    }
    store->history[store->history_count] = *entry;
    store->history_count += 1;
}

void record_song(Store *store, const char *song_id) {
    HistoryEntry entry;
    entry.kind = ENTRY_SONG;
    snprintf(entry.id, sizeof(entry.id), "%s", song_id);
    entry.position = 0;
    entry.has_chord = false;
    push_history(store, &entry);
}

void record_add(Store *store, const char *song_id) {
    HistoryEntry entry;
    entry.kind = ENTRY_ADD;
    snprintf(entry.id, sizeof(entry.id), "%s", song_id);
    entry.position = 0;
    entry.has_chord = false;
    push_history(store, &entry);
}

void record_del(Store *store, const char *song_id, int position, const Chord *chord) {
    HistoryEntry entry;
    entry.kind = ENTRY_DEL;
    snprintf(entry.id, sizeof(entry.id), "%s", song_id);
    entry.position = position;
    entry.has_chord = true;
    entry.chord = *chord;
    push_history(store, &entry);
}

static bool remove_song(Store *store, const char *song_id) {
    for (int i = 0; i < store->song_count; ++i) {
        if (strcmp(store->songs[i].id, song_id) == 0) {
            for (int j = i; j + 1 < store->song_count; ++j) {
                store->songs[j] = store->songs[j + 1];
            }
            store->song_count -= 1;
            return true;
        }
    }
    return false;
}

void cmd_undo(Store *store, char **args, int argc, char *out, size_t outsz) {
    (void)args;
    if (argc != 0) {
        snprintf(out, outsz, "ERR ARGS");
        return;
    }
    if (store->history_count == 0) {
        snprintf(out, outsz, "ERR EMPTY_HISTORY");
        return;
    }
    store->history_count -= 1;
    HistoryEntry entry = store->history[store->history_count];
    Song *song = find_song(store, entry.id);
    if (song == NULL) {
        snprintf(out, outsz, "ERR NO_SONG");
        return;
    }
    if (entry.kind == ENTRY_SONG) {
        if (!remove_song(store, entry.id)) {
            snprintf(out, outsz, "ERR NO_SONG");
            return;
        }
        snprintf(out, outsz, "UNDO SONG %s", entry.id);
        return;
    }
    if (entry.kind == ENTRY_ADD) {
        if (song->chord_count == 0) {
            snprintf(out, outsz, "ERR INDEX");
            return;
        }
        song->chord_count -= 1;
        snprintf(out, outsz, "UNDO ADD %s", entry.id);
        return;
    }
    if (entry.kind == ENTRY_DEL) {
        if (!insert_chord(song, entry.position, &entry.chord)) {
            snprintf(out, outsz, "ERR CAPACITY");
            return;
        }
        snprintf(out, outsz, "UNDO DEL %s", entry.id);
        return;
    }
    snprintf(out, outsz, "ERR HISTORY");
}
