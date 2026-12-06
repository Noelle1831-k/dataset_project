#include "app.hpp"

static const int MAX_HISTORY = 4096;

bool canRecord(const App &app) {
    return static_cast<int>(app.history.size()) < MAX_HISTORY;
}

void record(App &app, const Action &action) {
    app.history.push_back(action);
}

std::string undo(App &app, std::string &kind, std::string &id) {
    if (app.history.empty()) {
        return "EMPTY_HISTORY";
    }
    Action action = app.history.back();
    app.history.pop_back();
    kind = action.kind;
    id = action.id;
    if (kind == "EXADD") {
        app.exercises.erase(id);
    } else if (kind == "EXUPD") {
        Exercise *item = findExercise(app, id);
        if (item != nullptr) {
            item->minutes = action.minutes;
            item->intensity = action.intensity;
            item->calories = action.calories;
        }
    } else if (kind == "EXDEL") {
        app.exercises[id] = action.oldExercise;
    } else if (kind == "PROFILE") {
        if (action.oldUserValid) {
            app.users[id] = action.oldUser;
        } else {
            app.users.erase(id);
        }
    } else if (kind == "GEN") {
        app.plans.erase(id);
    } else if (kind == "LOG") {
        Plan *plan = findPlan(app, action.planId);
        User *user = findUser(app, id);
        if (plan != nullptr) {
            plan->completed = false;
        }
        if (user != nullptr) {
            user->sessions -= 1;
            user->totalMinutes -= action.minutes;
            user->totalCalories -= action.calories;
        }
        for (const std::string &exerciseId : action.itemIds) {
            Exercise *item = findExercise(app, exerciseId);
            if (item != nullptr && item->popularity > 0) {
                item->popularity -= 1;
            }
        }
    }
    return "";
}
