#include "app.hpp"

User::User() : uid(), name(), xp(0), minutes(0) {
    for (int col = 0; col < SKILL_COUNT; col += 1) {
        scores[col] = BASE_SCORE;
        goals[col] = 0;
    }
}

User::User(const string &id, const string &nm) : uid(id), name(nm), xp(0), minutes(0) {
    for (int col = 0; col < SKILL_COUNT; col += 1) {
        scores[col] = BASE_SCORE;
        goals[col] = 0;
    }
}

User User::clone() const {
    User copy(uid, name);
    for (int col = 0; col < SKILL_COUNT; col += 1) {
        copy.scores[col] = scores[col];
        copy.goals[col] = goals[col];
    }
    copy.xp = xp;
    copy.minutes = minutes;
    return copy;
}

int User::total_score() const {
    int total = 0;
    for (int col = 0; col < SKILL_COUNT; col += 1) {
        total += scores[col];
    }
    return total;
}

int Store::count() const {
    return static_cast<int>(users.size());
}

User *Store::find(const string &uid) {
    map<string, User>::iterator it = users.find(uid);
    if (it == users.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Store::insert(const User &user) {
    if (users.count(user.uid) > 0) {
        return false;
    }
    users[user.uid] = user;
    return true;
}

bool Store::drop(const string &uid) {
    return users.erase(uid) > 0;
}

void Store::restore(const string &uid, bool present, const User &user) {
    drop(uid);
    if (present) {
        insert(user);
    }
}
