#include "app.hpp"

int clamp_score(int value) {
    if (value < SCORE_MIN) {
        return SCORE_MIN;
    }
    if (value > SCORE_MAX) {
        return SCORE_MAX;
    }
    return value;
}

string create_user(Store &store, History &history, const string &uid, const string &name) {
    if (store.find(uid) != nullptr) {
        return "ERR DUP_USER";
    }
    User user(uid, name);
    store.insert(user);
    history.record(uid, false, User());
    return "";
}

string apply_score(Store &store, History &history, const string &uid, int skill, long long delta, int &out) {
    User *user = store.find(uid);
    if (user == nullptr) {
        return "ERR NO_USER";
    }
    history.record(uid, true, user->clone());
    int next = clamp_score(user->scores[skill] + static_cast<int>(delta));
    user->scores[skill] = next;
    out = next;
    return "";
}

string apply_log(Store &store, History &history, const string &uid, int skill, long long minutes, int &out) {
    User *user = store.find(uid);
    if (user == nullptr) {
        return "ERR NO_USER";
    }
    history.record(uid, true, user->clone());
    int gain = static_cast<int>(minutes / 10);
    int next = clamp_score(user->scores[skill] + gain);
    user->scores[skill] = next;
    user->xp += minutes;
    user->minutes += minutes;
    out = next;
    return "";
}

string set_goal(Store &store, History &history, const string &uid, int skill, long long target) {
    User *user = store.find(uid);
    if (user == nullptr) {
        return "ERR NO_USER";
    }
    history.record(uid, true, user->clone());
    user->goals[skill] = static_cast<int>(target);
    return "";
}

string delete_user(Store &store, History &history, const string &uid, string &out_name) {
    User *user = store.find(uid);
    if (user == nullptr) {
        return "ERR NO_USER";
    }
    history.record(uid, true, user->clone());
    out_name = user->name;
    store.drop(uid);
    return "";
}

bool goal_ready(const User &user, int skill) {
    if (user.goals[skill] <= 0) {
        return false;
    }
    return user.scores[skill] >= user.goals[skill];
}

int ready_count(const User &user) {
    int hits = 0;
    for (int skill = 0; skill < SKILL_COUNT; skill += 1) {
        if (goal_ready(user, skill)) {
            hits += 1;
        }
    }
    return hits;
}

bool is_active(const User &user, int skill) {
    return user.scores[skill] >= SCORE_READY;
}
