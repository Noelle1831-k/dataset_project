#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

struct Candidate {
    int sortScore;
    string exId;
    const Exercise *exercise;
};

bool candidateOrder(const Candidate &left, const Candidate &right) {
    if (left.sortScore != right.sortScore) {
        return left.sortScore < right.sortScore;
    }
    return lessText(left.exId, right.exId);
}

} // namespace

vector<string> OperationEngine::registerUser(const string &uidToken,
                                             const string &goalToken,
                                             const string &levelToken,
                                             const string &equipToken) {
    string uid = decodeUid(uidToken);
    i64 level = decodeInt(levelToken, "level");
    i64 equipment = decodeInt(equipToken, "equip");
    User user = buildUser(uid, goalToken, level, equipment);
    registry.add(user);
    journal.record("REGISTER", uid, nullptr);
    return {"OK REGISTER " + uid};
}

vector<string> OperationEngine::logWorkout(const string &uidToken,
                                           const string &exToken,
                                           const string &minuteToken,
                                           const string &rpeToken) {
    string uid = decodeUid(uidToken);
    User &user = registry.get(uid);
    string exId = upperText(exToken);
    const Exercise *exercise = findExercise(exId);
    if (exercise == nullptr) {
        throw EngineError(Status::NotFound, "NOT_FOUND", exId);
    }
    i64 minutes = decodeInt(minuteToken, "minutes", true, 1, true, 180);
    i64 rpe = decodeInt(rpeToken, "rpe", true, 1, true, 10);
    i64 load = loadFor(*exercise, minutes, rpe);
    journal.record("LOG", uid, &user);
    user.totalLoad += load;
    user.sessions += 1;
    user.entries.push_back({exId, minutes, rpe, load, exercise->muscle});
    vector<string> lines{"OK LOG " + uid + " " + to_string(load)};
    if (load >= ALERT_LOAD) {
        lines.push_back("ALERT HIGH_LOAD " + uid + " " + to_string(load));
    }
    return lines;
}

vector<string> OperationEngine::buildPlan(const string &uidToken) {
    string uid = decodeUid(uidToken);
    User &user = registry.get(uid);
    i64 maximum = min<i64>(5, user.level + 1);
    i64 target = min<i64>(5, user.level + 1);
    vector<Candidate> choices;
    for (const Exercise &item : exerciseCatalog()) {
        if (find(item.goals.begin(), item.goals.end(), user.goal) == item.goals.end()) {
            continue;
        }
        if ((item.equipment & user.equipment) != item.equipment) {
            continue;
        }
        if (item.intensity > maximum) {
            continue;
        }
        i64 score = 40 - static_cast<i64>(abs(item.intensity - static_cast<int>(target))) * 5;
        score += (7 - goalRank(user.goal, item.muscle)) * 4;
        choices.push_back({static_cast<int>(-score), item.exId, &item});
    }
    sort(choices.begin(), choices.end(), candidateOrder);
    if (choices.empty()) {
        throw EngineError(Status::Empty, "EMPTY", "plan");
    }
    vector<const Exercise *> selected;
    set<string> muscles;
    for (const Candidate &choice : choices) {
        if (muscles.count(choice.exercise->muscle) == 0) {
            selected.push_back(choice.exercise);
            muscles.insert(choice.exercise->muscle);
        }
        if (selected.size() == 4) {
            break;
        }
    }
    if (selected.size() < 4) {
        for (const Candidate &choice : choices) {
            if (find(selected.begin(), selected.end(), choice.exercise) == selected.end()) {
                selected.push_back(choice.exercise);
            }
            if (selected.size() == 4) {
                break;
            }
        }
    }
    i64 sets = 2 + (user.level >= 3 ? 1 : 0) + (user.level >= 5 ? 1 : 0);
    i64 reps = 0;
    if (user.goal == "WL") {
        reps = 10 + (5 - user.level) * 2;
    } else if (user.goal == "MG") {
        reps = 6 + user.level * 2;
    } else {
        reps = 12 + user.level * 3;
    }
    vector<string> lines{"PLAN " + uid + " " + to_string(selected.size())};
    for (const Exercise *item : selected) {
        lines.push_back("ITEM " + item->exId + " " + to_string(sets) + " " + to_string(reps));
    }
    return lines;
}
