#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::registerProfile(Registry &registry, Journal &journal,
                                       const unordered_map<string, string> &args) {
    requireKeys(args, {"user", "goal", "level", "equipment", "minutes"});
    Profile fresh = buildProfile(args);
    Profile *old = registry.getProfile(fresh.user);
    journal.recordProfile(old, fresh.user);
    carryTotals(fresh, old);
    registry.upsertProfile(fresh);
    vector<string> lines;
    lines.push_back("OK REGISTER user=" + fresh.user + " goal=" + fresh.goal
        + " level=" + to_string(fresh.level) + " minutes=" + to_string(fresh.minutes));
    return lines;
}

vector<string> engine::addExerciseCommand(Registry &registry, Journal &journal,
                                          const unordered_map<string, string> &args) {
    requireKeys(args, {"ex", "name", "muscle", "equipment", "level", "minutes", "intensity"});
    Exercise exercise = buildExercise(args);
    if (registry.getExercise(exercise.ex) != nullptr) {
        throw EngineError("DUPLICATE");
    }
    journal.recordLibrary(registry.exerciseCount());
    registry.addExercise(exercise);
    vector<string> lines;
    lines.push_back("OK ADDEX ex=" + exercise.ex + " muscle=" + exercise.muscle
        + " equipment=" + exercise.equipment + " level=" + to_string(exercise.level)
        + " minutes=" + to_string(exercise.minutes)
        + " intensity=" + to_string(exercise.intensity));
    return lines;
}

vector<string> engine::generatePlan(Registry &registry,
                                    const unordered_map<string, string> &args) {
    requireKeys(args, {"user"});
    Profile *profile = registry.getProfile(args.at("user"));
    if (profile == nullptr) {
        throw EngineError("NOT_FOUND");
    }
    PlanResult result = buildPlan(registry, *profile);
    if (result.items.empty()) {
        throw EngineError("NO_MATCH");
    }
    vector<string> lines;
    lines.push_back("PLAN user=" + profile->user + " goal=" + profile->goal
        + " minutes=" + to_string(result.totalMinutes)
        + " count=" + to_string(result.items.size())
        + " score=" + to_string(result.totalScore));
    for (const PlanItem &item : result.items) {
        lines.push_back("ITEM slot=" + to_string(item.slot) + " ex=" + item.exercise.ex
            + " muscle=" + item.exercise.muscle
            + " minutes=" + to_string(item.exercise.minutes)
            + " intensity=" + to_string(item.exercise.intensity)
            + " score=" + to_string(item.score));
    }
    return lines;
}

vector<string> engine::logSession(Registry &registry, Journal &journal,
                                  const unordered_map<string, string> &args) {
    requireKeys(args, {"user", "ex", "reps", "effort"});
    i64 reps = decodeInt(args, "reps", 1, 100);
    i64 effort = decodeInt(args, "effort", 1, 5);
    Profile *profile = registry.getProfile(args.at("user"));
    Exercise *exercise = registry.getExercise(args.at("ex"));
    if (profile == nullptr || exercise == nullptr) {
        throw EngineError("NOT_FOUND");
    }
    i64 points = (exercise->intensity * 10 + reps) * effort / 5;
    journal.recordProfile(profile, profile->user);
    i64 previousPoints = profile->points;
    profile->sessions += 1;
    profile->points += points;
    profile->totalMinutes += exercise->minutes;
    profile->totalReps += reps;
    profile->totalEffort += effort;
    profile->effortHist[static_cast<size_t>(effort)] += 1;
    profile->musclePoints[exercise->muscle] += points;
    vector<string> lines;
    lines.push_back("OK LOG user=" + profile->user + " ex=" + exercise->ex
        + " points=" + to_string(points) + " sessions=" + to_string(profile->sessions)
        + " total_points=" + to_string(profile->points));
    if (points >= 40) {
        lines.push_back("ALERT user=" + profile->user + " code=HIGH_EFFORT value="
            + to_string(points));
    }
    if (previousPoints < 500 && profile->points >= 500) {
        lines.push_back("ALERT user=" + profile->user + " code=MILESTONE value="
            + to_string(profile->points));
    }
    return lines;
}
