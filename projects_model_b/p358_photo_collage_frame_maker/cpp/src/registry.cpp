#include "common.hpp"
using namespace std;
using namespace engine;

Photo *Registry::find(const string &id) {
    auto it = items.find(id);
    return it == items.end() ? nullptr : &it->second;
}

const Photo *Registry::find(const string &id) const {
    auto it = items.find(id);
    return it == items.end() ? nullptr : &it->second;
}

bool Registry::add(const Photo &photo) {
    if (static_cast<int>(items.size()) >= MAX_ITEMS || items.count(photo.id) != 0) return false;
    items[photo.id] = photo;
    return true;
}

bool Registry::remove(const string &id) {
    return items.erase(id) > 0;
}

size_t Registry::count() const {
    return items.size();
}

size_t Registry::placed_count() const {
    size_t total = 0;
    for (const auto &entry : items) {
        if (entry.second.placed) ++total;
    }
    return total;
}

vector<Photo> Registry::ordered() const {
    vector<Photo> photos;
    photos.reserve(items.size());
    for (const auto &entry : items) photos.push_back(entry.second);
    return photos;
}

Registry Registry::clone() const {
    return *this;
}
