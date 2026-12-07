#include "app.hpp"

Store create_store() {
    Store store;
    return store;
}

Song *find_song(Store &store, const std::string &song_id) {
    for (std::size_t i = 0; i < store.songs.size(); ++i) {
        if (store.songs[i].id == song_id) {
            return &store.songs[i];
        }
    }
    return nullptr;
}

int song_count(const Store &store) {
    return static_cast<int>(store.songs.size());
}

int chord_start(const Song &song, int position) {
    int total = 1;
    int index = 1;
    while (index < position && index <= static_cast<int>(song.chords.size())) {
        total += song.chords[static_cast<std::size_t>(index - 1)].beats;
        index += 1;
    }
    return total;
}

int append_chord(Song &song, int root, const std::string &quality, int beats) {
    Chord chord;
    chord.root = root;
    chord.quality = quality;
    chord.beats = beats;
    song.chords.push_back(chord);
    return static_cast<int>(song.chords.size());
}

bool remove_chord(Song &song, int position, Chord &removed) {
    if (position < 1 || position > static_cast<int>(song.chords.size())) {
        return false;
    }
    removed = song.chords[static_cast<std::size_t>(position - 1)];
    song.chords.erase(song.chords.begin() + (position - 1));
    return true;
}

bool insert_chord(Song &song, int position, const Chord &chord) {
    int count = static_cast<int>(song.chords.size());
    if (position < 1 || position > count + 1) {
        return false;
    }
    song.chords.insert(song.chords.begin() + (position - 1), chord);
    return true;
}

int total_beats(const Song &song) {
    int total = 0;
    for (std::size_t i = 0; i < song.chords.size(); ++i) {
        total += song.chords[i].beats;
    }
    return total;
}

int distinct_root_count(const Song &song) {
    bool seen[12] = {false};
    int count = 0;
    for (std::size_t i = 0; i < song.chords.size(); ++i) {
        int root = song.chords[i].root;
        if (!seen[root]) {
            seen[root] = true;
            count += 1;
        }
    }
    return count;
}

Chord *find_position(Song &song, int position) {
    if (position < 1 || position > static_cast<int>(song.chords.size())) {
        return nullptr;
    }
    return &song.chords[static_cast<std::size_t>(position - 1)];
}
