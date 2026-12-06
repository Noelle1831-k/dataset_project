#include "app.hpp"

#include <algorithm>

using namespace std;

namespace ranking {

int goal_weight(const string &goal, const string &category) {
    if (goal == "strength") {
        if (category == "strength") { return 3; }
        if (category == "cardio") { return 1; }
        if (category == "mobility") { return 1; }
    } else if (goal == "cardio") {
        if (category == "strength") { return 1; }
        if (category == "cardio") { return 3; }
        if (category == "mobility") { return 1; }
    } else if (goal == "mobility") {
        if (category == "strength") { return 1; }
        if (category == "cardio") { return 1; }
        if (category == "mobility") { return 3; }
    } else if (goal == "loss") {
        if (category == "strength") { return 2; }
        if (category == "cardio") { return 3; }
        if (category == "mobility") { return 1; }
    }
    return 1;
}

int exercise_score(const Profile &profile, const Exercise &exercise) {
    int weight = goal_weight(profile.goal, exercise.category);
    int gap = exercise.intensity - profile.level;
    if (gap < 0) {
        gap = -gap;
    }
    int closeness = 10 - gap;
    int duration_bonus = 40 - exercise.duration;
    if (duration_bonus < 0) {
        duration_bonus = 0;
    }
    return weight * 100 + closeness * 6 + duration_bonus;
}

vector<Exercise> order_candidates(const Profile &profile, vector<Exercise> exercises) {
    sort(exercises.begin(), exercises.end(), [&profile](const Exercise &left, const Exercise &right) {
        int left_score = exercise_score(profile, left);
        int right_score = exercise_score(profile, right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left.eid < right.eid;
    });
    return exercises;
}

Plan plan_for_profile(Store &store, const string &uid, const Profile &profile) {
    Plan plan;
    plan.uid = uid;
    vector<Exercise> ordered = order_candidates(profile, storelib::all_exercises(store));
    for (const Exercise &exercise : ordered) {
        if (plan.items.size() >= 5) {
            break;
        }
        if (plan.total + exercise.duration > profile.minutes) {
            continue;
        }
        PlanItem item;
        item.eid = exercise.eid;
        item.duration = exercise.duration;
        plan.items.push_back(item);
        plan.total += exercise.duration;
    }
    int used_blocks = (plan.total + 29) / 30;
    if (used_blocks > 7) {
        used_blocks = 7;
    }
    plan.rest_days = 7 - used_blocks;
    return plan;
}

}
