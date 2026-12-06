#include "app.hpp"

using namespace std;

namespace storelib {

Profile *find_profile(Store &store, const string &uid) {
    auto found = store.profiles.find(uid);
    if (found == store.profiles.end()) {
        return nullptr;
    }
    return &found->second;
}

Exercise *find_exercise(Store &store, const string &eid) {
    auto found = store.exercises.find(eid);
    if (found == store.exercises.end()) {
        return nullptr;
    }
    return &found->second;
}

bool require_profile(Store &store, const string &uid, Profile *&out, string &error) {
    out = find_profile(store, uid);
    if (out == nullptr) {
        error = "USER_NOT_FOUND";
        return false;
    }
    return true;
}

bool require_exercise(Store &store, const string &eid, Exercise *&out, string &error) {
    out = find_exercise(store, eid);
    if (out == nullptr) {
        error = "EXERCISE_NOT_FOUND";
        return false;
    }
    return true;
}

void put_profile(Store &store, const Profile &profile) {
    store.profiles[profile.uid] = profile;
}

void put_exercise(Store &store, const Exercise &exercise) {
    store.exercises[exercise.eid] = exercise;
}

vector<Exercise> all_exercises(Store &store) {
    vector<Exercise> result;
    for (const auto &entry : store.exercises) {
        result.push_back(entry.second);
    }
    return result;
}

void append_log(Store &store, const Log &log) {
    store.logs.push_back(log);
}

bool remove_matching_log(Store &store, const Log &wanted) {
    int index = static_cast<int>(store.logs.size()) - 1;
    while (index >= 0) {
        const Log &entry = store.logs[static_cast<size_t>(index)];
        if (entry.uid == wanted.uid && entry.eid == wanted.eid &&
            entry.day == wanted.day && entry.minutes == wanted.minutes) {
            store.logs.erase(store.logs.begin() + index);
            return true;
        }
        index -= 1;
    }
    return false;
}

}
