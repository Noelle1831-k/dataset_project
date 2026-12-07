#include "common.hpp"

namespace engine {
using namespace std;

int Registry::count() const {
    return static_cast<int>(users_.size());
}

int Registry::total_records() const {
    int total = 0;
    for (const auto &entry : users_) {
        total += static_cast<int>(entry.second.records.size());
    }
    return total;
}

bool Registry::has(const string &uid) const {
    return users_.find(uid) != users_.end();
}

User *Registry::find(const string &uid) {
    auto found = users_.find(uid);
    return found == users_.end() ? nullptr : &found->second;
}

const User *Registry::find(const string &uid) const {
    auto found = users_.find(uid);
    return found == users_.end() ? nullptr : &found->second;
}

Status Registry::add(const User &user) {
    if (has(user.uid)) {
        return Status::Exists;
    }
    if (count() >= kMaxUsers) {
        return Status::Full;
    }
    users_.emplace(user.uid, clone_user(user));
    return Status::Ok;
}

Status Registry::remove(const string &uid) {
    auto found = users_.find(uid);
    if (found == users_.end()) {
        return Status::NotFound;
    }
    users_.erase(found);
    return Status::Ok;
}

vector<const User *> Registry::all_users() const {
    vector<const User *> ordered;
    ordered.reserve(users_.size());
    for (const auto &entry : users_) {
        ordered.push_back(&entry.second);
    }
    sort(ordered.begin(), ordered.end(),
         [](const User *left, const User *right) {
             return left->uid < right->uid;
         });
    return ordered;
}

map<string, User> Registry::clone_users() const {
    map<string, User> snapshot;
    for (const auto &entry : users_) {
        snapshot.emplace(entry.first, clone_user(entry.second));
    }
    return snapshot;
}

void Registry::replace_users(const map<string, User> &snapshot) {
    users_.clear();
    for (const auto &entry : snapshot) {
        users_.emplace(entry.first, clone_user(entry.second));
    }
}

}  // namespace engine
