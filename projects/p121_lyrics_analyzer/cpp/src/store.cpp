#include "app.hpp"

int Song::words() const {
    int total = 0;
    for (size_t i = 0; i < lines.size(); ++i) {
        total += static_cast<int>(lines[i].size());
    }
    return total;
}

int Song::letters() const {
    int total = 0;
    std::vector<std::string> flat = flatWords();
    for (size_t i = 0; i < flat.size(); ++i) {
        for (size_t j = 0; j < flat[i].size(); ++j) {
            char ch = flat[i][j];
            if (ch >= 'a' && ch <= 'z') {
                total += 1;
            }
        }
    }
    return total;
}

std::vector<std::string> Song::flatWords() const {
    std::vector<std::string> flat;
    for (size_t i = 0; i < lines.size(); ++i) {
        for (size_t j = 0; j < lines[i].size(); ++j) {
            flat.push_back(lines[i][j]);
        }
    }
    return flat;
}

int Store::size() const {
    return static_cast<int>(songs.size());
}

bool Store::has(const std::string &sid) const {
    return songs.find(sid) != songs.end();
}

Song *Store::get(const std::string &sid) {
    std::map<std::string, Song>::iterator it = songs.find(sid);
    if (it == songs.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Store::put(const Song &song) {
    if (!has(song.sid) && songs.size() >= static_cast<size_t>(MAX_SONGS)) {
        return false;
    }
    songs[song.sid] = song;
    return true;
}

bool Store::remove(const std::string &sid) {
    std::map<std::string, Song>::iterator it = songs.find(sid);
    if (it == songs.end()) {
        return false;
    }
    songs.erase(it);
    return true;
}

std::vector<std::string> Store::ids() const {
    std::vector<std::string> list;
    for (std::map<std::string, Song>::const_iterator it = songs.begin(); it != songs.end(); ++it) {
        list.push_back(it->first);
    }
    return list;
}

std::map<std::string, Song> Store::snapshot() const {
    std::map<std::string, Song> saved;
    for (std::map<std::string, Song>::const_iterator it = songs.begin(); it != songs.end(); ++it) {
        saved[it->first] = it->second;
    }
    return saved;
}

void Store::restore(const std::map<std::string, Song> &saved) {
    songs.clear();
    for (std::map<std::string, Song>::const_iterator it = saved.begin(); it != saved.end(); ++it) {
        songs[it->first] = it->second;
    }
}
