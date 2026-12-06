#include "app.hpp"

Exercise *findExercise(App &app, const std::string &id) {
    auto found = app.exercises.find(id);
    return found == app.exercises.end() ? nullptr : &found->second;
}

User *findUser(App &app, const std::string &id) {
    auto found = app.users.find(id);
    return found == app.users.end() ? nullptr : &found->second;
}

Plan *findPlan(App &app, const std::string &id) {
    auto found = app.plans.find(id);
    return found == app.plans.end() ? nullptr : &found->second;
}

Counts globalCounts(const App &app) {
    Counts counts;
    counts.exercises = static_cast<int>(app.exercises.size());
    counts.users = static_cast<int>(app.users.size());
    counts.plans = static_cast<int>(app.plans.size());
    for (const auto &entry : app.plans) {
        if (entry.second.completed) {
            counts.completed += 1;
        }
    }
    for (const auto &entry : app.users) {
        counts.minutes += entry.second.totalMinutes;
        counts.calories += entry.second.totalCalories;
    }
    return counts;
}
