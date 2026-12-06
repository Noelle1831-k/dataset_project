#include "app.h"

void history_record(History *history, const char *kind, const char *song_id,
                    int index, const char *old_text) {
    Action *action;
    if (history->count >= MAX_HISTORY) {
        memmove(&history->actions[0], &history->actions[1],
                sizeof(Action) * (size_t)(MAX_HISTORY - 1));
        history->count -= 1;
    }
    action = &history->actions[history->count];
    snprintf(action->kind, sizeof(action->kind), "%s", kind);
    snprintf(action->song_id, sizeof(action->song_id), "%s", song_id);
    action->index = index;
    snprintf(action->old_text, sizeof(action->old_text), "%s", old_text);
    history->count += 1;
}

void history_undo(Store *store, History *history, char *out, int cap) {
    Action action;
    Song *song;
    if (history->count <= 0) {
        snprintf(out, (size_t)cap, "ERR EMPTY_HISTORY");
        return;
    }
    history->count -= 1;
    action = history->actions[history->count];
    song = store_find(store, action.song_id);
    if (strcmp(action.kind, "CREATE") == 0) {
        store_drop(store, action.song_id);
    } else if (strcmp(action.kind, "ADD") == 0) {
        if (song == NULL) {
            snprintf(out, (size_t)cap, "ERR NO_SONG");
            return;
        }
        store_pop_last(song);
    } else if (strcmp(action.kind, "SET") == 0) {
        if (song == NULL) {
            snprintf(out, (size_t)cap, "ERR NO_SONG");
            return;
        }
        store_set_line(song, action.index, action.old_text);
    } else if (strcmp(action.kind, "DEL") == 0) {
        if (song == NULL) {
            snprintf(out, (size_t)cap, "ERR NO_SONG");
            return;
        }
        store_insert_line(song, action.index, action.old_text);
    } else {
        snprintf(out, (size_t)cap, "ERR CMD");
        return;
    }
    snprintf(out, (size_t)cap, "OK UNDO %s %s", action.kind, action.song_id);
}
