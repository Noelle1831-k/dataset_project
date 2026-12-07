// Indexed repository preserving insertion order for deterministic scans.

#include "common.hpp"

namespace engine {

bool Registry::add(const Photo& photo) {
    if (index_.count(photo.pid) > 0) {
        return false;
    }
    index_[photo.pid] = photos_.size();
    photos_.push_back(photo);
    return true;
}

Photo* Registry::find(const std::string& pid) {
    auto it = index_.find(pid);
    if (it == index_.end()) {
        return nullptr;
    }
    return &photos_[it->second];
}

std::vector<Photo*> Registry::all() {
    std::vector<Photo*> result;
    for (Photo& photo : photos_) {
        result.push_back(&photo);
    }
    return result;
}

std::vector<std::string> Registry::ids() const {
    std::vector<std::string> result;
    for (const auto& entry : index_) {
        result.push_back(entry.first);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::size_t Registry::count() const {
    return photos_.size();
}

}  // namespace engine
