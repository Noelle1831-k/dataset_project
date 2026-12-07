#include "common.hpp"

using namespace std;
using namespace engine;

Registry engine::make_registry() {
    return Registry{};
}

bool engine::Registry::has_template(const string& id) const {
    return templates.count(id) > 0;
}

bool engine::Registry::has_photo(const string& id) const {
    return photos.count(id) > 0;
}

Template engine::Registry::get_template(const string& id) const {
    auto found = templates.find(id);
    if (found == templates.end()) {
        throw ProtocolError(Status::NotFound);
    }
    return found->second;
}

Photo engine::Registry::get_photo(const string& id) const {
    auto found = photos.find(id);
    if (found == photos.end()) {
        throw ProtocolError(Status::NotFound);
    }
    return found->second;
}

bool engine::Registry::slot_used(const string& template_id, i64 slot) const {
    for (const auto& entry : photos) {
        if (entry.second.template_id == template_id && entry.second.slot == slot) {
            return true;
        }
    }
    return false;
}

void engine::Registry::add_template(const Template& layout) {
    if (has_template(layout.id)) {
        throw ProtocolError(Status::Exists);
    }
    templates[layout.id] = layout;
}

void engine::Registry::add_photo(const Photo& photo) {
    if (has_photo(photo.id)) {
        throw ProtocolError(Status::Exists);
    }
    if (slot_used(photo.template_id, photo.slot)) {
        throw ProtocolError(Status::Full);
    }
    photos[photo.id] = photo;
}

void engine::Registry::replace_photo(const Photo& photo) {
    photos[photo.id] = photo;
}

vector<Photo> engine::Registry::photos_for(const string& template_id) const {
    vector<Photo> result;
    for (const auto& entry : photos) {
        if (entry.second.template_id == template_id) {
            result.push_back(entry.second);
        }
    }
    sort(result.begin(), result.end(), [](const Photo& left, const Photo& right) {
        if (left.slot != right.slot) {
            return left.slot < right.slot;
        }
        return left.id < right.id;
    });
    return result;
}

vector<Photo> engine::Registry::all_photos() const {
    vector<Photo> result;
    for (const auto& entry : photos) {
        result.push_back(entry.second);
    }
    sort(result.begin(), result.end(), [](const Photo& left, const Photo& right) {
        if (left.template_id != right.template_id) {
            return left.template_id < right.template_id;
        }
        if (left.slot != right.slot) {
            return left.slot < right.slot;
        }
        return left.id < right.id;
    });
    return result;
}
