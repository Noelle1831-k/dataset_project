#include "common.hpp"

namespace engine {

bool Registry::has(const std::string &uid) const {
    return users_.find(uid) != users_.end();
}

User &Registry::get(const std::string &uid) {
    auto found = users_.find(uid);
    if (found == users_.end()) throw ProtocolError("NOUSER");
    return found->second;
}

const User &Registry::at(const std::string &uid) const {
    auto found = users_.find(uid);
    if (found == users_.end()) throw ProtocolError("NOUSER");
    return found->second;
}

void Registry::add(const User &user) {
    users_[user.uid] = user;
    mutations_ += 1;
}

std::vector<const User *> Registry::allUsers() const {
    std::vector<const User *> result;
    for (const auto &entry : users_) result.push_back(&entry.second);
    return result;
}

i64 Registry::count() const {
    return static_cast<i64>(users_.size());
}

i64 Registry::totalPoints() const {
    i64 total = 0;
    for (const auto &entry : users_) total += engine::totalPoints(entry.second);
    return total;
}

Snapshot Registry::snapshot() const {
    Snapshot saved;
    for (const auto &entry : users_) saved[entry.first] = cloneUser(entry.second);
    return saved;
}

void Registry::restore(const Snapshot &saved) {
    users_ = saved;
    mutations_ += 1;
}

}  // namespace engine
