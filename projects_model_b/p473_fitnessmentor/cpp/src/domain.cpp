#include "common.hpp"
using namespace std;
using namespace engine;

const vector<string> engine::GOALS = {"strength", "endurance", "mobility"};
const vector<string> engine::EQUIPMENT = {"none", "bands", "dumbbells", "barbell", "bench"};
const vector<string> engine::MUSCLES = {"upper", "lower", "core", "full", "cardio"};
const vector<string> engine::MUSCLE_ORDER = {"cardio", "core", "full", "lower", "upper"};
const vector<string> engine::METRICS = {"points", "minutes", "sessions"};
const map<string, map<string, i64>> engine::GOAL_WEIGHTS = {
    {"strength", {{"upper", 40}, {"lower", 40}, {"core", 25}, {"full", 20}, {"cardio", 5}}},
    {"endurance", {{"upper", 10}, {"lower", 30}, {"core", 20}, {"full", 20}, {"cardio", 40}}},
    {"mobility", {{"upper", 10}, {"lower", 20}, {"core", 40}, {"full", 35}, {"cardio", 5}}},
};

Profile engine::cloneProfile(const Profile &profile) {
    Profile copy = profile;
    return copy;
}

Profile engine::buildProfile(const unordered_map<string, string> &args) {
    Profile profile;
    profile.user = decodeId(args, "user");
    profile.goal = decodeChoice(args, "goal", GOALS);
    profile.level = static_cast<int>(decodeInt(args, "level", 1, 5));
    profile.equipment = decodeChoice(args, "equipment", EQUIPMENT);
    profile.minutes = static_cast<int>(decodeInt(args, "minutes", 10, 180));
    profile.musclePoints = {{"upper", 0}, {"lower", 0}, {"core", 0},
                            {"full", 0}, {"cardio", 0}};
    return profile;
}

Exercise engine::buildExercise(const unordered_map<string, string> &args) {
    Exercise exercise;
    exercise.ex = decodeId(args, "ex");
    exercise.name = decodeId(args, "name");
    exercise.muscle = decodeChoice(args, "muscle", MUSCLES);
    exercise.equipment = decodeChoice(args, "equipment", EQUIPMENT);
    exercise.level = static_cast<int>(decodeInt(args, "level", 1, 5));
    exercise.minutes = static_cast<int>(decodeInt(args, "minutes", 5, 60));
    exercise.intensity = static_cast<int>(decodeInt(args, "intensity", 1, 5));
    return exercise;
}

bool engine::isCompatible(const Profile &profile, const Exercise &exercise) {
    bool gearOk = exercise.equipment == "none" || exercise.equipment == profile.equipment;
    return gearOk && exercise.level <= profile.level + 1;
}

void engine::carryTotals(Profile &target, const Profile *source) {
    if (source == nullptr) {
        return;
    }
    target.sessions = source->sessions;
    target.points = source->points;
    target.totalMinutes = source->totalMinutes;
    target.totalReps = source->totalReps;
    target.totalEffort = source->totalEffort;
    target.effortHist = source->effortHist;
    target.musclePoints = source->musclePoints;
}
