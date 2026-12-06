#include "app.h"

bool can_record(const App *app) {
    return app->history_count < MAX_HISTORY;
}

void record_action(App *app, const Action *action) {
    if (app->history_count < MAX_HISTORY) {
        app->history[app->history_count] = *action;
        app->history_count += 1;
    }
}

const char *undo_action(App *app, char kind[16], char id[MAX_ID + 1]) {
    if (app->history_count == 0) {
        return "EMPTY_HISTORY";
    }
    app->history_count -= 1;
    Action action = app->history[app->history_count];
    copy_text(kind, 16, action.kind);
    copy_text(id, MAX_ID + 1, action.id);
    if (strcmp(action.kind, "EXADD") == 0) {
        remove_exercise(app, action.id);
    } else if (strcmp(action.kind, "EXUPD") == 0) {
        Exercise *item = find_exercise(app, action.id);
        if (item != NULL) {
            item->minutes = action.minutes;
            item->intensity = action.intensity;
            item->calories = action.calories;
        }
    } else if (strcmp(action.kind, "EXDEL") == 0) {
        if (app->exercise_count < MAX_EXERCISES) {
            app->exercises[app->exercise_count] = action.old_exercise;
            app->exercise_count += 1;
        }
    } else if (strcmp(action.kind, "PROFILE") == 0) {
        if (action.old_user_valid) {
            User *user = find_user(app, action.id);
            if (user == NULL && app->user_count < MAX_USERS) {
                app->users[app->user_count] = action.old_user;
                app->user_count += 1;
            } else if (user != NULL) {
                *user = action.old_user;
            }
        } else {
            remove_user(app, action.id);
        }
    } else if (strcmp(action.kind, "GEN") == 0) {
        remove_plan(app, action.id);
    } else if (strcmp(action.kind, "LOG") == 0) {
        Plan *plan = find_plan(app, action.plan_id);
        User *user = find_user(app, action.id);
        if (plan != NULL) {
            plan->completed = false;
        }
        if (user != NULL) {
            user->sessions -= 1;
            user->total_minutes -= action.minutes;
            user->total_calories -= action.calories;
        }
        int index = 0;
        while (index < action.item_count) {
            Exercise *item = find_exercise(app, action.item_ids[index]);
            if (item != NULL && item->popularity > 0) {
                item->popularity -= 1;
            }
            index += 1;
        }
    }
    return NULL;
}
