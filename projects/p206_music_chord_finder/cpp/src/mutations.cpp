#include "app.hpp"

#include <string>

std::string cmd_song(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR ARGS";
    }
    const std::string &song_id = args[0];
    if (!is_identifier(song_id)) {
        return "ERR ID";
    }
    int key = 0;
    int tempo = 0;
    if (!parse_int_strict(args[1], key) || !parse_int_strict(args[2], tempo)) {
        return "ERR TYPE";
    }
    if (!in_range(key, 0, 11)) {
        return "ERR KEY";
    }
    if (!in_range(tempo, 40, 240)) {
        return "ERR TEMPO";
    }
    if (find_song(store, song_id) != nullptr) {
        return "ERR DUP_ID";
    }
    if (song_count(store) >= MAX_SONGS) {
        return "ERR CAPACITY";
    }
    Song song;
    song.id = song_id;
    song.key = key;
    song.tempo = tempo;
    store.songs.push_back(song);
    record_song(store, song_id);
    return "OK SONG " + song_id;
}

std::string cmd_add(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR ARGS";
    }
    const std::string &song_id = args[0];
    if (!is_identifier(song_id)) {
        return "ERR ID";
    }
    int root = 0;
    int beats = 0;
    if (!parse_int_strict(args[1], root) || !parse_int_strict(args[3], beats)) {
        return "ERR TYPE";
    }
    if (!in_range(root, 0, 11)) {
        return "ERR ROOT";
    }
    if (quality_index(args[2]) < 0) {
        return "ERR QUALITY";
    }
    if (!in_range(beats, 1, 8)) {
        return "ERR BEATS";
    }
    Song *song = find_song(store, song_id);
    if (song == nullptr) {
        return "ERR NO_SONG";
    }
    if (static_cast<int>(song->chords.size()) >= MAX_CHORDS) {
        return "ERR CAPACITY";
    }
    int position = append_chord(*song, root, args[2], beats);
    int start = chord_start(*song, position);
    record_add(store, song_id);
    return "OK ADD " + song_id + " " + std::to_string(position) + " "
        + std::to_string(start);
}

std::string cmd_del(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    const std::string &song_id = args[0];
    if (!is_identifier(song_id)) {
        return "ERR ID";
    }
    int position = 0;
    if (!parse_int_strict(args[1], position)) {
        return "ERR TYPE";
    }
    Song *song = find_song(store, song_id);
    if (song == nullptr) {
        return "ERR NO_SONG";
    }
    Chord *found = find_position(*song, position);
    if (found == nullptr) {
        return "ERR INDEX";
    }
    Chord removed = *found;
    remove_chord(*song, position, removed);
    record_del(store, song_id, position, removed);
    return "OK DEL " + song_id + " " + std::to_string(position) + " "
        + std::to_string(removed.root) + " " + removed.quality + " "
        + std::to_string(removed.beats);
}
