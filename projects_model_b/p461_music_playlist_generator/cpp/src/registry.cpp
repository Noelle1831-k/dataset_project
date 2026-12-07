#include "common.hpp"
using namespace std;
using namespace engine;

const Song* Registry::find(const string& id) const {
    auto found = songs_.find(id);
    return found == songs_.end() ? nullptr : &found->second;
}

bool Registry::contains(const string& id) const {
    return songs_.find(id) != songs_.end();
}

bool Registry::put(const Song& song) {
    bool existed = contains(song.id);
    songs_[song.id] = song;
    return existed;
}

bool Registry::erase(const string& id, Song& removed) {
    auto found = songs_.find(id);
    if (found == songs_.end()) return false;
    removed = found->second;
    songs_.erase(found);
    return true;
}

vector<Song> Registry::all() const {
    vector<Song> songs;
    for (const auto& entry : songs_) songs.push_back(entry.second);
    sort(songs.begin(), songs.end(), [](const Song& left, const Song& right) {
        return left.id < right.id;
    });
    return songs;
}

i64 Registry::size() const {
    return static_cast<i64>(songs_.size());
}

pair<i64, i64> Registry::totals() const {
    i64 duration = 0;
    i64 rating = 0;
    for (const auto& entry : songs_) {
        duration += entry.second.duration;
        rating += entry.second.rating;
    }
    return {duration, rating};
}
