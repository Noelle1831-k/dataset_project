#include "common.hpp"

namespace engine {
using namespace std;

bool Registry::add(const Track& track) {
    if (tracks.count(track.id) != 0) {
        return false;
    }
    tracks.emplace(track.id, track);
    order.push_back(track.id);
    return true;
}

Track* Registry::find(const string& id) {
    auto it = tracks.find(id);
    return it == tracks.end() ? nullptr : &it->second;
}

const Track* Registry::find(const string& id) const {
    auto it = tracks.find(id);
    return it == tracks.end() ? nullptr : &it->second;
}

vector<string> Registry::all_ids() const {
    return order;
}

size_t Registry::count() const {
    return tracks.size();
}
}
