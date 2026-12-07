#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::addUser(const User &user) { users_[user.uid] = user; }

User *Registry::find(const string &uid) {
    auto found = users_.find(uid);
    return found == users_.end() ? nullptr : &found->second;
}

const User *Registry::find(const string &uid) const {
    auto found = users_.find(uid);
    return found == users_.end() ? nullptr : &found->second;
}

bool Registry::removeUser(const string &uid) {
    if (users_.erase(uid) == 0) return false;
    logs_.erase(remove_if(logs_.begin(), logs_.end(),
        [&uid](const Log &entry) { return entry.uid == uid; }), logs_.end());
    return true;
}

void Registry::addLog(const Log &entry) {
    User &user = users_.at(entry.uid);
    user.quality = entry.quality;
    user.caffeine = entry.caffeine;
    user.exercise = entry.exercise;
    user.logs += 1;
    user.lastDate = entry.date;
    logs_.push_back(entry);
}

Snapshot Registry::snapshot() const {
    Snapshot snap;
    snap.version = version_;
    snap.users = users_;
    snap.logs = logs_;
    return snap;
}

void Registry::restore(const Snapshot &snap) {
    users_ = snap.users;
    logs_ = snap.logs;
    version_ = snap.version;
}
