#include "common.hpp"

namespace engine {

std::size_t Registry::size() const {
    return items.size();
}

bool Registry::has(const std::string &id) const {
    return items.find(id) != items.end();
}

const Clip *Registry::get(const std::string &id) const {
    const auto found = items.find(id);
    return found == items.end() ? nullptr : &found->second;
}

void Registry::put(const Clip &clip) {
    items[clip.id] = clip;
}

bool Registry::remove(const std::string &id) {
    return items.erase(id) > 0;
}

std::vector<Clip> Registry::all_clips() const {
    std::vector<Clip> result;
    result.reserve(items.size());
    for (const auto &entry : items) {
        result.push_back(entry.second);
    }
    return result;
}

ClipMap Registry::snapshot() const {
    ClipMap saved;
    saved.reserve(items.size());
    for (const auto &entry : items) {
        saved[entry.first] = entry.second;
    }
    return saved;
}

std::size_t Registry::restore(const ClipMap &saved) {
    items = saved;
    return items.size();
}

}  // namespace engine
