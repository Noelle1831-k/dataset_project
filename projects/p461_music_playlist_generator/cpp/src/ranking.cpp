#include "app.hpp"

int song_score(const Song &song) {
    return song.energy * 3 + song.pop * 2 + song.dur / 60;
}

bool outranks(const Song &left, const Song &right) {
    int left_score = song_score(left);
    int right_score = song_score(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    if (left.pop != right.pop) {
        return left.pop > right.pop;
    }
    return left.id < right.id;
}

bool matches(const Song &song, const std::string &mood, const std::string &genre) {
    if (mood != "any" && song.mood != mood) {
        return false;
    }
    if (genre != "any" && song.genre != genre) {
        return false;
    }
    return true;
}

std::vector<Song> rank_songs(const std::vector<Song> &songs,
                             const std::string &mood,
                             const std::string &genre) {
    std::vector<Song> pool;
    for (size_t i = 0; i < songs.size(); i += 1) {
        if (matches(songs[i], mood, genre)) {
            pool.push_back(songs[i]);
        }
    }
    int index = 1;
    while (index < (int)pool.size()) {
        Song current = pool[(size_t)index];
        int probe = index - 1;
        while (probe >= 0 && outranks(current, pool[(size_t)probe])) {
            pool[(size_t)(probe + 1)] = pool[(size_t)probe];
            probe -= 1;
        }
        pool[(size_t)(probe + 1)] = current;
        index += 1;
    }
    return pool;
}
