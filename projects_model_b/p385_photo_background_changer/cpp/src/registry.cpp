#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

int reg_count(const Registry &registry) {
    return static_cast<int>(registry.photos.size());
}

Photo *reg_get(Registry &registry, const string &photo_id) {
    auto found = registry.photos.find(photo_id);
    return found == registry.photos.end() ? nullptr : &found->second;
}

const Photo *reg_get(const Registry &registry, const string &photo_id) {
    auto found = registry.photos.find(photo_id);
    return found == registry.photos.end() ? nullptr : &found->second;
}

bool reg_add(Registry &registry, const Photo &photo) {
    if (registry.photos.count(photo.photo_id) > 0 ||
        reg_count(registry) >= MAX_PHOTOS) {
        return false;
    }
    registry.photos[photo.photo_id] = photo;
    return true;
}

bool reg_replace(Registry &registry, const Photo &photo) {
    auto found = registry.photos.find(photo.photo_id);
    if (found == registry.photos.end()) {
        return false;
    }
    found->second = photo;
    return true;
}

vector<Photo> reg_all(const Registry &registry) {
    vector<Photo> photos;
    photos.reserve(registry.photos.size());
    for (const pair<const string, Photo> &entry : registry.photos) {
        photos.push_back(entry.second);
    }
    sort(photos.begin(), photos.end(), [](const Photo &left, const Photo &right) {
        return left.photo_id < right.photo_id;
    });
    return photos;
}

map<string, i64> reg_style_counts(const Registry &registry) {
    map<string, i64> counts{{"color", 0}, {"blur", 0}, {"gradient", 0}};
    for (const pair<const string, Photo> &entry : registry.photos) {
        counts[entry.second.bg_style] += 1;
    }
    return counts;
}

}  // namespace engine
