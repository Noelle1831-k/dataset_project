#include "common.hpp"

using namespace std;
using namespace engine;

void UserRegistry::add(const User &user) {
    if (users_.count(user.uid) != 0) {
        throw EngineError(Status::Exists, "EXISTS", user.uid);
    }
    users_.emplace(user.uid, user);
}

void UserRegistry::put(const User &user) {
    users_.insert_or_assign(user.uid, user);
}

User &UserRegistry::get(const string &uid) {
    auto position = users_.find(uid);
    if (position == users_.end()) {
        throw EngineError(Status::NotFound, "NOT_FOUND", uid);
    }
    return position->second;
}

const User &UserRegistry::get(const string &uid) const {
    auto position = users_.find(uid);
    if (position == users_.end()) {
        throw EngineError(Status::NotFound, "NOT_FOUND", uid);
    }
    return position->second;
}

bool UserRegistry::has(const string &uid) const {
    return users_.count(uid) != 0;
}

bool UserRegistry::remove(const string &uid) {
    return users_.erase(uid) != 0;
}

size_t UserRegistry::count() const {
    return users_.size();
}

size_t UserRegistry::catalogCount() const {
    return exerciseCatalog().size();
}

vector<string> UserRegistry::orderedUids() const {
    vector<string> result;
    for (const auto &pair : users_) {
        result.push_back(pair.first);
    }
    return result;
}

const map<string, User> &UserRegistry::users() const {
    return users_;
}
