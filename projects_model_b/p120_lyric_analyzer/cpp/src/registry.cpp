#include "common.hpp"
namespace engine {
using namespace std;

const Song* Registry::get(const string& sid) const {
    auto it = songs.find(sid);
    return it == songs.end() ? nullptr : &it->second;
}

bool Registry::has(const string& sid) const {
    return songs.find(sid) != songs.end();
}

void Registry::put(const Song& song) {
    songs[song.sid] = song;
}

bool Registry::remove(const string& sid) {
    return songs.erase(sid) > 0;
}

size_t Registry::count() const {
    return songs.size();
}

bool Registry::full() const {
    return songs.size() >= capacity;
}

vector<const Song*> Registry::ordered() const {
    vector<const Song*> result;
    for (const auto& item : songs) result.push_back(&item.second);
    sort(result.begin(), result.end(), [](const Song* left, const Song* right) {
        return left->sid < right->sid;
    });
    return result;
}

size_t Registry::genreCount(const string& genre) const {
    size_t total = 0;
    for (const auto& item : songs) {
        if (item.second.genre == genre) total += 1;
    }
    return total;
}

} // namespace engine
