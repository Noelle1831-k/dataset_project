#include "common.hpp"

using namespace std;

namespace engine {
const vector<string> GOALS = {"strength", "endurance", "weight_loss", "mobility"};
const vector<string> EQUIPMENTS = {"bodyweight", "basic", "gym"};
const vector<string> SORT_KEYS = {"id", "adherence", "load", "weekly"};

const vector<Exercise> &catalog() {
    static const vector<Exercise> items = {
        {"E01", "Squat", "strength", 1, 0, 6},
        {"E02", "PushUp", "strength", 1, 0, 5},
        {"E03", "Plank", "core", 1, 0, 4},
        {"E04", "Lunge", "strength", 2, 0, 7},
        {"E05", "Burpee", "cardio", 2, 0, 8},
        {"E06", "JumpRope", "cardio", 2, 1, 7},
        {"E07", "Row", "strength", 2, 1, 9},
        {"E08", "Run", "cardio", 1, 0, 8},
        {"E09", "Deadlift", "strength", 3, 2, 12},
        {"E10", "BenchPress", "strength", 3, 2, 11},
        {"E11", "KettlebellSwing", "cardio", 2, 1, 9},
        {"E12", "YogaFlow", "mobility", 1, 0, 4},
        {"E13", "HipMobility", "mobility", 1, 0, 3},
        {"E14", "Cycling", "cardio", 1, 1, 6},
        {"E15", "PullUp", "strength", 3, 1, 10},
        {"E16", "Stretch", "mobility", 1, 0, 2},
    };
    return items;
}

const Exercise *find_exercise(const string &code) {
    for (const Exercise &exercise : catalog()) {
        if (exercise.code == code) {
            return &exercise;
        }
    }
    return nullptr;
}

int equipment_rank(const string &equipment) {
    if (equipment == "basic") {
        return 1;
    }
    if (equipment == "gym") {
        return 2;
    }
    return 0;
}

int seed_of(const string &user_id) {
    int total = 0;
    for (char ch : user_id) {
        total += static_cast<int>(ch);
    }
    return total % 16;
}

vector<Exercise> eligible_exercises(const string &goal, int level, const string &equipment) {
    static const map<string, vector<string>> pools = {
        {"strength", {"E01", "E02", "E03", "E04", "E07", "E09", "E10", "E15"}},
        {"endurance", {"E08", "E14", "E06", "E05", "E11"}},
        {"weight_loss", {"E05", "E08", "E06", "E14", "E11", "E01", "E04"}},
        {"mobility", {"E12", "E13", "E16", "E03", "E08"}},
    };
    vector<Exercise> result;
    const auto found = pools.find(goal);
    if (found == pools.end()) {
        return result;
    }
    const int rank = equipment_rank(equipment);
    for (const string &code : found->second) {
        const Exercise *exercise = find_exercise(code);
        if (exercise != nullptr && exercise->min_level <= level && exercise->equipment <= rank) {
            result.push_back(*exercise);
        }
    }
    return result;
}

User create_user(const string &user_id, int level, const string &goal, int days,
                 int minutes, const string &equipment, int adherence) {
    User user;
    user.user_id = user_id;
    user.level = level;
    user.goal = goal;
    user.days = days;
    user.minutes = minutes;
    user.equipment = equipment;
    user.adherence = adherence;
    return user;
}
} // namespace engine
