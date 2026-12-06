#include "app.h"

void store_init(Store *store) {
    store->song_count = 0;
}

Song *store_find(Store *store, const char *song_id) {
    int index;
    for (index = 0; index < store->song_count; index += 1) {
        if (strcmp(store->songs[index].id, song_id) == 0) {
            return &store->songs[index];
        }
    }
    return NULL;
}

Song *store_create(Store *store, const char *song_id, const char *genre) {
    Song *song;
    if (store->song_count >= MAX_SONGS) {
        return NULL;
    }
    song = &store->songs[store->song_count];
    snprintf(song->id, sizeof(song->id), "%s", song_id);
    snprintf(song->genre, sizeof(song->genre), "%s", genre);
    song->line_count = 0;
    store->song_count += 1;
    return song;
}

int store_drop(Store *store, const char *song_id) {
    int index;
    for (index = 0; index < store->song_count; index += 1) {
        if (strcmp(store->songs[index].id, song_id) == 0) {
            int move;
            for (move = index + 1; move < store->song_count; move += 1) {
                store->songs[move - 1] = store->songs[move];
            }
            store->song_count -= 1;
            return 1;
        }
    }
    return 0;
}

int store_add_line(Song *song, const char *text) {
    if (song->line_count >= MAX_LINES) {
        return 0;
    }
    snprintf(song->lines[song->line_count], MAX_TEXT, "%s", text);
    song->line_count += 1;
    return song->line_count;
}

int store_set_line(Song *song, int index, const char *text) {
    if (index < 0 || index >= song->line_count) {
        return 0;
    }
    snprintf(song->lines[index], MAX_TEXT, "%s", text);
    return 1;
}

int store_insert_line(Song *song, int index, const char *text) {
    int move;
    if (song->line_count >= MAX_LINES) {
        return 0;
    }
    if (index < 0 || index > song->line_count) {
        return 0;
    }
    for (move = song->line_count; move > index; move -= 1) {
        memcpy(song->lines[move], song->lines[move - 1], MAX_TEXT);
    }
    snprintf(song->lines[index], MAX_TEXT, "%s", text);
    song->line_count += 1;
    return 1;
}

int store_delete_line(Song *song, int index, char *out, int cap) {
    int move;
    if (index < 0 || index >= song->line_count) {
        return 0;
    }
    snprintf(out, (size_t)cap, "%s", song->lines[index]);
    for (move = index + 1; move < song->line_count; move += 1) {
        memcpy(song->lines[move - 1], song->lines[move], MAX_TEXT);
    }
    song->line_count -= 1;
    return 1;
}

int store_pop_last(Song *song) {
    if (song->line_count <= 0) {
        return 0;
    }
    song->line_count -= 1;
    return 1;
}
