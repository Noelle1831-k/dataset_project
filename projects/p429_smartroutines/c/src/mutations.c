#include "app.h"

const char *add_exercise(App *app, const Exercise *values) {
    if (find_exercise(app, values->id) != NULL) {
        return "EXISTS";
    }
    if (!can_record(app)) {
        return "HISTORY_FULL";
    }
    Exercise item = *values;
    item.popularity = 0;
    Action action;
    memset(&action, 0, sizeof(Action));
    copy_text(action.kind, 16, "EXADD");
    copy_text(action.id, MAX_ID + 1, item.id);
    record_action(app, &action);
    app->exercises[app->exercise_count] = item;
    app->exercise_count += 1;
    return NULL;
}

const char *update_exercise(App *app, const char *id, int minutes, int intensity, int calories) {
    Exercise *item = find_exercise(app, id);
    if (item == NULL) {
        return "NOT_FOUND";
    }
    if (!can_record(app)) {
        return "HISTORY_FULL";
    }
    Action action;
    memset(&action, 0, sizeof(Action));
    copy_text(action.kind, 16, "EXUPD");
    copy_text(action.id, MAX_ID + 1, id);
    action.minutes = item->minutes;
    action.intensity = item->intensity;
    action.calories = item->calories;
    record_action(app, &action);
    item->minutes = minutes;
    item->intensity = intensity;
    item->calories = calories;
    return NULL;
}

const char *delete_exercise(App *app, const char *id) {
    Exercise *item = find_exercise(app, id);
    if (item == NULL) {
        return "NOT_FOUND";
    }
    if (!can_record(app)) {
        return "HISTORY_FULL";
    }
    Action action;
    memset(&action, 0, sizeof(Action));
    copy_text(action.kind, 16, "EXDEL");
    copy_text(action.id, MAX_ID + 1, id);
    action.old_exercise = *item;
    record_action(app, &action);
    remove_exercise(app, id);
    return NULL;
}

const char *set_profile(App *app, const User *values) {
    if (!can_record(app)) {
        return "HISTORY_FULL";
    }
    User *old = find_user(app, values->id);
    Action action;
    memset(&action, 0, sizeof(Action));
    copy_text(action.kind, 16, "PROFILE");
    copy_text(action.id, MAX_ID + 1, values->id);
    if (old != NULL) {
        action.old_user = *old;
        action.old_user_valid = true;
    }
    record_action(app, &action);
    if (old == NULL) {
        app->users[app->user_count] = *values;
        app->user_count += 1;
    } else {
        old->level = values->level;
        copy_text(old->goal, 16, values->goal);
        old->max_minutes = values->max_minutes;
        copy_text(old->equipment, 16, values->equipment);
    }
    return NULL;
}

const char *generate_plan(App *app, const char *uid, const char *plan_id, Plan *out) {
    User *user = find_user(app, uid);
    if (user == NULL) {
        return "USER_NOT_FOUND";
    }
    if (find_plan(app, plan_id) != NULL) {
        return "DUP_PLAN";
    }
    PlanItem items[MAX_ITEMS];
    int count = build_route(app, user, items);
    if (count == 0) {
        return "NO_MATCH";
    }
    if (!can_record(app)) {
        return "HISTORY_FULL";
    }
    memset(out, 0, sizeof(Plan));
    copy_text(out->id, MAX_ID + 1, plan_id);
    copy_text(out->user_id, MAX_ID + 1, uid);
    out->item_count = count;
    int index = 0;
    while (index < count) {
        out->items[index] = items[index];
        out->minutes += items[index].minutes;
        Exercise *item = find_exercise(app, items[index].id);
        if (item != NULL) {
            out->calories += item->calories;
        }
        index += 1;
    }
    app->plans[app->plan_count] = *out;
    app->plan_count += 1;
    Action action;
    memset(&action, 0, sizeof(Action));
    copy_text(action.kind, 16, "GEN");
    copy_text(action.id, MAX_ID + 1, plan_id);
    record_action(app, &action);
    return NULL;
}

const char *log_plan(App *app, const char *uid, const char *plan_id, int actual, int *earned) {
    User *user = find_user(app, uid);
    if (user == NULL) {
        return "USER_NOT_FOUND";
    }
    Plan *plan = find_plan(app, plan_id);
    if (plan == NULL) {
        return "PLAN_NOT_FOUND";
    }
    if (strcmp(plan->user_id, uid) != 0) {
        return "PLAN_USER";
    }
    if (plan->completed) {
        return "PLAN_DONE";
    }
    *earned = (int)((long long)plan->calories * actual / plan->minutes);
    if (!can_record(app)) {
        return "HISTORY_FULL";
    }
    plan->completed = true;
    user->sessions += 1;
    user->total_minutes += actual;
    user->total_calories += *earned;
    Action action;
    memset(&action, 0, sizeof(Action));
    copy_text(action.kind, 16, "LOG");
    copy_text(action.id, MAX_ID + 1, plan_id);
    copy_text(action.plan_id, MAX_ID + 1, plan_id);
    action.minutes = actual;
    action.calories = *earned;
    int index = 0;
    while (index < plan->item_count) {
        copy_text(action.item_ids[index], MAX_ID + 1, plan->items[index].id);
        Exercise *item = find_exercise(app, plan->items[index].id);
        if (item != NULL) {
            item->popularity += 1;
        }
        index += 1;
    }
    action.item_count = plan->item_count;
    record_action(app, &action);
    return NULL;
}
