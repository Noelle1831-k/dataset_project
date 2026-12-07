#include "common.hpp"

using namespace std;

namespace engine {
User *Registry::get(const string &user_id) {
    auto found = users.find(user_id);
    return found == users.end() ? nullptr : &found->second;
}

const User *Registry::get(const string &user_id) const {
    auto found = users.find(user_id);
    return found == users.end() ? nullptr : &found->second;
}

bool Registry::has(const string &user_id) const {
    return users.find(user_id) != users.end();
}

void Registry::add(const User &user) {
    users[user.user_id] = user;
}

bool Registry::remove(const string &user_id) {
    return users.erase(user_id) > 0;
}

size_t Registry::count() const {
    return users.size();
}

vector<User *> Registry::values() {
    vector<User *> result;
    for (auto &item : users) {
        result.push_back(&item.second);
    }
    return result;
}

vector<const User *> Registry::values() const {
    vector<const User *> result;
    for (const auto &item : users) {
        result.push_back(&item.second);
    }
    return result;
}

Snapshot Registry::snapshot() const {
    Snapshot copy;
    copy.users = users;
    copy.next_plan = next_plan;
    return copy;
}

void Registry::restore(const Snapshot &snapshot) {
    users = snapshot.users;
    next_plan = snapshot.next_plan;
}
} // namespace engine
