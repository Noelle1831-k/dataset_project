#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Photo &photo) {
    if (photos.count(photo.photo_id) != 0) {
        return false;
    }
    order.push_back(photo.photo_id);
    photos.emplace(photo.photo_id, photo);
    return true;
}

Photo *Registry::find(const string &photo_id) {
    auto found = photos.find(photo_id);
    if (found == photos.end()) {
        return nullptr;
    }
    return &found->second;
}

Photo &Registry::require(const string &photo_id) {
    Photo *photo = find(photo_id);
    if (photo == nullptr) {
        throw EngineError("NOT_FOUND");
    }
    return *photo;
}

vector<Photo> Registry::all() const {
    vector<Photo> result;
    result.reserve(order.size());
    for (const string &photo_id : order) {
        auto found = photos.find(photo_id);
        if (found != photos.end()) {
            result.push_back(found->second);
        }
    }
    return result;
}

vector<string> Registry::ordered_ids() const {
    return order;
}

map<string, i64> Registry::filter_counts() const {
    map<string, i64> counts;
    for (const auto &entry : photos) {
        counts[entry.second.filter_name] += 1;
    }
    return counts;
}

i64 Registry::total_pixels() const {
    i64 total = 0;
    for (const auto &entry : photos) {
        total += entry.second.pixels;
    }
    return total;
}

i64 Registry::size() const {
    return static_cast<i64>(photos.size());
}

void Registry::mark_edit() {
    edits += 1;
}

void Registry::mark_rollback() {
    rollbacks += 1;
}

i64 Registry::edit_count() const {
    return edits;
}

i64 Registry::rollback_count() const {
    return rollbacks;
}
