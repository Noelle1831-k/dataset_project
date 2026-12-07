#include "common.hpp"

using namespace std;
using namespace engine;

const vector<Exercise> &engine::exerciseCatalog() {
    static const vector<Exercise> catalog = {
        {"E01", "CARDIO", 1, 0, {"WL", "EN"}},
        {"E02", "CARDIO", 2, 4, {"WL", "EN"}},
        {"E03", "CARDIO", 3, 4, {"EN", "WL"}},
        {"E04", "LEGS", 3, 0, {"WL", "EN", "MG"}},
        {"E05", "LEGS", 5, 8, {"MG"}},
        {"E06", "CHEST", 2, 0, {"MG", "EN"}},
        {"E07", "CHEST", 4, 1, {"MG"}},
        {"E08", "BACK", 3, 2, {"MG", "WL"}},
        {"E09", "BACK", 4, 2, {"MG", "EN"}},
        {"E10", "CORE", 2, 16, {"WL", "EN", "MG"}},
        {"E11", "CORE", 1, 0, {"WL", "MG"}},
        {"E12", "FULL", 1, 16, {"WL", "EN"}},
        {"E13", "FULL", 3, 1, {"WL", "EN"}},
    };
    return catalog;
}

const Exercise *engine::findExercise(const string &exId) {
    for (const Exercise &item : exerciseCatalog()) {
        if (item.exId == exId) {
            return &item;
        }
    }
    return nullptr;
}

string engine::validateGoal(const string &token) {
    static const vector<string> goals = {"WL", "MG", "EN"};
    return decodeChoice(token, goals, "goal");
}

int engine::validateLevel(i64 value) {
    if (value < 1 || value > 5) {
        throw EngineError(Status::BadArg, "DOMAIN", "level");
    }
    return static_cast<int>(value);
}

int engine::validateEquipment(i64 value) {
    if (value < 0 || value > 31) {
        throw EngineError(Status::BadArg, "DOMAIN", "equipment");
    }
    return static_cast<int>(value);
}

User engine::buildUser(const string &uid, const string &goalToken,
                       i64 level, i64 equipment) {
    User user;
    user.uid = uid;
    user.goal = validateGoal(goalToken);
    user.level = validateLevel(level);
    user.equipment = validateEquipment(equipment);
    return user;
}

int engine::goalRank(const string &goal, const string &muscle) {
    static const vector<string> weightLoss{"CARDIO", "FULL", "CORE", "LEGS", "CHEST", "BACK"};
    static const vector<string> muscleGain{"CHEST", "BACK", "LEGS", "CORE", "FULL", "CARDIO"};
    static const vector<string> endurance{"CARDIO", "FULL", "LEGS", "BACK", "CORE", "CHEST"};
    const vector<string> *order = &weightLoss;
    if (goal == "MG") {
        order = &muscleGain;
    } else if (goal == "EN") {
        order = &endurance;
    }
    for (size_t index = 0; index < order->size(); index += 1) {
        if ((*order)[index] == muscle) {
            return static_cast<int>(index) + 1;
        }
    }
    return static_cast<int>(order->size()) + 1;
}

i64 engine::loadFor(const Exercise &exercise, i64 minutes, i64 rpe) {
    return minutes * rpe * (10 + 2 * exercise.intensity) / 10;
}
