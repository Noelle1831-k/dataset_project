#include "common.hpp"

using namespace std;
using namespace engine;

bool Repository::add(const Song &song) {
    if (songs_.find(song.sid) != songs_.end()) {
        return false;
    }
    songs_[song.sid] = song;
    return true;
}

Song *Repository::find(const string &sid) {
    auto it = songs_.find(sid);
    return it == songs_.end() ? nullptr : &it->second;
}

const Song *Repository::find(const string &sid) const {
    auto it = songs_.find(sid);
    return it == songs_.end() ? nullptr : &it->second;
}

bool Repository::remove(const string &sid) {
    return songs_.erase(sid) > 0;
}

size_t Repository::count() const {
    return songs_.size();
}

vector<string> Repository::ids() const {
    vector<string> out;
    out.reserve(songs_.size());
    for (const auto &entry : songs_) {
        out.push_back(entry.first);
    }
    return out;
}

vector<const Song *> Repository::values() const {
    vector<const Song *> out;
    out.reserve(songs_.size());
    for (const auto &entry : songs_) {
        out.push_back(&entry.second);
    }
    return out;
}

Repository Repository::snapshot() const {
    Repository clone;
    clone.songs_ = songs_;
    return clone;
}

const map<string, Song> &Repository::items() const {
    return songs_;
}
