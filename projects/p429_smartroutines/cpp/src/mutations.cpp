#include "app.hpp"

std::string addExercise(App &app, const Exercise &values) {
    if (app.exercises.count(values.id) > 0) {
        return "EXISTS";
    }
    if (!canRecord(app)) {
        return "HISTORY_FULL";
    }
    Exercise item = values;
    item.popularity = 0;
    Action action;
    action.kind = "EXADD";
    action.id = item.id;
    record(app, action);
    app.exercises[item.id] = item;
    return "";
}

std::string updateExercise(App &app, const std::string &id, int minutes, int intensity, int calories) {
    Exercise *item = findExercise(app, id);
    if (item == nullptr) {
        return "NOT_FOUND";
    }
    if (!canRecord(app)) {
        return "HISTORY_FULL";
    }
    Action action;
    action.kind = "EXUPD";
    action.id = id;
    action.minutes = item->minutes;
    action.intensity = item->intensity;
    action.calories = item->calories;
    record(app, action);
    item->minutes = minutes;
    item->intensity = intensity;
    item->calories = calories;
    return "";
}

std::string deleteExercise(App &app, const std::string &id) {
    Exercise *item = findExercise(app, id);
    if (item == nullptr) {
        return "NOT_FOUND";
    }
    if (!canRecord(app)) {
        return "HISTORY_FULL";
    }
    Action action;
    action.kind = "EXDEL";
    action.id = id;
    action.oldExercise = *item;
    record(app, action);
    app.exercises.erase(id);
    return "";
}

std::string setProfile(App &app, const User &values) {
    if (!canRecord(app)) {
        return "HISTORY_FULL";
    }
    User *old = findUser(app, values.id);
    Action action;
    action.kind = "PROFILE";
    action.id = values.id;
    if (old != nullptr) {
        action.oldUser = *old;
        action.oldUserValid = true;
    }
    record(app, action);
    if (old == nullptr) {
        User created = values;
        app.users[created.id] = created;
    } else {
        old->level = values.level;
        old->goal = values.goal;
        old->maxMinutes = values.maxMinutes;
        old->equipment = values.equipment;
    }
    return "";
}

std::string generatePlan(App &app, const std::string &uid, const std::string &planId, Plan &out) {
    User *user = findUser(app, uid);
    if (user == nullptr) {
        return "USER_NOT_FOUND";
    }
    if (app.plans.count(planId) > 0) {
        return "DUP_PLAN";
    }
    std::vector<PlanItem> items = buildRoute(app, *user);
    if (items.empty()) {
        return "NO_MATCH";
    }
    if (!canRecord(app)) {
        return "HISTORY_FULL";
    }
    out.id = planId;
    out.userId = uid;
    out.items = items;
    out.minutes = 0;
    out.calories = 0;
    for (const PlanItem &part : items) {
        out.minutes += part.minutes;
        Exercise *exercise = findExercise(app, part.id);
        if (exercise != nullptr) {
            out.calories += exercise->calories;
        }
    }
    out.completed = false;
    app.plans[planId] = out;
    Action action;
    action.kind = "GEN";
    action.id = planId;
    record(app, action);
    return "";
}

std::string logPlan(App &app, const std::string &uid, const std::string &planId, int actual, int &earned) {
    User *user = findUser(app, uid);
    if (user == nullptr) {
        return "USER_NOT_FOUND";
    }
    Plan *plan = findPlan(app, planId);
    if (plan == nullptr) {
        return "PLAN_NOT_FOUND";
    }
    if (plan->userId != uid) {
        return "PLAN_USER";
    }
    if (plan->completed) {
        return "PLAN_DONE";
    }
    long long amount = static_cast<long long>(plan->calories) * actual / plan->minutes;
    earned = static_cast<int>(amount);
    if (!canRecord(app)) {
        return "HISTORY_FULL";
    }
    plan->completed = true;
    user->sessions += 1;
    user->totalMinutes += actual;
    user->totalCalories += earned;
    Action action;
    action.kind = "LOG";
    action.id = planId;
    action.planId = planId;
    action.minutes = actual;
    action.calories = earned;
    for (const PlanItem &part : plan->items) {
        action.itemIds.push_back(part.id);
        Exercise *item = findExercise(app, part.id);
        if (item != nullptr) {
            item->popularity += 1;
        }
    }
    record(app, action);
    return "";
}
