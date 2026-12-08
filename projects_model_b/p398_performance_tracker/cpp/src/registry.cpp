#include "common.hpp"

namespace engine {

bool Registry::add(const Player &player) {
    if (items_.find(player.name) != items_.end()) {
        return false;
    }
    items_.insert(std::make_pair(player.name, player));
    registered_total += 1;
    return true;
}

Player *Registry::get(const std::string &name) {
    auto item = items_.find(name);
    return item == items_.end() ? nullptr : &item->second;
}

Player *Registry::require(const std::string &name) {
    return get(name);
}

bool Registry::remove(const std::string &name) {
    auto item = items_.find(name);
    if (item == items_.end()) {
        return false;
    }
    items_.erase(item);
    removed_total += 1;
    return true;
}

void Registry::note_update() {
    update_total += 1;
}

std::size_t Registry::size() const {
    return items_.size();
}

std::vector<std::string> Registry::names() const {
    std::vector<std::string> result;
    for (const auto &item : items_) {
        result.push_back(item.first);
    }
    return result;
}

std::vector<Player *> Registry::all_players() {
    std::vector<Player *> result;
    for (auto &item : items_) {
        result.push_back(&item.second);
    }
    return result;
}

std::vector<Player *> Registry::sport_names(const std::string &sport) {
    std::vector<Player *> result;
    for (auto &item : items_) {
        if (item.second.sport == sport) {
            result.push_back(&item.second);
        }
    }
    return result;
}

} // namespace engine
