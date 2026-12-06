#include "app.hpp"

using namespace std;

Song *Store::find(const string &song_id) {
    for (size_t index = 0; index < songs.size(); index += 1) {
        if (songs[index].song_id == song_id) {
            return &songs[index];
        }
    }
    return nullptr;
}

Song *Store::create(const string &song_id, const string &genre) {
    if (static_cast<int>(songs.size()) >= MAX_SONGS) {
        return nullptr;
    }
    Song song;
    song.song_id = song_id;
    song.genre = genre;
    songs.push_back(song);
    return &songs.back();
}

bool Store::drop(const string &song_id) {
    for (size_t index = 0; index < songs.size(); index += 1) {
        if (songs[index].song_id == song_id) {
            songs.erase(songs.begin() + static_cast<int>(index));
            return true;
        }
    }
    return false;
}

int Store::add_line(Song &song, const string &text) {
    if (static_cast<int>(song.lines.size()) >= MAX_LINES) {
        return 0;
    }
    song.lines.push_back(text);
    return static_cast<int>(song.lines.size());
}

bool Store::set_line(Song &song, int index, const string &text) {
    if (index < 0 || index >= static_cast<int>(song.lines.size())) {
        return false;
    }
    song.lines[static_cast<size_t>(index)] = text;
    return true;
}

bool Store::insert_line(Song &song, int index, const string &text) {
    if (static_cast<int>(song.lines.size()) >= MAX_LINES) {
        return false;
    }
    if (index < 0 || index > static_cast<int>(song.lines.size())) {
        return false;
    }
    song.lines.insert(song.lines.begin() + index, text);
    return true;
}

string Store::delete_line(Song &song, int index) {
    if (index < 0 || index >= static_cast<int>(song.lines.size())) {
        return "";
    }
    string removed = song.lines[static_cast<size_t>(index)];
    song.lines.erase(song.lines.begin() + index);
    return removed;
}

bool Store::pop_last(Song &song) {
    if (song.lines.empty()) {
        return false;
    }
    song.lines.pop_back();
    return true;
}
