#include "app.h"

void cmd_song(Store *store, char **args, int argc, char *out, size_t outsz) {
    if (argc != 3) {
        snprintf(out, outsz, "ERR ARGS");
        return;
    }
    if (!is_identifier(args[0])) {
        snprintf(out, outsz, "ERR ID");
        return;
    }
    int key = 0;
    int tempo = 0;
    if (!parse_int_strict(args[1], &key) || !parse_int_strict(args[2], &tempo)) {
        snprintf(out, outsz, "ERR TYPE");
        return;
    }
    if (!in_range(key, 0, 11)) {
        snprintf(out, outsz, "ERR KEY");
        return;
    }
    if (!in_range(tempo, 40, 240)) {
        snprintf(out, outsz, "ERR TEMPO");
        return;
    }
    if (find_song(store, args[0]) != NULL) {
        snprintf(out, outsz, "ERR DUP_ID");
        return;
    }
    if (song_count(store) >= MAX_SONGS) {
        snprintf(out, outsz, "ERR CAPACITY");
        return;
    }
    Song *song = &store->songs[store->song_count];
    snprintf(song->id, sizeof(song->id), "%s", args[0]);
    song->key = key;
    song->tempo = tempo;
    song->chord_count = 0;
    store->song_count += 1;
    record_song(store, args[0]);
    snprintf(out, outsz, "OK SONG %s", args[0]);
}

void cmd_add(Store *store, char **args, int argc, char *out, size_t outsz) {
    if (argc != 4) {
        snprintf(out, outsz, "ERR ARGS");
        return;
    }
    if (!is_identifier(args[0])) {
        snprintf(out, outsz, "ERR ID");
        return;
    }
    int root = 0;
    int beats = 0;
    if (!parse_int_strict(args[1], &root) || !parse_int_strict(args[3], &beats)) {
        snprintf(out, outsz, "ERR TYPE");
        return;
    }
    if (!in_range(root, 0, 11)) {
        snprintf(out, outsz, "ERR ROOT");
        return;
    }
    if (quality_index(args[2]) < 0) {
        snprintf(out, outsz, "ERR QUALITY");
        return;
    }
    if (!in_range(beats, 1, 8)) {
        snprintf(out, outsz, "ERR BEATS");
        return;
    }
    Song *song = find_song(store, args[0]);
    if (song == NULL) {
        snprintf(out, outsz, "ERR NO_SONG");
        return;
    }
    if (song->chord_count >= MAX_CHORDS) {
        snprintf(out, outsz, "ERR CAPACITY");
        return;
    }
    int position = append_chord(song, root, args[2], beats);
    int start = chord_start(song, position);
    record_add(store, args[0]);
    snprintf(out, outsz, "OK ADD %s %d %d", args[0], position, start);
}

void cmd_del(Store *store, char **args, int argc, char *out, size_t outsz) {
    if (argc != 2) {
        snprintf(out, outsz, "ERR ARGS");
        return;
    }
    if (!is_identifier(args[0])) {
        snprintf(out, outsz, "ERR ID");
        return;
    }
    int position = 0;
    if (!parse_int_strict(args[1], &position)) {
        snprintf(out, outsz, "ERR TYPE");
        return;
    }
    Song *song = find_song(store, args[0]);
    if (song == NULL) {
        snprintf(out, outsz, "ERR NO_SONG");
        return;
    }
    Chord *found = find_position(song, position);
    if (found == NULL) {
        snprintf(out, outsz, "ERR INDEX");
        return;
    }
    Chord removed = *found;
    remove_chord(song, position, &removed);
    record_del(store, args[0], position, &removed);
    snprintf(out, outsz, "OK DEL %s %d %d %s %d", args[0], position,
        removed.root, removed.quality, removed.beats);
}
