#include "app.h"

void store_init(Store *store) {
    store->song_count = 0;
    store->history_count = 0;
}

Song *find_song(Store *store, const char *song_id) {
    for (int i = 0; i < store->song_count; ++i) {
        if (strcmp(store->songs[i].id, song_id) == 0) {
            return &store->songs[i];
        }
    }
    return NULL;
}

int song_count(const Store *store) {
    return store->song_count;
}

int chord_start(const Song *song, int position) {
    int total = 1;
    int index = 1;
    while (index < position && index <= song->chord_count) {
        total += song->chords[index - 1].beats;
        index += 1;
    }
    return total;
}

int append_chord(Song *song, int root, const char *quality, int beats) {
    Chord *chord = &song->chords[song->chord_count];
    chord->root = root;
    snprintf(chord->quality, sizeof(chord->quality), "%s", quality);
    chord->beats = beats;
    song->chord_count += 1;
    return song->chord_count;
}

bool remove_chord(Song *song, int position, Chord *removed) {
    if (position < 1 || position > song->chord_count) {
        return false;
    }
    *removed = song->chords[position - 1];
    for (int i = position - 1; i + 1 < song->chord_count; ++i) {
        song->chords[i] = song->chords[i + 1];
    }
    song->chord_count -= 1;
    return true;
}

bool insert_chord(Song *song, int position, const Chord *chord) {
    if (position < 1 || position > song->chord_count + 1) {
        return false;
    }
    for (int i = song->chord_count; i >= position; --i) {
        song->chords[i] = song->chords[i - 1];
    }
    song->chords[position - 1] = *chord;
    song->chord_count += 1;
    return true;
}

int total_beats(const Song *song) {
    int total = 0;
    for (int i = 0; i < song->chord_count; ++i) {
        total += song->chords[i].beats;
    }
    return total;
}

int distinct_root_count(const Song *song) {
    bool seen[12] = {false};
    int count = 0;
    for (int i = 0; i < song->chord_count; ++i) {
        int root = song->chords[i].root;
        if (!seen[root]) {
            seen[root] = true;
            count += 1;
        }
    }
    return count;
}

Chord *find_position(Song *song, int position) {
    if (position < 1 || position > song->chord_count) {
        return NULL;
    }
    return &song->chords[position - 1];
}
