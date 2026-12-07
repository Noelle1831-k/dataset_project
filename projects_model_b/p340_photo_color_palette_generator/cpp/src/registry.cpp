#include "common.hpp"

namespace engine {

bool Registry::has(const std::string &id) const {
    return photos_.find(id) != photos_.end();
}

Photo *Registry::get(const std::string &id) {
    auto found = photos_.find(id);
    return found == photos_.end() ? nullptr : &found->second;
}

const Photo *Registry::get(const std::string &id) const {
    auto found = photos_.find(id);
    return found == photos_.end() ? nullptr : &found->second;
}

Photo &Registry::require(const std::string &id) {
    auto found = photos_.find(id);
    if (found == photos_.end()) fail(Status::NotFound);
    return found->second;
}

void Registry::put(const Photo &photo) {
    if (!has(photo.id) && photos_.size() >= static_cast<std::size_t>(MAX_PHOTOS)) {
        fail(Status::Limit);
    }
    photos_[photo.id] = photo;
}

void Registry::remove(const std::string &id) {
    photos_.erase(id);
}

std::vector<const Photo *> Registry::active() const {
    std::vector<const Photo *> result;
    for (const auto &entry : photos_) result.push_back(&entry.second);
    return result;
}

std::size_t Registry::size() const {
    return photos_.size();
}

} // namespace engine
