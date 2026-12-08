#include "common.hpp"

using namespace std;
using namespace engine;

size_t Registry::count() const {
    return items.size();
}

bool Registry::has(const string& id) const {
    return items.find(id) != items.end();
}

Image* Registry::find(const string& id) {
    auto entry = items.find(id);
    return entry == items.end() ? nullptr : &entry->second;
}

const Image* Registry::find(const string& id) const {
    auto entry = items.find(id);
    return entry == items.end() ? nullptr : &entry->second;
}

bool Registry::add(const Image& image) {
    if (has(image.id)) {
        return false;
    }
    items.emplace(image.id, image);
    return true;
}

void Registry::put(const Image& image) {
    items[image.id] = image;
}

vector<Image> Registry::all() const {
    vector<Image> images;
    for (const auto& entry : items) {
        images.push_back(entry.second);
    }
    sort(images.begin(), images.end(), [](const Image& left, const Image& right) {
        return left.id < right.id;
    });
    return images;
}
