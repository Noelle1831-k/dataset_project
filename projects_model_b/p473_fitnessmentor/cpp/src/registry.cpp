#include "common.hpp"
using namespace std;
using namespace engine;

Profile *Registry::getProfile(const string &user) {
    auto found = profiles.find(user);
    return found == profiles.end() ? nullptr : &found->second;
}

const Profile *Registry::getProfile(const string &user) const {
    auto found = profiles.find(user);
    return found == profiles.end() ? nullptr : &found->second;
}

void Registry::upsertProfile(const Profile &profile) {
    profiles[profile.user] = profile;
}

bool Registry::removeProfile(const string &user) {
    return profiles.erase(user) > 0;
}

Exercise *Registry::getExercise(const string &ex) {
    auto found = exercises.find(ex);
    return found == exercises.end() ? nullptr : &found->second;
}

const Exercise *Registry::getExercise(const string &ex) const {
    auto found = exercises.find(ex);
    return found == exercises.end() ? nullptr : &found->second;
}

void Registry::addExercise(const Exercise &exercise) {
    if (exercises.find(exercise.ex) == exercises.end()) {
        exerciseOrder.push_back(exercise.ex);
    }
    exercises[exercise.ex] = exercise;
}

void Registry::truncateExercises(size_t count) {
    if (count >= exerciseOrder.size()) {
        return;
    }
    for (size_t index = count; index < exerciseOrder.size(); ++index) {
        exercises.erase(exerciseOrder[index]);
    }
    exerciseOrder.resize(count);
}

size_t Registry::profileCount() const {
    return profiles.size();
}

size_t Registry::exerciseCount() const {
    return exercises.size();
}

vector<Profile> Registry::orderedProfiles() const {
    vector<Profile> result;
    for (const pair<const string, Profile> &item : profiles) {
        result.push_back(item.second);
    }
    sort(result.begin(), result.end(), [](const Profile &left, const Profile &right) {
        return left.user < right.user;
    });
    return result;
}

vector<Exercise> Registry::exerciseValues() const {
    vector<Exercise> result;
    for (const string &key : exerciseOrder) {
        auto found = exercises.find(key);
        if (found != exercises.end()) {
            result.push_back(found->second);
        }
    }
    return result;
}
