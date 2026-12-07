#include "app.hpp"

#include <string>

static bool undo_song(Store &store, const std::string &song_id) {
    for (std::size_t i = 0; i < store.songs.size(); ++i) {
        if (store.songs[i].id == song_id) {
            store.songs.erase(store.songs.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

void push_history(Store &store, const HistoryEntry &entry) {
    if (static_cast<int>(store.history.size()) >= MAX_HISTORY) {
        store.history.erase(store.history.begin());
    }
    store.history.push_back(entry);
}

void record_song(Store &store, const std::string &song_id) {
    HistoryEntry entry;
    entry.kind = "song";
    entry.id = song_id;
    entry.position = 0;
    entry.has_chord = false;
    push_history(store, entry);
}

void record_add(Store &store, const std::string &song_id) {
    HistoryEntry entry;
    entry.kind = "add";
    entry.id = song_id;
    entry.position = 0;
    entry.has_chord = false;
    push_history(store, entry);
}

void record_del(Store &store, const std::string &song_id,
    int position, const Chord &chord) {
    HistoryEntry entry;
    entry.kind = "del";
    entry.id = song_id;
    entry.position = position;
    entry.has_chord = true;
    entry.chord = chord;
    push_history(store, entry);
}

std::string cmd_undo(Store &store, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return "ERR ARGS";
    }
    if (store.history.empty()) {
        return "ERR EMPTY_HISTORY";
    }
    HistoryEntry entry = store.history.back();
    store.history.pop_back();
    Song *song = find_song(store, entry.id);
    if (song == nullptr) {
        return "ERR NO_SONG";
    }
    if (entry.kind == "song") {
        if (!undo_song(store, entry.id)) {
            return "ERR NO_SONG";
        }
        return "UNDO SONG " + entry.id;
    }
    if (entry.kind == "add") {
        if (song->chords.empty()) {
            return "ERR INDEX";
        }
        song->chords.pop_back();
        return "UNDO ADD " + entry.id;
    }
    if (entry.kind == "del") {
        if (!insert_chord(*song, entry.position, entry.chord)) {
            return "ERR CAPACITY";
        }
        return "UNDO DEL " + entry.id;
    }
    return "ERR HISTORY";
}
