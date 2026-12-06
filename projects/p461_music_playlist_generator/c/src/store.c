#include "app.h"

void store_init(Store *st) {
    memset(st, 0, sizeof(Store));
    st->song_n = 0;
    st->pl_n = 0;
    st->hist_n = 0;
}

Song *store_song(Store *st, const char *id) {
    for (int i = 0; i < st->song_n; i += 1) {
        if (strcmp(st->songs[i].id, id) == 0) {
            return &st->songs[i];
        }
    }
    return NULL;
}

Song *store_add_song(Store *st, const Song *song) {
    if (st->song_n >= MAX_SONGS) {
        return NULL;
    }
    st->songs[st->song_n] = *song;
    st->song_n += 1;
    return &st->songs[st->song_n - 1];
}

bool store_remove_song(Store *st, const char *id, Song *out_song,
                       char pl_ids[][ID_LEN], int *pl_idx, int *pl_n) {
    int found = -1;
    for (int i = 0; i < st->song_n; i += 1) {
        if (strcmp(st->songs[i].id, id) == 0) {
            found = i;
            break;
        }
    }
    if (found < 0) {
        return false;
    }
    *out_song = st->songs[found];
    *pl_n = 0;
    for (int p = 0; p < st->pl_n; p += 1) {
        Playlist *playlist = &st->playlists[p];
        int keep = 0;
        for (int t = 0; t < playlist->count; t += 1) {
            if (strcmp(playlist->tracks[t], id) == 0) {
                strcpy(pl_ids[*pl_n], playlist->id);
                pl_idx[*pl_n] = t;
                *pl_n += 1;
            } else {
                strcpy(playlist->tracks[keep], playlist->tracks[t]);
                keep += 1;
            }
        }
        playlist->count = keep;
    }
    for (int i = found; i + 1 < st->song_n; i += 1) {
        st->songs[i] = st->songs[i + 1];
    }
    st->song_n -= 1;
    return true;
}

void store_restore_song(Store *st, const Song *song,
                        char pl_ids[][ID_LEN], int *pl_idx, int pl_n) {
    if (st->song_n < MAX_SONGS) {
        st->songs[st->song_n] = *song;
        st->song_n += 1;
    }
    for (int i = 0; i < pl_n; i += 1) {
        Playlist *playlist = store_playlist(st, pl_ids[i]);
        if (playlist == NULL) {
            continue;
        }
        int idx = pl_idx[i];
        if (idx > playlist->count) {
            idx = playlist->count;
        }
        for (int t = playlist->count; t > idx; t -= 1) {
            strcpy(playlist->tracks[t], playlist->tracks[t - 1]);
        }
        strcpy(playlist->tracks[idx], song->id);
        playlist->count += 1;
    }
}

Playlist *store_playlist(Store *st, const char *pid) {
    for (int i = 0; i < st->pl_n; i += 1) {
        if (strcmp(st->playlists[i].id, pid) == 0) {
            return &st->playlists[i];
        }
    }
    return NULL;
}

Playlist *store_add_playlist(Store *st, const char *pid, const char *name,
                             const char *mood, const char *genre) {
    if (st->pl_n >= MAX_PLAYLISTS) {
        return NULL;
    }
    Playlist *playlist = &st->playlists[st->pl_n];
    memset(playlist, 0, sizeof(Playlist));
    strcpy(playlist->id, pid);
    strcpy(playlist->name, name);
    strcpy(playlist->mood, mood);
    strcpy(playlist->genre, genre);
    playlist->count = 0;
    st->pl_n += 1;
    return playlist;
}

bool store_remove_playlist(Store *st, const char *pid) {
    int found = -1;
    for (int i = 0; i < st->pl_n; i += 1) {
        if (strcmp(st->playlists[i].id, pid) == 0) {
            found = i;
            break;
        }
    }
    if (found < 0) {
        return false;
    }
    for (int i = found; i + 1 < st->pl_n; i += 1) {
        st->playlists[i] = st->playlists[i + 1];
    }
    st->pl_n -= 1;
    return true;
}

void store_set_word(Song *song, const char *field, const char *value) {
    if (strcmp(field, "title") == 0) {
        strcpy(song->title, value);
    } else if (strcmp(field, "genre") == 0) {
        strcpy(song->genre, value);
    } else if (strcmp(field, "mood") == 0) {
        strcpy(song->mood, value);
    }
}

void store_set_num(Song *song, const char *field, int value) {
    if (strcmp(field, "energy") == 0) {
        song->energy = value;
    } else if (strcmp(field, "dur") == 0) {
        song->dur = value;
    } else if (strcmp(field, "pop") == 0) {
        song->pop = value;
    }
}
